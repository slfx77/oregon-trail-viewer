namespace OregonTrailViewer.Core.Converters;

public static class WaveAudioConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.LooseWav)
        {
            return ConversionResult.Fail(node, "Not a loose WAVE audio file");
        }

        try
        {
            var header = WaveHeader.TryRead(node.FilePath);
            if (header is null)
            {
                return ConversionResult.Fail(node, "WAVE header could not be read");
            }

            var outDir = Path.Combine(outputRoot, "audio", "wave");
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir, BuildOutputFileName(node.FilePath));

            File.Copy(node.FilePath, outPath, overwrite: true);
            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex)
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
