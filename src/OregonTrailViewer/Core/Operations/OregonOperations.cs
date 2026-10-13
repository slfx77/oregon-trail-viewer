using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Operations;

namespace OregonTrailViewer.Core.Operations;

/// <summary>Provides the same registered conversion operation to GUI and CLI callers.</summary>
public sealed class OregonOperations : IExecutableOperation<BatchConversionRequest, IReadOnlyList<ConversionResult>>
{
    /// <summary>The invariant identifier for a complete Oregon asset conversion batch.</summary>
    public const string ConvertOperationId = "otv.convert";

    private static readonly OperationCapability ConversionCapability = new(
        ConvertOperationId,
        "Batch.Convert",
        Array.AsReadOnly<string>(["image", "text", "audio", "midi"]),
        Array.AsReadOnly<string>(["Windows", "Linux", "macOS"]),
        Array.AsReadOnly<string>(["MIDI requires a local SF2 or DLS bank; Windows defaults to its installed gm.dls."]));

    private readonly CapabilityRegistry _registry = new();

    /// <summary>Registers the portable conversion handler with its conditional MIDI bank requirement.</summary>
    public OregonOperations()
    {
        _registry.Register(ConversionCapability, new BatchConversionOperation());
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
    /// <returns>An independent descriptor list containing the registered conversion operation.</returns>
    public IReadOnlyList<OperationCapability> ListExecutableCapabilities() => _registry.ListExecutable();
}
