using System.Globalization;
using System.Text.Json;
using OregonTrailViewer.CLI;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Localization;
using Slfx77.Multitool.Core.Localization;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks localized CLI display output without changing public command, source or machine contracts.</summary>
public sealed class PortableCliLocalizationTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvCliLocalization-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates a private directory containing only synthetic command inputs.</summary>
    public PortableCliLocalizationTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes the private inputs after each command has retired its source.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Retains every original help byte and help-before-cancellation behavior through the public entry point.</summary>
    [Fact]
    public async Task DefaultHelpKeepsLegacyEnglishAndPrecedence()
    {
        const string expected = """
            OregonTrailViewer <command> [input] [options]
              scan          List files and PE/NE resources with stable asset IDs.
              inspect       Show asset metadata; --id selects individual resources.
              extract       Copy original assets without conversion.
              convert       Convert supported assets to PNG, CSV, or WAV.
              capabilities  Describe portable features and platform limitations.
              preferences   Show or change shared theme and language preferences.
              help          Show this help.
            Options:
              --json                    Write machine-readable JSON.
              --id <asset-id>            Select an exact ID from scan; repeat to select several.
              -o, --output <directory>   Required for extract and convert.
              --force                   Replace existing output files.
              --soundfont <bank.sf2>     Use a local SF2 bank for MIDI rendering.
              --dls <bank.dls>           Use a local DLS bank for MIDI rendering.
              --theme <mode>            Preferences only: system, light, or dark.
              --language <name>         Preferences only: system or en-US.
              -h, --help                Show help.
            Windows with no arguments opens the GUI; --gui [input] opens a GUI source.
            CLI commands run on .NET 10 platforms.
            Exit codes: 0 success, 1 failed operation/item, 2 invalid arguments, 130 canceled.
            """;
        using var output = new StringWriter(CultureInfo.InvariantCulture);
        using var error = new StringWriter(CultureInfo.InvariantCulture);
        Assert.Equal(0, await ViewerCli.RunAsync(["--help"], output, error, new CancellationToken(true)));
        // The catalog uses LF internally regardless of the source checkout's line endings.
        Assert.Equal(expected.ReplaceLineEndings("\n") + Environment.NewLine, output.ToString());
        Assert.Empty(error.ToString());
    }

    /// <summary>Provides independently retained public argument failures and exact original English text.</summary>
    public static TheoryData<string[], string> ArgumentFailures => new()
    {
        { ["wat"], "Unknown command: wat. Use help to list commands." },
        { ["scan", "source", "--id"], "Missing value for --id." },
        { ["scan", "source", "--wat"], "Unexpected argument: --wat." },
        { ["preferences", "source"], "Preferences accepts only --theme, --language, and --json." },
        { ["scan", "source", "--theme", "light"], "Theme and language options apply only to preferences." },
        { ["scan"], "An input file or directory is required." },
        { ["convert", "source"], "--output is required." },
        { ["convert", "source", "-o", "source"], "The output directory must differ from the input." },
        { ["convert", "source", "-o", "destination", "--soundfont", "bank.sf2", "--dls", "bank.dls"], "Specify --soundfont or --dls, not both." },
        { ["scan", "source", "--soundfont", "bank.sf2"], "MIDI bank options apply only to convert." },
        { ["scan", "source", "--force"], "Output options apply only to extract and convert." }
    };

    /// <summary>Preserves validation, exit two, error-stream routing and refusal before any source admission.</summary>
    /// <param name="args">The public command arguments.</param>
    /// <param name="expected">The exact original diagnostic, independent of catalog lookup.</param>
    [Theory]
    [MemberData(nameof(ArgumentFailures))]
    public async Task DefaultArgumentErrorsKeepExactMessages(string[] args, string expected)
    {
        using var output = new StringWriter(CultureInfo.InvariantCulture);
        using var error = new StringWriter(CultureInfo.InvariantCulture);
        var admissions = 0;
        var result = await ViewerCli.RunAsync(args, output, error, (_, _) =>
        {
            admissions++;
            throw new InvalidOperationException("Argument validation unexpectedly admitted a source.");
        }, TestContext.Current.CancellationToken);
        Assert.Equal(2, result);
        Assert.Equal(0, admissions);
        Assert.Empty(output.ToString());
        Assert.Equal(expected + Environment.NewLine, error.ToString());
    }

    /// <summary>Uses explicit pseudo display text while preserving literal command and option spellings.</summary>
    [Fact]
    public async Task PseudoHelpLocalizesDisplayOnly()
    {
        var result = await CaptureAsync(["help"], Pseudo());
        Assert.Equal(0, result.Code);
        Assert.StartsWith("[OregonTrailViewer <command> [input] [options]", result.Output, StringComparison.Ordinal);
        Assert.Contains("--soundfont <bank.sf2>", result.Output, StringComparison.Ordinal);
        Assert.Contains("Exit codes: 0 success, 1 failed operation/item, 2 invalid arguments, 130 canceled.", result.Output, StringComparison.Ordinal);
        Assert.EndsWith("]" + Environment.NewLine, result.Output, StringComparison.Ordinal);
        Assert.Empty(result.Error);
    }

    /// <summary>Expands the display diagnostic without changing option identity or the validation exit.</summary>
    [Fact]
    public async Task PseudoArgumentErrorKeepsExitAndLiteralValue()
    {
        var result = await CaptureAsync(["scan", "source", "--id"], Pseudo());
        Assert.Equal(2, result.Code);
        Assert.Empty(result.Output);
        Assert.StartsWith("[Missing value for --id.", result.Error, StringComparison.Ordinal);
        Assert.EndsWith("]" + Environment.NewLine, result.Error, StringComparison.Ordinal);
    }

    /// <summary>Reports localized cancellation before a missing source can be admitted, retaining exit 130.</summary>
    [Fact]
    public async Task PseudoCancellationKeeps130BeforeAdmission()
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        await cancellation.CancelAsync();
        using var output = new StringWriter(CultureInfo.InvariantCulture);
        using var error = new StringWriter(CultureInfo.InvariantCulture);
        var admissions = 0;
        var code = await ViewerCli.RunAsync(["scan", Path.Combine(_root, "missing.dll")], output, error, (_, _) =>
        {
            admissions++;
            throw new InvalidOperationException("A pre-canceled command unexpectedly admitted a source.");
        }, Pseudo(), cancellation.Token);
        Assert.Equal(130, code);
        Assert.Equal(0, admissions);
        Assert.Empty(output.ToString());
        Assert.StartsWith("[Canceled.", error.ToString(), StringComparison.Ordinal);
        Assert.EndsWith("]" + Environment.NewLine, error.ToString(), StringComparison.Ordinal);
    }

    /// <summary>Retains JSON, invariant table fields and failed operation-result messages under an explicit pseudo catalog.</summary>
    /// <param name="route">The public machine-output route to exercise.</param>
    [Theory]
    [InlineData("capabilities")]
    [InlineData("scan-json")]
    [InlineData("scan-text")]
    [InlineData("convert-json")]
    public async Task PseudoMachineAndJsonOutputStayInvariant(string route)
    {
        var input = Path.Combine(_root, "original.bin");
        await File.WriteAllBytesAsync(input, [1, 2, 3, 4], TestContext.Current.CancellationToken);
        string[] args;
        var expectedExit = 0;
        if (route == "capabilities") args = ["capabilities"];
        else if (route == "scan-json") args = ["scan", input, "--json"];
        else if (route == "scan-text") args = ["scan", input];
        else
        {
            var scanned = await CaptureAsync(["scan", input, "--json"], English());
            Assert.Equal(0, scanned.Code);
            using var json = JsonDocument.Parse(scanned.Output);
            var id = json.RootElement[0].GetProperty("Id").GetString()!;
            args = ["convert", input, "--id", id, "-o", Path.Combine(_root, "output"), "--json"];
            expectedExit = 1;
        }
        var plain = await CaptureAsync(args, English());
        var pseudo = await CaptureAsync(args, Pseudo());
        Assert.Equal(expectedExit, plain.Code);
        Assert.Equal(plain.Code, pseudo.Code);
        Assert.Equal(plain.Output, pseudo.Output);
        Assert.Equal(plain.Error, pseudo.Error);
        Assert.Empty(pseudo.Error);
        if (route == "convert-json")
        {
            using var json = JsonDocument.Parse(pseudo.Output);
            Assert.False(json.RootElement[0].GetProperty("Success").GetBoolean());
            Assert.Equal("No converter is registered for this asset; use extract for original bytes.", json.RootElement[0].GetProperty("Message").GetString());
        }
    }

    /// <summary>Localizes human-only source failures while preserving original identifiers and their established exit codes.</summary>
    /// <param name="unknownId">Whether selection fails rather than conversion finding no applicable assets.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task PseudoHumanSourceErrorsKeepCodesAndLiteralIds(bool unknownId)
    {
        const string missing = "missing:{ID}/lang/0409";
        var input = Path.Combine(_root, "original.bin");
        await File.WriteAllBytesAsync(input, [1, 2, 3, 4], TestContext.Current.CancellationToken);
        string[] args = unknownId ? ["inspect", input, "--id", missing]
            : ["convert", input, "-o", Path.Combine(_root, "output")];
        var plain = await CaptureAsync(args, English());
        var pseudo = await CaptureAsync(args, Pseudo());
        var expected = unknownId ? "Unknown asset ID: " + missing : "No convertible assets were found.";
        Assert.Equal(unknownId ? 2 : 1, plain.Code);
        Assert.Equal(plain.Code, pseudo.Code);
        Assert.Empty(plain.Output);
        Assert.Empty(pseudo.Output);
        Assert.Equal(expected + Environment.NewLine, plain.Error);
        Assert.StartsWith("[" + expected, pseudo.Error, StringComparison.Ordinal);
        Assert.EndsWith("]" + Environment.NewLine, pseudo.Error, StringComparison.Ordinal);
    }

    /// <summary>Runs the actual CLI pipeline with its existing source-factory seam and explicit display catalog.</summary>
    /// <param name="args">The unchanged public command and options.</param>
    /// <param name="strings">The display catalog; machine result serialization is independently asserted unchanged.</param>
    /// <returns>The real command exit and both writer contents after source retirement.</returns>
    private static async Task<(int Code, string Output, string Error)> CaptureAsync(string[] args, IStringCatalog strings)
    {
        using var output = new StringWriter(CultureInfo.InvariantCulture);
        using var error = new StringWriter(CultureInfo.InvariantCulture);
        var code = await ViewerCli.RunAsync(args, output, error,
            static (input, excluded) => new OregonAssetSource(input, excluded), strings, TestContext.Current.CancellationToken);
        return (code, output.ToString(), error.ToString());
    }

    /// <summary>Creates the shipped English display catalog without changing thread or process culture.</summary>
    private static IStringCatalog English() => AppStrings.Create(CultureInfo.GetCultureInfo("en-US"));

    /// <summary>Creates the existing explicit pseudo catalog for display-only expansion checks.</summary>
    private static IStringCatalog Pseudo() => AppStrings.Create(CultureInfo.GetCultureInfo("en-US"), true);
}
