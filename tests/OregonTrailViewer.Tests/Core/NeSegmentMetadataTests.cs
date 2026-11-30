// SPDX-License-Identifier: 0BSD
using Xunit;
using AuditProgram = OregonTrailViewer.AssetAudit.Program;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks the actual audit segment reader's literal NE ranges and bounded source access.</summary>
public sealed class NeSegmentMetadataTests
{
    /// <summary>Uses segment alignment, flags and the NE zero-size convention without reading the logical image.</summary>
    /// <param name="fragmentBytes">The maximum physical fragment returned by each underlying read.</param>
    [Theory]
    [InlineData(1)]
    [InlineData(3)]
    [InlineData(64)]
    public void SparseInputKeepsOriginalSegmentsAndBorrowedCursor(int fragmentBytes)
    {
        using var input = new ResourceCaptureTestStream(8L * 1024 * 1024 * 1024, (0, NeMetadataFixture.Headers()))
        {
            FragmentBytes = fragmentBytes,
            ReadBudget = 128,
            Position = 29
        };

        var segments = AuditProgram.EnumerateNeSegments(input);

        Assert.Equal(2, segments.Count);
        Assert.Equal("segment", segments[0].Kind);
        Assert.Equal("segment_001", segments[0].Name);
        Assert.Equal("code", segments[0].Class);
        Assert.Equal(0x500u, segments[0].RawStart);
        Assert.Equal(0x104FFu, segments[0].RawEnd);
        Assert.Equal(0x10000u, segments[0].Size);
        Assert.Equal("flags=0x0000, align_shift=8", segments[0].Notes);
        Assert.Equal("data", segments[1].Class);
        Assert.Equal(0x123400u, segments[1].RawStart);
        Assert.Equal(0x123412u, segments[1].RawEnd);
        Assert.Equal(19u, segments[1].Size);
        Assert.Equal(0u, segments[1].RvaStart);
        Assert.InRange(input.BytesRead, 1, 128);
        Assert.InRange(input.MaximumRequested, 1, 64);
        Assert.Equal(29, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Preserves complete prefix records when the next declared segment is incomplete.</summary>
    [Fact]
    public void TruncatedSegmentTableKeepsCompletePrefix()
    {
        using var input = new MemoryStream(NeMetadataFixture.Headers()[..0x10F], writable: false) { Position = 31 };

        var segment = Assert.Single(AuditProgram.EnumerateNeSegments(input));

        Assert.Equal(0x500u, segment.RawStart);
        Assert.Equal(31, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Preserves the segment-only reader's zero fallback for absent optional header words.</summary>
    [Fact]
    public void MissingOptionalHeaderFieldsKeepEmptySegmentList()
    {
        using var input = new MemoryStream(NeMetadataFixture.Headers()[..0x42], writable: false) { Position = 3 };

        Assert.Empty(AuditProgram.EnumerateNeSegments(input));

        Assert.Equal(3, input.Position);
        Assert.True(input.CanRead);
    }
}
