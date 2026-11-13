namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Extracts a RIFF/WAVE payload stored as an RT_RCDATA resource inside
///     a PE container. The game's C code plays these directly via
///     <c>sndPlaySoundA</c> with <c>SND_MEMORY</c>; their bytes are already
///     a valid .wav file with no transformation required — we just copy
///     them out to disk next to the loose-wav output folder.
/// </summary>
public static class EmbeddedWaveConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
        => Convert(node, outputRoot, default);

    /// <summary>Copies the exact resource through bounded reads without allocating another complete payload.</summary>
    /// <param name="node">The original embedded WAVE occurrence, including its language.</param>
    /// <param name="outputRoot">The existing conversion output or batch staging root.</param>
    /// <param name="cancellationToken">Cancels resource capture, copying and completion.</param>
    /// <returns>The existing output path or ordinary per-item failure.</returns>
    /// <exception cref="OperationCanceledException">The caller canceled the conversion.</exception>
    public static ConversionResult Convert(ScanNode node, string outputRoot, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();

        if (node.Kind != NodeKind.EmbeddedWav)
        {
            return ConversionResult.Fail(node, "Not an embedded WAV");
        }

        if (node.ResourceIdentity is null)
        {
            return ConversionResult.Fail(node, "Missing resource type/name ids");
        }

        Stream? input = null;
        string outPath;
        try
        {
            input = OpenRead(node, cancellationToken);
            var container = OutputPathNames.ContainerKey(node.FilePath);
            var outDir = Path.Combine(outputRoot, "audio", container);
            Directory.CreateDirectory(outDir);
            outPath = Path.Combine(outDir, $"wav_{OutputPathNames.ResourceKey(node)}.wav");
        }
        catch (Exception failure)
        {
            if (input is not null) ResourceContainer.RetireFailedInput(input, failure);
            if (ResourceContainer.HasPendingRetirement(failure) ||
                failure is OperationCanceledException && cancellationToken.IsCancellationRequested) throw;
            return ConversionResult.Fail(node, failure.Message);
        }
        return WaveAudioConverter.PublishRetained(node, input, outPath, cancellationToken);
    }

    public static byte[] LoadBytes(ScanNode node)
        => LoadBytes(node, default);

    /// <summary>Retains the compatibility byte API while allowing resource preparation to be canceled.</summary>
    /// <param name="node">The original embedded WAVE occurrence.</param>
    /// <param name="cancellationToken">Cancels capture and publication of the copied payload.</param>
    /// <returns>An independent array with the original resource bytes, including allocation padding.</returns>
    public static byte[] LoadBytes(ScanNode node, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        if (node.Kind != NodeKind.EmbeddedWav)
        {
            throw new InvalidOperationException("Not an embedded WAV");
        }

        if (node.ResourceIdentity is null)
        {
            throw new InvalidOperationException("Missing resource type/name ids");
        }

        return ResourceContainer.ReadOwned(node.OpenResources(cancellationToken), module =>
        {
            var bytes = module.LoadResourceBytesById(node.ResourceIdentity!.Value);
            cancellationToken.ThrowIfCancellationRequested();
            return bytes;
        });
    }

    /// <summary>Opens the retained WAVE resource, or captures a legacy path-based occurrence, through one owning cursor.</summary>
    /// <param name="node">The original embedded occurrence; no format or sample conversion occurs.</param>
    /// <param name="cancellationToken">Cancels capture and admission; subsequent reads use their own tokens.</param>
    /// <returns>A caller-owned cursor that closes its module view; the caller retains any source lease.</returns>
    /// <exception cref="InvalidOperationException">The node kind or resource identity is invalid.</exception>
    public static Stream OpenRead(ScanNode node, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(node);
        if (node.Kind != NodeKind.EmbeddedWav) throw new InvalidOperationException("Not an embedded WAV");
        if (node.ResourceIdentity is not { } identity)
            throw new InvalidOperationException("Missing resource type/name ids");
        return node.ResourceInputs is null
            ? ResourceContainer.OpenRead(node.FilePath, identity, cancellationToken)
            : ResourceContainer.OpenCaptured(node.OpenResources(cancellationToken), identity, cancellationToken);
    }
}
