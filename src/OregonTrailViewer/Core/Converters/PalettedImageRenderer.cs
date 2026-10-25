using System.Security.Cryptography;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;
using Slfx77.Multitool.Core.Media;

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

    /// <summary>Renders the original indexed pixels with the existing palette policy and no cancellation request.</summary>
    public static Image<Rgba32> Render(
        ReadOnlySpan<byte> pixels,
        int width,
        int height,
        IReadOnlyList<Rgb24> palette) => Render(pixels, width, height, palette, default);

    /// <summary>Renders the original bottom-up indexed pixels, checking cancellation for every output row.</summary>
    /// <param name="pixels">The original padded source bytes.</param>
    /// <param name="width">The original bitmap width.</param>
    /// <param name="height">The original bitmap height.</param>
    /// <param name="palette">The resolved immutable palette colors.</param>
    /// <param name="cancellationToken">Cancels preparation, row processing and publication.</param>
    /// <returns>A caller-owned opaque RGBA image using the existing missing-pixel fallback.</returns>
    public static Image<Rgba32> Render(ReadOnlySpan<byte> pixels, int width, int height,
        IReadOnlyList<Rgb24> palette, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        if (width <= 0 || height <= 0)
        {
            throw new InvalidDataException($"Invalid bitmap dimensions {width}x{height}");
        }

        var stride = (width + 3) / 4 * 4;
        var image = new Image<Rgba32>(width, height);
        try
        {
            cancellationToken.ThrowIfCancellationRequested();
            var pixelsArray = pixels.ToArray();
            cancellationToken.ThrowIfCancellationRequested();
            image.ProcessPixelRows(accessor =>
            {
                for (var row = 0; row < height; row++)
                {
                    cancellationToken.ThrowIfCancellationRequested();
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
            cancellationToken.ThrowIfCancellationRequested();
            return image;
        }
        catch
        {
            image.Dispose();
            throw;
        }
    }

    /// <summary>Copies the original bottom-up indexed pixels directly to independently owned RGBA storage.</summary>
    /// <param name="pixels">The unchanged source bytes, including four-byte row padding.</param>
    /// <param name="width">The original positive bitmap width.</param>
    /// <param name="height">The original positive bitmap height.</param>
    /// <param name="palette">The resolved colors, retained unchanged for this call.</param>
    /// <param name="cancellationToken">Cancels before allocation, between rows and before returning.</param>
    /// <returns>Top-left RGBA pixels with the existing index-zero and missing-color fallbacks and opaque alpha.</returns>
    internal static DecodedImage RenderRgba(ReadOnlySpan<byte> pixels, int width, int height,
        IReadOnlyList<Rgb24> palette, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        if (width <= 0 || height <= 0)
        {
            throw new InvalidDataException($"Invalid bitmap dimensions {width}x{height}");
        }

        var stride = ((long)width + 3) / 4 * 4;
        var rgba = new byte[checked(width * height * 4)];
        for (var row = 0; row < height; row++)
        {
            cancellationToken.ThrowIfCancellationRequested();
            var sourceOffset = (height - 1L - row) * stride;
            var targetOffset = row * width * 4;
            for (var col = 0; col < width; col++)
            {
                var index = sourceOffset + col < pixels.Length ? pixels[(int)(sourceOffset + col)] : (byte)0;
                var rgb = index < palette.Count ? palette[index] : new Rgb24(0, 0, 0);
                rgba[targetOffset++] = rgb.R;
                rgba[targetOffset++] = rgb.G;
                rgba[targetOffset++] = rgb.B;
                rgba[targetOffset++] = 255;
            }
        }
        cancellationToken.ThrowIfCancellationRequested();
        return new DecodedImage(width, height, rgba);
    }

    /// <summary>Resolves current container or sibling palette bytes before reusing immutable decoded colors.</summary>
    /// <param name="module">The exact resource-container view, including its preferred language.</param>
    /// <param name="containerPath">The original path used only to locate fallback sibling containers.</param>
    /// <returns>Colors from the resolved payload, independent of any earlier file at the same path.</returns>
    /// <exception cref="InvalidDataException">No readable, structurally valid palette can be resolved.</exception>
    public static IReadOnlyList<Rgb24> GetPalette(IResourceContainer module, string containerPath) =>
        GetPalette(module, containerPath, default);

    /// <summary>Preserves palette and sibling selection while canceling resource preparation and palette decoding.</summary>
    /// <param name="module">The exact resource-container view, including its preferred language.</param>
    /// <param name="containerPath">The original path used to locate fallback sibling containers.</param>
    /// <param name="cancellationToken">Cancels resource capture, sibling enumeration and palette processing.</param>
    /// <returns>The same immutable colors selected by the existing palette policy.</returns>
    public static IReadOnlyList<Rgb24> GetPalette(IResourceContainer module, string containerPath,
        CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(module);
        ArgumentException.ThrowIfNullOrEmpty(containerPath);
        cancellationToken.ThrowIfCancellationRequested();
        return LoadPaletteWithFallback(module, containerPath, null, cancellationToken);
    }

    /// <summary>Resolves palettes from the same retained source generation as the selected resource.</summary>
    /// <param name="module">The borrowed module view with the original preferred language.</param>
    /// <param name="node">The original occurrence; its path identifies captured siblings without reopening files.</param>
    /// <param name="cancellationToken">Cancels captured palette reads and sibling traversal.</param>
    /// <returns>Immutable content-keyed colors, preserving path-based behavior for legacy nodes.</returns>
    internal static IReadOnlyList<Rgb24> GetPalette(IResourceContainer module, ScanNode node,
        CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(module);
        ArgumentNullException.ThrowIfNull(node);
        cancellationToken.ThrowIfCancellationRequested();
        return LoadPaletteWithFallback(module, node.FilePath, node.ResourceInputs, cancellationToken);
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
    /// <param name="containerPath">The selected file's original location.</param>
    /// <param name="inputs">The retained source's captured modules, or null for the public legacy path API.</param>
    /// <param name="cancellationToken">Cancels palette preparation and sibling traversal.</param>
    /// <returns>The first readable palette under the existing resolution policy.</returns>
    /// <exception cref="InvalidDataException">The container and its siblings have no readable palette.</exception>
    private static IReadOnlyList<Rgb24> LoadPaletteWithFallback(
        IResourceContainer module, string containerPath, OregonResourceInputs? inputs, CancellationToken cancellationToken)
    {
        try
        {
            return LoadPalette(module, cancellationToken);
        }
        catch (InvalidDataException error) when (!ResourceContainer.HasPendingRetirement(error))
        {
            // The game's runtime uses a single shared palette across sibling
            // modules (EXE + DLL pair). If this container has none, probe
            // other PE/NE files in the same folder.
        }

        foreach (var sibling in EnumeratePaletteSiblings(containerPath, inputs, cancellationToken))
        {
            try
            {
                using var sibMod = inputs is null
                    ? ResourceContainer.Load(sibling, module.PreferredLanguage, cancellationToken)
                    : inputs.Load(sibling, module.PreferredLanguage, cancellationToken);
                return LoadPalette(sibMod, cancellationToken);
            }
            catch (Exception error) when (!ResourceContainer.HasPendingRetirement(error)
                                          && !(error is OperationCanceledException && cancellationToken.IsCancellationRequested))
            {
                // Try the next sibling
            }
        }

        cancellationToken.ThrowIfCancellationRequested();
        throw new InvalidDataException(
            "No readable palette (type 0x07D8) resource found in container or siblings");
    }

    /// <summary>Preserves sibling order using retained paths and formats, or the original filesystem policy for legacy callers.</summary>
    /// <param name="containerPath">The selected module's original location.</param>
    /// <param name="inputs">Captured module metadata, or null for legacy filesystem discovery.</param>
    /// <param name="cancellationToken">Cancels traversal and legacy format detection.</param>
    /// <returns>Recognized sibling modules from the selected directory in their original enumeration order.</returns>
    private static IEnumerable<string> EnumeratePaletteSiblings(string containerPath, OregonResourceInputs? inputs,
        CancellationToken cancellationToken)
    {
        var selectedPath = inputs is null ? containerPath : Path.GetFullPath(containerPath);
        var dir = Path.GetDirectoryName(selectedPath);
        if (string.IsNullOrEmpty(dir) || (inputs is null && !Directory.Exists(dir)))
        {
            throw new InvalidDataException("No readable palette (type 0x07D8) resource found in container");
        }
        var pathComparison = inputs is null || OperatingSystem.IsWindows()
            ? StringComparison.OrdinalIgnoreCase : StringComparison.Ordinal;
        var siblings = inputs is null ? Directory.EnumerateFiles(dir) : inputs.GetPaths();
        foreach (var sibling in siblings)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (!IsPaletteSibling(sibling, selectedPath, inputs is null ? null : dir, pathComparison)) continue;
            if (inputs is null ? ResourceContainer.DetectFormat(sibling, cancellationToken) is null
                : !inputs.TryGetFormat(sibling, out _)) continue;
            yield return sibling;
        }
    }

    /// <summary>Matches the original executable/library sibling policy without filesystem access.</summary>
    /// <param name="candidate">The original enumerated or captured path.</param>
    /// <param name="selectedPath">The selected module, excluded from fallback.</param>
    /// <param name="directory">The captured parent directory to match, or null for an already scoped legacy enumeration.</param>
    /// <param name="comparison">The existing legacy comparison or captured host-filesystem path comparison.</param>
    /// <returns>Whether the candidate has an eligible path and extension.</returns>
    private static bool IsPaletteSibling(string candidate, string selectedPath, string? directory, StringComparison comparison)
    {
        if (string.Equals(candidate, selectedPath, comparison)) return false;
        if (directory is not null && !string.Equals(Path.GetDirectoryName(candidate), directory, comparison)) return false;
        var extension = Path.GetExtension(candidate);
        return string.Equals(extension, ".exe", StringComparison.OrdinalIgnoreCase)
            || string.Equals(extension, ".dll", StringComparison.OrdinalIgnoreCase);
    }

    /// <summary>Keys a bounded color cache by validated palette bytes instead of filename or language alone.</summary>
    /// <param name="module">The exact container whose resource lookup selects the palette language.</param>
    /// <param name="cancellationToken">Cancels reading, hashing and decoding before cache publication.</param>
    /// <returns>Immutable decoded colors; at most 64 distinct palettes are retained globally.</returns>
    /// <exception cref="InvalidDataException">The selected palette is missing, too short or truncated.</exception>
    private static IReadOnlyList<Rgb24> LoadPalette(IResourceContainer module, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var bytes = LoadPaletteBytes(module, cancellationToken)
            ?? throw new InvalidDataException("No readable palette (type 0x07D8) resource found in container");
        var length = ValidatedPaletteLength(bytes);
        var key = Convert.ToHexString(SHA256.HashData(bytes.AsSpan(0, length)));
        cancellationToken.ThrowIfCancellationRequested();
        lock (PaletteCacheGate)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (PaletteCache.TryGetValue(key, out var existing)) return existing;
        }

        IReadOnlyList<Rgb24> palette = Array.AsReadOnly(ParsePalette(bytes, cancellationToken));
        lock (PaletteCacheGate)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (PaletteCache.TryGetValue(key, out var existing)) return existing;
            if (PaletteCache.Count == MaximumCachedPalettes)
                PaletteCache.Remove(PaletteCacheOrder.Dequeue());
            PaletteCache.Add(key, palette);
            PaletteCacheOrder.Enqueue(key);
        }
        return palette;
    }

    /// <summary>Reads the same default or first readable numeric palette without swallowing caller cancellation.</summary>
    /// <param name="module">The original module and preferred language.</param>
    /// <param name="cancellationToken">Cancels between resource reads and enumerated entries.</param>
    /// <returns>The selected palette bytes, or null under the existing missing-palette rules.</returns>
    private static byte[]? LoadPaletteBytes(IResourceContainer module, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        try
        {
            var bytes = module.LoadResource(PeResources.PaletteType, PeResources.DefaultPaletteId);
            cancellationToken.ThrowIfCancellationRequested();
            return bytes;
        }
        catch (InvalidOperationException error) when (!ResourceContainer.HasPendingRetirement(error))
        {
            // Default id missing — fall through to an enumeration scan.
        }

        foreach (var entry in module.EnumerateResources())
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (entry.Type.IsName || entry.Name.IsName) continue;
            if (entry.Type.Id != PeResources.PaletteType) continue;
            try
            {
                var bytes = module.LoadResourceBytesById(entry);
                cancellationToken.ThrowIfCancellationRequested();
                return bytes;
            }
            catch (InvalidOperationException error) when (!ResourceContainer.HasPendingRetirement(error))
            {
                // Corrupt or unreadable entry — try the next palette.
            }
        }

        cancellationToken.ThrowIfCancellationRequested();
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
    /// <param name="cancellationToken">Cancels between decoded colors.</param>
    /// <returns>A new array containing each declared RGB color.</returns>
    private static Rgb24[] ParsePalette(byte[] bytes, CancellationToken cancellationToken)
    {
        var count = (ushort)(bytes[0x16] | (bytes[0x17] << 8));
        var palette = new Rgb24[count];
        var offset = 0x18;
        for (var i = 0; i < count; i++)
        {
            cancellationToken.ThrowIfCancellationRequested();
            palette[i] = new Rgb24(bytes[offset], bytes[offset + 1], bytes[offset + 2]);
            offset += 4;
        }

        return palette;
    }
}
