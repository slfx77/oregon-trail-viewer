using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks the metadata-only reader's original locations, strict validation and borrowed-input contract.</summary>
public sealed class PeResourceMetadataTests
{
    /// <summary>PE32 and PE32+ expose independently known data locations without changing the caller's position or ownership.</summary>
    /// <param name="pe64">Whether the synthetic original has PE32+ optional headers.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void SingleResourceRetainsOriginalLocationAndBorrowedCursor(bool pe64)
    {
        var entry = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        byte[] payload = [0x41, 0x42, 0x43];
        using var input = new MemoryStream(PeFixtures.Build([(entry, payload)], pe64), writable: false) { Position = 13 };

        var metadata = Assert.Single(PeResources.ReadMetadata(input, TestContext.Current.CancellationToken));

        Assert.Equal(entry, metadata.Entry);
        // Three one-entry directories occupy 72 bytes; their 16-byte data entry precedes the payload.
        Assert.Equal(0x1058u, metadata.DataRva);
        Assert.Equal(0x258, metadata.RawOffset);
        Assert.Equal(3, metadata.SizeBytes);
        Assert.Equal(13, input.Position);
        Assert.True(input.CanRead);
        input.Position = 0;
        Assert.Equal((int)'M', input.ReadByte());
    }

    /// <summary>Metadata and normal captured modules retain the same named, numeric and exact-language identities.</summary>
    [Fact]
    public void MetadataAndCaptureUseTheSameCompleteIdentityIndex()
    {
        var english = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        var german = english with { LanguageId = 0x407 };
        var named = new ResourceEntry(ResourceId.FromName("CUSTOM"), ResourceId.FromName("../image"), 0);
        var payloads = new Dictionary<ResourceEntry, byte[]>
        {
            [english] = [1, 2],
            [german] = [3],
            [named] = [4, 5, 6]
        };
        var bytes = PeFixtures.Build(payloads.Select(pair => (pair.Key, pair.Value)).ToArray());
        using var input = new MemoryStream(bytes, writable: false) { Position = 11 };
        var metadata = PeResources.ReadMetadata(input, TestContext.Current.CancellationToken);
        using var captured = PeResources.PeModule.Parse(input, TestContext.Current.CancellationToken);

        Assert.Equal(captured.EnumerateResources(), metadata.Select(resource => resource.Entry));
        Assert.Equal(3, metadata.Count);
        foreach (var resource in metadata)
        {
            Assert.Equal(payloads[resource.Entry], bytes.AsSpan((int)resource.RawOffset, resource.SizeBytes).ToArray());
            Assert.Equal(resource.DataRva, (uint)(resource.RawOffset - PeFixtures.ResourceOffset + PeFixtures.ResourceRva));
            Assert.Equal(resource.SizeBytes, (int)captured.GetResourceSize(resource.Entry));
        }
        Assert.Equal(11, input.Position);
    }

    /// <summary>A sparse multi-gigabyte image reads only headers and resource metadata, never the declared payload or whole image.</summary>
    [Fact]
    public void MetadataOnlyReadsSkipPayloadOnLargeBorrowedInput()
    {
        var entry = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0);
        byte[] payload = [0x41, 0x42, 0x43];
        var bytes = PeFixtures.Build([(entry, payload)]);
        using var sparse = new ResourceCaptureTestStream(5L * 1024 * 1024 * 1024, (0, bytes))
        {
            FragmentBytes = 7,
            ReadBudget = 4096,
            Position = 17
        };
        using var input = new ResourceReadTestStream(sparse, (offset, count) =>
        {
            if (offset < 0x25b && offset + count > 0x258)
                throw new IOException("The metadata-only reader touched resource payload bytes.");
        });

        var metadata = Assert.Single(PeResources.ReadMetadata(input, TestContext.Current.CancellationToken));

        Assert.Equal(entry, metadata.Entry);
        Assert.Equal(0x258, metadata.RawOffset);
        Assert.InRange(sparse.BytesRead, 1, 4096);
        Assert.Equal(17, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Cancellation during actual directory reads retains the exact caller token and borrowed cursor.</summary>
    [Fact]
    public void MetadataCancellationRestoresBorrowedInput()
    {
        var entry = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0);
        byte[] payload = [1];
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        using var input = new ResourceReadTestStream(new MemoryStream(PeFixtures.Build([(entry, payload)]), writable: false)
        { Position = 19 }, (offset, count) =>
        {
            if (count > 0 && offset >= PeFixtures.ResourceOffset) cancellation.Cancel();
        });

        var failure = Assert.ThrowsAny<OperationCanceledException>(() => PeResources.ReadMetadata(input, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Equal(19, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>The new metadata route rejects the same malformed structures as the captured production reader.</summary>
    /// <param name="malformation">The directory, name, numeric-identity or payload corruption to apply.</param>
    [Theory]
    [InlineData("cycle")]
    [InlineData("truncated-directory")]
    [InlineData("invalid-name")]
    [InlineData("wide-numeric-id")]
    [InlineData("payload-overrun")]
    public void MetadataAndCaptureRejectMalformedOriginals(string malformation)
    {
        var entry = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0);
        byte[] payload = [1, 2, 3];
        var bytes = PeFixtures.Build([(entry, payload)]);
        switch (malformation)
        {
            case "cycle":
                PeFixtures.U32(bytes, PeFixtures.ResourceOffset + 20, 0x80000000u);
                break;
            case "truncated-directory":
                PeFixtures.U32(bytes, 0x98 + 96 + 20, 31);
                break;
            case "invalid-name":
                PeFixtures.U32(bytes, PeFixtures.ResourceOffset + 16, 0x8000ffffu);
                break;
            case "wide-numeric-id":
                PeFixtures.U32(bytes, PeFixtures.ResourceOffset + 16, 0x10000u);
                break;
            case "payload-overrun":
                PeFixtures.U32(bytes, PeFixtures.ResourceOffset + 72, 0xffff0000u);
                break;
            default:
                throw new ArgumentOutOfRangeException(nameof(malformation));
        }
        using var input = new MemoryStream(bytes, writable: false) { Position = 23 };

        Assert.Throws<InvalidDataException>(() => PeResources.ReadMetadata(input, TestContext.Current.CancellationToken));
        Assert.Throws<InvalidDataException>(() => PeResources.PeModule.Parse(input, TestContext.Current.CancellationToken));
        Assert.Equal(23, input.Position);
        Assert.True(input.CanRead);
    }
}
