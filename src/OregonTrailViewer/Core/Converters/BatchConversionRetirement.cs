using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Core.Converters;

/// <summary>Hands a failed stage to the existing job input owner before that owner can release the source lease.</summary>
/// <remarks>
/// One instance belongs to one execution and is composed into its Shared input owner before admission.
/// Execution stops at the first failed stage cleanup. Shared drains execution before disposing this bridge,
/// so publication never races input retirement. The first disposal reports the already-observed failure;
/// later explicit attempts retry the same Shared stage owner, without replacing or deleting installed output.
/// </remarks>
/// <param name="deleteDirectory">The optional internal directory operation, used by deterministic failure fixtures.</param>
internal sealed class BatchConversionRetirement(Action<string>? deleteDirectory = null) : IAsyncDisposable
{
    private Exception? _unreportedFailure;
    private MediaInputOwner? _stageOwner;

    /// <summary>Gets the borrowed directory operation; null preserves the ordinary filesystem behavior.</summary>
    internal Action<string>? DeleteDirectory { get; } = deleteDirectory;

    /// <summary>Publishes the failed stage before execution becomes terminal; no cleanup is attempted here.</summary>
    /// <param name="cleanupFailure">The original cleanup error that the job must report independently of cancellation.</param>
    /// <param name="stageOwner">The Shared owner whose unsuccessful first attempt retains this exact stage.</param>
    internal void Retain(Exception cleanupFailure, MediaInputOwner stageOwner)
    {
        _stageOwner = stageOwner;
        _unreportedFailure = cleanupFailure;
    }

    /// <summary>Reports the first cleanup failure, then permits explicit retry before source retirement.</summary>
    /// <returns>The retained failure or the same stage owner's current retirement attempt.</returns>
    public ValueTask DisposeAsync()
    {
        var failure = Interlocked.Exchange(ref _unreportedFailure, null);
        return failure is not null ? ValueTask.FromException(failure)
            : _stageOwner?.DisposeAsync() ?? ValueTask.CompletedTask;
    }
}
