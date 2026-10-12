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

        if (node.Kind != NodeKind.RawBitmap)
        {
            return ConversionResult.Fail(node, "Not a raw bitmap");
        }

        try
        {
            using var image = RenderImage(node);
            var container = OutputPathNames.ContainerKey(node.FilePath);
            var outDir = Path.Combine(outputRoot, "images", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir, BuildFileName(node));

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
        if (node.Kind != NodeKind.RawBitmap)
        {
            throw new InvalidOperationException("Not a raw bitmap");
        }

        using var image = RenderImage(node);
        image.SaveAsPng(destination);
    }

    // Slug + hex id keeps the filename game-meaningful but still uniquely
    // tied to the resource — the hex suffix doubles as a search anchor when
    // grepping the manifest CSV against a filename. For named entries the
    // resource name itself is the unique suffix.
    private static string BuildFileName(ScanNode node)
    {
        if (node.ResourceNameString is not null)
        {
            var resourceName = OutputPathNames.ResourceKey(node);
            return string.IsNullOrEmpty(node.FileNameSlug)
                ? $"rcdata_{resourceName}.png"
                : $"{node.FileNameSlug}_{resourceName}.png";
        }

        var id = node.ResourceNameId ?? 0;
        return string.IsNullOrEmpty(node.FileNameSlug)
            ? $"rcdata_{id:x4}.png"
            : $"{node.FileNameSlug}_{id:x4}.png";
    }

    private static Image<Rgba32> RenderImage(ScanNode node)
    {
        if (node.BitmapWidth is not int width || node.BitmapHeight is not int height)
        {
            var key = node.ResourceNameString ?? $"0x{node.ResourceNameId ?? 0:X4}";
            throw new InvalidDataException(
                $"Resource {key} has no dimensions recorded on the scan node");
        }

        using var module = ResourceContainer.Load(node.FilePath, node.ResourceLanguageId);
        var palette = PalettedImageRenderer.GetPalette(module, node.FilePath);
        var pixels = LoadPixels(module, node);
        return PalettedImageRenderer.Render(pixels, width, height, palette);
    }

    private static byte[] LoadPixels(IResourceContainer module, ScanNode node)
    {
        if (node.ResourceNameString is string resourceName)
        {
            var entry = new ResourceEntry(
                ResourceId.FromId(PeResources.RtRcData),
                ResourceId.FromName(resourceName));
            return module.LoadResourceBytesById(entry with { LanguageId = node.ResourceLanguageId });
        }

        if (node.ResourceNameId is not int resourceId)
        {
            throw new InvalidOperationException("Missing resource name id");
        }

        return module.LoadResource(PeResources.RtRcData, (ushort)resourceId);
    }
}
