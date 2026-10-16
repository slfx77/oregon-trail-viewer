using System.Text;
using System.Text.Json;
using OregonTrailViewer.CLI;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises actual CLI operations against preloaded original sources after their paths change.</summary>
public sealed class PortableCliRetainedSourceTests : IDisposable
{
    private const string EnglishText = "The original English resource remains available after replacement of its module.";
    private const string GermanText = "The original German resource remains separate from the English resource after replacement.";
    private static readonly byte[] ReplacementModule = "A replacement file is not the originally cataloged module."u8.ToArray();
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvCliRetained-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates one private synthetic-input directory for this test instance.</summary>
    public PortableCliRetainedSourceTests() => Directory.CreateDirectory(_root);

    /// <summary>Both commands retain every original language variant after the primary module is replaced.</summary>
    /// <param name="command">Original-byte extraction or text conversion through the same registered operations as the GUI.</param>
    /// <returns>Completion after original resource contents and CLI source retirement are verified.</returns>
    [Theory]
    [InlineData("extract")]
    [InlineData("convert")]
    public async Task ModuleReplacementKeepsCapturedResourceLanguages(string command)
    {
        var token = TestContext.Current.CancellationToken;
        var input = Path.Combine(_root, "source.dll");
        var resource = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromName("CREDITS"), 0x409);
        await File.WriteAllBytesAsync(input, PeFixtures.Build(
            [(resource, Encoding.ASCII.GetBytes(EnglishText)),
                (resource with { LanguageId = 0x407 }, Encoding.ASCII.GetBytes(GermanText))]), token);
        var destination = Path.Combine(_root, "output");
        await using var source = new OregonAssetSource(input, destination);
        var content = await source.LoadAsync(token);
        Assert.Equal(2, content.Catalog.Count);
        File.Move(input, input + ".original");
        await File.WriteAllBytesAsync(input, ReplacementModule, token);
        using var output = new StringWriter();
        using var error = new StringWriter();

        var exitCode = await ViewerCli.RunAsync([command, input, "-o", destination, "--json"], output, error,
            (path, excludedDirectory) =>
            {
                Assert.Equal(input, path);
                Assert.Equal(destination, excludedDirectory);
                return source;
            }, token);

        Assert.Equal(0, exitCode);
        Assert.Equal(string.Empty, error.ToString());
        using var results = JsonDocument.Parse(output.ToString());
        var rows = results.RootElement.EnumerateArray().ToArray();
        Assert.Equal(2, rows.Length);
        foreach (var row in rows)
        {
            Assert.True(row.GetProperty("Success").GetBoolean());
            var identity = row.GetProperty("Id").GetString()!;
            var expected = identity.EndsWith("language=0409", StringComparison.Ordinal) ? EnglishText : GermanText;
            Assert.True(identity.EndsWith("language=0409", StringComparison.Ordinal) ||
                identity.EndsWith("language=0407", StringComparison.Ordinal));
            var text = await File.ReadAllTextAsync(row.GetProperty("OutputPath").GetString()!, token);
            if (command == "extract")
            {
                Assert.Equal(expected, text);
            }
            else
            {
                Assert.Contains(expected, text, StringComparison.Ordinal);
            }
        }
        AssertSourceRetired(source, token);
    }

    /// <summary>Removing a loose file's pathname neither changes its captured bytes nor recomputes its naming root.</summary>
    /// <param name="command">Original-byte extraction or WAVE conversion using retained loose handles.</param>
    /// <returns>Completion after the old bytes, stable identity and source retirement are verified.</returns>
    [Theory]
    [InlineData("extract")]
    [InlineData("convert")]
    public async Task LooseInputRemovalKeepsOriginalBytesAndNamingRoot(string command)
    {
        var token = TestContext.Current.CancellationToken;
        var input = HeaderFixtures.WriteWave(_root, "sound.wav", 22050, 1, 8, 20);
        var expected = await File.ReadAllBytesAsync(input, token);
        var destination = Path.Combine(_root, "output");
        await using var source = new OregonAssetSource(input, destination);
        var content = await source.LoadAsync(token);
        var identity = Assert.Single(content.Catalog).Id;
        File.Move(input, input + ".original");
        Assert.False(File.Exists(input));
        using var output = new StringWriter();
        using var error = new StringWriter();

        var exitCode = await ViewerCli.RunAsync([command, input, "-o", destination, "--json"], output, error,
            (_, _) => source, token);

        Assert.Equal(0, exitCode);
        Assert.Equal(string.Empty, error.ToString());
        using var results = JsonDocument.Parse(output.ToString());
        var row = Assert.Single(results.RootElement.EnumerateArray());
        Assert.True(row.GetProperty("Success").GetBoolean());
        Assert.Equal(identity, row.GetProperty("Id").GetString());
        Assert.Equal(expected, await File.ReadAllBytesAsync(row.GetProperty("OutputPath").GetString()!, token));
        AssertSourceRetired(source, token);
    }

    /// <summary>The public command still omits an existing output subtree when creating its retained source.</summary>
    /// <returns>Completion after only the original input is converted and existing output bytes remain unchanged.</returns>
    [Fact]
    public async Task ConversionExcludesExistingOutputSubtree()
    {
        var token = TestContext.Current.CancellationToken;
        var input = HeaderFixtures.WriteWave(_root, "source.wav", 22050, 1, 8, 20);
        var destination = Directory.CreateDirectory(Path.Combine(_root, "output")).FullName;
        var existing = HeaderFixtures.WriteWave(destination, "existing.wav", 11025, 1, 8, 30);
        var expected = await File.ReadAllBytesAsync(existing, token);
        using var output = new StringWriter();
        using var error = new StringWriter();

        Assert.Equal(0, await ViewerCli.RunAsync(["convert", _root, "-o", destination, "--json"], output, error, token));

        Assert.Equal(string.Empty, error.ToString());
        using var results = JsonDocument.Parse(output.ToString());
        var row = Assert.Single(results.RootElement.EnumerateArray());
        Assert.True(row.GetProperty("Success").GetBoolean());
        Assert.Equal(AssetCatalog.Identity(_root, input, null), row.GetProperty("Id").GetString());
        Assert.Equal(expected, await File.ReadAllBytesAsync(existing, token));
    }

    /// <summary>Requires command retirement to close source admission after all output has been serialized.</summary>
    /// <param name="source">The exact source transferred to the CLI command.</param>
    /// <param name="token">The active test token, separate from the already retired source.</param>
    private static void AssertSourceRetired(OregonAssetSource source, CancellationToken token)
    {
        Assert.Throws<ObjectDisposedException>(() => { _ = source.LoadAsync(token); });
    }

    /// <summary>Removes only this test instance's synthetic input and output files after source disposal.</summary>
    public void Dispose() => Directory.Delete(_root, true);
}
