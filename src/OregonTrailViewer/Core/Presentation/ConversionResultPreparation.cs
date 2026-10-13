using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Operations;

namespace OregonTrailViewer.Core.Presentation;

/// <summary>Copies original batch outcomes for presentation after the job's source lease has retired.</summary>
public static class ConversionResultPreparation
{
    /// <summary>Preserves result order, duplicate outputs and exact failure text without opening source files.</summary>
    /// <param name="request">The executed batch, containing its captured absolute source root.</param>
    /// <param name="results">The converter's completed per-item outcomes, including ordinary failures.</param>
    /// <param name="cancellationToken">Cancels copying before the next result is read or published.</param>
    /// <returns>Read-only rows containing copied strings and flags, independent of later source or result mutations.</returns>
    /// <exception cref="ArgumentNullException">The request or results are null.</exception>
    /// <exception cref="OperationCanceledException">Copying was canceled.</exception>
    public static IReadOnlyList<ConversionResultRow> Create(BatchConversionRequest request,
        IReadOnlyList<ConversionResult> results, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(request);
        ArgumentNullException.ThrowIfNull(results);
        cancellationToken.ThrowIfCancellationRequested();
        var rows = new ConversionResultRow[results.Count];
        for (var index = 0; index < results.Count; index++)
        {
            cancellationToken.ThrowIfCancellationRequested();
            var result = results[index];
            var source = result.Source;
            rows[index] = new ConversionResultRow(
                AssetCatalog.Identity(request.Options.SourceRoot, source.FilePath, source.ResourceIdentity),
                Path.GetRelativePath(request.Options.SourceRoot, source.FilePath).Replace('\\', '/'),
                result.Success, result.OutputPath, result.Message);
        }
        cancellationToken.ThrowIfCancellationRequested();
        return Array.AsReadOnly(rows);
    }
}
