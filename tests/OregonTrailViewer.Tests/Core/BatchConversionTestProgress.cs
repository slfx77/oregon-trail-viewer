using OregonTrailViewer.Core.Converters;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Pauses the real converter's first item callback until a test finishes replacing or canceling its source.</summary>
/// <param name="cancellationToken">The test lifetime, independent of source replacement and job cancellation.</param>
internal sealed class BatchConversionTestProgress(CancellationToken cancellationToken) : IProgress<ConversionProgress>, IDisposable
{
    private readonly TaskCompletionSource _entered = new(TaskCreationOptions.RunContinuationsAsynchronously);
    private readonly ManualResetEventSlim _continue = new();
    private int _blocked;

    /// <summary>Gets the signal that conversion has started and is synchronously held before its first item.</summary>
    public Task Entered => _entered.Task;

    /// <summary>Blocks only the first item callback, with a bounded failure deadline and no polling.</summary>
    /// <param name="value">The existing converter's progress report.</param>
    public void Report(ConversionProgress value)
    {
        if (value.Current is null || Interlocked.Exchange(ref _blocked, 1) != 0) return;
        _entered.TrySetResult();
        if (!_continue.Wait(TimeSpan.FromSeconds(30), cancellationToken))
            throw new TimeoutException("The test did not release the first conversion callback.");
    }

    /// <summary>Allows the converter to resume after source lifetime assertions have completed.</summary>
    public void Release() => _continue.Set();

    /// <summary>Releases wait resources after the job has drained.</summary>
    public void Dispose() => _continue.Dispose();
}
