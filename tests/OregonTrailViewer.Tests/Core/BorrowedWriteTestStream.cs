namespace OregonTrailViewer.Tests.Core;

/// <summary>Records accepted writes while rejecting every seek, position and length query on a borrowed destination.</summary>
internal sealed class BorrowedWriteTestStream : Stream
{
    private readonly MemoryStream _bytes = new();

    /// <summary>Seeds existing output without exposing a readable or seekable destination to the writer.</summary>
    /// <param name="prefix">Optional caller-owned bytes that must survive append-only output.</param>
    internal BorrowedWriteTestStream(byte[]? prefix = null)
    {
        if (prefix is not null) _bytes.Write(prefix);
    }

    /// <summary>Gets or sets the synchronous observation after each accepted nonempty write.</summary>
    internal Action<BorrowedWriteTestStream>? AfterWrite { get; set; }

    /// <summary>Gets or sets an optional original failure injected when a borrower attempts to flush.</summary>
    internal Action? BeforeFlush { get; set; }

    /// <summary>Gets the largest individual write supplied by the writer.</summary>
    internal int MaximumWrite { get; private set; }

    /// <summary>Gets the total accepted bytes, including the caller's initial prefix.</summary>
    internal long AcceptedBytes => _bytes.Length;

    /// <summary>Gets whether anyone retired this caller-owned stream.</summary>
    internal bool WasDisposed { get; private set; }

    /// <summary>Gets how often a borrower flushed the caller-owned stream.</summary>
    internal int FlushCalls { get; private set; }

    /// <summary>Gets false because this destination exposes no readable interface.</summary>
    public override bool CanRead => false;

    /// <summary>Gets false because the writer must append forward without seeking.</summary>
    public override bool CanSeek => false;

    /// <summary>Gets whether the caller still owns a writable destination.</summary>
    public override bool CanWrite => _bytes.CanWrite;

    /// <summary>Rejects querying the destination's length.</summary>
    public override long Length => throw new NotSupportedException();

    /// <summary>Rejects both querying and assigning a forward-only destination's position.</summary>
    public override long Position
    {
        get => throw new NotSupportedException();
        set => throw new NotSupportedException();
    }

    /// <summary>Copies accepted fixture bytes without exposing a read operation to production code.</summary>
    /// <returns>The original prefix and every write accepted so far.</returns>
    internal byte[] ToArray() => _bytes.ToArray();

    /// <summary>Routes legacy array writes through the same bounded observation path.</summary>
    /// <param name="buffer">The source bytes.</param>
    /// <param name="offset">The first source byte.</param>
    /// <param name="count">The number of bytes to accept.</param>
    public override void Write(byte[] buffer, int offset, int count) => Write(buffer.AsSpan(offset, count));

    /// <summary>Records each exact write and permits synchronous cancellation or an original IO failure after acceptance.</summary>
    /// <param name="buffer">The output supplied in one writer call.</param>
    public override void Write(ReadOnlySpan<byte> buffer)
    {
        MaximumWrite = Math.Max(MaximumWrite, buffer.Length);
        _bytes.Write(buffer);
        if (!buffer.IsEmpty) AfterWrite?.Invoke(this);
    }

    /// <summary>Flushes accepted bytes while leaving the destination owned by the test.</summary>
    public override void Flush()
    {
        FlushCalls++;
        BeforeFlush?.Invoke();
        _bytes.Flush();
    }

    /// <summary>Records retirement before releasing the test-owned storage.</summary>
    /// <param name="disposing">Whether managed resources are being released.</param>
    protected override void Dispose(bool disposing)
    {
        WasDisposed = true;
        if (disposing) _bytes.Dispose();
        base.Dispose(disposing);
    }

    /// <summary>Rejects reading the destination.</summary>
    /// <param name="buffer">The unused destination buffer.</param>
    /// <param name="offset">The unused buffer offset.</param>
    /// <param name="count">The unused byte count.</param>
    /// <returns>No read is supported.</returns>
    public override int Read(byte[] buffer, int offset, int count) => throw new NotSupportedException();

    /// <summary>Rejects every seek, including requests that would not change the offset.</summary>
    /// <param name="offset">The rejected offset.</param>
    /// <param name="origin">The rejected origin.</param>
    /// <returns>No seek is supported.</returns>
    public override long Seek(long offset, SeekOrigin origin) => throw new NotSupportedException();

    /// <summary>Rejects truncation or preallocation through the borrowed destination.</summary>
    /// <param name="value">The rejected length.</param>
    public override void SetLength(long value) => throw new NotSupportedException();
}
