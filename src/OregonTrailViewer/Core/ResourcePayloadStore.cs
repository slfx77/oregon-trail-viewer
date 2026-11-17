using System.Buffers;
using Slfx77.Multitool.Core.IO;

namespace OregonTrailViewer.Core;

/// <summary>Retains immutable resource bytes without retaining executable code or unused file regions.</summary>
/// <remarks>
/// Small captures use at most one MiB of payload memory, optionally within a source's aggregate allowance.
/// Larger captures and captures exceeding that allowance use Shared's delete-on-close
/// snapshot and a 64 KiB copy buffer. Range metadata scales with resource count; an individual Read
/// still allocates its requested result. Original offsets remain the lookup identity after compaction.
/// The caller serializes access to the borrowed input throughout Capture. The store lock protects Read
/// and OpenRead admission, not later operations on returned cursors: finish and dispose every borrowed
/// cursor before retiring this store or refunding its payload allowance.
/// </remarks>
internal sealed class ResourcePayloadStore : IDisposable
{
    private const int MemoryLimit = 1024 * 1024;
    private const int CopyBufferSize = 64 * 1024;
    private readonly Lock _gate = new();
    private readonly (long Offset, long Length, long StoredOffset)[] _ranges;
    private byte[]? _memory;
    private SeekableInputSnapshot? _snapshot;
    private ResourceCaptureReservation? _reservation;
    private bool _disposed;

    /// <summary>Takes ownership of a completed compact capture and its original-to-stored range map.</summary>
    /// <param name="ranges">Sorted, disjoint captured ranges with compact offsets.</param>
    /// <param name="length">The sum of captured range lengths.</param>
    /// <param name="memory">Small immutable payload storage, or null when snapshot storage is used.</param>
    /// <param name="snapshot">The private large-payload owner, or null for memory storage.</param>
    /// <param name="reservation">The aggregate allowance transferred with memory storage, or null when unbudgeted.</param>
    private ResourcePayloadStore((long Offset, long Length, long StoredOffset)[] ranges, long length,
        byte[]? memory, SeekableInputSnapshot? snapshot, ResourceCaptureReservation? reservation)
    {
        _ranges = ranges;
        StoredLength = length;
        _memory = memory;
        _snapshot = snapshot;
        _reservation = reservation;
    }

    /// <summary>Gets the captured union's byte count, excluding metadata and storage allocation overhead.</summary>
    internal long StoredLength { get; }

    /// <summary>Copies resource ranges once, preserving the borrowed input's position and ownership.</summary>
    /// <param name="input">A readable, seekable input; offsets are absolute from its zero origin.</param>
    /// <param name="ranges">Declared resource ranges. Out-of-file tails are clipped for NE's deferred read checks.</param>
    /// <param name="cancellationToken">Cancels preparation at copy boundaries.</param>
    /// <returns>An owner independent of subsequent mutations or disposal of the original input.</returns>
    /// <exception cref="ArgumentOutOfRangeException">A resource offset or length is negative.</exception>
    /// <exception cref="IOException">Reading or temporary storage fails, including input ending inside its declared length.</exception>
    /// <exception cref="OperationCanceledException">Preparation is canceled.</exception>
    internal static ResourcePayloadStore Capture(Stream input, IEnumerable<(long Offset, long Length)> ranges,
        CancellationToken cancellationToken = default) => Capture(input, ranges, null, cancellationToken);

