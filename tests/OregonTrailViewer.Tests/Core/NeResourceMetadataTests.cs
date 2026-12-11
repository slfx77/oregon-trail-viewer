// SPDX-License-Identifier: 0BSD
using System.Buffers.Binary;
using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks metadata-only NE parsing against literal table fields and borrowed-input failures.</summary>
public sealed class NeResourceMetadataTests
{
    /// <summary>Preserves all occurrences while reading only metadata from a fragmented eight-GiB logical source.</summary>
    /// <param name="fragmentBytes">The maximum physical fragment returned by one source read.</param>
    [Theory]
    [InlineData(1)]
    [InlineData(3)]
    [InlineData(64)]
    public void LargeSparseInputKeepsDeclaredLocationsAndBorrowedCursor(int fragmentBytes)
    {
        using var sparse = new ResourceCaptureTestStream(8L * 1024 * 1024 * 1024, (0, NeMetadataFixture.Headers()))
        {
            FragmentBytes = fragmentBytes,
            ReadBudget = 512,
            Position = 37
        };
        using var input = new ResourceReadTestStream(sparse, (offset, count) =>
        {
            if (offset + count > 0x120) throw new IOException("Metadata read touched an undeclared region or payload.");
        });

        var metadata = NeResources.ReadMetadata(input, TestContext.Current.CancellationToken);

        Assert.Equal<NeResourceMetadata>(
        [
            new(new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7)), 0x1000, 32, 0x1234),
            new(new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7)), 0x2000, 48, 0x0040),
            new(new ResourceEntry(ResourceId.FromId(10), ResourceId.FromName("TRAIL")), 0x3000, 64, 0x0001),
            new(new ResourceEntry(ResourceId.FromName("CUSTOM"), ResourceId.FromId(9)), 0x4000, 80, 0x8000)
        ], metadata);
        Assert.InRange(sparse.BytesRead, 1, 512);
        Assert.InRange(sparse.MaximumRequested, 1, 64);
        Assert.Equal(37, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Keeps declared locations even when normal payload access must reject an overrun later.</summary>
    [Fact]
    public void MetadataDoesNotCapturePayloadOrCloseDeferredRangeValidation()
    {
        using var input = new MemoryStream(NeMetadataFixture.Headers(), writable: false) { Position = 13 };

        var metadata = NeResources.ReadMetadata(input, TestContext.Current.CancellationToken);
        using var module = NeResources.NeModule.Parse(input, "fixture.ne", TestContext.Current.CancellationToken);

        Assert.Equal(4, metadata.Count);
        Assert.Equal(module.EnumerateResources(), metadata.Select(row => row.Entry));
        Assert.Equal(48u, module.GetResourceSize(10, 7)); // Numeric lookup keeps the last occurrence.
        Assert.Throws<InvalidDataException>(() => module.LoadResource(10, 7));
        Assert.Throws<InvalidDataException>(() => module.GetResourceSize(metadata[2].Entry));
        Assert.Throws<InvalidDataException>(() => module.LoadResourceBytesById(metadata[2].Entry));
        Assert.Equal(13, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Retains the module reader's empty-name fallback for invalid table-relative Pascal strings.</summary>
    /// <param name="length">Zero or an out-of-range Pascal length.</param>
    [Theory]
    [InlineData(0)]
    [InlineData(255)]
    public void InvalidPascalNameKeepsNamedIdentityWithoutReadingOutsideSource(byte length)
    {
        var bytes = NeMetadataFixture.Headers();
        bytes[0xE0] = length;
        using var input = new MemoryStream(bytes, writable: false) { Position = 9 };

        var metadata = NeResources.ReadMetadata(input, TestContext.Current.CancellationToken);

        Assert.True(metadata[2].Entry.Name.IsName);
        Assert.Equal(string.Empty, metadata[2].Entry.Name.Name);
        Assert.Equal(4, metadata.Count);
        Assert.Equal(9, input.Position);
    }

    /// <summary>Retains complete resource occurrences when the following NAMEINFO is truncated.</summary>
    [Fact]
    public void PartialNameInfoReturnsTheCompletePrefix()
    {
        using var input = new MemoryStream(NeMetadataFixture.Headers()[..0xAD], writable: false) { Position = 5 };

        var metadata = NeResources.ReadMetadata(input, TestContext.Current.CancellationToken);

        Assert.Equal(2, metadata.Count);
        Assert.Equal(0x1000u, metadata[0].RawOffset);
        Assert.Equal(0x2000u, metadata[1].RawOffset);
        Assert.Equal(5, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>An absent resource-table pointer cannot reinterpret the NE header as a resource table.</summary>
    [Fact]
    public void ZeroResourceTableOffsetReturnsNoResources()
    {
        var bytes = NeMetadataFixture.Headers();
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(0x64), 0);
        using var input = new MemoryStream(bytes, writable: false) { Position = 11 };

        Assert.Empty(NeResources.ReadMetadata(input, TestContext.Current.CancellationToken));

        Assert.Equal(11, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Pre-cancellation retains the caller token and performs no source reads.</summary>
    [Fact]
    public void PreCancellationDoesNotReadOrRetireSource()
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        cancellation.Cancel();
        using var input = new ResourceCaptureTestStream(0x120, (0, NeMetadataFixture.Headers())) { Position = 17 };

        var failure = Assert.Throws<OperationCanceledException>(() => NeResources.ReadMetadata(input, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Equal(0, input.BytesRead);
        Assert.Equal(17, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Cancellation during actual table access preserves the original token, cursor and source owner.</summary>
    [Fact]
    public void CancellationDuringTableReadRetainsBorrowedSource()
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        using var original = new MemoryStream(NeMetadataFixture.Headers(), writable: false) { Position = 19 };
        using var input = new ResourceReadTestStream(original, (offset, _) =>
        {
            if (offset >= 0x80) cancellation.Cancel();
        });

        var failure = Assert.Throws<OperationCanceledException>(() => NeResources.ReadMetadata(input, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Equal(19, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>An original I/O failure cannot become malformed-input refusal or a successful partial index.</summary>
    [Fact]
    public void TableReadFailureRetainsExactErrorAndBorrowedSource()
    {
        var originalFailure = new IOException("fixture source fault");
        using var original = new MemoryStream(NeMetadataFixture.Headers(), writable: false) { Position = 23 };
        using var input = new ResourceReadTestStream(original, (offset, _) =>
        {
            if (offset >= 0x80) throw originalFailure;
        });

        var failure = Assert.Throws<IOException>(() => NeResources.ReadMetadata(input, TestContext.Current.CancellationToken));

        Assert.Same(originalFailure, failure);
        Assert.Equal(23, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Metadata-only callers use the module reader's same complete-header admission.</summary>
    /// <param name="defect">The independently corrupted header field.</param>
    [Theory]
    [InlineData("mz")]
    [InlineData("signature")]
    [InlineData("offset-zero")]
    [InlineData("offset-huge")]
    [InlineData("short-header")]
    public void InvalidHeaderFailsWithoutMovingOrRetiringSource(string defect)
    {
        var bytes = NeMetadataFixture.Headers();
        switch (defect)
        {
            case "mz": bytes[0] = 0; break;
            case "signature": bytes[0x40] = 0; break;
            case "offset-zero": BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(0x3C), 0); break;
            case "offset-huge": BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(0x3C), int.MaxValue); break;
            case "short-header": bytes = bytes[..0x7F]; break;
            default: throw new ArgumentOutOfRangeException(nameof(defect));
        }
        using var input = new MemoryStream(bytes, writable: false) { Position = 7 };

        Assert.Throws<InvalidDataException>(() => NeResources.ReadMetadata(input, TestContext.Current.CancellationToken));

        Assert.Equal(7, input.Position);
        Assert.True(input.CanRead);
    }
}
