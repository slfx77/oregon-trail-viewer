using System.Globalization;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Localization;
using OregonTrailViewer.Core.Operations;
using OregonTrailViewer.Core.Presentation;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Operations;
using Xunit;
using Fixture = OregonTrailViewer.Tests.Core.OregonResourceSnapshotFixture;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks original embedded-resource bytes through retained catalog, preview, extraction and conversion lifetimes.</summary>
public sealed class OregonResourceSnapshotTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), $"OtvResourceSnapshot-{Guid.NewGuid():N}");

    /// <summary>Creates one private fixture directory, unrelated to the user's source corpus.</summary>
    public OregonResourceSnapshotTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes the private outputs after every source, cursor and browser lease has retired.</summary>
    public void Dispose() => Directory.Delete(_root, recursive: true);

    /// <summary>The exact catalog entries and scanner nodes keep original bytes and text after their module is rewritten and deleted.</summary>
    /// <param name="pe">Whether original identities include PE languages or NE allocation padding.</param>
    /// <returns>Completion after actual preview, extraction and registered conversion outputs are checked.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task CatalogPreviewExtractionAndConversionShareOriginalResources(bool pe)
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "strings.dll");
        await File.WriteAllBytesAsync(path, Fixture.Strings(pe), token);
        using var baseline = ResourceContainer.Load(path, token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(path, cancellationToken: token);
        await using var lease = workspace.Session.AcquireCurrent()!;
        var snapshot = lease.Snapshot;
        var source = Assert.IsType<OregonAssetSource>(snapshot.Source);
        var content = await source.LoadAsync(token);
        Assert.Equal(pe ? 2 : 1, content.Catalog.Count);
        var original = content.Catalog.ToDictionary(entry => entry.Id,
            entry => baseline.LoadResourceBytesById(entry.Resource!.Value), StringComparer.Ordinal);
        Assert.All(content.Catalog, entry => Assert.Equal(NodeKind.StringTable, entry.ConvertibleNode!.Kind));

        await File.WriteAllBytesAsync(path, Fixture.Strings(pe, replacement: true), token);
        using (var current = ResourceContainer.Load(path, token))
        {
            Assert.NotEqual(original[content.Catalog[0].Id], current.LoadResourceBytesById(content.Catalog[0].Resource!.Value));
        }
        File.Delete(path);
        Assert.Same(content, await source.LoadAsync(token));
        var strings = AppStrings.Create(CultureInfo.InvariantCulture);
        foreach (var entry in content.Catalog)
        {
            var node = entry.ConvertibleNode!;
            Assert.Equal(entry.Resource, node.ResourceIdentity);
            Assert.Equal(original[entry.Id].LongLength, entry.SizeBytes);
            Assert.Equal(original[entry.Id], await ReadOriginalAsync(source, new AssetReference(source.Id, entry.Id), token));
            using (var resources = node.OpenResources(token))
            {
                Assert.Equal(original[entry.Id], resources.LoadResourceBytesById(entry.Resource!.Value));
            }
            var expectedText = entry.Resource!.Value.LanguageId == 0x407 ? Fixture.German : Fixture.English;
            var preview = await ScanDocumentPreparation.PrepareAsync(node, snapshot, token);
            Assert.Equal(expectedText, Assert.Single(preview.Properties).Value.Resolve(strings));
            var extracted = await new OregonOperations().ExecuteAsync(
                new AssetExtractionRequest(entry, _root, Path.Combine(_root, "originals"), false, source), token);
            Assert.Equal(original[entry.Id], await File.ReadAllBytesAsync(extracted, token));
        }

        var nodes = content.Catalog.Select(entry => entry.ConvertibleNode!).ToArray();
        var results = await new OregonOperations().ExecuteAsync(new BatchConversionRequest(nodes,
            Path.Combine(_root, "converted"), new ConversionOptions(_root)), token);
        Assert.Equal(nodes.Length, results.Count);
        foreach (var result in results)
        {
            Assert.True(result.Success, result.Message);
            Assert.Contains(result.Source, nodes);
            var expectedText = result.Source.ResourceLanguageId == 0x407 ? Fixture.German : Fixture.English;
            var rows = await File.ReadAllLinesAsync(result.OutputPath!, token);
            Assert.Equal(2, rows.Length);
            Assert.Equal("block_id,string_id,value", rows[0]);
            Assert.Equal($"1,0,{expectedText}", rows[1]);
        }
    }

    /// <summary>Scanner-created descriptors use their original language's pixels and sibling palette after both physical files disappear.</summary>
    /// <returns>Completion after prepared pixels and actual registered PNG outputs are checked independently.</returns>
    [Fact]
    public async Task DescriptorAndSiblingPaletteStayInTheOriginalLanguageSnapshot()
    {
        var token = TestContext.Current.CancellationToken;
        var target = Path.Combine(_root, "a-target.dll");
        var donor = Path.Combine(_root, "b-palette.dll");
        await File.WriteAllBytesAsync(target, Fixture.Images(), token);
        await File.WriteAllBytesAsync(donor, Fixture.Palettes(), token);
        await using var source = new OregonAssetSource(_root);
        var content = await source.LoadAsync(token);
        var nodes = content.Catalog.Where(entry => entry.ConvertibleNode?.Kind == NodeKind.BitmapDescriptor)
            .Select(entry => entry.ConvertibleNode!).ToArray();
        Assert.Equal(2, nodes.Length);
        Assert.All(nodes, node => Assert.Equal(target, node.FilePath));
        await File.WriteAllBytesAsync(target, Fixture.Images(replacement: true), token);
        await File.WriteAllBytesAsync(donor, Fixture.Palettes(replacement: true), token);
        File.Delete(target);
        File.Delete(donor);

        foreach (var node in nodes)
        {
            var pixels = BitmapResourceConverter.PrepareImage(node, token).RenderIndexed(token);
            using var image = Image.LoadPixelData<Rgba32>(pixels.Pixels.Span, pixels.Width, pixels.Height);
            AssertDescriptorPixels(image, node.ResourceLanguageId);
        }
        var results = await new OregonOperations().ExecuteAsync(new BatchConversionRequest(nodes,
            Path.Combine(_root, "converted"), new ConversionOptions(_root)), token);
        Assert.Equal(2, results.Count);
        Assert.NotEqual(results[0].OutputPath, results[1].OutputPath);
        foreach (var result in results)
        {
            Assert.True(result.Success, result.Message);
            using var image = await Image.LoadAsync<Rgba32>(result.OutputPath!, token);
            AssertDescriptorPixels(image, result.Source.ResourceLanguageId);
        }
    }

    /// <summary>A retained browser lease keeps embedded originals available to an admitted job after the browser selects another source.</summary>
    /// <returns>Completion after extraction retires the exact old source through the Shared job owner.</returns>
    [Fact]
    public async Task ReplacementRetainsOriginalResourcesUntilOwnedExtractionDrains()
    {
        var token = TestContext.Current.CancellationToken;
        var oldPath = Path.Combine(_root, "old.dll");
        var newPath = Path.Combine(_root, "new.dll");
        await File.WriteAllBytesAsync(oldPath, Fixture.Strings(false), token);
        await File.WriteAllBytesAsync(newPath, Fixture.Strings(false, replacement: true), token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(oldPath, cancellationToken: token);
        await using var lease = workspace.Session.AcquireCurrent()!;
        var snapshot = lease.Snapshot;
        var source = Assert.IsType<OregonAssetSource>(snapshot.Source);
        var content = await source.LoadAsync(token);
        var entry = Assert.Single(content.Catalog);
        var expected = await ReadOriginalAsync(source, new AssetReference(source.Id, entry.Id), token);
        File.Delete(oldPath);
        await workspace.OpenAsync(newPath, cancellationToken: token);
        Assert.True(snapshot.CancellationToken.IsCancellationRequested);
        Assert.False(workspace.Session.IsCurrent(snapshot));
        Assert.Same(content, await source.LoadAsync(token));

        var request = new AssetExtractionRequest(entry, _root, Path.Combine(_root, "extracted"), false, source);
        await using var jobs = new OwnedSequentialJob<AssetExtractionRequest, string>(new OregonOperations());
        var outcome = await jobs.RunAsync(new SequentialOperationRequest<AssetExtractionRequest, string>([request]), lease, token);
        Assert.Equal(OperationJobOutcome.Completed, outcome.Outcome);
        Assert.False(outcome.CancellationRequested);
        Assert.Null(outcome.ExecutionFailure);
        Assert.Null(outcome.CleanupFailure);
        Assert.Null(outcome.FailedInputOwner);
        var result = Assert.Single(outcome.Results);
        Assert.Same(request, result.Input);
        Assert.Equal(expected, await File.ReadAllBytesAsync(result.Result, token));
        Assert.Throws<ObjectDisposedException>(() => { _ = source.LoadAsync(token); });
        Assert.Throws<ObjectDisposedException>(() =>
        {
            using var resources = entry.ConvertibleNode!.OpenResources(token);
        });
    }

    /// <summary>Borrowed language views do not retire cached modules, and sealing refuses new paths before opening a later file.</summary>
    /// <returns>Completion after original bytes and closed admission are verified.</returns>
    [Fact]
    public async Task SealedInputsNeverRecaptureChangedOrUnknownPaths()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "retained.dll");
        var unknown = Path.Combine(_root, "later.dll");
        await File.WriteAllBytesAsync(path, Fixture.Strings(true), token);
        using var inputs = new OregonResourceInputs();
        byte[] expected;
        using (var first = inputs.Load(path, 0x407, token))
        {
            expected = first.LoadResource(6, 1);
        }
        inputs.Seal();
        await File.WriteAllBytesAsync(path, Fixture.Strings(true, replacement: true), token);
        await File.WriteAllBytesAsync(unknown, Fixture.Strings(true), token);
        using var second = inputs.Load(path, 0x407, token);
        Assert.Equal(expected, second.LoadResource(6, 1));
        File.Delete(path);
        using (var third = inputs.Load(path, 0x407, token))
        {
            Assert.Equal(expected, third.LoadResource(6, 1));
        }
        Assert.Throws<InvalidOperationException>(() => inputs.Load(unknown, null, token));
        using var canceled = CancellationTokenSource.CreateLinkedTokenSource(token);
        await canceled.CancelAsync();
        var failure = Assert.ThrowsAny<OperationCanceledException>(() => inputs.Load(path, null, canceled.Token));
        Assert.Equal(canceled.Token, failure.CancellationToken);
        inputs.Dispose();
        Assert.Throws<ObjectDisposedException>(() => inputs.Load(path, null, token));
        Assert.Throws<ObjectDisposedException>(() => second.LoadResource(6, 1));
    }

    /// <summary>A canceled or failed scan can be retired without permitting reuse or publishing a partial catalog.</summary>
    /// <param name="canceled">Chooses pre-cancellation instead of a malformed later container after an earlier valid module.</param>
    /// <returns>Completion after the original terminal scan and source disposal.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task CanceledOrFailedScanClosesSourceAdmission(bool canceled)
    {
        var token = TestContext.Current.CancellationToken;
        await File.WriteAllBytesAsync(Path.Combine(_root, "a-valid.dll"), Fixture.Strings(true), token);
        var malformed = Fixture.Strings(true);
        PeFixtures.U32(malformed, PeFixtures.ResourceOffset + 20, 0x80000000);
        await File.WriteAllBytesAsync(Path.Combine(_root, "z-invalid.dll"), malformed, token);
        await using var source = new OregonAssetSource(_root);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        if (canceled)
        {
            await cancellation.CancelAsync();
            var failure = await Assert.ThrowsAnyAsync<OperationCanceledException>(() => source.LoadAsync(cancellation.Token));
            Assert.Equal(cancellation.Token, failure.CancellationToken);
        }
        else
        {
            await Assert.ThrowsAsync<InvalidDataException>(() => source.LoadAsync(token));
        }
        await RetireAsync(source);
        Assert.Throws<ObjectDisposedException>(() => { _ = source.LoadAsync(token); });
    }

    /// <summary>An unknown occurrence cannot obtain another resource's bytes through either direct reads or source-backed extraction.</summary>
    /// <returns>Completion after both actual consumer paths reject the forged identity.</returns>
    [Fact]
    public async Task UnknownOccurrenceDoesNotFallBackToResourceIdentity()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "original.dll");
        await File.WriteAllBytesAsync(path, Fixture.Strings(false), token);
        await using var source = new OregonAssetSource(path);
        var entry = Assert.Single((await source.LoadAsync(token)).Catalog);
        await Assert.ThrowsAsync<ArgumentException>(() => ReadOriginalAsync(source,
            new AssetReference(source.Id, entry.Id, "unknown-original-occurrence"), token));
        var unknown = entry with { Id = entry.Id + "&occurrence=missing" };
        await Assert.ThrowsAsync<FileNotFoundException>(() => ReadOriginalAsync(source, new AssetReference(source.Id, unknown.Id), token));
        var output = Path.Combine(_root, "rejected");
        await Assert.ThrowsAsync<FileNotFoundException>(() => new OregonOperations().ExecuteAsync(
            new AssetExtractionRequest(unknown, _root, output, false, source), token));
        Assert.False(Directory.Exists(output) && Directory.EnumerateFiles(output, "*", SearchOption.AllDirectories).Any());
        Assert.NotEmpty(await ReadOriginalAsync(source, new AssetReference(source.Id, entry.Id), token));
    }

    /// <summary>Reads one exact catalog occurrence through the actual source interface without reopening its module path.</summary>
    /// <param name="source">The caller-retained source.</param><param name="reference">The exact occurrence identity.</param>
    /// <param name="cancellationToken">The unchanged read request token.</param><returns>The complete tiny original payload.</returns>
    private static async Task<byte[]> ReadOriginalAsync(OregonAssetSource source, AssetReference reference, CancellationToken cancellationToken)
    {
        await using var stream = await source.OpenReadAsync(reference, cancellationToken);
        var bytes = new byte[checked((int)stream.Length)];
        await stream.ReadExactlyAsync(bytes, cancellationToken);
        return bytes;
    }

    /// <summary>Checks independently authored language-specific pixels rather than comparing two uses of the same converter.</summary>
    /// <param name="image">The actual rendered or decoded PNG.</param><param name="language">The original descriptor's exact language.</param>
    private static void AssertDescriptorPixels(Image<Rgba32> image, ushort? language)
    {
        Assert.Equal(2, image.Width);
        Assert.Equal(1, image.Height);
        if (language == 0x407)
        {
            Assert.Equal(new Rgba32(50, 51, 52, 255), image[0, 0]);
            Assert.Equal(new Rgba32(40, 41, 42, 255), image[1, 0]);
        }
        else
        {
            Assert.Equal((ushort)0x409, language);
            Assert.Equal(new Rgba32(10, 11, 12, 255), image[0, 0]);
            Assert.Equal(new Rgba32(20, 21, 22, 255), image[1, 0]);
        }
    }

    /// <summary>Awaits one freshly obtained source-retirement value without reusing its awaitable.</summary>
    /// <param name="source">The source whose completed scan must drain before its captured resources retire.</param>
    /// <returns>Completion of this explicit disposal attempt.</returns>
    private static async Task RetireAsync(OregonAssetSource source) => await source.DisposeAsync();
}
