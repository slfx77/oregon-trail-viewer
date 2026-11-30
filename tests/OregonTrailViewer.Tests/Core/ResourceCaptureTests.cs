using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks immutable resource capture with fragmented sparse images instead of allocating or writing giant files.</summary>
public sealed class ResourceCaptureTests
{
    private const long LargeImageLength = 8L * 1024 * 1024 * 1024;
    private static readonly byte[] English = [0x45, 1, 2];
    private static readonly byte[] German = [0x44, 3];
    private static readonly byte[] Neutral = [0x4e, 4];
    private static readonly byte[] Named = [0x50, 5, 6, 7];
    private static readonly byte[] NePadded = [9, 8, 7, 6, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0];

    /// <summary>A distant resource section keeps exact identities while code-sized gaps and a huge overlay remain unread.</summary>
    /// <param name="pe64">Whether the existing fixture uses a PE32+ optional header.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void PeSparseImagePreservesLanguagesWithBoundedReads(bool pe64)
    {
        const uint resourceOffset = 1024 * 1024 * 1024;
        var english = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        var german = english with { LanguageId = 0x407 };
        var neutral = english with { LanguageId = 0 };
        var named = new ResourceEntry(ResourceId.FromName("DATA"), ResourceId.FromName("../name"), 0x409);
        var bytes = PeFixtures.Build([(english, English), (german, German), (neutral, Neutral), (named, Named)], pe64);
        PeFixtures.U32(bytes, 0x98 + (pe64 ? 240 : 224) + 20, resourceOffset);
        using var input = new ResourceCaptureTestStream(LargeImageLength,
            (0, bytes[..PeFixtures.ResourceOffset]), (resourceOffset, bytes[PeFixtures.ResourceOffset..]))
        {
            Position = 13,
            ReadBudget = 65536,
            FillByte = 0xcc
        };

        using var module = PeResources.PeModule.Parse(input, TestContext.Current.CancellationToken);

        Assert.Equal(4, module.EnumerateResources().Count);
        Assert.Equal(English, module.LoadResourceBytesById(english));
        Assert.Equal(German, module.LoadResourceBytesById(german));
        Assert.Equal(Neutral, module.LoadResource(10, 7));
        Assert.Equal(Named, module.LoadResourceBytesById(named));
        Assert.Equal(Named[..2], module.LoadResourcePreview(named, 2));
        Assert.InRange(input.BytesRead, 1, 65536);
        Assert.InRange(input.MaximumRequested, 1, 65536);
        module.Dispose();
        Assert.True(input.CanRead);
        Assert.Equal(13, input.Position);
    }

    /// <summary>NE capture retains sector padding, and a truncated allocation still allows valid previews before a full-read failure.</summary>
    [Fact]
    public void NeSparseImagePreservesPaddingAndDeferredOverrun()
    {
        var bytes = NeFixtures.BuildMinimalNe(4, [new NeFixtures.ResourceSpec(NeFixtures.RtRcData, 7, NePadded[..5])]);
        using var input = new ResourceCaptureTestStream(LargeImageLength, (0, bytes)) { Position = 7, ReadBudget = 4096 };
        using var module = NeResources.NeModule.Parse(input, "sparse-ne", TestContext.Current.CancellationToken);

        Assert.Null(Assert.Single(module.EnumerateResources()).LanguageId);
        Assert.Equal(16u, module.GetResourceSize(NeFixtures.RtRcData, 7));
        Assert.Equal(NePadded, module.LoadResource(NeFixtures.RtRcData, 7));
        Assert.Equal(NePadded[..5], module.LoadResourcePreview(NeFixtures.RtRcData, 7, 5));
        Assert.InRange(input.BytesRead, 1, 4096);
        Assert.InRange(input.MaximumRequested, 1, 4096);
        module.Dispose();
        Assert.True(input.CanRead);
        Assert.Equal(7, input.Position);

        var truncated = bytes[..^8];
        using var shortInput = new ResourceCaptureTestStream(truncated.Length, (0, truncated)) { Position = 11 };
        using var partial = NeResources.NeModule.Parse(shortInput, "clipped-ne", TestContext.Current.CancellationToken);
        Assert.Equal(16u, partial.GetResourceSize(NeFixtures.RtRcData, 7));
        Assert.Equal(NePadded[..8], partial.LoadResourcePreview(NeFixtures.RtRcData, 7, 8));
        Assert.Throws<InvalidDataException>(() => partial.LoadResource(NeFixtures.RtRcData, 7));
        Assert.True(shortInput.CanRead);
        Assert.Equal(11, shortInput.Position);
    }

