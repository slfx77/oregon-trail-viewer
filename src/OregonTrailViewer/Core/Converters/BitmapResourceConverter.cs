using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;

namespace OregonTrailViewer.Core.Converters;

public static class BitmapResourceConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.BitmapDescriptor)
        {
            return ConversionResult.Fail(node, "Not a bitmap descriptor");
        }

        try
        {
            using var image = RenderImage(node);
            var container = OutputPathNames.ContainerKey(node.FilePath);
            var outDir = Path.Combine(outputRoot, "images", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir,
                $"descriptor_{node.ResourceNameId:x4}.png");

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
        if (node.Kind != NodeKind.BitmapDescriptor)
        {
            throw new InvalidOperationException("Not a bitmap descriptor");
        }

        using var image = RenderImage(node);
        image.SaveAsPng(destination);
    }

    public static void ClearPaletteCache()
    {
        PalettedImageRenderer.ClearPaletteCache();
    }

    private static Image<Rgba32> RenderImage(ScanNode node)
    {
        if (node.ResourceTypeId is not int typeId || node.ResourceNameId is not int descriptorId)
        {
            throw new InvalidOperationException("Missing resource type/name ids");
        }

        using var module = ResourceContainer.Load(node.FilePath, node.ResourceLanguageId);
        var palette = PalettedImageRenderer.GetPalette(module, node.FilePath);
        var descriptorBytes = module.LoadResource((ushort)typeId, (ushort)descriptorId);

        if (descriptorBytes.Length < 10)
        {
            throw new InvalidDataException("Descriptor resource is too small");
        }

        var width = ReadInt16(descriptorBytes, 4);
        var height = ReadInt16(descriptorBytes, 6);
        var bitmapResourceId = ReadInt16(descriptorBytes, 8);

        if (bitmapResourceId <= 0)
        {
            throw new InvalidDataException("Descriptor has no bitmap resource id");
        }

        var pixels = module.LoadResource(PeResources.RtRcData, (ushort)bitmapResourceId);
        return PalettedImageRenderer.Render(pixels, width, height, palette);
    }

    private static short ReadInt16(byte[] data, int offset)
    {
        return (short)(data[offset] | (data[offset + 1] << 8));
    }
}