    /// <summary>Captures original resource ranges within an optional aggregate retained-payload allowance.</summary>
    /// <param name="input">The borrowed whole source; its position and ownership remain unchanged.</param>
    /// <param name="ranges">Declared ranges with the existing clipping and union rules.</param>
    /// <param name="budget">The source-session memory allowance, or null for the existing per-store policy.</param>
    /// <param name="cancellationToken">Cancels metadata preparation and bounded payload copies.</param>
    /// <returns>An independent memory or snapshot owner with unchanged original-offset lookup semantics.</returns>
    internal static ResourcePayloadStore Capture(Stream input, IEnumerable<(long Offset, long Length)> ranges,
        ResourceCaptureBudget? budget, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(input);
        ArgumentNullException.ThrowIfNull(ranges);
        cancellationToken.ThrowIfCancellationRequested();
        using var source = new BorrowedReadOnlyRangeStream(input, 0, input.Length, cancellationToken);
        var map = MergeRanges(ranges, source.Length, cancellationToken);
        var length = map.Length == 0 ? 0 : map[^1].StoredOffset + map[^1].Length;
        ResourceCaptureReservation? reservation = null;
        if (length <= MemoryLimit && (budget is null || (reservation = budget.TryReserve(length)) is not null))
        {
            try
            {
                var memory = new byte[(int)length];
                using var destination = new MemoryStream(memory, true);
                CopyRanges(source, destination, map, cancellationToken);
                return new ResourcePayloadStore(map, length, memory, null, reservation);
            }
            catch
            {
                reservation?.Dispose();
                throw;
            }
        }

        var snapshot = SeekableInputSnapshot.CreateGenerated(
            (output, token) => CopyRanges(source, output, map, token), length, cancellationToken);
        return new ResourcePayloadStore(map, length, null, snapshot, null);
    }

