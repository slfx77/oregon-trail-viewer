using System.Buffers;
using System.Buffers.Binary;
using System.Globalization;
using Microsoft.VisualBasic.FileIO;
using OregonTrailViewer.Core;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;
using Xunit;
using AuditProgram = OregonTrailViewer.AssetAudit.Program;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks exact-language audit images, compatible default output and collision-safe review paths.</summary>
public sealed class AssetAuditImageLanguageTests : IDisposable
{
    private const string NumericHeader = "binary,resource_id,category,slug,dimensions,size_bytes,extracted_file,purpose_guess,notes";
    private const string NamedHeader = "binary,name,kind,dimensions,size_bytes,extracted_file,purpose_guess,notes";
    private const string SnakeName = "BMP_SNAKE_RIVERSNOW";
    private const int NumericPathColumn = 6;
    private const int NamedPathColumn = 5;
    private static readonly SearchValues<char> UnsafeFileCharacters = SearchValues.Create("<>:\"/\\|?*");
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvAuditImages-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates a private directory for synthetic resource originals and their audit outputs.</summary>
    public AssetAuditImageLanguageTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes only this test's private directory after all images and audit writers are disposed.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Each numeric variant retains its pixels and palette while neutral or lowest language owns the legacy path.</summary>
    /// <param name="includeNeutral">Whether the neutral variant takes precedence over German and English.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task NumericVariantsKeepExactPixelsAndDefaultLegacyPath(bool includeNeutral)
    {
        var identity = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromId(0x3b11));
        await RunAuditAsync(ImageVariants(identity, 67, 25, includeNeutral));

