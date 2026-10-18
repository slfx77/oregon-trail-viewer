using System.Globalization;
using System.Text;
using OregonTrailViewer.Core;
using Xunit;
using AuditProgram = OregonTrailViewer.AssetAudit.Program;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks the audit command's compatible CSV output and strict resource-reader failures.</summary>
public sealed class AssetAuditOutputTests : IDisposable
{
    private const string PrimaryHeader = "block_id,string_id,value";
    private const string LanguageHeader = "block_id,string_id,language_id,value";
    private const string ResourceHeader = "binary,format,type_id,type_name,name_id,name,language_id,class,rva,raw_offset,size_bytes,manifest_status";
    private static readonly byte[] MalformedFixturePayload = [1, 2, 3];
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvAssetAudit-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates a private directory containing only this test case's tiny inputs and audit outputs.</summary>
    public AssetAuditOutputTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes the private fixture directory after the audit has closed all input and output files.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>A single PE language retains the original three-column string file and CSV escaping.</summary>
    [Fact]
    public async Task SingleLanguageStringsKeepLegacyThreeColumnOutput()
    {
        var identity = new ResourceEntry(ResourceId.FromId(PeResources.RtString), ResourceId.FromId(2), 0x409);
        var image = PeFixtures.Build([(identity, StringBlock("Hello, \"trail\""))]);
        var result = await RunAuditAsync(image);

        Assert.Equal(0, result.ExitCode);
        Assert.Empty(result.Error);
        Assert.Contains("Wrote audit output to ", result.Output, StringComparison.Ordinal);
        string[] primary = [PrimaryHeader, "2,0x0010,\"Hello, \"\"trail\"\"\""];
        string[] languages = [LanguageHeader, "2,0x0010,0x0409,\"Hello, \"\"trail\"\"\""];
        Assert.Equal(primary, await ReadOutputAsync("strings_sample_dll.csv"));
        Assert.Equal(languages, await ReadOutputAsync("strings_sample_dll_languages.csv"));
    }

    /// <summary>The compatible file selects neutral or lowest language once while the sidecar retains every exact payload.</summary>
    /// <param name="includeNeutral">Whether a neutral resource takes precedence over the lowest nonneutral language.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task StringLanguageSidecarKeepsExactVariantsAndDeterministicDefault(bool includeNeutral)
    {
        var english = new ResourceEntry(ResourceId.FromId(PeResources.RtString), ResourceId.FromId(1), 0x409);
        List<(ResourceEntry Entry, byte[] Bytes)> resources =
        [
            (english, StringBlock("English trail")),
            (english with { LanguageId = 0x407 }, StringBlock("Deutscher Weg"))
        ];
        if (includeNeutral) resources.Add((english with { LanguageId = 0 }, StringBlock("Neutral trail")));
        var result = await RunAuditAsync(PeFixtures.Build(resources));

        Assert.Equal(0, result.ExitCode);
        Assert.Empty(result.Error);
        string[] primary = [PrimaryHeader, includeNeutral ? "1,0x0000,Neutral trail" : "1,0x0000,Deutscher Weg"];
        var languages = new List<string> { LanguageHeader };
        if (includeNeutral) languages.Add("1,0x0000,0x0000,Neutral trail");
        languages.Add("1,0x0000,0x0407,Deutscher Weg");
        languages.Add("1,0x0000,0x0409,English trail");
        Assert.Equal(primary, await ReadOutputAsync("strings_sample_dll.csv"));
        Assert.Equal(languages, await ReadOutputAsync("strings_sample_dll_languages.csv"));
    }

    /// <summary>PE32 and PE32+ resource rows preserve original identity, language, RVA and raw payload locations.</summary>
    /// <param name="pe64">Whether the synthetic original uses the PE32+ optional-header layout.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task ResourceCsvKeepsNamedNumericLanguagesAndOriginalLocations(bool pe64)
    {
        var numeric = new ResourceEntry(ResourceId.FromId(0x1234), ResourceId.FromId(0x42), 0x409);
        var named = new ResourceEntry(ResourceId.FromName("CUSTOM"), ResourceId.FromName("NAMED"), 0);
        byte[] english = [0xf1, 0x0a, 0xc9, 0x7d, 0x99];
        byte[] german = [0xf2, 0x0b, 0xca, 0x7e, 0x98];
        byte[] custom = [0xf3, 0x0c, 0xcb, 0x7f, 0x97];
        var image = PeFixtures.Build([(numeric, english), (numeric with { LanguageId = 0x407 }, german), (named, custom)], pe64);
        var result = await RunAuditAsync(image);

        Assert.Equal(0, result.ExitCode);
        Assert.Empty(result.Error);
        var rows = await ReadOutputAsync("resources_sample_dll.csv");
        Assert.Equal(ResourceHeader, rows[0]);
        string[] expected =
        [
            ResourceRow(image, english, "0x1234", "TYPE_0x1234", "0x0042", "0x0042", "0x0409", "resource"),
            ResourceRow(image, german, "0x1234", "TYPE_0x1234", "0x0042", "0x0042", "0x0407", "resource"),
            ResourceRow(image, custom, string.Empty, "CUSTOM", string.Empty, "NAMED", "0x0000", "named_resource")
        ];
        Assert.Equal(expected.Order(StringComparer.Ordinal), rows.Skip(1).Order(StringComparer.Ordinal));
    }

