using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Operations;
using OregonTrailViewer.Core.Presentation;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks retained conversion outcomes against original resource identity and output policy.</summary>
public sealed class ConversionResultPreparationTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvConversionResults-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates a private output fixture root.</summary>
    public ConversionResultPreparationTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes only the test's temporary files after conversion has finished.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Same-labeled resources and shared outputs remain separate, including named identifiers and languages.</summary>
    [Fact]
    public void ResourceIdentityAndErrorsSurviveResultAndSourceChanges()
    {
        var path = Path.Combine(_root, "missing module.dll");
        var numeric = new ScanNode(NodeKind.StringTable, "same", path)
            { ResourceTypeId = 6, ResourceNameId = 12, ResourceLanguageId = 0x409 };
        var named = new ScanNode(NodeKind.StringTable, "same", path)
            { ResourceTypeId = 6, ResourceNameId = 12, ResourceNameString = "12", ResourceLanguageId = 0x409 };
        var neutral = new ScanNode(NodeKind.StringTable, "same", path)
            { ResourceTypeId = 6, ResourceNameId = 12, ResourceLanguageId = 0 };
        var output = Path.Combine(_root, "output.csv");
        const string error = "Exact error {0}\r\nsecond line";
        var results = new List<ConversionResult>
            { ConversionResult.Ok(numeric, output), ConversionResult.Ok(named, output), ConversionResult.Fail(neutral, error) };
        var request = new BatchConversionRequest([numeric, named, neutral], _root, new ConversionOptions(_root));

        var rows = ConversionResultPreparation.Create(request, results, TestContext.Current.CancellationToken);
        results.Clear();
        numeric.ResourceLanguageId = 0x407;
        named.Detail = "changed";
        neutral.IsChecked = true;

        Assert.Equal(3, rows.Count);
        Assert.Equal("missing%20module.dll#type=id:0006&name=id:000c&language=0409", rows[0].Identity);
        Assert.Equal("missing%20module.dll#type=id:0006&name=name:12&language=0409", rows[1].Identity);
        Assert.Equal("missing%20module.dll#type=id:0006&name=id:000c&language=0000", rows[2].Identity);
        Assert.All(rows, row => Assert.Equal("missing module.dll", row.RelativePath));
        Assert.True(rows[0].Success);
        Assert.True(rows[1].Success);
        Assert.Equal(output, rows[0].OutputPath);
        Assert.Equal(output, rows[1].OutputPath);
        Assert.False(rows[2].Success);
        Assert.Null(rows[2].OutputPath);
        Assert.Equal(error, rows[2].Message);
        Assert.False(File.Exists(path));
    }

    /// <summary>Existing outputs survive by default; a captured overwrite option permits replacement without masking failed items.</summary>
    /// <param name="overwrite">Whether the admitted job explicitly permits replacing an existing output.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task CapturedOverwritePolicyAndPartialFailuresRemainVisible(bool overwrite)
    {
        var token = TestContext.Current.CancellationToken;
        var source = HeaderFixtures.WriteWave(_root, "sound.wav", 22050, 1, 8, 20);
        var node = new ScanNode(NodeKind.LooseWav, "sound.wav", source);
        var missing = new ScanNode(NodeKind.LooseWav, "missing.wav", Path.Combine(_root, "missing.wav"));
        var outputRoot = Path.Combine(_root, "out");
        var operation = new OregonOperations();
        var initial = await operation.ExecuteAsync(new BatchConversionRequest([node], outputRoot, new ConversionOptions(_root)), token);
        var published = Assert.Single(initial);
        Assert.True(published.Success, published.Message);
        var original = await File.ReadAllBytesAsync(published.OutputPath!, token);
        HeaderFixtures.WriteWave(_root, "sound.wav", 11025, 1, 8, 30);
        var replacement = await File.ReadAllBytesAsync(source, token);
        Assert.NotEqual(original.Length, replacement.Length);
        var options = new ConversionOptions(_root, overwrite);
        var request = new BatchConversionRequest([missing, node], outputRoot, options);
        options = options with { Overwrite = !overwrite };

        var results = await operation.ExecuteAsync(request, token);
        var rows = ConversionResultPreparation.Create(request, results, token);

        Assert.NotEqual(options.Overwrite, request.Options.Overwrite);
        Assert.Collection(rows,
            row => { Assert.Equal("missing.wav", row.Identity); Assert.False(row.Success); Assert.NotEmpty(row.Message!); },
            row => { Assert.Equal("sound.wav", row.Identity); Assert.Equal(overwrite, row.Success); });
        Assert.Equal(overwrite ? replacement : original, await File.ReadAllBytesAsync(published.OutputPath!, token));
        Assert.Equal(overwrite ? published.OutputPath : null, rows[1].OutputPath);
        Assert.Equal(results[1].Message, rows[1].Message);
    }
}
