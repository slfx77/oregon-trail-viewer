using Slfx77.Multitool.Core.Operations;

namespace OregonTrailViewer.Core.Operations;

/// <summary>Runs the existing original-byte extractor on a worker without changing its output policy.</summary>
public sealed class AssetExtractionOperation : IExecutableOperation<AssetExtractionRequest, string>
{
    /// <summary>Classifies ordinary item failures that a checked extraction may report while continuing later items.</summary>
    /// <param name="failure">The original extractor failure, including any retained input-owner markers.</param>
    /// <returns>True for expected file, format or identity failures with no pending resource retirement.</returns>
    /// <exception cref="ArgumentNullException">The failure is null.</exception>
    /// <remarks>Cancellation, resource exhaustion and failed input retirement always stop the job.</remarks>
    public static bool IsRecoverableFailure(Exception failure)
    {
        ArgumentNullException.ThrowIfNull(failure);
        return (failure is IOException or UnauthorizedAccessException or InvalidOperationException
            or NotSupportedException or ArgumentException) && !ResourceContainer.HasPendingRetirement(failure);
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
        return Task.Run(() => AssetExtractor.Extract(request.Entry, request.SourceRoot, request.OutputRoot,
            request.Overwrite, cancellationToken), cancellationToken);
    }
}
