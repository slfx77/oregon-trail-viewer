namespace OregonTrailViewer.Core;

/// <summary>Returns one resource capture's aggregate payload allowance exactly once.</summary>
/// <param name="budget">The original source-session allowance.</param>
/// <param name="bytes">The complete compact union length reserved before memory allocation.</param>
internal sealed class ResourceCaptureReservation(ResourceCaptureBudget budget, long bytes) : IDisposable
{
    private ResourceCaptureBudget? _budget = budget;

    /// <summary>Refunds the reservation after failed capture or after the store releases its owned payload array.</summary>
    public void Dispose() => Interlocked.Exchange(ref _budget, null)?.Release(bytes);
}
