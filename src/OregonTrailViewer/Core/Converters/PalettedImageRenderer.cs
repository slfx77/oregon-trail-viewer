using System.Security.Cryptography;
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
    private const int MaximumCachedPalettes = 64;
    private static readonly object PaletteCacheGate = new();
    private static readonly Dictionary<string, IReadOnlyList<Rgb24>> PaletteCache = new(StringComparer.Ordinal);
    private static readonly Queue<string> PaletteCacheOrder = new();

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

    /// <summary>Resolves current container or sibling palette bytes before reusing immutable decoded colors.</summary>
    /// <param name="module">The exact resource-container view, including its preferred language.</param>
    /// <param name="containerPath">The original path used only to locate fallback sibling containers.</param>
    /// <returns>Colors from the resolved payload, independent of any earlier file at the same path.</returns>
    /// <exception cref="InvalidDataException">No readable, structurally valid palette can be resolved.</exception>
    public static IReadOnlyList<Rgb24> GetPalette(IResourceContainer module, string containerPath)
    {
        ArgumentNullException.ThrowIfNull(module);
        ArgumentException.ThrowIfNullOrEmpty(containerPath);
        return LoadPaletteWithFallback(module, containerPath);
    }

    /// <summary>Releases cached decoded colors without changing any caller's retained immutable palette.</summary>
    public static void ClearPaletteCache()
    {
        lock (PaletteCacheGate)
        {
            PaletteCache.Clear();
            PaletteCacheOrder.Clear();
        }
    }

    /// <summary>Prefers the selected container, then preserves the existing sibling search order.</summary>
    /// <param name="module">The selected container and language.</param>
    /// <param name="containerPath">The selected file's physical location.</param>
    /// <returns>The first readable palette under the existing resolution policy.</returns>
    /// <exception cref="InvalidDataException">The container and its siblings have no readable palette.</exception>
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

            if (ResourceContainer.DetectFormat(sibling) is null) continue;
            try
            {
                using var sibMod = ResourceContainer.Load(sibling, module.PreferredLanguage);
                return LoadPalette(sibMod);
            }
            catch
            {
                // Try the next sibling
            }
        }

        throw new InvalidDataException(
            "No readable palette (type 0x07D8) resource found in container or siblings");
    }

    /// <summary>Keys a bounded color cache by validated palette bytes instead of filename or language alone.</summary>
    /// <param name="module">The exact container whose resource lookup selects the palette language.</param>
    /// <returns>Immutable decoded colors; at most 64 distinct palettes are retained globally.</returns>
    /// <exception cref="InvalidDataException">The selected palette is missing, too short or truncated.</exception>
    private static IReadOnlyList<Rgb24> LoadPalette(IResourceContainer module)
    {
        var bytes = LoadPaletteBytes(module)
            ?? throw new InvalidDataException("No readable palette (type 0x07D8) resource found in container");
        var length = ValidatedPaletteLength(bytes);
        var key = Convert.ToHexString(SHA256.HashData(bytes.AsSpan(0, length)));
        lock (PaletteCacheGate)
        {
            if (PaletteCache.TryGetValue(key, out var existing)) return existing;
        }

        IReadOnlyList<Rgb24> palette = Array.AsReadOnly(ParsePalette(bytes));
        lock (PaletteCacheGate)
        {
            if (PaletteCache.TryGetValue(key, out var existing)) return existing;
            if (PaletteCache.Count == MaximumCachedPalettes)
                PaletteCache.Remove(PaletteCacheOrder.Dequeue());
            PaletteCache.Add(key, palette);
            PaletteCacheOrder.Enqueue(key);
        }
        return palette;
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

    /// <summary>Validates the declared entry table without hashing or parsing unrelated trailing resource bytes.</summary>
    /// <param name="bytes">The original palette resource.</param>
    /// <returns>The header and declared color-table length.</returns>
    /// <exception cref="InvalidDataException">The header or declared table is truncated.</exception>
    private static int ValidatedPaletteLength(byte[] bytes)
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

        return needed;
    }

    /// <summary>Decodes the validated RGB entries while retaining the format's existing flag-byte handling.</summary>
    /// <param name="bytes">A structurally validated original palette resource.</param>
    /// <returns>A new array containing each declared RGB color.</returns>
    private static Rgb24[] ParsePalette(byte[] bytes)
    {
        var count = (ushort)(bytes[0x16] | (bytes[0x17] << 8));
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
