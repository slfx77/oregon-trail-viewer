using System.Security.Cryptography;
using OregonTrailViewer.Core.Sf2;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Compares both writer APIs with actual predecessor bytes and checks borrowed forward-only output boundaries.</summary>
/// <remarks>
/// Golden lengths and SHA-256 values were captured from the unchanged built writer before implementation,
/// assembly SHA-256 8A6B2A01A56C5C629E1D46FCC23B27339B1EAF2D888248FFDBAE8656A0C47F67.
/// The independent capture script and receipt are in canonical Shared TestOutput/otv-sf2-streaming-20261013.
/// </remarks>
public sealed class Sf2StreamingTests
{
    private const int MaximumPcmWrite = 64 * 1024;
    private const int MultiSampleDataOffset = 104;
    private static readonly byte[] Prefix = [0xCA, 0xFE, 0x7F];

    /// <summary>Preserves full predecessor bytes while appending to a destination that cannot reveal or change its offset.</summary>
    /// <param name="fixture">The deterministic model captured by the unchanged writer.</param>
    /// <param name="length">The actual predecessor output length.</param>
    /// <param name="sha256">The independently captured SHA-256 digest.</param>
    [Theory]
    [InlineData("empty", 350, "81EC5FE039F621B65D34B6DB2D7F9DF913C63E140B60877AE5D0B4796E64A175")]
    [InlineData("minimal", 566, "65667F7C9146F5D44D89AF35D15196A07942590D7FC95BC0EAFF70782EEA2D74")]
    [InlineData("multi", 132264, "970C5C2D4A25682ACFAC5A949A35F840D4FE643A4203BC0B81E7F3C4241B80E1")]
    [InlineData("odd", 842, "9061873928C277D0B4230A48444A0ACEBCA92AA725D52428DABC9F5B9A806822")]
    public void BothApisMatchPredecessorAndBorrowForwardOnlyDestination(string fixture, int length, string sha256)
    {
        var font = Sf2StreamingFixture.Create(fixture);
        var sampleHashes = font.Samples.Select(sample => Convert.ToHexString(SHA256.HashData(sample.Data))).ToArray();
        using var destination = new BorrowedWriteTestStream(Prefix);

        Sf2Writer.Write(font, destination, TestContext.Current.CancellationToken);
        var legacy = Sf2Writer.Write(font);

        var accepted = destination.ToArray();
        Assert.Equal(Prefix, accepted[..Prefix.Length]);
        Assert.Equal(length + Prefix.Length, accepted.Length);
        Assert.Equal(sha256, Convert.ToHexString(SHA256.HashData(accepted.AsSpan(Prefix.Length))));
        Assert.Equal(length, legacy.Length);
        Assert.Equal(sha256, Convert.ToHexString(SHA256.HashData(legacy)));
        Assert.Equal(sampleHashes, font.Samples.Select(sample => Convert.ToHexString(SHA256.HashData(sample.Data))).ToArray());
        Assert.InRange(destination.MaximumWrite, 1, MaximumPcmWrite);
        Assert.False(destination.WasDisposed);
        Assert.Equal(0, destination.FlushCalls);
        Assert.True(destination.CanWrite);
        destination.WriteByte(0xAC);
        Assert.Equal(length + Prefix.Length + 1, destination.AcceptedBytes);
    }

    /// <summary>A pre-canceled call leaves the existing prefix intact and preserves the caller's stream and cancellation token.</summary>
    [Fact]
    public void CancellationBeforeWritingPreservesPrefixAndBorrowedStream()
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        cancellation.Cancel();
        using var destination = new BorrowedWriteTestStream(Prefix);

        var failure = Assert.ThrowsAny<OperationCanceledException>(() =>
            Sf2Writer.Write(Sf2StreamingFixture.Create("multi"), destination, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Equal(Prefix, destination.ToArray());
        Assert.Equal(0, destination.MaximumWrite);
        Assert.Equal(0, destination.FlushCalls);
        Assert.False(destination.WasDisposed);
        Assert.True(destination.CanWrite);
    }

    /// <summary>Cancellation after one bounded PCM segment stops before any later sample or metadata output and keeps the destination open.</summary>
    [Fact]
    public void CancellationDuringPcmStopsAfterTheAcceptedWrite()
    {
        var font = Sf2StreamingFixture.Create("multi");
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        using var destination = new BorrowedWriteTestStream(Prefix);
        long canceledAt = 0;
        destination.AfterWrite = stream =>
        {
            if (canceledAt != 0 || stream.AcceptedBytes < Prefix.Length + MultiSampleDataOffset + MaximumPcmWrite) return;
            canceledAt = stream.AcceptedBytes;
            cancellation.Cancel();
        };

        var failure = Assert.ThrowsAny<OperationCanceledException>(() => Sf2Writer.Write(font, destination, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.InRange(canceledAt, Prefix.Length + MultiSampleDataOffset + MaximumPcmWrite,
            Prefix.Length + MultiSampleDataOffset + font.Samples[0].Data.Length - 1L);
        Assert.Equal(canceledAt, destination.AcceptedBytes);
        Assert.InRange(destination.MaximumWrite, 1, MaximumPcmWrite);
        var accepted = destination.ToArray();
        Assert.Equal(Prefix, accepted[..Prefix.Length]);
        Assert.Equal(font.Samples[0].Data[..(accepted.Length - Prefix.Length - MultiSampleDataOffset)],
            accepted[(Prefix.Length + MultiSampleDataOffset)..]);
        Assert.Equal(0, destination.FlushCalls);
        Assert.False(destination.WasDisposed);
        Assert.True(destination.CanWrite);
    }

    /// <summary>The destination's exact IO exception escapes without later writes, flushing, closing or losing accepted PCM.</summary>
    [Fact]
    public void DestinationIOExceptionPropagatesUnchangedAndLeavesStreamOpen()
    {
        var font = Sf2StreamingFixture.Create("multi");
        var original = new IOException("Synthetic PCM destination failure.");
        using var destination = new BorrowedWriteTestStream(Prefix);
        long failedAt = 0;
        destination.AfterWrite = stream =>
        {
            if (stream.AcceptedBytes < Prefix.Length + MultiSampleDataOffset + MaximumPcmWrite) return;
            if (failedAt == 0) failedAt = stream.AcceptedBytes;
            throw original;
        };

        var failure = Assert.Throws<IOException>(() => Sf2Writer.Write(font, destination, TestContext.Current.CancellationToken));

        Assert.Same(original, failure);
        Assert.InRange(failedAt, Prefix.Length + MultiSampleDataOffset + MaximumPcmWrite,
            Prefix.Length + MultiSampleDataOffset + font.Samples[0].Data.Length - 1L);
        Assert.Equal(failedAt, destination.AcceptedBytes);
        Assert.InRange(destination.MaximumWrite, 1, MaximumPcmWrite);
        Assert.Equal(0, destination.FlushCalls);
        Assert.False(destination.WasDisposed);
        Assert.True(destination.CanWrite);
        var accepted = destination.ToArray();
        Assert.Equal(Prefix, accepted[..Prefix.Length]);
        Assert.Equal(font.Samples[0].Data[..(accepted.Length - Prefix.Length - MultiSampleDataOffset)],
            accepted[(Prefix.Length + MultiSampleDataOffset)..]);
        destination.AfterWrite = null;
        destination.WriteByte(0xAC);
        Assert.Equal(failedAt + 1, destination.AcceptedBytes);
    }
}
