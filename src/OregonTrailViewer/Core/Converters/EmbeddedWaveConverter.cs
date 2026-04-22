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
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.PeEmbeddedWav)
        {
            return ConversionResult.Fail(node, "Not an embedded WAV");
        }

        if (!OperatingSystem.IsWindows())
        {
            return ConversionResult.Fail(node, "PE resource extraction requires Windows");
        }

        if (node.ResourceTypeId is not int typeId || node.ResourceNameId is not int nameId)
        {
            return ConversionResult.Fail(node, "Missing resource type/name ids");
        }

        try
        {
            using var module = PeResources.Load(node.FilePath);
            var bytes = PeResources.LoadResource(module, (ushort)typeId, (ushort)nameId);
            var container = Path.GetFileNameWithoutExtension(node.FilePath);
            var outDir = Path.Combine(outputRoot, "audio", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir, $"wav_{nameId:x4}.wav");
            File.WriteAllBytes(outPath, bytes);
            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex)
        {
            return ConversionResult.Fail(node, ex.Message);
        }
    }

    public static byte[] LoadBytes(ScanNode node)
    {
        ArgumentNullException.ThrowIfNull(node);
        if (node.Kind != NodeKind.PeEmbeddedWav)
        {
            throw new InvalidOperationException("Not an embedded WAV");
        }

        if (node.ResourceTypeId is not int typeId || node.ResourceNameId is not int nameId)
        {
            throw new InvalidOperationException("Missing resource type/name ids");
        }

        using var module = PeResources.Load(node.FilePath);
        return PeResources.LoadResource(module, (ushort)typeId, (ushort)nameId);
    }
}
