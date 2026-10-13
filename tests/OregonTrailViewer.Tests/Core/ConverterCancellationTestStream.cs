namespace OregonTrailViewer.Tests.Core;

/// <summary>Injects cancellation only after a real PNG write, retaining the small encoded prefix for assertions.</summary>
/// <param name="afterFirstWrite">The callback invoked once after the first nonempty write.</param>
internal sealed class ConverterCancellationTestStream(Action afterFirstWrite) : Stream
{
    private readonly MemoryStream _bytes = new();
    private bool _observed;

    /// <summary>Gets false because this fixture is an encoder destination.</summary>
    public override bool CanRead => false;

    /// <summary>Gets false to exercise the encoder's sequential output contract.</summary>
    public override bool CanSeek => false;

    /// <summary>Gets whether the borrowed destination remains open.</summary>
    public override bool CanWrite => _bytes.CanWrite;

    /// <summary>Gets the amount of encoded output written before or after cancellation.</summary>
    public override long Length => _bytes.Length;

    /// <summary>Gets the sequential write position; repositioning is unsupported.</summary>
    public override long Position
    {
        get => _bytes.Position;
        set => throw new NotSupportedException();
    }

    /// <summary>Copies the small encoded output for independent assertions.</summary>
    /// <returns>The bytes actually accepted by the encoder destination.</returns>
    internal byte[] ToArray() => _bytes.ToArray();

    /// <summary>Writes through the common span path.</summary>
    /// <param name="buffer">The encoded bytes.</param>
    /// <param name="offset">The first byte to accept.</param>
    /// <param name="count">The number of bytes to accept.</param>
    public override void Write(byte[] buffer, int offset, int count) => Write(buffer.AsSpan(offset, count));

    /// <summary>Accepts output before invoking the cancellation callback exactly once.</summary>
    /// <param name="buffer">The encoded bytes.</param>
    public override void Write(ReadOnlySpan<byte> buffer)
    {
        _bytes.Write(buffer);
        if (_observed || buffer.IsEmpty) return;
        _observed = true;
        afterFirstWrite();
    }

    /// <summary>Flushes the fixture's accepted bytes.</summary>
    public override void Flush() => _bytes.Flush();

    /// <summary>Retires the test-owned output after checking the converter's borrowed lifetime.</summary>
    /// <param name="disposing">Whether managed resources are being disposed.</param>
    protected override void Dispose(bool disposing)
    {
        if (disposing) _bytes.Dispose();
        base.Dispose(disposing);
    }

    /// <summary>Rejects reading a PNG destination.</summary>
    /// <param name="buffer">The unused destination.</param>
    /// <param name="offset">The unused starting index.</param>
    /// <param name="count">The unused count.</param>
    /// <returns>No read is supported.</returns>
    public override int Read(byte[] buffer, int offset, int count) => throw new NotSupportedException();

    /// <summary>Rejects repositioning the sequential destination.</summary>
    /// <param name="offset">The rejected offset.</param>
    /// <param name="origin">The rejected origin.</param>
    /// <returns>No seek is supported.</returns>
    public override long Seek(long offset, SeekOrigin origin) => throw new NotSupportedException();

    /// <summary>Rejects changing the encoded length independently of writes.</summary>
    /// <param name="value">The rejected length.</param>
    public override void SetLength(long value) => throw new NotSupportedException();
}
