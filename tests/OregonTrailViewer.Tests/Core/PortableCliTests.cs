using System.Text;
using System.Text.Json;
using OregonTrailViewer.CLI;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class PortableCliTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvCli-" + Guid.NewGuid().ToString("N"));
    public PortableCliTests() => Directory.CreateDirectory(_root);
    public void Dispose() => Directory.Delete(_root, true);

    [Fact]
    public async Task Commands_ExposeHelpCapabilitiesErrorsAndCancellation()
    {
        var output = new StringWriter(); var error = new StringWriter();
        Assert.Equal(0, await ViewerCli.RunAsync(["--help"], output, error, TestContext.Current.CancellationToken));
        Assert.Contains("extract", output.ToString(), StringComparison.Ordinal);
        output.GetStringBuilder().Clear();
        Assert.Equal(0, await ViewerCli.RunAsync(["capabilities"], output, error, TestContext.Current.CancellationToken));
        using var json = JsonDocument.Parse(output.ToString());
        Assert.Equal(1, json.RootElement.GetProperty("SchemaVersion").GetInt32());
        var containers = json.RootElement.GetProperty("Containers").EnumerateArray().Select(item => item.GetString());
        Assert.Contains("NE (numeric resources)", containers);
        Assert.Contains("NE (named resources)", containers);
        Assert.Equal(2, await ViewerCli.RunAsync(["convert", _root], output, error, TestContext.Current.CancellationToken));
        Assert.Equal(2, await ViewerCli.RunAsync(["wat"], output, error, TestContext.Current.CancellationToken));
        Assert.Equal(130, await ViewerCli.RunAsync(["scan", _root], output, error, new CancellationToken(true)));
    }

    [Fact]
    public async Task ScanInspectExtract_PreserveOriginalLanguageAndRejectUnknownSelection()
    {
        var input = Path.Combine(_root, "source.dll");
        var first = new ResourceEntry(ResourceId.FromName("../TYPE"), ResourceId.FromName("NAME"), 0x409);
        await File.WriteAllBytesAsync(input, PeFixtures.Build([(first, [1, 2, 3]), (first with { LanguageId = 0x407 }, [4, 5])]), TestContext.Current.CancellationToken);
        var output = new StringWriter(); var error = new StringWriter();
        Assert.Equal(0, await ViewerCli.RunAsync(["scan", input, "--json"], output, error, TestContext.Current.CancellationToken));
        using var scanned = JsonDocument.Parse(output.ToString());
        var id = scanned.RootElement[0].GetProperty("Id").GetString()!;
        output.GetStringBuilder().Clear();
        Assert.Equal(0, await ViewerCli.RunAsync(["inspect", input, "--id", id, "--json"], output, error, TestContext.Current.CancellationToken));
        using var inspected = JsonDocument.Parse(output.ToString());
        Assert.Equal(1, inspected.RootElement.GetArrayLength());
        var destination = Path.Combine(_root, "output");
        output.GetStringBuilder().Clear();
        Assert.Equal(0, await ViewerCli.RunAsync(["extract", input, "-o", destination, "--json"], output, error, TestContext.Current.CancellationToken));
        using var extracted = JsonDocument.Parse(output.ToString());
        var paths = extracted.RootElement.EnumerateArray().Select(e => e.GetProperty("OutputPath").GetString()!).ToArray();
        Assert.Equal(2, paths.Distinct(StringComparer.OrdinalIgnoreCase).Count());
        Assert.All(paths, p => Assert.StartsWith(Path.GetFullPath(destination), Path.GetFullPath(p), StringComparison.OrdinalIgnoreCase));
        Assert.Equal((string[])["010203", "0405"], paths.Select(p => Convert.ToHexString(File.ReadAllBytes(p))).Order().ToArray());
        Assert.Equal(1, await ViewerCli.RunAsync(["extract", input, "-o", destination], output, error, TestContext.Current.CancellationToken));
        Assert.Equal(0, await ViewerCli.RunAsync(["extract", input, "-o", destination, "--force"], output, error, TestContext.Current.CancellationToken));
        Assert.Equal(2, await ViewerCli.RunAsync(["inspect", input, "--id", "missing"], output, error, TestContext.Current.CancellationToken));
    }

    [Fact]
    public async Task Conversion_IgnoresCheckboxStatePreservesDuplicateFilenamesAndRefusesOverwrite()
    {
        var a = Directory.CreateDirectory(Path.Combine(_root, "a")).FullName;
        var b = Directory.CreateDirectory(Path.Combine(_root, "b")).FullName;
        HeaderFixtures.WriteWave(a, "sound.wav", 22050, 1, 8, 20);
        HeaderFixtures.WriteWave(b, "sound.wav", 11025, 1, 8, 30);
        var nodes = GameFolderScanner.Scan(_root, TestContext.Current.CancellationToken).Root.Descendants().Where(n => n.IsConvertible).ToArray();
        Assert.All(nodes, n => Assert.False(n.IsChecked));
        var converter = new BatchConverter(Path.Combine(_root, "output"));
        var options = new ConversionOptions(_root);
        var results = await converter.RunAsync(nodes, options, cancellationToken: TestContext.Current.CancellationToken);
        Assert.Equal(2, results.Count);
        Assert.All(results, r => Assert.True(r.Success, r.Message));
        Assert.Equal(2, results.Select(r => r.OutputPath).Distinct().Count());
        foreach (var result in results) Assert.Equal(await File.ReadAllBytesAsync(result.Source.FilePath, TestContext.Current.CancellationToken), await File.ReadAllBytesAsync(result.OutputPath!, TestContext.Current.CancellationToken));
        Assert.All(await converter.RunAsync(nodes, options, cancellationToken: TestContext.Current.CancellationToken), r => Assert.False(r.Success));
        Assert.All(await converter.RunAsync(nodes, options with { Overwrite = true }, cancellationToken: TestContext.Current.CancellationToken), r => Assert.True(r.Success));
    }

    [Fact]
    public async Task ConvertNamedText_KeepsLanguageContentsSeparate()
    {
        var input = Path.Combine(_root, "text.dll");
        var identity = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromName("CREDITS"), 0x409);
        await File.WriteAllBytesAsync(input, PeFixtures.Build([(identity, Encoding.ASCII.GetBytes("The quick brown fox jumps over a lazy dog.")),
            (identity with { LanguageId = 0x407 }, Encoding.ASCII.GetBytes("Another meaningful description for testing resource text."))]), TestContext.Current.CancellationToken);
        var output = new StringWriter();
        Assert.Equal(0, await ViewerCli.RunAsync(["convert", input, "-o", Path.Combine(_root, "converted"), "--json"], output, new StringWriter(), TestContext.Current.CancellationToken));
        using var result = JsonDocument.Parse(output.ToString());
        var contents = result.RootElement.EnumerateArray().Select(e => File.ReadAllText(e.GetProperty("OutputPath").GetString()!)).ToArray();
        Assert.Equal(2, contents.Distinct().Count());
        Assert.Contains(contents, s => s.Contains("quick brown fox", StringComparison.Ordinal));
        Assert.Contains(contents, s => s.Contains("meaningful description", StringComparison.Ordinal));
    }
}
