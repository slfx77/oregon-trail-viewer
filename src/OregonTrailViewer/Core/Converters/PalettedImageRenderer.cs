using System.Collections.Concurrent;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Shared 8-bit indexed → RGBA renderer for PE resources that use the game's
///     paletted bitmap format. The source bytes are bottom-up, with rows padded
///     up to the next 4-byte boundary, indexing into the container's palette
///     resource (type <see cref="PeResources.PaletteType" />).
/// </summary>
public static class PalettedImageRenderer
{
    private static readonly ConcurrentDictionary<string, IReadOnlyList<Rgb24>> PaletteCache = new();

    public static Image<Rgba32> Render(
        ReadOnlySpan<byte> pixels,
        int width,
        int height,
        IReadOnlyList<Rgb24> palette)
    {
        if (width <= 0 || height <= 0)
        {
            throw new InvalidDataException($"Invalid bitmap dimensions {width}x{height}");
        }

        var stride = (width + 3) / 4 * 4;
        var image = new Image<Rgba32>(width, height);
        var pixelsArray = pixels.ToArray();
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
                    var index = idx < pixelsArray.Length ? pixelsArray[idx] : (byte)0;
                    var rgb = index < palette.Count ? palette[index] : new Rgb24(0, 0, 0);
                    pixelRow[col] = new Rgba32(rgb.R, rgb.G, rgb.B, 255);
                }
            }
        });
        return image;
    }

    public static IReadOnlyList<Rgb24> GetPalette(IResourceContainer module, string containerPath)
    {
        ArgumentNullException.ThrowIfNull(module);
        ArgumentException.ThrowIfNullOrEmpty(containerPath);
        return PaletteCache.GetOrAdd(containerPath, key => LoadPaletteWithFallback(module, key));
    }

    public static void ClearPaletteCache()
    {
        PaletteCache.Clear();
    }

    private static IReadOnlyList<Rgb24> LoadPaletteWithFallback(
        IResourceContainer module, string containerPath)
    {
        try
        {
            return LoadPalette(module);
        }
        catch (InvalidDataException)
        {
            // The game's runtime uses a single shared palette across sibling
            // modules (EXE + DLL pair). If this container has none, probe
            // other PE/NE files in the same folder.
        }

        var dir = Path.GetDirectoryName(containerPath);
        if (string.IsNullOrEmpty(dir) || !Directory.Exists(dir))
        {
            throw new InvalidDataException(
                "No readable palette (type 0x07D8) resource found in container");
        }

        foreach (var sibling in Directory.EnumerateFiles(dir))
        {
            if (string.Equals(sibling, containerPath, StringComparison.OrdinalIgnoreCase)) continue;
            var ext = Path.GetExtension(sibling);
            if (!string.Equals(ext, ".exe", StringComparison.OrdinalIgnoreCase)
                && !string.Equals(ext, ".dll", StringComparison.OrdinalIgnoreCase))
            {
                continue;
            }

            if (PaletteCache.TryGetValue(sibling, out var cached)) return cached;
            if (ResourceContainer.DetectFormat(sibling) is null) continue;
            try
            {
                using var sibMod = ResourceContainer.Load(sibling);
                var palette = LoadPalette(sibMod);
                PaletteCache.TryAdd(sibling, palette);
                return palette;
            }
            catch
            {
                // Try the next sibling
            }
        }

        throw new InvalidDataException(
            "No readable palette (type 0x07D8) resource found in container or siblings");
    }

    private static Rgb24[] LoadPalette(IResourceContainer module)
    {
        var bytes = LoadPaletteBytes(module)
            ?? throw new InvalidDataException("No readable palette (type 0x07D8) resource found in container");
        return ParsePalette(bytes);
    }

    private static byte[]? LoadPaletteBytes(IResourceContainer module)
    {
        try
        {
            return module.LoadResource(PeResources.PaletteType, PeResources.DefaultPaletteId);
        }
        catch (InvalidOperationException)
        {
            // Default id missing — fall through to an enumeration scan.
        }

        foreach (var entry in module.EnumerateResources())
        {
            if (entry.Type.IsName || entry.Name.IsName) continue;
            if (entry.Type.Id != PeResources.PaletteType) continue;
            try
            {
                return module.LoadResourceBytesById(entry);
            }
            catch (InvalidOperationException)
            {
                // Corrupt or unreadable entry — try the next palette.
            }
        }

        return null;
    }

    private static Rgb24[] ParsePalette(byte[] bytes)
    {
        if (bytes.Length < 0x18)
        {
            throw new InvalidDataException("Palette resource is too small");
        }

        var count = (ushort)(bytes[0x16] | (bytes[0x17] << 8));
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
}