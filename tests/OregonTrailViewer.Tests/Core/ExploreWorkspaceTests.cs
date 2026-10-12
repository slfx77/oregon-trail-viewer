using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Assets;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class ExploreWorkspaceTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvExplore-" + Guid.NewGuid().ToString("N"));
    public ExploreWorkspaceTests() => Directory.CreateDirectory(_root);
    public void Dispose() => Directory.Delete(_root, true);

    [Fact]
    public async Task SharedSourceReadsDistinctResourceNamesAndLanguages()
    {
        var token = TestContext.Current.CancellationToken;
        var numeric = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        var named = new ResourceEntry(ResourceId.FromName("../type"), ResourceId.FromName("../name"), 0x409);
        var path = Path.Combine(_root, "resource.dll");
        await File.WriteAllBytesAsync(path, PeFixtures.Build([(numeric, [1]), (numeric with { LanguageId = 0x407 }, [2]), (named, [3])]), token);
        await using var source = new OregonAssetSource(path);
        var entries = new List<AssetEntry>();
        await foreach (var entry in source.EnumerateAsync(cancellationToken: token)) entries.Add(entry);
        Assert.Equal(3, entries.Select(e => e.Reference).Distinct().Count());
        var payloads = new List<int>();
        foreach (var entry in entries)
        {
            await using var stream = await source.OpenReadAsync(entry.Reference, token);
            payloads.Add(stream.ReadByte());
        }
        Assert.Equal([1, 2, 3], payloads.Order());
        await Assert.ThrowsAsync<ArgumentException>(async () => await source.OpenReadAsync(new AssetReference("foreign", entries[0].Reference.Path), token));
        await Assert.ThrowsAnyAsync<OperationCanceledException>(async () => await source.OpenReadAsync(entries[0].Reference, new CancellationToken(true)));
    }

    [Fact]
    public async Task ReplacingSourceKeepsTheCapturedBatchOnItsOriginalSourceAndPaths()
    {
        var token = TestContext.Current.CancellationToken;
        var oldRoot = Directory.CreateDirectory(Path.Combine(_root, "old")).FullName;
        var oldNested = Directory.CreateDirectory(Path.Combine(oldRoot, "nested")).FullName;
        var newRoot = Directory.CreateDirectory(Path.Combine(_root, "new")).FullName;
        HeaderFixtures.WriteWave(oldNested, "sound.wav", 22050, 1, 8, 20);
        HeaderFixtures.WriteWave(newRoot, "sound.wav", 11025, 1, 8, 30);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(oldRoot, cancellationToken: token);
        await using var jobLease = workspace.Session.AcquireCurrent();
        var original = jobLease!.Snapshot;
        var content = await ((OregonAssetSource)original.Source).LoadAsync(token);
        var selected = content.Scan.Root.Descendants().Where(node => node.IsConvertible).ToArray();
        await workspace.OpenAsync(newRoot, cancellationToken: token);
        Assert.True(original.CancellationToken.IsCancellationRequested);
        Assert.False(workspace.Session.IsCurrent(original));
        var result = Assert.Single(await new BatchConverter(Path.Combine(_root, "output")).RunAsync(selected,
            new ConversionOptions(oldRoot), cancellationToken: token));
        Assert.True(result.Success, result.Message);
        Assert.Contains("nested", result.OutputPath!, StringComparison.Ordinal);
        Assert.Equal(await File.ReadAllBytesAsync(selected[0].FilePath, token), await File.ReadAllBytesAsync(result.OutputPath!, token));
        await using var retained = await original.Source.OpenReadAsync(new AssetReference(original.Source.Id, content.Catalog[0].Id), token);
        Assert.Equal(content.Catalog[0].SizeBytes, retained.Length);
    }

    [Fact]
    public async Task RefreshInvalidOpenAndThrowingRetirementPreserveSourceOwnership()
    {
        var token = TestContext.Current.CancellationToken;
        await File.WriteAllTextAsync(Path.Combine(_root, "asset.txt"), "payload", token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var original = workspace.Session.Current!;
        await workspace.OpenAsync(_root, cancellationToken: token);
        Assert.Same(original, workspace.Session.Current);
        await Assert.ThrowsAsync<FileNotFoundException>(() => workspace.OpenAsync(Path.Combine(_root, "missing"), cancellationToken: token));
        Assert.Same(original, workspace.Session.Current);
        await using var lease = workspace.Session.AcquireCurrent();
        using var registration = original.CancellationToken.Register(() => throw new InvalidOperationException("retirement callback"));
        await Assert.ThrowsAsync<AggregateException>(() => workspace.OpenAsync(_root, refresh: true, cancellationToken: token));
        Assert.NotSame(original, workspace.Session.Current);
        var source = (OregonAssetSource)workspace.Session.Current!.Source;
        Assert.Single((await source.LoadAsync(token)).Catalog);
    }
}
