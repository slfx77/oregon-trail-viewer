using System.Buffers;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Cancels at a deterministic borrowed-span boundary without throwing on the parser's behalf.</summary>
/// <param name="bytes">The small synthetic input, retained unchanged across attempts.</param>
internal sealed class CancelingDlsMemory(byte[] bytes) : MemoryManager<byte>
{
    private CancellationTokenSource? _cancellation;
    private int _cancelAt;

    /// <summary>Gets memory without fetching its span or advancing the observation counter.</summary>
    internal ReadOnlyMemory<byte> View => CreateMemory(bytes.Length);

    /// <summary>Gets the number of actual span acquisitions since the last reset.</summary>
    internal int SpanReads { get; private set; }

    /// <summary>Gets whether a borrower improperly disposed the input owner.</summary>
    internal bool WasDisposed { get; private set; }

    /// <summary>Resets observation and optionally arms one cancellation request during span acquisition.</summary>
    /// <param name="cancelAt">One-based span access to cancel, or zero for a successful observation.</param>
    /// <param name="cancellation">The independently owned cancellation source, if armed.</param>
    internal void Reset(int cancelAt = 0, CancellationTokenSource? cancellation = null)
    {
        SpanReads = 0;
        _cancelAt = cancelAt;
        _cancellation = cancellation;
    }

    /// <summary>Returns the original bytes after requesting cancellation at the selected access.</summary>
    /// <returns>The same borrowed span even when cancellation was just requested.</returns>
    public override Span<byte> GetSpan()
    {
        ObjectDisposedException.ThrowIf(WasDisposed, this);
        SpanReads++;
        if (_cancelAt != 0 && SpanReads == _cancelAt) _cancellation!.Cancel();
        return bytes;
    }

    /// <summary>Rejects pinning because these parser tests only borrow managed spans.</summary>
    /// <param name="elementIndex">The unused requested index.</param>
    /// <returns>No pinned handle is supported.</returns>
    public override MemoryHandle Pin(int elementIndex = 0) => throw new NotSupportedException();

    /// <summary>Releases no pin because pinning is unsupported.</summary>
    public override void Unpin() { }

    /// <summary>Records disposal and releases the borrowed cancellation callback.</summary>
    /// <param name="disposing">Whether the memory owner is being explicitly retired.</param>
    protected override void Dispose(bool disposing)
    {
        WasDisposed = true;
        _cancellation = null;
    }
}
