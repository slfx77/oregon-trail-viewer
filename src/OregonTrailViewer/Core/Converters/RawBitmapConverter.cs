using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Converts known raw RT_RCDATA indexed-bitmap resources (hunt backgrounds,
///     location animation frames, etc.) to PNG. Dimensions come from
///     <see cref="RawBitmapCatalog" /> since the descriptor chain does not cover
///     these payloads — the game loads them with hardcoded W×H.
/// </summary>
public static class RawBitmapConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.PeRawBitmap)
        {
            return ConversionResult.Fail(node, "Not a PE raw bitmap");
        }

        try
        {
            using var image = RenderImage(node);
            var container = Path.GetFileNameWithoutExtension(node.FilePath);
            var outDir = Path.Combine(outputRoot, "images", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir,
                $"rcdata_{node.ResourceNameId:x4}.png");

            image.Save(outPath);
            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex)
        {
            return ConversionResult.Fail(node, ex.Message);
        }
    }

    public static void RenderToPngStream(ScanNode node, Stream destination)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentNullException.ThrowIfNull(destination);
        if (node.Kind != NodeKind.PeRawBitmap)
        {
            throw new InvalidOperationException("Not a PE raw bitmap");
        }

        using var image = RenderImage(node);
        image.SaveAsPng(destination);
    }

    private static Image<Rgba32> RenderImage(ScanNode node)
    {
        if (!OperatingSystem.IsWindows())
        {
            throw new PlatformNotSupportedException("PE resource extraction requires Windows");
        }

        if (node.ResourceNameId is not int resourceId)
        {
            throw new InvalidOperationException("Missing resource name id");
        }

        if (node.BitmapWidth is not int width || node.BitmapHeight is not int height)
        {
            throw new InvalidDataException(
                $"Resource 0x{resourceId:X4} has no dimensions recorded on the scan node");
        }

        using var module = PeResources.Load(node.FilePath);
        var palette = PalettedImageRenderer.GetPalette(module, node.FilePath);
        var pixels = PeResources.LoadResource(module, PeResources.RtRcData, (ushort)resourceId);
        return PalettedImageRenderer.Render(pixels, width, height, palette);
    }
}