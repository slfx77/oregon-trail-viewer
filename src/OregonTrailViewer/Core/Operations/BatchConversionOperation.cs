using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Operations;

namespace OregonTrailViewer.Core.Operations;

/// <summary>Runs one captured batch through the existing app-owned converters and output staging policy.</summary>
public sealed class BatchConversionOperation : IExecutableOperation<BatchConversionRequest, IReadOnlyList<ConversionResult>>
{
    /// <summary>Delegates the entire batch without splitting source/language groups or translating results.</summary>
    /// <param name="request">The captured selection, paths, conversion options, and progress sink.</param>
    /// <param name="cancellationToken">The caller's execution token, independent of browser source replacement.</param>
    /// <returns>The existing converter's task and its original per-node results.</returns>
    /// <exception cref="ArgumentNullException">The request is null.</exception>
    public Task<IReadOnlyList<ConversionResult>> ExecuteAsync(BatchConversionRequest request,
        CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(request);
        return new BatchConverter(request.OutputRoot).RunAsync(request.Selected, request.Options, request.Progress,
            cancellationToken);
    }
}