        var primary = await ReadRowsAsync("unreferenced_assets.csv", NumericHeader);
        var variants = await ReadRowsAsync("unreferenced_assets_languages.csv", NumericHeader + ",language_id");
        Assert.Equal(includeNeutral ? 3 : 2, variants.Count);
        var german = Variant(variants, "0x0407");
        var english = Variant(variants, "0x0409");
        Assert.Equal("0x3B11", german[1]);
        Assert.Equal("travel_transition_frame", german[3]);
        Assert.Equal("67x25", german[4]);
        Assert.Equal("1700", german[5]);
        Assert.Equal(NumericPath(includeNeutral ? (ushort)0x407 : null), german[NumericPathColumn]);
        Assert.Equal(NumericPath(0x409), english[NumericPathColumn]);
        await AssertImageAsync(german[NumericPathColumn], 67, 25, new Rgba32(10, 11, 12, 255), new Rgba32(20, 21, 22, 255));
        await AssertImageAsync(english[NumericPathColumn], 67, 25, new Rgba32(100, 101, 102, 255), new Rgba32(90, 91, 92, 255));
        var selected = german;
        if (includeNeutral)
        {
            selected = Variant(variants, "0x0000");
            Assert.Equal(NumericPath(), selected[NumericPathColumn]);
            await AssertImageAsync(selected[NumericPathColumn], 67, 25, new Rgba32(150, 151, 152, 255), new Rgba32(160, 161, 162, 255));
        }
        Assert.Equal(selected[..^1], Assert.Single(primary));
        Assert.Equal(variants.Count, variants.Select(row => row[NumericPathColumn]).Distinct(StringComparer.OrdinalIgnoreCase).Count());
    }

    /// <summary>A sole numeric language preserves its original filename and all existing primary CSV columns.</summary>
    [Fact]
    public async Task SingleLanguageNumericKeepsExistingHeadersAndPath()
    {
        var identity = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromId(0x3b11), 0x409);
        List<(ResourceEntry Entry, byte[] Bytes)> resources =
        [
            (identity, Pixels(67, 25, 1, 0)),
            (PaletteEntry(0x409), Palette(90))
        ];
        await RunAuditAsync(resources);

        var primary = Assert.Single(await ReadRowsAsync("unreferenced_assets.csv", NumericHeader));
        var variant = Assert.Single(await ReadRowsAsync("unreferenced_assets_languages.csv", NumericHeader + ",language_id"));
        Assert.Equal("sample.dll", primary[0]);
        Assert.Equal(NumericPath(), primary[NumericPathColumn]);
        Assert.Equal("0x0409", variant[^1]);
        Assert.Equal(primary, variant[..^1]);
        Assert.Empty(primary[^1]);
        await AssertImageAsync(primary[NumericPathColumn], 67, 25, new Rgba32(100, 101, 102, 255), new Rgba32(90, 91, 92, 255));
        Assert.Empty(await ReadRowsAsync("named_assets_for_review.csv", NamedHeader));
        Assert.Empty(await ReadRowsAsync("named_assets_for_review_languages.csv", NamedHeader + ",language_id"));
    }

    /// <summary>Named image pixels and palettes use the same exact language without replacing the default legacy PNG.</summary>
    /// <param name="includeNeutral">Whether a neutral image is the compatible primary variant.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task NamedVariantsKeepExactPixelsAndDefaultLegacyPath(bool includeNeutral)
    {
        var identity = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromName(SnakeName));
        await RunAuditAsync(ImageVariants(identity, 300, 177, includeNeutral), large: true);

        var primary = await ReadRowsAsync("named_assets_for_review.csv", NamedHeader);
        var variants = await ReadRowsAsync("named_assets_for_review_languages.csv", NamedHeader + ",language_id");
        Assert.Equal(includeNeutral ? 3 : 2, variants.Count);
        var german = Variant(variants, "0x0407");
        var english = Variant(variants, "0x0409");
        Assert.Equal(SnakeName, german[1]);
        Assert.Equal("300x177", german[3]);
        Assert.Equal("53100", german[4]);
        Assert.Equal(NamedPath(SnakeName, includeNeutral ? (ushort)0x407 : null), german[NamedPathColumn]);
        Assert.Equal(NamedPath(SnakeName, 0x409), english[NamedPathColumn]);
        await AssertImageAsync(german[NamedPathColumn], 300, 177, new Rgba32(10, 11, 12, 255), new Rgba32(20, 21, 22, 255));
        await AssertImageAsync(english[NamedPathColumn], 300, 177, new Rgba32(100, 101, 102, 255), new Rgba32(90, 91, 92, 255));
        var selected = german;
        if (includeNeutral)
        {
            selected = Variant(variants, "0x0000");
            Assert.Equal(NamedPath(SnakeName), selected[NamedPathColumn]);
            await AssertImageAsync(selected[NamedPathColumn], 300, 177, new Rgba32(150, 151, 152, 255), new Rgba32(160, 161, 162, 255));
        }
        Assert.Equal(selected[..^1], Assert.Single(primary));
        Assert.Equal(variants.Count, variants.Select(row => row[NamedPathColumn]).Distinct(StringComparer.OrdinalIgnoreCase).Count());
    }

    /// <summary>A sole named language preserves its original review filename and compatible primary CSV header.</summary>
    [Fact]
    public async Task SingleLanguageNamedKeepsExistingHeadersAndPath()
    {
        var identity = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromName(SnakeName), 0x409);
        List<(ResourceEntry Entry, byte[] Bytes)> resources =
        [
            (identity, Pixels(300, 177, 1, 0)),
            (PaletteEntry(0x409), Palette(90))
        ];
        await RunAuditAsync(resources, large: true);

        var primary = Assert.Single(await ReadRowsAsync("named_assets_for_review.csv", NamedHeader));
        var variant = Assert.Single(await ReadRowsAsync("named_assets_for_review_languages.csv", NamedHeader + ",language_id"));
        Assert.Equal("sample.dll", primary[0]);
        Assert.Equal(NamedPath(SnakeName), primary[NamedPathColumn]);
        Assert.Equal("0x0409", variant[^1]);
        Assert.Equal(primary, variant[..^1]);
        Assert.Empty(primary[^1]);
        await AssertImageAsync(primary[NamedPathColumn], 300, 177, new Rgba32(100, 101, 102, 255), new Rgba32(90, 91, 92, 255));
        Assert.Empty(await ReadRowsAsync("unreferenced_assets.csv", NumericHeader));
        Assert.Empty(await ReadRowsAsync("unreferenced_assets_languages.csv", NumericHeader + ",language_id"));
    }

    /// <summary>Case-only and unsafe names retain separate image content within the selected output root.</summary>
    /// <param name="unsafeNames">Whether names contain slash/backslash characters rather than differing only by case.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task NamedCaseAndUnsafeNamesCannotOverwriteOneAnother(bool unsafeNames)
    {
        var firstName = unsafeNames ? "BMP_SNAKE_RIVER/SNOW" : SnakeName;
        var secondName = unsafeNames ? "BMP_SNAKE_RIVER\\SNOW" : "bmp_snake_riversnow";
        var type = ResourceId.FromId(PeResources.RtRcData);
        List<(ResourceEntry Entry, byte[] Bytes)> resources =
        [
            (new ResourceEntry(type, ResourceId.FromName(firstName), 0x409), Pixels(300, 177, 0, 1)),
            (new ResourceEntry(type, ResourceId.FromName(secondName), 0x409), Pixels(300, 177, 1, 0)),
            (PaletteEntry(0x409), Palette(10))
        ];
        await RunAuditAsync(resources, large: true);

        var primary = await ReadRowsAsync("named_assets_for_review.csv", NamedHeader);
        var variants = await ReadRowsAsync("named_assets_for_review_languages.csv", NamedHeader + ",language_id");
        Assert.Equal(2, primary.Count);
        Assert.Equal(2, variants.Count);
        var first = Assert.Single(primary, row => row[1] == firstName);
        var second = Assert.Single(primary, row => row[1] == secondName);
        Assert.False(string.Equals(first[NamedPathColumn], second[NamedPathColumn], StringComparison.OrdinalIgnoreCase));
        foreach (var row in primary)
        {
            AssertContainedOutput(row[NamedPathColumn]);
            Assert.Equal(-1, Path.GetFileName(row[NamedPathColumn]).AsSpan().IndexOfAny(UnsafeFileCharacters));
            var variant = Assert.Single(variants, candidate => candidate[1] == row[1]);
            Assert.Equal("0x0409", variant[^1]);
            Assert.Equal(row, variant[..^1]);
        }
        await AssertImageAsync(first[NamedPathColumn], 300, 177, new Rgba32(10, 11, 12, 255), new Rgba32(20, 21, 22, 255));
        await AssertImageAsync(second[NamedPathColumn], 300, 177, new Rgba32(20, 21, 22, 255), new Rgba32(10, 11, 12, 255));
        Assert.Equal(2, Directory.EnumerateFiles(Path.Combine(_root, "output"), "*.png", System.IO.SearchOption.AllDirectories).Count());
    }

    /// <summary>An unsupported named-image size is reported per variant while another language remains successfully exported.</summary>
    /// <param name="invalidDefault">Whether the malformed payload belongs to the default German variant.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task MalformedNamedSizePreservesOtherLanguageOutput(bool invalidDefault)
    {
        var identity = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromName(SnakeName));
        var resources = ImageVariants(identity, 300, 177, includeNeutral: false);
        var invalidLanguage = invalidDefault ? (ushort)0x407 : (ushort)0x409;
        var index = resources.FindIndex(item => item.Entry.Type == identity.Type && item.Entry.Name == identity.Name
            && item.Entry.LanguageId == invalidLanguage);
        resources[index] = (resources[index].Entry, [1, 2, 3]);
        await RunAuditAsync(resources, large: true);

        var primary = Assert.Single(await ReadRowsAsync("named_assets_for_review.csv", NamedHeader));
        var variants = await ReadRowsAsync("named_assets_for_review_languages.csv", NamedHeader + ",language_id");
        Assert.Equal(2, variants.Count);
        var invalid = Variant(variants, invalidDefault ? "0x0407" : "0x0409");
        var valid = Variant(variants, invalidDefault ? "0x0409" : "0x0407");
        Assert.Empty(invalid[NamedPathColumn]);
        Assert.NotEmpty(invalid[7]);
        Assert.Empty(valid[7]);
        Assert.Equal(NamedPath(SnakeName, invalidDefault ? (ushort)0x409 : null), valid[NamedPathColumn]);
        if (invalidDefault)
        {
            Assert.Equal(invalid[..^1], primary);
            await AssertImageAsync(valid[NamedPathColumn], 300, 177, new Rgba32(100, 101, 102, 255), new Rgba32(90, 91, 92, 255));
        }
        else
        {
            Assert.Equal(valid[..^1], primary);
            await AssertImageAsync(valid[NamedPathColumn], 300, 177, new Rgba32(10, 11, 12, 255), new Rgba32(20, 21, 22, 255));
        }
        Assert.Single(Directory.EnumerateFiles(Path.Combine(_root, "output"), "*.png", System.IO.SearchOption.AllDirectories));
    }

    /// <summary>A failed language palette retains the processing-failure exit code and another language's successful PNG.</summary>
    [Fact]
    public async Task NamedPaletteFailurePreservesOtherLanguageOutputAndFailureExitCode()
    {
        var identity = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromName(SnakeName));
        var resources = ImageVariants(identity, 300, 177, includeNeutral: false);
        var index = resources.FindIndex(item => item.Entry == PaletteEntry(0x407));
        resources[index] = (resources[index].Entry, [1, 2, 3]);
        await RunAuditAsync(resources, large: true, expectedExitCode: 1);

        var primary = Assert.Single(await ReadRowsAsync("named_assets_for_review.csv", NamedHeader));
        var variants = await ReadRowsAsync("named_assets_for_review_languages.csv", NamedHeader + ",language_id");
        Assert.Equal(2, variants.Count);
        var german = Variant(variants, "0x0407");
        var english = Variant(variants, "0x0409");
        Assert.Empty(german[NamedPathColumn]);
        Assert.NotEmpty(german[7]);
        Assert.Empty(english[7]);
        Assert.Equal(german[..^1], primary);
        Assert.Equal(NamedPath(SnakeName, 0x409), english[NamedPathColumn]);
        await AssertImageAsync(english[NamedPathColumn], 300, 177, new Rgba32(100, 101, 102, 255), new Rgba32(90, 91, 92, 255));
        Assert.Single(Directory.EnumerateFiles(Path.Combine(_root, "output"), "*.png", System.IO.SearchOption.AllDirectories));
    }

    /// <summary>Writes one bounded synthetic module and calls the actual audit entry point without executing module code.</summary>
    /// <param name="resources">The exact resource identities, indexed pixels and palette payloads.</param>
    /// <param name="large">Whether named images require the opt-in 256 KiB fixture capacity.</param>
    /// <param name="expectedExitCode">Zero for complete or per-image success, or one for an ordinary palette processing failure.</param>
    private async Task RunAuditAsync(IReadOnlyList<(ResourceEntry Entry, byte[] Bytes)> resources, bool large = false,
        int expectedExitCode = 0)
    {
        var binary = Path.Combine(_root, "sample.dll");
        var image = PeFixtures.Build(resources, capacity: large ? 0x40000 : 0x4000);
        await File.WriteAllBytesAsync(binary, image, TestContext.Current.CancellationToken);
        using var output = new StringWriter(CultureInfo.InvariantCulture);
        using var error = new StringWriter(CultureInfo.InvariantCulture);
        string[] args = ["--output", Path.Combine(_root, "output"), "--binary", binary];
        Assert.Equal(expectedExitCode, AuditProgram.Run(args, output, error));
        if (expectedExitCode == 0)
        {
            Assert.Empty(error.ToString());
            Assert.Contains("Wrote audit output to ", output.ToString(), StringComparison.Ordinal);
        }
        else
        {
            Assert.Empty(output.ToString());
            Assert.StartsWith("otassetaudit failed: ", error.ToString(), StringComparison.Ordinal);
        }
    }

    /// <summary>Reads quoted CSV fields and verifies the complete compatible header before returning data rows.</summary>
    /// <param name="name">The fixed audit CSV filename within this test's output directory.</param>
    /// <param name="header">The exact existing header or that header with language_id appended.</param>
    /// <returns>All data rows with the same column count as the independently specified header.</returns>
    private async Task<List<string[]>> ReadRowsAsync(string name, string header)
    {
        var text = await File.ReadAllTextAsync(Path.Combine(_root, "output", name), TestContext.Current.CancellationToken);
        using var reader = new StringReader(text);
        using var parser = new TextFieldParser(reader) { TextFieldType = FieldType.Delimited, HasFieldsEnclosedInQuotes = true, TrimWhiteSpace = false };
        parser.SetDelimiters(",");
        Assert.Equal(header.Split(','), parser.ReadFields());
        var rows = new List<string[]>();
        while (!parser.EndOfData)
        {
            var row = parser.ReadFields() ?? throw new InvalidDataException("Missing audit CSV row.");
            Assert.Equal(header.Count(character => character == ',') + 1, row.Length);
            rows.Add(row);
        }
        return rows;
    }

    /// <summary>Finds the sole exact language row without depending on row emission order.</summary>
    /// <param name="rows">The image-language sidecar rows.</param>
    /// <param name="language">The independently specified hexadecimal language identifier.</param>
    /// <returns>The only row for that language.</returns>
    private static string[] Variant(IEnumerable<string[]> rows, string language) => Assert.Single(rows, row => row[^1] == language);

    /// <summary>Builds exact German and English pixels with distinct palettes, optionally adding neutral resources.</summary>
    /// <param name="identity">The common RCDATA type and numeric or named image identity.</param>
    /// <param name="width">The known image width.</param>
    /// <param name="height">The known image height.</param>
    /// <param name="includeNeutral">Whether to include a third image and palette with language zero.</param>
    /// <returns>The independently authored indexed-image and palette resource payloads.</returns>
    private static List<(ResourceEntry Entry, byte[] Bytes)> ImageVariants(ResourceEntry identity, int width, int height, bool includeNeutral)
    {
        List<(ResourceEntry Entry, byte[] Bytes)> resources =
        [
            (identity with { LanguageId = 0x409 }, Pixels(width, height, 1, 0)),
            (PaletteEntry(0x409), Palette(90)),
            (identity with { LanguageId = 0x407 }, Pixels(width, height, 0, 1)),
            (PaletteEntry(0x407), Palette(10))
        ];
        if (includeNeutral)
        {
            resources.Add((identity with { LanguageId = 0 }, Pixels(width, height, 0, 1)));
            resources.Add((PaletteEntry(0), Palette(150)));
        }
        return resources;
    }

    /// <summary>Encodes bottom-up padded indexed pixels with distinct top and bottom rows.</summary>
    /// <param name="width">The bitmap width before four-byte row padding.</param>
    /// <param name="height">The bitmap height.</param>
    /// <param name="top">The palette index expected at the displayed top-left corner.</param>
    /// <param name="bottom">The palette index expected at the displayed bottom-left corner.</param>
    /// <returns>The complete bounded raw pixel payload without an image header.</returns>
    private static byte[] Pixels(int width, int height, byte top, byte bottom)
    {
        var stride = (width + 3) / 4 * 4;
        var bytes = new byte[stride * height];
        bytes.AsSpan().Fill(bottom);
        bytes.AsSpan((height - 1) * stride, stride).Fill(top);
        return bytes;
    }

    /// <summary>Constructs the original numeric palette identity for one explicit language.</summary>
    /// <param name="language">The exact preferred palette language.</param>
    /// <returns>The standard palette resource identity.</returns>
    private static ResourceEntry PaletteEntry(ushort language) => new(
        ResourceId.FromId(PeResources.PaletteType), ResourceId.FromId(PeResources.DefaultPaletteId), language);

    /// <summary>Encodes two RGB colors independently from the production palette reader.</summary>
    /// <param name="first">The first color's red channel; the remaining channels use fixed offsets.</param>
    /// <returns>A valid two-entry palette with zero format flag bytes.</returns>
    private static byte[] Palette(byte first)
    {
        var bytes = new byte[0x20];
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(0x16), 2);
        bytes[0x18] = first;
        bytes[0x19] = (byte)(first + 1);
        bytes[0x1a] = (byte)(first + 2);
        bytes[0x1c] = (byte)(first + 10);
        bytes[0x1d] = (byte)(first + 11);
        bytes[0x1e] = (byte)(first + 12);
        return bytes;
    }

    /// <summary>Computes the specified numeric legacy path or nondefault-language directory without using production naming helpers.</summary>
    /// <param name="language">The additional language directory, or null for the legacy default path.</param>
    /// <returns>The exact expected output path beneath this test's output root.</returns>
    private string NumericPath(ushort? language = null)
    {
        var directory = Path.Combine(_root, "output", "extracted_for_review");
        if (language.HasValue) directory = Path.Combine(directory, "language_" + language.Value.ToString("x4", CultureInfo.InvariantCulture));
        return Path.Combine(directory, "images", "sample.dll", "travel_transition_frame_3b11.png");
    }

    /// <summary>Computes a safe ordinary named image's legacy path or nondefault-language directory.</summary>
    /// <param name="name">The ordinary resource name, whose unchanged spelling is part of this assertion.</param>
    /// <param name="language">The additional language directory, or null for the legacy default path.</param>
    /// <returns>The independently specified named image output path.</returns>
    private string NamedPath(string name, ushort? language = null)
    {
        var directory = Path.Combine(_root, "output", "named_assets_for_review", "sample.dll");
        if (language.HasValue) directory = Path.Combine(directory, "language_" + language.Value.ToString("x4", CultureInfo.InvariantCulture));
        return Path.Combine(directory, name + ".png");
    }

    /// <summary>Checks that collision handling never writes outside the audit's selected output directory.</summary>
    /// <param name="path">An emitted absolute or relative image path.</param>
    private void AssertContainedOutput(string path)
    {
        Assert.False(string.IsNullOrEmpty(path));
        var relative = Path.GetRelativePath(Path.Combine(_root, "output"), Path.GetFullPath(path));
        Assert.False(Path.IsPathRooted(relative));
        Assert.NotEqual("..", relative);
        Assert.False(relative.StartsWith(".." + Path.DirectorySeparatorChar, StringComparison.Ordinal));
        Assert.True(File.Exists(path));
    }

    /// <summary>Decodes the actual saved PNG and compares independent RGB expectations at opposite displayed rows.</summary>
    /// <param name="path">The exact image path reported by the production audit.</param>
    /// <param name="width">The expected image width.</param>
    /// <param name="height">The expected image height.</param>
    /// <param name="top">The expected opaque top-left pixel.</param>
    /// <param name="bottom">The expected opaque bottom-left pixel.</param>
    private static async Task AssertImageAsync(string path, int width, int height, Rgba32 top, Rgba32 bottom)
    {
        Assert.True(File.Exists(path), path);
        using var image = await Image.LoadAsync<Rgba32>(path, TestContext.Current.CancellationToken);
        Assert.Equal(width, image.Width);
        Assert.Equal(height, image.Height);
        Assert.Equal(top, image[0, 0]);
        Assert.Equal(bottom, image[0, height - 1]);
    }
}
