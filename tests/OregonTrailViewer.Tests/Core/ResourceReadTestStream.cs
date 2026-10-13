namespace OregonTrailViewer.Tests.Core;

/// <summary>Runs a synchronous observation after each real source read to inject cancellation at exact parser boundaries.</summary>
/// <param name="source">The readable cursor owned by this fixture wrapper.</param>
/// <param name="afterRead">Receives the original read offset and actual count before control returns to the parser.</param>
internal sealed class ResourceReadTestStream(Stream source, Action<long, int> afterRead) : Stream
{
    /// <summary>Gets the number of real source reads completed by this fixture.</summary>
    internal int ReadCalls { get; private set; }

    /// <summary>Gets the source's current read admission.</summary>
    public override bool CanRead => source.CanRead;

    /// <summary>Gets the source's positioning capability.</summary>
    public override bool CanSeek => source.CanSeek;

    /// <summary>Gets false because parser inputs are read-only.</summary>
    public override bool CanWrite => false;

    /// <summary>Gets the original source's declared extent.</summary>
    public override long Length => source.Length;

    /// <summary>Gets or sets the real source cursor used to verify restoration after cancellation.</summary>
    public override long Position
    {
        get => source.Position;
        set => source.Position = value;
    }

    /// <summary>Observes an array read through the same span implementation.</summary>
    /// <param name="buffer">The caller's destination.</param>
    /// <param name="offset">The first destination index.</param>
    /// <param name="count">The maximum requested bytes.</param>
    /// <returns>The actual source read count.</returns>
    public override int Read(byte[] buffer, int offset, int count) => Read(buffer.AsSpan(offset, count));

    /// <summary>Reads original bytes and invokes the boundary callback only after the source returns.</summary>
    /// <param name="buffer">The caller's bounded destination.</param>
    /// <returns>The actual source read count.</returns>
    public override int Read(Span<byte> buffer)
    {
        var offset = source.Position;
        var count = source.Read(buffer);
        ReadCalls++;
        afterRead(offset, count);
        return count;
    }

    /// <summary>Preserves the source's original seek behavior.</summary>
    /// <param name="offset">The requested displacement.</param>
    /// <param name="origin">The displacement's origin.</param>
    /// <returns>The original cursor's resulting position.</returns>
    public override long Seek(long offset, SeekOrigin origin) => source.Seek(offset, origin);

    /// <summary>Closes fixture-owned input after the parser's borrowed lifetime has been checked.</summary>
    /// <param name="disposing">Whether managed disposal was requested.</param>
    protected override void Dispose(bool disposing)
    {
        if (disposing) source.Dispose();
        base.Dispose(disposing);
    }

    /// <summary>Rejects flushing a parser input.</summary>
    public override void Flush() => throw new NotSupportedException();

    /// <summary>Rejects changing the original source extent.</summary>
    /// <param name="value">The rejected proposed length.</param>
    public override void SetLength(long value) => throw new NotSupportedException();

    /// <summary>Rejects mutation of the original parser input.</summary>
    /// <param name="buffer">The rejected bytes.</param>
    /// <param name="offset">The unused starting index.</param>
    /// <param name="count">The unused write count.</param>
    public override void Write(byte[] buffer, int offset, int count) => throw new NotSupportedException();
}
