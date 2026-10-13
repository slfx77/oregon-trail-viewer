using System.Buffers.Binary;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using SixLabors.ImageSharp.PixelFormats;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Verifies palette payload and resource-language identity across same-path replacements.</summary>
public sealed class PaletteIdentityTests : IDisposable
{
    private readonly string _directory = Path.Combine(Path.GetTempPath(), "OtvPaletteIdentity_" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates one isolated directory for synthetic managed resource containers.</summary>
    public PaletteIdentityTests() => Directory.CreateDirectory(_directory);

    /// <summary>Removes only the files owned by this test instance.</summary>
    public void Dispose()
    {
        if (Directory.Exists(_directory)) Directory.Delete(_directory, true);
    }

    /// <summary>A refreshed file at the same path uses its new palette without global cache clearing.</summary>
    [Fact]
    public void SamePathReplacementUsesCurrentPalettePixels()
    {
        var path = WritePalette("colors.dll", new Rgb24(230, 10, 20));
        AssertPixel(path, new Rgba32(230, 10, 20, 255));
        WritePalette("colors.dll", new Rgb24(5, 40, 245));
        AssertPixel(path, new Rgba32(5, 40, 245, 255));
    }

    /// <summary>A retired reader cannot poison the current file's cache entry after replacement.</summary>
    [Fact]
    public void RetiredReaderKeepsItsOwnPayloadWithoutOverwritingCurrentColors()
    {
        var path = WritePalette("retained.dll", new Rgb24(220, 10, 30));
        using var retired = ResourceContainer.Load(path, TestContext.Current.CancellationToken);
        WritePalette("retained.dll", new Rgb24(10, 220, 30));
        using var current = ResourceContainer.Load(path, TestContext.Current.CancellationToken);
        Assert.Equal(new Rgb24(10, 220, 30), PalettedImageRenderer.GetPalette(current, path, TestContext.Current.CancellationToken)[0]);
        Assert.Equal(new Rgb24(220, 10, 30), PalettedImageRenderer.GetPalette(retired, path, TestContext.Current.CancellationToken)[0]);
        Assert.Equal(new Rgb24(10, 220, 30), PalettedImageRenderer.GetPalette(current, path, TestContext.Current.CancellationToken)[0]);
    }

    /// <summary>Preferred PE resource language selects the palette before content reuse.</summary>
    [Fact]
    public void SameResourceIdentityRetainsDistinctLanguages()
    {
        var path = Path.Combine(_directory, "languages.dll");
        File.WriteAllBytes(path, PeFixtures.Build([
            (PaletteEntry(0x409), Palette(new Rgb24(210, 20, 30))),
            (PaletteEntry(0x407), Palette(new Rgb24(30, 20, 210)))
        ]));
        using var english = ResourceContainer.Load(path, 0x409, TestContext.Current.CancellationToken);
        using var german = ResourceContainer.Load(path, 0x407, TestContext.Current.CancellationToken);
        Assert.Equal(new Rgb24(210, 20, 30), PalettedImageRenderer.GetPalette(english, path, TestContext.Current.CancellationToken)[0]);
        Assert.Equal(new Rgb24(30, 20, 210), PalettedImageRenderer.GetPalette(german, path, TestContext.Current.CancellationToken)[0]);
        Assert.Equal(new Rgb24(210, 20, 30), PalettedImageRenderer.GetPalette(english, path, TestContext.Current.CancellationToken)[0]);
    }

    /// <summary>A changed sibling palette is re-read even when the target resource reader is retained.</summary>
    [Fact]
    public void SamePathSiblingReplacementUsesCurrentDonorBytes()
    {
        var target = Path.Combine(_directory, "target.exe");
        File.WriteAllBytes(target, PeFixtures.Build([]));
        WritePalette("palette.dll", new Rgb24(220, 30, 40));
        using var module = ResourceContainer.Load(target, TestContext.Current.CancellationToken);
        Assert.Equal(new Rgb24(220, 30, 40), PalettedImageRenderer.GetPalette(module, target, TestContext.Current.CancellationToken)[0]);
        WritePalette("palette.dll", new Rgb24(40, 30, 220));
        Assert.Equal(new Rgb24(40, 30, 220), PalettedImageRenderer.GetPalette(module, target, TestContext.Current.CancellationToken)[0]);
    }

    /// <summary>Cached color lists cannot be modified through a writable collection interface.</summary>
    [Fact]
    public void CallerCannotMutateCachedPaletteColors()
    {
        var path = WritePalette("immutable.dll", new Rgb24(12, 34, 56));
        using var module = ResourceContainer.Load(path, TestContext.Current.CancellationToken);
        var colors = PalettedImageRenderer.GetPalette(module, path, TestContext.Current.CancellationToken);
        var list = Assert.IsAssignableFrom<IList<Rgb24>>(colors);
        Assert.Throws<NotSupportedException>(() => list[0] = new Rgb24(255, 0, 0));
        Assert.Equal(new Rgb24(12, 34, 56), PalettedImageRenderer.GetPalette(module, path, TestContext.Current.CancellationToken)[0]);
    }

    /// <summary>Clearing cache storage leaves already returned palette values intact.</summary>
    [Fact]
    public void CacheClearDoesNotChangeRetainedPalette()
    {
        var path = WritePalette("clear.dll", new Rgb24(7, 80, 190));
        using var module = ResourceContainer.Load(path, TestContext.Current.CancellationToken);
        var colors = PalettedImageRenderer.GetPalette(module, path, TestContext.Current.CancellationToken);
        PalettedImageRenderer.ClearPaletteCache();
        Assert.Equal(new Rgb24(7, 80, 190), colors[0]);
        Assert.Equal(colors[0], PalettedImageRenderer.GetPalette(module, path, TestContext.Current.CancellationToken)[0]);
    }

    /// <summary>A previous valid file cannot mask a truncated replacement at the same path.</summary>
    [Fact]
    public void MalformedReplacementCannotReuseEarlierColors()
    {
        var path = WritePalette("malformed.dll", new Rgb24(50, 60, 70));
        AssertPixel(path, new Rgba32(50, 60, 70, 255));
        File.WriteAllBytes(path, PeFixtures.Build([(PaletteEntry(), new byte[8])]));
        using var module = ResourceContainer.Load(path, TestContext.Current.CancellationToken);
        Assert.Throws<InvalidDataException>(() => PalettedImageRenderer.GetPalette(module, path, TestContext.Current.CancellationToken));
    }

    /// <summary>Writes a complete synthetic PE container with one declared opaque palette entry.</summary>
    /// <param name="name">The filename inside this test's isolated directory.</param>
    /// <param name="color">The original RGB palette entry.</param>
    /// <returns>The exact physical path of the created container.</returns>
    private string WritePalette(string name, Rgb24 color)
    {
        var path = Path.Combine(_directory, name);
        File.WriteAllBytes(path, PeFixtures.Build([(PaletteEntry(), Palette(color))]));
        return path;
    }

    /// <summary>Constructs the exact palette resource identity with an explicit language.</summary>
    /// <param name="language">The original resource-language identifier.</param>
    /// <returns>The standard numeric palette type and name with its language.</returns>
    private static ResourceEntry PaletteEntry(ushort language = 0x409)
        => new(ResourceId.FromId(PeResources.PaletteType), ResourceId.FromId(PeResources.DefaultPaletteId), language);

    /// <summary>Creates the independently authored palette header and one four-byte RGB entry.</summary>
    /// <param name="color">The original RGB channels; the fourth format byte stays zero.</param>
    /// <returns>A complete one-entry palette resource.</returns>
    private static byte[] Palette(Rgb24 color)
    {
        var bytes = new byte[0x1c];
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(0x16), 1);
        bytes[0x18] = color.R;
        bytes[0x19] = color.G;
        bytes[0x1a] = color.B;
        return bytes;
    }

    /// <summary>Checks actual rendered RGBA pixels, including the decoder's existing opaque alpha behavior.</summary>
    /// <param name="path">The current container file.</param>
    /// <param name="expected">The expected first indexed pixel.</param>
    private static void AssertPixel(string path, Rgba32 expected)
    {
        using var module = ResourceContainer.Load(path);
        using var image = PalettedImageRenderer.Render([0, 0, 0, 0], 1, 1, PalettedImageRenderer.GetPalette(module, path));
        Assert.Equal(expected, image[0, 0]);
    }
}