    /// <summary>A recursive resource-directory pointer fails the production command rather than emitting a partial resource audit.</summary>
    [Fact]
    public async Task CyclicResourceDirectoryReturnsProcessingFailure()
    {
        var identity = new ResourceEntry(ResourceId.FromId(0x1234), ResourceId.FromId(1), 0);
        var image = PeFixtures.Build([(identity, MalformedFixturePayload)]);
        PeFixtures.U32(image, PeFixtures.ResourceOffset + 20, 0x80000000u);
        var result = await RunAuditAsync(image);

        Assert.Equal(1, result.ExitCode);
        Assert.StartsWith("otassetaudit failed: ", result.Error, StringComparison.Ordinal);
        Assert.Empty(result.Output);
        Assert.False(File.Exists(Path.Combine(_root, "output", "resources_sample_dll.csv")));
    }

    /// <summary>A valid PE header with a truncated resource section returns a processing failure before resource output.</summary>
    [Fact]
    public async Task TruncatedResourceSectionReturnsProcessingFailure()
    {
        var identity = new ResourceEntry(ResourceId.FromId(0x1234), ResourceId.FromId(1), 0);
        var image = PeFixtures.Build([(identity, MalformedFixturePayload)]);
        var result = await RunAuditAsync(image[..(PeFixtures.ResourceOffset + 8)]);

        Assert.Equal(1, result.ExitCode);
        Assert.StartsWith("otassetaudit failed: ", result.Error, StringComparison.Ordinal);
        Assert.Empty(result.Output);
        Assert.False(File.Exists(Path.Combine(_root, "output", "resources_sample_dll.csv")));
    }

    /// <summary>Help and unknown arguments keep the existing argument-failure code and usage on the error stream.</summary>
    /// <param name="option">An existing help option or an unsupported command-line option.</param>
    [Theory]
    [InlineData("--help")]
    [InlineData("--unknown")]
    public void HelpAndInvalidArgumentsKeepExitCodeTwo(string option)
    {
        using var output = new StringWriter(CultureInfo.InvariantCulture);
        using var error = new StringWriter(CultureInfo.InvariantCulture);
        string[] args = [option];

        Assert.Equal(2, AuditProgram.Run(args, output, error));
        Assert.Empty(output.ToString());
        Assert.Contains("usage: otassetaudit --output <dir> --binary <path> [--binary <path> ...]", error.ToString(), StringComparison.Ordinal);
        if (option == "--unknown") Assert.Contains("Unknown argument: --unknown", error.ToString(), StringComparison.Ordinal);
        Assert.Empty(Directory.EnumerateFileSystemEntries(_root));
    }

    /// <summary>Writes a tiny original module and invokes the actual audit entry point with captured diagnostic streams.</summary>
    /// <param name="image">The complete or deliberately malformed synthetic PE bytes.</param>
    /// <returns>The production exit code and captured success and failure text.</returns>
    private async Task<(int ExitCode, string Output, string Error)> RunAuditAsync(byte[] image)
    {
        var binary = Path.Combine(_root, "sample.dll");
        await File.WriteAllBytesAsync(binary, image, TestContext.Current.CancellationToken);
        using var output = new StringWriter(CultureInfo.InvariantCulture);
        using var error = new StringWriter(CultureInfo.InvariantCulture);
        string[] args = ["--output", Path.Combine(_root, "output"), "--binary", binary];
        var exitCode = AuditProgram.Run(args, output, error);
        return (exitCode, output.ToString(), error.ToString());
    }

    /// <summary>Reads one audit CSV after the production command has disposed its writers.</summary>
    /// <param name="name">The fixed output file name inside this case's private output directory.</param>
    /// <returns>The decoded CSV lines without the optional UTF-8 byte-order marker.</returns>
    private Task<string[]> ReadOutputAsync(string name) =>
        File.ReadAllLinesAsync(Path.Combine(_root, "output", name), TestContext.Current.CancellationToken);

    /// <summary>Builds one nonempty UTF-16 string slot followed by the other fifteen empty slots.</summary>
    /// <param name="value">The original text to retain in slot zero.</param>
    /// <returns>A valid sixteen-slot PE string-table payload.</returns>
    private static byte[] StringBlock(string value)
    {
        using var bytes = new MemoryStream();
        using var writer = new BinaryWriter(bytes, Encoding.Unicode, true);
        writer.Write((ushort)value.Length);
        writer.Write(Encoding.Unicode.GetBytes(value));
        for (var slot = 1; slot < 16; slot++) writer.Write((ushort)0);
        writer.Flush();
        return bytes.ToArray();
    }

    /// <summary>Forms the expected CSV row from an independently located unique fixture payload.</summary>
    /// <param name="image">The complete original synthetic PE image.</param>
    /// <param name="payload">The unique marker bytes inserted by the fixture builder.</param>
    /// <param name="typeId">The expected numeric type column, or empty for a named type.</param>
    /// <param name="typeName">The expected type description.</param>
    /// <param name="nameId">The expected numeric name column, or empty for a named resource.</param>
    /// <param name="name">The original named or hexadecimal resource name.</param>
    /// <param name="language">The original hexadecimal language identifier.</param>
    /// <param name="classification">The established audit classification.</param>
    /// <returns>The existing twelve-column resource row with original payload locations.</returns>
    private static string ResourceRow(byte[] image, byte[] payload, string typeId, string typeName,
        string nameId, string name, string language, string classification)
    {
        var offset = image.AsSpan().IndexOf(payload);
        Assert.True(offset >= PeFixtures.ResourceOffset);
        Assert.Equal(-1, image.AsSpan(offset + 1).IndexOf(payload));
        var rva = PeFixtures.ResourceRva + offset - PeFixtures.ResourceOffset;
        return string.Create(CultureInfo.InvariantCulture,
            $"sample.dll,Pe,{typeId},{typeName},{nameId},{name},{language},{classification},0x{rva:X8},0x{offset:X8},{payload.Length},");
    }
}
