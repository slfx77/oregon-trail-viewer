using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Operations;

namespace OregonTrailViewer.Core.Operations;

/// <summary>Runs the existing original-byte extractor on a worker without changing its output policy.</summary>
public sealed class AssetExtractionOperation : IExecutableOperation<AssetExtractionRequest, string>
{
    /// <summary>Names the cached projection of unfinished original input owners.</summary>
    internal const string InputRetirementDataKey = "AssetExtractionOperation.InputRetirement";

    /// <summary>Names a later failed retirement attempt without replacing the original execution failure.</summary>
    internal const string InputCleanupFailureDataKey = "AssetExtractionOperation.InputCleanupFailure";

    private static readonly string[][] RetirementStages =
        [[ResourceContainer.InputRetirementDataKey, "SeekableInputSnapshot.InputRetirement"]];
    private static readonly string[] PreparationKeys =
        [ResourceContainer.InputCleanupFailureDataKey, "SeekableInputSnapshot.InputCleanupFailure"];
    private readonly Action<Exception>? _captureInputFailure;

    /// <summary>Creates the existing registered extraction handler without a presentation observer.</summary>
    public AssetExtractionOperation() : this(null)
    {
    }

    /// <summary>Observes original marked failures before Shared classifies cooperative cancellation.</summary>
    /// <param name="captureInputFailure">A nonthrowing adapter retaining only the original failure for later projection.</param>
    internal AssetExtractionOperation(Action<Exception>? captureInputFailure)
    {
        _captureInputFailure = captureInputFailure;
    }

    /// <summary>Projects existing resource and snapshot failure markers into one cached retry owner.</summary>
    /// <param name="failure">The original completed extraction failure or Shared's aggregate containing it.</param>
    /// <returns>The exact deferred input cleanup, or null when no declared owner remains.</returns>
    /// <remarks>Projection does not dispose inputs. Retain its result before the original browser lease.</remarks>
    internal static IAsyncDisposable? GetRetirement(Exception failure) =>
        MediaInputRetirement.GetRetirement(failure, InputRetirementDataKey, RetirementStages, PreparationKeys,
            static input => new OregonSynchronousInput(input));

    /// <summary>Classifies ordinary item failures that a checked extraction may report while continuing later items.</summary>
    /// <param name="failure">The original extractor failure, including any retained input-owner markers.</param>
    /// <returns>True for expected file, format or identity failures with no pending resource retirement.</returns>
    /// <exception cref="ArgumentNullException">The failure is null.</exception>
    /// <remarks>Nonempty aggregates require every leaf to remain ordinary. Cancellation, unexpected faults and pending retirement stop the job.</remarks>
    public static bool IsRecoverableFailure(Exception failure)
    {
        ArgumentNullException.ThrowIfNull(failure);
        if (ResourceContainer.HasPendingRetirement(failure))
        {
            return false;
        }
        if (failure is AggregateException aggregate)
        {
            return aggregate.InnerExceptions.Count > 0 && aggregate.InnerExceptions.All(IsRecoverableFailure);
        }
        return failure is IOException or UnauthorizedAccessException or InvalidOperationException
            or NotSupportedException or ArgumentException;
    }

    /// <summary>Extracts one original using the existing naming, overwrite, staging, and cancellation behavior.</summary>
    /// <param name="request">The captured original entry, source root, output root, and overwrite policy.</param>
    /// <param name="cancellationToken">The caller's execution token, passed unchanged to scheduling and extraction.</param>
    /// <returns>The original extractor's published output path.</returns>
    /// <exception cref="ArgumentNullException">The request is null.</exception>
    /// <remarks>Execution failures retain the extractor's exception types and messages.</remarks>
    public Task<string> ExecuteAsync(AssetExtractionRequest request, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(request);
        return Task.Run(() =>
        {
            try
            {
                Func<CancellationToken, Stream>? openSource = request.Source is { } source
                    ? token => OpenOriginal(source, request.Entry.Id, token) : null;
                return AssetExtractor.Extract(request.Entry, request.SourceRoot, request.OutputRoot,
                    request.Overwrite, openSource, cancellationToken);
            }
            catch (Exception failure)
            {
                if (_captureInputFailure is not null && ResourceContainer.HasPendingRetirement(failure))
                {
                    try
                    {
                        _captureInputFailure(failure);
                    }
                    catch (Exception observationFailure)
                    {
                        throw new AggregateException("Extraction and input failure observation failed.", failure,
                            observationFailure);
                    }
                }
                throw;
            }
        }, cancellationToken);
    }

    /// <summary>Resolves the original occurrence on the extraction worker using the caller-retained source.</summary>
    /// <param name="source">The source retained by the existing job lease.</param>
    /// <param name="identity">The original catalog identity, including embedded resource language.</param>
    /// <param name="cancellationToken">The independent job token, not the current preview's cancellation token.</param>
    /// <returns>The original source cursor transferred to the extractor.</returns>
    /// <remarks>The synchronous extractor invokes this only on Task.Run's worker without a UI synchronization context.</remarks>
    private static Stream OpenOriginal(IAssetSource source, string identity, CancellationToken cancellationToken) =>
        source.OpenReadAsync(new AssetReference(source.Id, identity), cancellationToken).AsTask().GetAwaiter().GetResult();
}
