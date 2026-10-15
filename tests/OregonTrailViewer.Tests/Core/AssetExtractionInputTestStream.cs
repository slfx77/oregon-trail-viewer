// SPDX-License-Identifier: 0BSD
namespace OregonTrailViewer.Tests.Core;

/// <summary>Provides fragmented forward-only reads and a retryable close boundary for extraction tests.</summary>
/// <param name="bytes">The small fixture payload owned by this cursor.</param>
internal sealed class AssetExtractionInputTestStream(byte[] bytes) : Stream
{
    private readonly MemoryStream _input = new(bytes, writable: false);

    /// <summary>Gets or sets the original exception thrown before an input read.</summary>
    internal Exception? ReadFailure { get; set; }

    /// <summary>Gets or sets the original exception thrown until the test permits close to succeed.</summary>
    internal Exception? DisposeFailure { get; set; }

    /// <summary>Gets or sets an observation after an actual read and before returning its bytes.</summary>
    internal Action<int>? AfterRead { get; set; }

    /// <summary>Gets or sets an observation before each attempted close.</summary>
    internal Action? Closing { get; set; }

    /// <summary>Gets or sets the largest returned fragment, independently of the requested window.</summary>
    internal int FragmentBytes { get; set; } = 1021;

    /// <summary>Gets the largest requested read window, independently of the fragment returned.</summary>
    internal int MaximumRequested { get; private set; }

    /// <summary>Gets the number of bytes read from the original fixture.</summary>
    internal long BytesRead { get; private set; }

    /// <summary>Gets the number of unfinished cursor-close attempts.</summary>
    internal int DisposeAttempts { get; private set; }

    /// <summary>Gets whether the fixture cursor has closed successfully.</summary>
    internal bool Closed => !_input.CanRead;

    /// <summary>Gets the real cursor's current read capability.</summary>
    public override bool CanRead => _input.CanRead;

    /// <summary>Gets false: extraction must copy this cursor to EOF without seeking.</summary>
    public override bool CanSeek => false;

    /// <summary>Gets false because extraction inputs cannot be mutated.</summary>
    public override bool CanWrite => false;

    /// <summary>Rejects length queries, as a forward-only source need not expose an extent.</summary>
    public override long Length => throw new NotSupportedException();

    /// <summary>Rejects position queries and changes on the forward-only source.</summary>
    public override long Position
    {
        get => throw new NotSupportedException();
        set => throw new NotSupportedException();
    }

    /// <summary>Routes array reads through the same original failure and fragment boundary.</summary>
    /// <param name="buffer">The caller-owned output array.</param>
    /// <param name="offset">The first writable array index.</param>
    /// <param name="count">The maximum requested count.</param>
    /// <returns>The actual number of original bytes returned.</returns>
    public override int Read(byte[] buffer, int offset, int count) => Read(buffer.AsSpan(offset, count));

    /// <summary>Returns a real bounded fragment, observing failures before reads and callbacks afterward.</summary>
    /// <param name="buffer">The caller-owned bounded destination.</param>
    /// <returns>The actual count, including zero only at EOF or for an empty destination.</returns>
    public override int Read(Span<byte> buffer)
    {
        MaximumRequested = Math.Max(MaximumRequested, buffer.Length);
        if (ReadFailure is { } failure) throw failure;
        var count = _input.Read(buffer[..Math.Min(buffer.Length, FragmentBytes)]);
        BytesRead += count;
        AfterRead?.Invoke(count);
        return count;
    }

    /// <summary>Uses the same synchronous fixture boundary without a timer or a thread-pool read.</summary>
    /// <param name="buffer">The caller-owned bounded destination.</param>
    /// <param name="cancellationToken">Cancellation checked before touching the original input.</param>
    /// <returns>The completed original read count.</returns>
    public override ValueTask<int> ReadAsync(Memory<byte> buffer, CancellationToken cancellationToken = default)
    {
        cancellationToken.ThrowIfCancellationRequested();
        return ValueTask.FromResult(Read(buffer.Span));
    }

    /// <summary>Retries only unfinished close work and leaves the input open after an injected failure.</summary>
    /// <param name="disposing">Whether managed cursor retirement was requested.</param>
    protected override void Dispose(bool disposing)
    {
        if (disposing && _input.CanRead)
        {
            DisposeAttempts++;
            Closing?.Invoke();
            if (DisposeFailure is { } failure) throw failure;
            _input.Dispose();
        }
        base.Dispose(disposing);
    }

    /// <summary>Rejects flushing a read-only input.</summary>
    public override void Flush() => throw new NotSupportedException();

    /// <summary>Rejects positioning a forward-only input.</summary>
    /// <param name="offset">The rejected displacement.</param>
    /// <param name="origin">The rejected reference position.</param>
    /// <returns>No position is returned.</returns>
    public override long Seek(long offset, SeekOrigin origin) => throw new NotSupportedException();

    /// <summary>Rejects changing the original payload extent.</summary>
    /// <param name="value">The rejected length.</param>
    public override void SetLength(long value) => throw new NotSupportedException();

    /// <summary>Rejects changing the original bytes.</summary>
    /// <param name="buffer">The rejected byte array.</param>
    /// <param name="offset">The rejected first index.</param>
    /// <param name="count">The rejected write count.</param>
    public override void Write(byte[] buffer, int offset, int count) => throw new NotSupportedException();
}
