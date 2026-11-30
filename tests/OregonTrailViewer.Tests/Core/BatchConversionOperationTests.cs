using System.Text;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Operations;
using Slfx77.Multitool.Core.Operations;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks the registered whole-batch adapter against original outputs and retained source ownership.</summary>
public sealed class BatchConversionOperationTests : IDisposable
{
    private static readonly TimeSpan Deadline = TimeSpan.FromSeconds(30);
    private static readonly string[] EnglishRows = ["block_id,string_id,value", "1,0,English first", "2,16,English second"];
    private static readonly string[] GermanRows = ["block_id,string_id,value", "1,0,Deutsch zuerst", "2,16,Deutsch danach"];
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvBatchOperation-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates a private directory for sources and both independently executed output trees.</summary>
    public BatchConversionOperationTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes the private fixture tree after every job and source lease has retired.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Two blocks remain in one CSV per language when dispatched through the registered operation.</summary>
    [Fact]
    public async Task StringBlocksStayCombinedPerSourceAndLanguage()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "strings.dll");
        var first = new ResourceEntry(ResourceId.FromId(PeResources.RtString), ResourceId.FromId(1), 0x409);
        var second = first with { Name = ResourceId.FromId(2) };
        await File.WriteAllBytesAsync(path, PeFixtures.Build([
            (first, StringBlock("English first")), (second, StringBlock("English second")),
            (first with { LanguageId = 0x407 }, StringBlock("Deutsch zuerst")),
            (second with { LanguageId = 0x407 }, StringBlock("Deutsch danach"))
        ]), token);
        ScanNode[] selected = [StringNode(path, 2, 0x409), StringNode(path, 1, 0x407),
            StringNode(path, 1, 0x409), StringNode(path, 2, 0x407)];
        var request = new BatchConversionRequest(selected, Path.Combine(_root, "registered"), new ConversionOptions(_root));

        var results = await ExecuteAndCompareAsync(request);

        Assert.Equal(4, results.Count);
        Assert.All(results, result => Assert.True(result.Success, result.Message));
        var english = results.Where(result => result.Source.ResourceLanguageId == 0x409).ToArray();
        var german = results.Where(result => result.Source.ResourceLanguageId == 0x407).ToArray();
        var englishPath = Assert.Single(english.Select(result => result.OutputPath).Distinct());
        var germanPath = Assert.Single(german.Select(result => result.OutputPath).Distinct());
        Assert.NotEqual(englishPath, germanPath);
        Assert.Equal(EnglishRows, await File.ReadAllLinesAsync(englishPath!, token));
        Assert.Equal(GermanRows, await File.ReadAllLinesAsync(germanPath!, token));
        Assert.Equal(2, Directory.GetFiles(request.OutputRoot, "strings.dll.csv", SearchOption.AllDirectories).Length);
        var manifests = Directory.GetFiles(request.OutputRoot, "manifest_strings.dll.csv", SearchOption.AllDirectories);
        Assert.Equal(2, manifests.Length);
        foreach (var manifest in manifests)
            Assert.Equal("resource_id,slug,category,status,dimensions,size_bytes",
                Assert.Single(await File.ReadAllLinesAsync(manifest, token)));
    }

    /// <summary>Captured membership ignores later list and checkbox changes while retaining converter deduplication and paths.</summary>
    [Fact]
    public async Task SnapshotKeepsOriginalReferencesAndDistinctFolders()
    {
        var token = TestContext.Current.CancellationToken;
        var firstRoot = Directory.CreateDirectory(Path.Combine(_root, "first")).FullName;
        var secondRoot = Directory.CreateDirectory(Path.Combine(_root, "second")).FullName;
        var first = WaveNode(HeaderFixtures.WriteWave(firstRoot, "sound.wav", 22050, 1, 8, 20));
        var second = WaveNode(HeaderFixtures.WriteWave(secondRoot, "sound.wav", 11025, 1, 8, 30));
        var later = WaveNode(HeaderFixtures.WriteWave(_root, "later.wav", 8000, 1, 8, 10));
        first.IsChecked = second.IsChecked = true;
        var selected = new List<ScanNode> { first, first, second };
        var relativeRoot = Path.GetRelativePath(Environment.CurrentDirectory, _root);
        var options = new ConversionOptions(relativeRoot, Overwrite: true);
        var request = new BatchConversionRequest(selected, Path.Combine(relativeRoot, "registered"), options);
        selected.Clear();
        selected.Add(later);
        first.IsChecked = second.IsChecked = false;
        later.IsChecked = true;

        Assert.Collection(request.Selected, node => Assert.Same(first, node), node => Assert.Same(first, node),
            node => Assert.Same(second, node));
        Assert.NotSame(options, request.Options);
        Assert.Equal(_root, request.Options.SourceRoot);
        Assert.Equal(Path.Combine(_root, "registered"), request.OutputRoot);
        Assert.True(request.Options.Overwrite);
        var results = await ExecuteAndCompareAsync(request);

        Assert.Collection(results, result => Assert.Same(first, result.Source), result => Assert.Same(second, result.Source));
        Assert.All(results, result => Assert.True(result.Success, result.Message));
        Assert.NotEqual(results[0].OutputPath, results[1].OutputPath);
        Assert.Equal("first", Path.GetRelativePath(request.OutputRoot, results[0].OutputPath!).Split(Path.DirectorySeparatorChar)[0]);
        Assert.Equal("second", Path.GetRelativePath(request.OutputRoot, results[1].OutputPath!).Split(Path.DirectorySeparatorChar)[0]);
        foreach (var result in results)
            Assert.Equal(await File.ReadAllBytesAsync(result.Source.FilePath, token), await File.ReadAllBytesAsync(result.OutputPath!, token));
        Assert.Equal(2, Directory.GetFiles(request.OutputRoot, "*.wav", SearchOption.AllDirectories).Length);
    }

    /// <summary>An expected bad item stays a failure result while the next original item still publishes its output.</summary>
    [Fact]
    public async Task ExpectedItemFailurePreservesSuccessfulOutputs()
    {
        var token = TestContext.Current.CancellationToken;
        var missing = WaveNode(Path.Combine(_root, "missing.wav"));
        var valid = WaveNode(HeaderFixtures.WriteWave(_root, "valid.wav", 22050, 1, 8, 20));
        var request = new BatchConversionRequest([missing, valid], Path.Combine(_root, "registered"), new ConversionOptions(_root));

        var results = await ExecuteAndCompareAsync(request);

        Assert.Equal(2, results.Count);
        Assert.Same(missing, results[0].Source);
        Assert.False(results[0].Success);
        Assert.Null(results[0].OutputPath);
        Assert.NotEmpty(results[0].Message!);
        Assert.Same(valid, results[1].Source);
        Assert.True(results[1].Success, results[1].Message);
        Assert.Equal(await File.ReadAllBytesAsync(valid.FilePath, token), await File.ReadAllBytesAsync(results[1].OutputPath!, token));
    }

    /// <summary>Source replacement cannot cancel or dispose an admitted job's source; its own retirement releases the lease.</summary>
    /// <param name="cancelJob">Whether the independent job lifetime is explicitly canceled before conversion resumes.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task OwnedJobRetainsOriginalSourceUntilCompletionOrItsOwnCancellation(bool cancelJob)
    {
        var token = TestContext.Current.CancellationToken;
        var oldRoot = Directory.CreateDirectory(Path.Combine(_root, "old")).FullName;
        var newRoot = Directory.CreateDirectory(Path.Combine(_root, "new")).FullName;
        var oldPath = HeaderFixtures.WriteWave(oldRoot, "sound.wav", 22050, 1, 8, 20);
        HeaderFixtures.WriteWave(newRoot, "sound.wav", 11025, 1, 8, 30);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(oldRoot, cancellationToken: token);
        await using var lease = workspace.Session.AcquireCurrent()!;
        var snapshot = lease.Snapshot;
        var source = (OregonAssetSource)snapshot.Source;
        var content = await source.LoadAsync(token);
        var node = Assert.Single(content.Scan.Root.Descendants(), item => item.IsConvertible);
        using var progress = new BatchConversionTestProgress(token);
        var request = new BatchConversionRequest([node], Path.Combine(_root, "registered"), new ConversionOptions(oldRoot), progress);
        Assert.Same(progress, request.Progress);
        await using var jobs = new OwnedSequentialJob<BatchConversionRequest, IReadOnlyList<ConversionResult>>(new OregonOperations());
        var run = jobs.RunAsync(new SequentialOperationRequest<BatchConversionRequest, IReadOnlyList<ConversionResult>>([request]), lease, token);
        try
        {
            await progress.Entered.WaitAsync(Deadline, token);
            await workspace.OpenAsync(newRoot, cancellationToken: token);
            Assert.True(snapshot.CancellationToken.IsCancellationRequested);
            Assert.False(workspace.Session.IsCurrent(snapshot));
            Assert.Same(content, await source.LoadAsync(token));
            Assert.False(run.IsCompleted);
            if (cancelJob) jobs.Cancel();
        }
        finally
        {
            progress.Release();
        }

        var outcome = await run.WaitAsync(Deadline, token);
        Assert.Equal(cancelJob ? OperationJobOutcome.Canceled : OperationJobOutcome.Completed, outcome.Outcome);
        Assert.Equal(cancelJob, outcome.CancellationRequested);
        Assert.Null(outcome.ExecutionFailure);
        Assert.Null(outcome.CancellationFailure);
        Assert.Null(outcome.CleanupFailure);
        Assert.Null(outcome.FailedInputOwner);
        Assert.Throws<ObjectDisposedException>(() => { _ = source.LoadAsync(token); });
        if (cancelJob)
        {
            Assert.Empty(outcome.Results);
            Assert.False(Directory.Exists(request.OutputRoot));
        }
        else
        {
            var item = Assert.Single(outcome.Results);
            Assert.Same(request, item.Input);
            var result = Assert.Single(item.Result);
            Assert.Same(node, result.Source);
            Assert.True(result.Success, result.Message);
            Assert.Equal(await File.ReadAllBytesAsync(oldPath, token), await File.ReadAllBytesAsync(result.OutputPath!, token));
        }
    }

    /// <summary>The registered adapter renders exactly the existing converter's PCM with an explicit synthetic SF2 bank.</summary>
    [Fact]
    public async Task ExplicitSoundFontProducesOriginalConverterBytes()
    {
        using var fixture = new MidiPlaybackFixture();
        var options = new ConversionOptions(Path.GetDirectoryName(fixture.MidiPath)!, Midi: new MidiRenderOptions(SoundFontPath: fixture.BankPath));
        var node = new ScanNode(NodeKind.LooseMid, "prepared.mid", fixture.MidiPath);
        var request = new BatchConversionRequest([node], Path.Combine(_root, "registered"), options);

        var result = Assert.Single(await ExecuteAndCompareAsync(request));

        Assert.Same(options.Midi, request.Options.Midi);
        Assert.True(result.Success, result.Message);
        Assert.True(new FileInfo(result.OutputPath!).Length > 44);
    }

    /// <summary>An explicit unavailable DLS remains the selected bank and produces the existing expected failure.</summary>
    [Fact]
    public async Task ExplicitDlsFailureIsForwardedWithoutDefaultBankFallback()
    {
        using var fixture = new MidiPlaybackFixture();
        var bank = Path.Combine(_root, "selected-missing-bank.dls");
        var options = new ConversionOptions(Path.GetDirectoryName(fixture.MidiPath)!, Midi: new MidiRenderOptions(DlsPath: bank));
        var request = new BatchConversionRequest([new ScanNode(NodeKind.LooseMid, "prepared.mid", fixture.MidiPath)],
            Path.Combine(_root, "registered"), options);

        var result = Assert.Single(await ExecuteAndCompareAsync(request));

        Assert.False(result.Success);
        Assert.Null(result.OutputPath);
        Assert.Contains(Path.GetFileName(bank), result.Message!, StringComparison.Ordinal);
        Assert.False(Directory.Exists(request.OutputRoot));
    }

    /// <summary>Runs the unchanged converter separately and compares source identity, failures, output names and exact payloads.</summary>
    /// <param name="request">The captured operation under test.</param>
    /// <returns>The registered operation's results for independent fixture assertions.</returns>
    private async Task<IReadOnlyList<ConversionResult>> ExecuteAndCompareAsync(BatchConversionRequest request)
    {
        var token = TestContext.Current.CancellationToken;
        var baselineRoot = Path.Combine(_root, "existing");
        var expected = await new BatchConverter(baselineRoot).RunAsync(request.Selected, request.Options, cancellationToken: token);
        var actual = await new OregonOperations().ExecuteAsync(request, token);
        Assert.Equal(expected.Count, actual.Count);
        for (var index = 0; index < expected.Count; index++)
        {
            Assert.Same(expected[index].Source, actual[index].Source);
            Assert.Equal(expected[index].Success, actual[index].Success);
            Assert.Equal(expected[index].Message, actual[index].Message);
            if (expected[index].OutputPath is not { } expectedPath)
            {
                Assert.Null(actual[index].OutputPath);
                continue;
            }
            Assert.NotNull(actual[index].OutputPath);
            Assert.Equal(Path.GetRelativePath(baselineRoot, expectedPath), Path.GetRelativePath(request.OutputRoot, actual[index].OutputPath!));
            Assert.Equal(await File.ReadAllBytesAsync(expectedPath, token), await File.ReadAllBytesAsync(actual[index].OutputPath!, token));
        }
        return actual;
    }

    /// <summary>Builds an original WAVE node without deriving its checkbox state from conversion membership.</summary>
    /// <param name="path">The exact source file.</param>
    /// <returns>The borrowed conversion node.</returns>
    private static ScanNode WaveNode(string path) => new(NodeKind.LooseWav, Path.GetFileName(path), path);

    /// <summary>Identifies one numeric string block and language in the synthetic module.</summary>
    /// <param name="path">The original module path.</param>
    /// <param name="block">The numeric block identifier.</param>
    /// <param name="language">The exact resource language.</param>
    /// <returns>The original block node consumed by the converter.</returns>
    private static ScanNode StringNode(string path, int block, ushort language) => new(NodeKind.StringTable, "strings", path)
    {
        ResourceTypeId = PeResources.RtString,
        ResourceNameId = block,
        ResourceLanguageId = language,
        StringTableLayout = StringTableLayout.Utf16Block16
    };

    /// <summary>Encodes one nonempty UTF-16 slot and fifteen empty slots independently of the production string parser.</summary>
    /// <param name="value">The first slot's expected literal value.</param>
    /// <returns>A complete sixteen-slot string resource.</returns>
    private static byte[] StringBlock(string value)
    {
        using var bytes = new MemoryStream();
        using var writer = new BinaryWriter(bytes, Encoding.Unicode, leaveOpen: true);
        writer.Write((ushort)value.Length);
        writer.Write(Encoding.Unicode.GetBytes(value));
        for (var index = 1; index < 16; index++) writer.Write((ushort)0);
        return bytes.ToArray();
    }
}
