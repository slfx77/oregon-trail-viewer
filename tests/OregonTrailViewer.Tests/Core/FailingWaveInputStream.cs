namespace OregonTrailViewer.Tests.Core;

/// <summary>Provides real readable fixture bytes while failing the first two explicit asynchronous retirements.</summary>
internal sealed class FailingWaveInputStream : MemoryStream
{
    /// <summary>Opens immutable fixture bytes for the same shared staging path used by production file streams.</summary>
    /// <param name="bytes">The original encoded WAVE payload.</param>
    public FailingWaveInputStream(byte[] bytes) : base(bytes, writable: false) { }

    /// <summary>The original close failure, preserved by the preparation helper.</summary>
    public IOException OriginalFailure { get; } = new("The original input could not close.");

    /// <summary>The subsequent cleanup failure that must retain the input and prepared file.</summary>
    public IOException CleanupFailure { get; } = new("The input cleanup retry could not close.");

    /// <summary>Counts actual retirement attempts without any timer or filesystem polling.</summary>
    public int DisposalAttempts { get; private set; }

    /// <summary>Leaves input readable on failure, then closes normally on the explicit third attempt.</summary>
    /// <returns>The injected original/cleanup failure or the completed normal retirement.</returns>
    public override ValueTask DisposeAsync()
    {
        DisposalAttempts++;
        return DisposalAttempts switch
        {
            1 => ValueTask.FromException(OriginalFailure),
            2 => ValueTask.FromException(CleanupFailure),
            _ => base.DisposeAsync()
        };
    }
}
