namespace OregonTrailViewer.Core;

/// <summary>Bounds aggregate retained resource-payload arrays across captures owned by one source session.</summary>
/// <remarks>Metadata, bounded copy buffers, returned byte-array copies, and snapshot storage are outside this budget.</remarks>
internal sealed class ResourceCaptureBudget
{
    private readonly Lock _gate = new();
    private long _reservedBytes;

    /// <summary>Creates an independent payload allowance without reserving or allocating resource bytes.</summary>
    /// <param name="maximumBytes">The nonnegative aggregate limit for retained payload arrays.</param>
    internal ResourceCaptureBudget(long maximumBytes)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(maximumBytes);
        MaximumBytes = maximumBytes;
    }

    /// <summary>Gets the fixed aggregate payload-array allowance.</summary>
    internal long MaximumBytes { get; }

    /// <summary>Gets bytes currently reserved by pending captures or live memory-backed resource stores.</summary>
    internal long ReservedBytes
    {
        get
        {
            lock (_gate)
            {
                return _reservedBytes;
            }
        }
    }

    /// <summary>Reserves a complete compact payload union atomically before its array is allocated.</summary>
    /// <param name="bytes">The nonnegative union length, excluding overlap and uncaptured file regions.</param>
    /// <returns>An idempotent reservation, or null when the capture must use snapshot storage.</returns>
    internal ResourceCaptureReservation? TryReserve(long bytes)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(bytes);
        lock (_gate)
        {
            if (bytes > MaximumBytes - _reservedBytes)
            {
                return null;
            }
            var reservation = new ResourceCaptureReservation(this, bytes);
            _reservedBytes += bytes;
            return reservation;
        }
    }

    /// <summary>Returns an allowance only after its reservation has relinquished ownership exactly once.</summary>
    /// <param name="bytes">The unchanged byte count from a successful reservation.</param>
    internal void Release(long bytes)
    {
        lock (_gate)
        {
            _reservedBytes -= bytes;
        }
    }
}
