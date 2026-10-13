using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Operations;

namespace OregonTrailViewer.Core.Operations;

/// <summary>Runs one captured batch through the existing app-owned converters and output staging policy.</summary>
public sealed class BatchConversionOperation : IExecutableOperation<BatchConversionRequest, IReadOnlyList<ConversionResult>>
{
    /// <summary>Delegates the entire batch without splitting source/language groups or translating results.</summary>
    /// <param name="request">The captured selection, paths, options, progress sink, and optional confirmed-result observer.</param>
    /// <param name="cancellationToken">The caller's execution token, independent of browser source replacement.</param>
    /// <returns>The existing converter's task and its original per-node results.</returns>
    /// <remarks>The borrowed observer runs synchronously on the conversion worker; its exceptions propagate unchanged.</remarks>
    /// <exception cref="ArgumentNullException">The request is null.</exception>
    public Task<IReadOnlyList<ConversionResult>> ExecuteAsync(BatchConversionRequest request,
        CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(request);
        return new BatchConverter(request.OutputRoot, request.StagingRetirement).RunAsync(request.Selected, request.Options, request.Progress,
            request.ConfirmedResults, cancellationToken);
    }
}
