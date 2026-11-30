using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using Slfx77.Multitool.Core.Assets;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks original-byte streams through resource, catalog and extraction consumers with bounded cursor allocation.</summary>
public sealed class ResourceReadStreamTests : IDisposable
{
    private static readonly byte[] English = [0x45, 1, 2];
    private static readonly byte[] German = [0x44, 3, 4, 5];
    private static readonly byte[] Named = [0x4e, 6, 7];
    private static readonly byte[] NePadded = [9, 8, 7, 6, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0];
    private static readonly long[] PeCancellationOffsets = [0, 0x200, 0x258];
    private static readonly long[] NeCancellationOffsets = [0, 0x80, 0xa0];
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvResourceRead-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates one private directory for tiny original modules and extracted outputs.</summary>
    public ResourceReadStreamTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes fixture files after every stream and module has retired.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Factory, preferred-language and actual catalog streams retain exact original bytes after a same-path rewrite.</summary>
    [Fact]
    public async Task PeFactoryAndCatalogStreamsKeepOriginalLanguageBytesAfterRewrite()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "original.dll");
        var english = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        var german = english with { LanguageId = 0x407 };
        var named = new ResourceEntry(ResourceId.FromName("DATA"), ResourceId.FromName("NAME"), 0x409);
        await File.WriteAllBytesAsync(path, PeFixtures.Build([(english, English), (german, German), (named, Named)]), token);
        await using var source = new OregonAssetSource(path);
        var content = await source.LoadAsync(token);
        var namedEntry = Assert.Single(content.Catalog, entry => entry.Resource == named);
        using var first = ResourceContainer.OpenRead(path, english, token);
        using var preferred = ResourceContainer.Load(path, 0x407, token);
        using var second = preferred.OpenResourceRead(english with { LanguageId = null }, token);
        await using var catalogStream = await source.OpenReadAsync(new AssetReference(source.Id, namedEntry.Id), token);
        await File.WriteAllBytesAsync(path, PeFixtures.Build([(english, [99])]), token);

        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        await cancellation.CancelAsync();
        var canceledRead = await Assert.ThrowsAnyAsync<OperationCanceledException>(() =>
            first.ReadAsync(new byte[1].AsMemory(), cancellation.Token).AsTask());
        Assert.Equal(cancellation.Token, canceledRead.CancellationToken);
        Assert.Equal(0, first.Position);
        await AssertBytesAsync(first, English, token);
        await AssertBytesAsync(second, German, token);
        await AssertBytesAsync(catalogStream, Named, token);
        await catalogStream.DisposeAsync();
        Assert.Same(content, await source.LoadAsync(token));
        first.Position = 0;
        Assert.Equal(English[0], first.ReadByte());
    }

    /// <summary>The native catalog and extractor retain the original NE allocation padding and established resource output suffix.</summary>
    [Fact]
    public async Task NeCatalogAndExtractionKeepPaddingAndOriginalPath()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "original16.dll");
        await File.WriteAllBytesAsync(path,
            NeFixtures.BuildMinimalNe(4, [new NeFixtures.ResourceSpec(NeFixtures.RtRcData, 7, NePadded[..5])]), token);
        await using var source = new OregonAssetSource(path);
        var entry = Assert.Single((await source.LoadAsync(token)).Catalog);
        await using var stream = await source.OpenReadAsync(new AssetReference(source.Id, entry.Id), token);

        var output = AssetExtractor.Extract(entry, _root, Path.Combine(_root, "output"), cancellationToken: token);
        File.Delete(path);

        Assert.EndsWith(Path.Combine("0x000A-id", "0x0007-id", "none.bin"), output, StringComparison.Ordinal);
        Assert.Equal(NePadded, await File.ReadAllBytesAsync(output, token));
        await AssertBytesAsync(stream, NePadded, token);
    }

    /// <summary>Opening a full payload cursor allocates fixed cursor state instead of another resource-sized array.</summary>
    /// <param name="length">A payload below or above the capture's memory threshold.</param>
    [Theory]
    [InlineData(262144)]
    [InlineData(2097169)]
    public void PayloadCursorsAvoidAnotherPayloadAllocation(int length)
    {
        var token = TestContext.Current.CancellationToken;
        using var input = new ResourceCaptureTestStream(length + 8L, (length + 7L, [3]))
        {
            FillByte = 0x5a,
            FragmentBytes = 4093,
            ReadBudget = length
        };
        using var store = ResourcePayloadStore.Capture(input, [(8, length)], token);
        using (var warmup = store.OpenRead(8, 1, token)) Assert.Equal(0x5a, warmup.ReadByte());
        var before = GC.GetAllocatedBytesForCurrentThread();
        using var cursor = store.OpenRead(8, length, token);
        var allocated = GC.GetAllocatedBytesForCurrentThread() - before;

        Assert.InRange(allocated, 0, 65536);
        Assert.Equal(length, cursor.Length);
        Assert.False(cursor.CanWrite);
        var prefix = new byte[16];
        cursor.ReadExactly(prefix);
        Assert.All(prefix, value => Assert.Equal((byte)0x5a, value));
        using var tail = store.OpenRead(length + 5L, 3, token);
        cursor.Position = length - 1;
        Assert.Equal(3, cursor.ReadByte());
        Assert.Equal(0, tail.Position);
        cursor.Dispose();
        Assert.Equal(0x5a, tail.ReadByte());
        Assert.Equal(0x5a, tail.ReadByte());
        Assert.Equal(3, tail.ReadByte());
        Assert.Equal(-1, tail.ReadByte());
    }

    /// <summary>Cancellation after real header, table and payload reads preserves the exact token and borrowed input position.</summary>
    /// <param name="pe">Whether to use the PE or NE parser's cancellable overload.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void ParserCancellationAtEachReadPhaseKeepsTokenAndBorrowedInput(bool pe)
    {
        var bytes = pe
            ? PeFixtures.Build([(new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0), English)])
            : NeFixtures.BuildMinimalNe(4, [new NeFixtures.ResourceSpec(NeFixtures.RtRcData, 7, English)]);
        foreach (var boundary in pe ? PeCancellationOffsets : NeCancellationOffsets)
        {
            using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
            var triggered = false;
            using var input = new ResourceReadTestStream(new MemoryStream(bytes, writable: false) { Position = 11 },
                (offset, count) =>
                {
                    if (count == 0 || offset < boundary) return;
                    triggered = true;
                    cancellation.Cancel();
                });

            var failure = Assert.ThrowsAny<OperationCanceledException>(() =>
            {
                using IResourceContainer module = pe
                    ? PeResources.PeModule.Parse(input, cancellation.Token)
                    : NeResources.NeModule.Parse(input, "cancel-ne", cancellation.Token);
            });

            Assert.True(triggered);
            Assert.Equal(cancellation.Token, failure.CancellationToken);
            Assert.True(input.ReadCalls > 0);
            Assert.True(input.CanRead);
            Assert.Equal(11, input.Position);
        }
    }

    /// <summary>A canceled large capture cannot publish its partial snapshot or consume ownership of the caller's sparse input.</summary>
    [Fact]
    public void CaptureCancellationAfterInputReadPreservesBorrowedCursor()
    {
        const int length = 2 * 1024 * 1024;
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        var sparse = new ResourceCaptureTestStream(length + 32L) { Position = 17, FillByte = 0x5a, ReadBudget = 65536 };
        using var input = new ResourceReadTestStream(sparse, (_, count) =>
        {
            if (count > 0) cancellation.Cancel();
        });

        var failure = Assert.ThrowsAny<OperationCanceledException>(() =>
        {
            using var store = ResourcePayloadStore.Capture(input, [(32, length)], cancellation.Token);
        });

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.InRange(sparse.BytesRead, 1, 65536);
        Assert.Equal(17, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Checks exact resource bytes, read-only admission and bounded EOF through the caller's actual stream.</summary>
    /// <param name="stream">The existing owning or borrowed resource cursor.</param>
    /// <param name="expected">The independently authored original resource bytes.</param>
    /// <param name="cancellationToken">The test's read lifetime.</param>
    /// <returns>Completion after the entire tiny fixture payload has been compared.</returns>
    private static async Task AssertBytesAsync(Stream stream, byte[] expected, CancellationToken cancellationToken)
    {
        Assert.False(stream.CanWrite);
        Assert.Equal(expected.Length, stream.Length);
        Assert.Equal(0, stream.Position);
        var actual = new byte[expected.Length];
        await stream.ReadExactlyAsync(actual, cancellationToken);
        Assert.Equal(expected, actual);
        Assert.Equal(-1, stream.ReadByte());
    }
}
