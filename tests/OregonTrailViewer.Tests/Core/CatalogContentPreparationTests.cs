using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Browsing;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises leased original-byte inspection through actual Oregon catalogs and resource readers.</summary>
public sealed class CatalogContentPreparationTests : IDisposable
{
    private static readonly byte[] Payload = [0, 0x81, 0xff, 0x20, 0x0a];
    private static readonly byte[] GermanPayload = [0x47, 0, 0x81];
    private static readonly byte[] NamedPayload = [0x4e, 0xff, 0, 0x20];
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvCatalogContent-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates one private source directory for each test instance.</summary>
    public CatalogContentPreparationTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes fixture files after readers and their source sessions have retired.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>A loose catalog entry exposes exact offsets and original binary search bytes without conversion.</summary>
    [Fact]
    public async Task LooseFileOffsetsAndSearchUseOriginalBytes()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "payload.bin");
        var bytes = new byte[9000];
        Array.Fill(bytes, (byte)'.');
        Payload.CopyTo(bytes, 4093);
        await File.WriteAllBytesAsync(path, bytes, token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(path, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var entry = Assert.Single(await CatalogAsync(snapshot, token));
        await using var reader = await CatalogContentPreparation.CreateAsync(snapshot, entry, token);
        Assert.Equal(new AssetReference(snapshot.Source.Id, entry.Id), reader.Reference);
        Assert.Equal(bytes.Length, reader.Length);
        Assert.Equal(snapshot.CancellationToken, reader.SourceCancellation);
        var page = await reader.ReadAsync(4088, 24, token);
        Assert.Equal(4088, page.Offset);
        Assert.Equal(bytes.Length, page.TotalLength);
        Assert.Equal(bytes[4088..4112], page.Bytes.ToArray());
        Assert.Equal(4093L, await reader.FindAsync(Payload, 0, token));
        Assert.Null(await reader.FindAsync(Payload, 4094, token));
        Assert.Equal(bytes[5..12], (await reader.ReadAsync(5, 7, token)).Bytes.ToArray());
    }

    /// <summary>PE named/numeric resources and language variants remain distinct original byte occurrences.</summary>
    /// <param name="pe64">Whether the synthetic resource container uses the PE32+ optional header.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task PeResourceReadersPreserveNamesLanguagesAndBytes(bool pe64)
    {
        var token = TestContext.Current.CancellationToken;
        var numeric = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        var german = numeric with { LanguageId = 0x407 };
        var named = new ResourceEntry(ResourceId.FromName("../type"), ResourceId.FromName("../name"), 0x409);
        var path = Path.Combine(_root, "resources.dll");
        await File.WriteAllBytesAsync(path,
            PeFixtures.Build([(numeric, Payload), (german, GermanPayload), (named, NamedPayload)], pe64), token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(path, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var catalog = await CatalogAsync(snapshot, token);
        Assert.Equal(3, catalog.Count);
        var expected = new Dictionary<ResourceEntry, byte[]>
        {
            [numeric] = Payload,
            [german] = GermanPayload,
            [named] = NamedPayload
        };
        foreach (var entry in catalog)
        {
            var identity = Assert.IsType<ResourceEntry>(entry.Resource);
            var bytes = expected[identity];
            await using var reader = await CatalogContentPreparation.CreateAsync(snapshot, entry, token);
            Assert.Equal(new AssetReference(snapshot.Source.Id, entry.Id), reader.Reference);
            Assert.Equal(bytes.Length, reader.Length);
            Assert.Equal(bytes, (await reader.ReadAsync(0, bytes.Length, token)).Bytes.ToArray());
        }
    }

    /// <summary>NE inspection preserves sector padding as original bytes instead of returning decoded or trimmed text.</summary>
    [Fact]
    public async Task NeResourceReaderKeepsOriginalAllocationPadding()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "resources16.dll");
        await File.WriteAllBytesAsync(path,
            NeFixtures.BuildMinimalNe(4, [new NeFixtures.ResourceSpec(NeFixtures.RtRcData, 7, Payload)]), token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(path, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var entry = Assert.Single(await CatalogAsync(snapshot, token));
        await using var reader = await CatalogContentPreparation.CreateAsync(snapshot, entry, token);
        var expected = new byte[16];
        Payload.CopyTo(expected, 0);
        Assert.Equal(16, reader.Length);
        Assert.Null(Assert.IsType<ResourceEntry>(entry.Resource).LanguageId);
        Assert.Equal(expected, (await reader.ReadAsync(0, 16, token)).Bytes.ToArray());
    }

    /// <summary>Equal IDs from another opening or copied records cannot acquire inspection authority from a current catalog.</summary>
    [Fact]
    public async Task SamePathForeignAndCopiedEntriesAreRejectedWithoutLeakingTheLease()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "payload.bin");
        await File.WriteAllBytesAsync(path, Payload, token);
        await using var first = new ExploreWorkspace();
        await using var second = new ExploreWorkspace();
        await first.OpenAsync(path, cancellationToken: token);
        await second.OpenAsync(path, cancellationToken: token);
        var snapshot = first.Session.Current!;
        var firstEntry = Assert.Single(await CatalogAsync(snapshot, token));
        var secondEntry = Assert.Single(await CatalogAsync(second.Session.Current!, token));
        var copy = firstEntry with { };
        Assert.Equal(firstEntry.Id, secondEntry.Id);
        Assert.Equal(firstEntry, copy);
        Assert.NotSame(firstEntry, secondEntry);
        Assert.NotSame(firstEntry, copy);
        await Assert.ThrowsAsync<ArgumentException>(() => CatalogContentPreparation.CreateAsync(snapshot, secondEntry, token));
        await Assert.ThrowsAsync<ArgumentException>(() => CatalogContentPreparation.CreateAsync(snapshot, copy, token));
        await first.DisposeAsync();
        var retiredSource = Assert.IsType<OregonAssetSource>(snapshot.Source);
        await Assert.ThrowsAsync<ObjectDisposedException>(() => retiredSource.LoadAsync(token));

        await using var reader = await CatalogContentPreparation.CreateAsync(second.Session.Current!, secondEntry, token);
        Assert.Equal(Payload, (await reader.ReadAsync(0, Payload.Length, token)).Bytes.ToArray());
    }

    /// <summary>Replacement cancels the old reader while its own lease keeps the original source alive until reader cleanup.</summary>
    [Fact]
    public async Task SourceReplacementRejectsStaleEntriesAndRetiresTheReaderLease()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "payload.bin");
        await File.WriteAllBytesAsync(path, Payload, token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(path, cancellationToken: token);
        var original = workspace.Session.Current!;
        var originalSource = Assert.IsType<OregonAssetSource>(original.Source);
        var entry = Assert.Single(await CatalogAsync(original, token));
        await using var reader = await CatalogContentPreparation.CreateAsync(original, entry, token);
        Assert.Equal(Payload, (await reader.ReadAsync(0, Payload.Length, token)).Bytes.ToArray());

        await workspace.OpenAsync(path, refresh: true, cancellationToken: token);
        var replacement = workspace.Session.Current!;
        Assert.True(reader.SourceCancellation.IsCancellationRequested);
        await Assert.ThrowsAnyAsync<OperationCanceledException>(() => reader.ReadAsync(0, 1, token));
        Assert.Same(entry, Assert.Single((await originalSource.LoadAsync(token)).Catalog));
        await Assert.ThrowsAsync<ArgumentException>(() => CatalogContentPreparation.CreateAsync(replacement, entry, token));
        await Assert.ThrowsAnyAsync<OperationCanceledException>(() => CatalogContentPreparation.CreateAsync(original, entry, token));

        await reader.DisposeAsync();
        await Assert.ThrowsAsync<ObjectDisposedException>(() => originalSource.LoadAsync(token));
        var currentEntry = Assert.Single(await CatalogAsync(replacement, token));
        Assert.Equal(entry.Id, currentEntry.Id);
        await using var current = await CatalogContentPreparation.CreateAsync(replacement, currentEntry, token);
        Assert.Equal(Payload, (await current.ReadAsync(0, Payload.Length, token)).Bytes.ToArray());
    }

    /// <summary>Canceling admission leaves the same source available for a later valid content reader.</summary>
    [Fact]
    public async Task CanceledAdmissionPreservesItsTokenAndAllowsRetry()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "payload.bin");
        await File.WriteAllBytesAsync(path, Payload, token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(path, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var entry = Assert.Single(await CatalogAsync(snapshot, token));
        var canceled = new CancellationToken(true);
        var error = await Assert.ThrowsAnyAsync<OperationCanceledException>(() =>
            CatalogContentPreparation.CreateAsync(snapshot, entry, canceled));
        Assert.Equal(canceled, error.CancellationToken);
        await using var reader = await CatalogContentPreparation.CreateAsync(snapshot, entry, token);
        Assert.Equal(Payload, (await reader.ReadAsync(0, Payload.Length, token)).Bytes.ToArray());
    }

    /// <summary>A generic folder source cannot stand in for the Oregon catalog that defines an entry's exact membership.</summary>
    [Fact]
    public async Task NonOregonSourceIsRejected()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "payload.bin");
        await File.WriteAllBytesAsync(path, Payload, token);
        await using var session = new BrowserSession();
        await session.ReplaceAsync(new FolderAssetSource(_root), token);
        var entry = new AssetCatalogEntry("payload.bin", "payload.bin", "File", Payload.Length, null, path, null);
        await Assert.ThrowsAsync<ArgumentException>(() => CatalogContentPreparation.CreateAsync(session.Current!, entry, token));
    }

    /// <summary>Returns the actual source-owned catalog so tests never recreate admission identities from labels.</summary>
    /// <param name="snapshot">The source opening owned by the current test workspace.</param>
    /// <param name="token">Cancellation for fixture scanning.</param>
    /// <returns>The same entry objects subsequently passed to the reader factory.</returns>
    private static async Task<IReadOnlyList<AssetCatalogEntry>> CatalogAsync(BrowserSnapshot snapshot, CancellationToken token)
    {
        var source = Assert.IsType<OregonAssetSource>(snapshot.Source);
        return (await source.LoadAsync(token)).Catalog;
    }
}