    /// <summary>Overlapping and repeated ranges capture each original byte once and remain immutable after source mutation.</summary>
    [Fact]
    public void CompactCaptureKeepsUnionBytesCursorAndOriginalContent()
    {
        const long offset = 4L * 1024 * 1024 * 1024;
        var original = Enumerable.Range(0, 32).Select(value => (byte)value).ToArray();
        using var input = new ResourceCaptureTestStream(LargeImageLength, (offset, original)) { Position = 17, ReadBudget = 15 };
        using var store = ResourcePayloadStore.Capture(input,
            [(offset + 4, 8), (offset, 8), (offset + 20, 3), (offset + 2, 4), (offset, 8)], TestContext.Current.CancellationToken);

        Assert.Equal(15, store.StoredLength);
        Assert.Equal(15, input.BytesRead);
        Assert.Equal(17, input.Position);
        Array.Fill(original, (byte)0xff);
        Assert.Equal(Enumerable.Range(0, 12).Select(value => (byte)value), store.Read(offset, 12));
        Assert.Equal([20, 21, 22], store.Read(offset + 20, 3));
        Assert.Throws<InvalidDataException>(() => store.Read(offset + 10, 12));
        var returned = store.Read(offset, 2);
        returned[0] = 99;
        Assert.Equal([0, 1], store.Read(offset, 2));
        store.Dispose();
        Assert.Throws<ObjectDisposedException>(() => store.Read(offset, 0));
        Assert.True(input.CanRead);
        Assert.Equal(17, input.Position);
    }

    /// <summary>A payload beyond the memory threshold remains exact after source mutation and releases only its owned capture.</summary>
    [Fact]
    public void LargeCaptureRetainsExactBytesAndDisposesIndependently()
    {
        const long offset = 5L * 1024 * 1024 * 1024;
        const int length = 1024 * 1024 + 37;
        using var input = new ResourceCaptureTestStream(LargeImageLength,
            (offset, [1]), (offset + length / 2, [2]), (offset + length - 1, [3]))
        {
            Position = 91,
            FragmentBytes = 4093,
            FillByte = 0x5a,
            ReadBudget = length
        };
        using var store = ResourcePayloadStore.Capture(input, [(offset, length)], TestContext.Current.CancellationToken);
        var expected = new byte[length];
        Array.Fill(expected, (byte)0x5a);
        expected[0] = 1;
        expected[length / 2] = 2;
        expected[^1] = 3;
        input.FillByte = 0xcc;

        Assert.Equal(length, store.StoredLength);
        Assert.Equal(length, input.BytesRead);
        Assert.InRange(input.MaximumRequested, 1, 1024 * 1024);
        Assert.Equal(expected, store.Read(offset, length));
        Assert.Equal(91, input.Position);
        store.Dispose();
        Assert.Throws<ObjectDisposedException>(() => store.Read(offset, 1));
        Assert.True(input.CanRead);
        Assert.Equal(91, input.Position);
    }

    /// <summary>Premature EOF cannot publish a partial capture, close borrowed input, or leave its cursor moved.</summary>
    [Fact]
    public void CaptureFailureRestoresTheBorrowedInput()
    {
        using var input = new ResourceCaptureTestStream(16) { Position = 11, ReadableLength = 5 };

        Assert.ThrowsAny<IOException>(() => ResourcePayloadStore.Capture(input, [(0, 8)], TestContext.Current.CancellationToken));

        Assert.Equal(5, input.BytesRead);
        Assert.Equal(11, input.Position);
        Assert.True(input.CanRead);
    }
}
