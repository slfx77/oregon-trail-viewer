using System.Buffers.Binary;
using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks borrowed header positions, cancellation and bounded WAVE format reads.</summary>
public sealed class RetainedHeaderTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvRetainedHeaders-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates a private directory for the existing tiny header fixtures.</summary>
    public RetainedHeaderTests() => Directory.CreateDirectory(_root);

    /// <summary>Deletes fixture files after all borrowed streams have closed.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Borrowed metadata reads restore their original position and propagate cancellation.</summary>
    /// <param name="kind">The existing loose header kind.</param>
    [Theory]
    [InlineData(NodeKind.LooseBmp)]
    [InlineData(NodeKind.LooseWav)]
    [InlineData(NodeKind.LooseMid)]
    public void BorrowedInputPositionAndCancellationArePreserved(NodeKind kind)
    {
        var token = TestContext.Current.CancellationToken;
        var path = kind switch
        {
            NodeKind.LooseBmp => HeaderFixtures.WriteBitmap(_root, "header.bmp", 2, 1, 24),
            NodeKind.LooseWav => HeaderFixtures.WriteWave(_root, "header.wav", 8000, 1, 8, 100),
            _ => HeaderFixtures.WriteMidiWithTrack(_root, "header.mid", 96, 0, 48)
        };
        using var stream = File.OpenRead(path);
        stream.Position = 3;
        Assert.NotNull(ReadHeader(kind, stream, token));
        Assert.Equal(3, stream.Position);
        Assert.True(stream.CanRead);
        using var canceled = CancellationTokenSource.CreateLinkedTokenSource(token);
        canceled.Cancel();
        var failure = Assert.ThrowsAny<OperationCanceledException>(() => ReadHeader(kind, stream, canceled.Token));
        Assert.Equal(canceled.Token, failure.CancellationToken);
        Assert.Equal(3, stream.Position);
    }

    /// <summary>A large declared format extension is skipped without reading or allocating its payload.</summary>
    [Fact]
    public void WaveFormatExtensionUsesBoundedReads()
    {
        var token = TestContext.Current.CancellationToken;
        var path = HeaderFixtures.WriteWave(_root, "small.wav", 8000, 1, 8, 100);
        var bytes = File.ReadAllBytes(path);
        const int formatBytes = 64 * 1024 * 1024;
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(16, 4), formatBytes);
        using var sparse = new ResourceCaptureTestStream(20L + formatBytes + 808,
            (0, bytes[..36]), (20L + formatBytes, bytes[36..]))
        { ReadBudget = 44 };
        sparse.Position = 5;
        Assert.Equal(new WaveHeader(8000, 1, 8, 100), WaveHeader.TryRead(sparse, token));
        Assert.Equal(44, sparse.BytesRead);
        Assert.True(sparse.MaximumRequested <= 16);
        Assert.Equal(5, sparse.Position);
    }

    /// <summary>A final complete data header is recognized even when the WAVE contains no sample frames.</summary>
    [Fact]
    public void EmptyWaveDataAtEndOfInputIsRecognized()
    {
        var token = TestContext.Current.CancellationToken;
        var path = HeaderFixtures.WriteWave(_root, "empty.wav", 8000, 1, 8, 0);
        using var stream = File.OpenRead(path);
        stream.Position = 3;

        Assert.Equal(new WaveHeader(8000, 1, 8, 0), WaveHeader.TryRead(stream, token));
        Assert.Equal(3, stream.Position);
        Assert.True(stream.CanRead);
    }

    /// <summary>An odd-sized format extension consumes its RIFF pad before reading the following data header.</summary>
    [Fact]
    public void OddWaveFormatExtensionSkipsRiffPadding()
    {
        var token = TestContext.Current.CancellationToken;
        var path = HeaderFixtures.WriteWave(_root, "odd-format.wav", 8000, 1, 8, 100);
        var original = File.ReadAllBytes(path);
        var bytes = new byte[original.Length + 4];
        original.AsSpan(0, 36).CopyTo(bytes);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(4, 4), (uint)(bytes.Length - 8));
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(16, 4), 19);
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(36, 2), 1);
        bytes[38] = 0x5A;
        bytes[39] = 0;
        original.AsSpan(36).CopyTo(bytes.AsSpan(40));
        using var stream = new MemoryStream(bytes, writable: false);
        stream.Position = 5;

        Assert.Equal(new WaveHeader(8000, 1, 8, 100), WaveHeader.TryRead(stream, token));
        Assert.Equal(5, stream.Position);
        Assert.True(stream.CanRead);
    }

    /// <summary>Invokes the actual typed probe without transferring stream ownership.</summary>
    /// <param name="kind">The selected header family.</param>
    /// <param name="input">The borrowed whole-file cursor.</param>
    /// <param name="cancellationToken">Cancellation passed unchanged to the probe.</param>
    /// <returns>The boxed recognized metadata or null.</returns>
    private static object? ReadHeader(NodeKind kind, Stream input, CancellationToken cancellationToken) => kind switch
    {
        NodeKind.LooseBmp => BitmapHeader.TryRead(input, cancellationToken),
        NodeKind.LooseMid => MidiHeader.TryRead(input, cancellationToken),
        _ => WaveHeader.TryRead(input, cancellationToken)
    };
}
