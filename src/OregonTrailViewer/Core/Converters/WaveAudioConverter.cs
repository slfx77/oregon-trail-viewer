namespace OregonTrailViewer.Core.Converters;

public static class WaveAudioConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
        => Convert(node, outputRoot, default);

    /// <summary>Copies an original loose WAVE with cancellation around the native copy and the existing metadata and overwrite policy.</summary>
    /// <param name="node">The original loose WAVE file.</param>
    /// <param name="outputRoot">The conversion output or batch staging root.</param>
    /// <param name="cancellationToken">Cancels preparation or completion; the native copy is synchronous.</param>
    /// <returns>The original output path or ordinary per-item failure.</returns>
    /// <exception cref="OperationCanceledException">The caller canceled before copying completed.</exception>
    public static ConversionResult Convert(ScanNode node, string outputRoot, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();

        if (node.Kind != NodeKind.LooseWav)
        {
            return ConversionResult.Fail(node, "Not a loose WAVE audio file");
        }

        try
        {
            var header = WaveHeader.TryRead(node.FilePath);
            cancellationToken.ThrowIfCancellationRequested();
            if (header is null)
            {
                return ConversionResult.Fail(node, "WAVE header could not be read");
            }

            var outDir = Path.Combine(outputRoot, "audio", "wave");
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir, BuildOutputFileName(node.FilePath));

            cancellationToken.ThrowIfCancellationRequested();
            File.Copy(node.FilePath, outPath, true);
            cancellationToken.ThrowIfCancellationRequested();
            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex) when (ex is not OperationCanceledException || !cancellationToken.IsCancellationRequested)
        {
            return ConversionResult.Fail(node, ex.Message);
        }
    }

    private static string BuildOutputFileName(string path)
    {
        var baseName = Path.GetFileNameWithoutExtension(path);
        var extension = Path.GetExtension(path);
        if (extension.Equals(".wav", StringComparison.OrdinalIgnoreCase))
        {
            return baseName + ".wav";
        }

        var sourceExtension = extension.TrimStart('.').ToLowerInvariant();
        return string.IsNullOrEmpty(sourceExtension)
            ? baseName + ".wav"
            : $"{baseName}.{sourceExtension}.wav";
    }
}
