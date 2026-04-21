using System.Collections.Concurrent;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;

namespace OregonTrailViewer.Core.Converters;

public static class BitmapResourceConverter
{
    private static readonly ConcurrentDictionary<string, IReadOnlyList<Rgb24>> PaletteCache = new();

    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.PeBitmapDescriptor)
        {
            return ConversionResult.Fail(node, "Not a PE bitmap descriptor");
        }

        try
        {
            using var image = RenderImage(node);
            var container = Path.GetFileNameWithoutExtension(node.FilePath);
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
        if (node.Kind != NodeKind.PeBitmapDescriptor)
        {
            throw new InvalidOperationException("Not a PE bitmap descriptor");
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

        if (node.ResourceTypeId is not int typeId || node.ResourceNameId is not int descriptorId)
        {
            throw new InvalidOperationException("Missing resource type/name ids");
        }

        using var module = PeResources.Load(node.FilePath);
        var palette = GetPalette(module, node.FilePath);
        var descriptorBytes = PeResources.LoadResource(module, (ushort)typeId, (ushort)descriptorId);

        if (descriptorBytes.Length < 10)
        {
            throw new InvalidDataException("Descriptor resource is too small");
        }

        var width = ReadInt16(descriptorBytes, 4);
        var height = ReadInt16(descriptorBytes, 6);
        var bitmapResourceId = ReadInt16(descriptorBytes, 8);

        if (width <= 0 || height <= 0)
        {
            throw new InvalidDataException($"Invalid bitmap dimensions {width}x{height}");
        }

        if (bitmapResourceId <= 0)
        {
            throw new InvalidDataException("Descriptor has no bitmap resource id");
        }

        var pixels = PeResources.LoadResource(module, PeResources.RtRcData, (ushort)bitmapResourceId);
        var image = new Image<Rgba32>(width, height);
        var stride = ((width + 3) / 4) * 4;
        image.ProcessPixelRows(accessor =>
        {
            for (var row = 0; row < height; row++)
            {
                var sourceRow = height - 1 - row;
                var sourceOffset = sourceRow * stride;
                var pixelRow = accessor.GetRowSpan(row);
                for (var col = 0; col < width; col++)
                {
                    var idx = sourceOffset + col;
                    byte index = idx < pixels.Length ? pixels[idx] : (byte)0;
                    var rgb = index < palette.Count ? palette[index] : new Rgb24(0, 0, 0);
                    pixelRow[col] = new Rgba32(rgb.R, rgb.G, rgb.B, 255);
                }
            }
        });
        return image;
    }

    public static void ClearPaletteCache() => PaletteCache.Clear();

    private static IReadOnlyList<Rgb24> GetPalette(PeResources.PeModule module, string containerPath)
    {
        return PaletteCache.GetOrAdd(containerPath, _ => LoadPalette(module));
    }

    private static IReadOnlyList<Rgb24> LoadPalette(PeResources.PeModule module)
    {
        byte[]? bytes = null;
        try
        {
            bytes = PeResources.LoadResource(module, PeResources.PaletteType, PeResources.DefaultPaletteId);
        }
        catch
        {
            var entries = PeResources.EnumerateResources(module);
            foreach (var entry in entries)
            {
                if (entry.Type.IsName || entry.Name.IsName) continue;
                if (entry.Type.Id != PeResources.PaletteType) continue;
                try
                {
                    bytes = PeResources.LoadResourceBytesById(module, entry);
                    break;
                }
                catch
                {
                    // Try the next palette
                }
            }
        }

        if (bytes is null)
        {
            throw new InvalidDataException("No readable palette (type 0x07D8) resource found in container");
        }

        if (bytes.Length < 0x18)
        {
            throw new InvalidDataException("Palette resource is too small");
        }

        var count = ReadUInt16(bytes, 0x16);
        var needed = 0x18 + count * 4;
        if (bytes.Length < needed)
        {
            throw new InvalidDataException("Palette resource is truncated");
        }

        var palette = new Rgb24[count];
        var offset = 0x18;
        for (var i = 0; i < count; i++)
        {
            palette[i] = new Rgb24(bytes[offset], bytes[offset + 1], bytes[offset + 2]);
            offset += 4;
        }
        return palette;
    }

    private static short ReadInt16(byte[] data, int offset) =>
        (short)(data[offset] | (data[offset + 1] << 8));

    private static ushort ReadUInt16(byte[] data, int offset) =>
        (ushort)(data[offset] | (data[offset + 1] << 8));
}