    /// <summary>Opens an independent read-only cursor without allocating another resource-sized array.</summary>
    /// <param name="originalOffset">The first byte in the original input.</param>
    /// <param name="count">The captured resource length.</param>
    /// <param name="cancellationToken">Cancels cursor admission; reads accept their own tokens.</param>
    /// <returns>A borrowed payload cursor; this store must remain alive until its reads and disposal finish.</returns>
    /// <exception cref="InvalidDataException">The request extends outside the captured resource union.</exception>
    /// <exception cref="ObjectDisposedException">The capture has retired.</exception>
    internal Stream OpenRead(long originalOffset, int count, CancellationToken cancellationToken = default)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(originalOffset);
        ArgumentOutOfRangeException.ThrowIfNegative(count);
        cancellationToken.ThrowIfCancellationRequested();
        lock (_gate)
        {
            ObjectDisposedException.ThrowIf(_disposed, this);
            if (count == 0) return new BorrowedMemoryReadStream(ReadOnlyMemory<byte>.Empty);
            var storedOffset = Resolve(originalOffset, count);
            return _memory is not null
                ? new BorrowedMemoryReadStream(_memory.AsMemory((int)storedOffset, count))
                : _snapshot!.OpenRead(storedOffset, count, cancellationToken);
        }
    }

    /// <summary>Returns an independent copy of a captured resource or prefix using its original file offset.</summary>
    /// <param name="originalOffset">The zero-based offset in the original input.</param>
    /// <param name="count">The requested byte count; zero returns an empty array.</param>
    /// <returns>Exactly the requested original bytes.</returns>
    /// <exception cref="InvalidDataException">The request includes bytes outside a captured range.</exception>
    /// <exception cref="ObjectDisposedException">The capture has been retired.</exception>
    /// <exception cref="IOException">Reading the private snapshot fails.</exception>
    internal byte[] Read(long originalOffset, int count)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(originalOffset);
        ArgumentOutOfRangeException.ThrowIfNegative(count);
        lock (_gate)
        {
            ObjectDisposedException.ThrowIf(_disposed, this);
            if (count == 0) return [];
            var storedOffset = Resolve(originalOffset, count);
            if (_memory is not null) return _memory.AsSpan((int)storedOffset, count).ToArray();
            var result = new byte[count];
            var stream = _snapshot!.Stream;
            stream.Position = storedOffset;
            stream.ReadExactly(result);
            return result;
        }
    }

    /// <summary>Serializes retirement with Read/OpenRead admission and deletes private storage; callers first drain borrowed cursors.</summary>
    public void Dispose()
    {
        lock (_gate)
        {
            _disposed = true;
            _snapshot?.Dispose();
            _snapshot = null;
            _memory = null;
            _reservation?.Dispose();
            _reservation = null;
        }
    }

    /// <summary>Clips declared extents, then merges overlap and adjacency into compact storage locations.</summary>
    /// <param name="ranges">Original resource extents, potentially duplicated or overlapping.</param>
    /// <param name="sourceLength">The input's captured logical length.</param>
    /// <param name="cancellationToken">Cancellation observed during enumeration and around sorting.</param>
    /// <returns>Sorted, disjoint ranges with contiguous stored offsets.</returns>
    private static (long Offset, long Length, long StoredOffset)[] MergeRanges(
        IEnumerable<(long Offset, long Length)> ranges, long sourceLength, CancellationToken cancellationToken)
    {
        List<(long Offset, long Length)> sorted = [];
        foreach (var (offset, length) in ranges)
        {
            cancellationToken.ThrowIfCancellationRequested();
            ArgumentOutOfRangeException.ThrowIfNegative(offset);
            ArgumentOutOfRangeException.ThrowIfNegative(length);
            if (length > 0 && offset < sourceLength)
                sorted.Add((offset, Math.Min(length, sourceLength - offset)));
        }
        sorted.Sort(static (a, b) => a.Offset.CompareTo(b.Offset));
        cancellationToken.ThrowIfCancellationRequested();
        List<(long Offset, long Length, long StoredOffset)> merged = [];
        long total = 0;
        foreach (var (offset, length) in sorted)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (merged.Count > 0 && offset <= merged[^1].Offset + merged[^1].Length)
            {
                var previous = merged[^1];
                var extendedLength = Math.Max(previous.Length, offset + length - previous.Offset);
                merged[^1] = (previous.Offset, extendedLength, previous.StoredOffset);
                total += extendedLength - previous.Length;
            }
            else
            {
                merged.Add((offset, length, total));
                total += length;
            }
        }
        return merged.ToArray();
    }

    /// <summary>Copies only merged payload extents through a fixed-size buffer.</summary>
    /// <param name="source">A private borrowed cursor whose reads restore the original input position.</param>
    /// <param name="destination">The capture's bounded output cursor.</param>
    /// <param name="ranges">The sorted, merged original ranges.</param>
    /// <param name="cancellationToken">Cancellation checked before and after each bounded read.</param>
    private static void CopyRanges(Stream source, Stream destination,
        (long Offset, long Length, long StoredOffset)[] ranges, CancellationToken cancellationToken)
    {
        if (ranges.Length == 0) return;
        var buffer = ArrayPool<byte>.Shared.Rent(CopyBufferSize);
        try
        {
            foreach (var (offset, length, _) in ranges)
            {
                source.Position = offset;
                var remaining = length;
                while (remaining > 0)
                {
                    cancellationToken.ThrowIfCancellationRequested();
                    var count = (int)Math.Min(CopyBufferSize, remaining);
                    source.ReadExactly(buffer.AsSpan(0, count));
                    cancellationToken.ThrowIfCancellationRequested();
                    destination.Write(buffer.AsSpan(0, count));
                    remaining -= count;
                }
            }
        }
        finally
        {
            ArrayPool<byte>.Shared.Return(buffer, true);
        }
    }

    /// <summary>Finds the containing original range in logarithmic time without allowing reads across omitted gaps.</summary>
    /// <param name="offset">The original starting position.</param>
    /// <param name="count">The positive requested length.</param>
    /// <returns>The matching compact storage offset.</returns>
    /// <exception cref="InvalidDataException">The entire request is not present in one merged range.</exception>
    private long Resolve(long offset, int count)
    {
        var lower = 0;
        var upper = _ranges.Length - 1;
        while (lower <= upper)
        {
            var middle = lower + (upper - lower) / 2;
            var range = _ranges[middle];
            if (offset < range.Offset) upper = middle - 1;
            else if (offset - range.Offset >= range.Length) lower = middle + 1;
            else if (count <= range.Length - (offset - range.Offset))
                return range.StoredOffset + offset - range.Offset;
            else break;
        }
        throw new InvalidDataException("Resource bytes are outside the captured payload ranges.");
    }
}
