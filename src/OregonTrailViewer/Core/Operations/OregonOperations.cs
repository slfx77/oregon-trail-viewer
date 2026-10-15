using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Operations;

namespace OregonTrailViewer.Core.Operations;

/// <summary>Provides the same registered conversion and extraction operations to GUI and CLI callers.</summary>
public sealed class OregonOperations : IExecutableOperation<BatchConversionRequest, IReadOnlyList<ConversionResult>>,
    IExecutableOperation<AssetExtractionRequest, string>
{
    /// <summary>The invariant identifier for a complete Oregon asset conversion batch.</summary>
    public const string ConvertOperationId = "otv.convert";

    /// <summary>The invariant identifier for extracting one original Oregon catalog entry.</summary>
    public const string ExtractOperationId = "otv.extract";

    private static readonly OperationCapability ConversionCapability = new(
        ConvertOperationId,
        "Batch.Convert",
        Array.AsReadOnly<string>(["image", "text", "audio", "midi"]),
        Array.AsReadOnly<string>(["Windows", "Linux", "macOS"]),
        Array.AsReadOnly<string>(["MIDI requires a local SF2 or DLS bank; Windows defaults to its installed gm.dls."]));

    private static readonly OperationCapability ExtractionCapability = new(
        ExtractOperationId,
        "Data.Extract",
        Array.AsReadOnly<string>(["asset"]),
        Array.AsReadOnly<string>(["Windows", "Linux", "macOS"]),
        Array.Empty<string>());

    private readonly CapabilityRegistry _registry = new();

    /// <summary>Registers portable extraction and conversion, including conversion's conditional MIDI bank requirement.</summary>
    public OregonOperations() : this(null)
    {
    }

    /// <summary>Registers the same operations while observing marked extraction failures before cancellation normalization.</summary>
    /// <param name="captureExtractionInputFailure">The optional nonthrowing observer retaining the exact extraction failure for caller-owned cleanup.</param>
    /// <remarks>The observer does not change capability identity, dispatch, conversion or source ownership.</remarks>
    internal OregonOperations(Action<Exception>? captureExtractionInputFailure)
    {
        _registry.Register(ConversionCapability, new BatchConversionOperation());
        _registry.Register(ExtractionCapability, new AssetExtractionOperation(captureExtractionInputFailure));
    }

    /// <summary>Executes registered original-byte extraction without altering its result, failure, or token.</summary>
    /// <param name="request">The original catalog entry and captured extraction policy.</param>
    /// <param name="cancellationToken">The caller's operation token, passed unchanged to the extractor.</param>
    /// <returns>The registered handler's task containing the published output path.</returns>
    public Task<string> ExecuteAsync(AssetExtractionRequest request, CancellationToken cancellationToken = default)
    {
        return _registry.ExecuteAsync<AssetExtractionRequest, string>(ExtractOperationId, request, cancellationToken);
    }

    /// <summary>Executes the registered conversion contract without altering its task, result, failure, or token.</summary>
    /// <param name="request">The captured whole-batch request supplied by the invoking workflow.</param>
    /// <param name="cancellationToken">The caller's operation token, passed unchanged to the converter.</param>
    /// <returns>The registered handler's conversion task.</returns>
    public Task<IReadOnlyList<ConversionResult>> ExecuteAsync(BatchConversionRequest request,
        CancellationToken cancellationToken = default)
    {
        return _registry.ExecuteAsync<BatchConversionRequest, IReadOnlyList<ConversionResult>>(
            ConvertOperationId, request, cancellationToken);
    }

    /// <summary>Lists implemented executable capabilities without changing the CLI's existing capability schema.</summary>
    /// <returns>An independent descriptor list containing the registered conversion and extraction operations.</returns>
    public IReadOnlyList<OperationCapability> ListExecutableCapabilities() => _registry.ListExecutable();
}
