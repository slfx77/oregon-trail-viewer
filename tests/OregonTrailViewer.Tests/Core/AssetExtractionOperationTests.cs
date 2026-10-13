using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Operations;
using Slfx77.Multitool.Core.Operations;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks registered extraction against original bytes, output paths, overwrite rules and source ownership.</summary>
public sealed class AssetExtractionOperationTests : IDisposable
{
    private static readonly TimeSpan Deadline = TimeSpan.FromSeconds(30);
    private static readonly byte[] ExistingBytes = [91, 92, 93];
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvExtractOperation-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates private source and output directories for both extraction entry points.</summary>
    public AssetExtractionOperationTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes the fixture tree after extraction jobs and borrowed source leases have retired.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Named and numeric identities and both language variants preserve their exact payloads and original paths.</summary>
    [Fact]
    public async Task ResourceNamesAndLanguagesKeepOriginalBytesAndOutputPaths()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "resources.dll");
        var numeric = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        var german = numeric with { LanguageId = 0x407 };
        var named = new ResourceEntry(ResourceId.FromName("DATA"), ResourceId.FromName("0x0007"), 0x409);
        (ResourceEntry Entry, byte[] Bytes, string Suffix)[] originals = [
            (numeric, [1, 2, 3], Path.Combine("0x000A-id", "0x0007-id", "0409.bin")),
            (german, [4, 5], Path.Combine("0x000A-id", "0x0007-id", "0407.bin")),
            (named, [6, 7, 8, 9], Path.Combine("DATA-name", "0x0007-name", "0409.bin"))
        ];
        await File.WriteAllBytesAsync(path, PeFixtures.Build(originals.Select(item => (item.Entry, item.Bytes)).ToArray()), token);
        var catalog = AssetCatalog.Scan(path, token);
        var outputRoot = Path.Combine(_root, "registered");
        var outputs = new HashSet<string>(StringComparer.Ordinal);

        foreach (var original in originals)
        {
            var entry = Assert.Single(catalog, item => item.Resource == original.Entry);
            var request = new AssetExtractionRequest(entry, _root, outputRoot);
            Assert.Same(entry, request.Entry);
            var output = await ExecuteAndCompareAsync(request);
            Assert.EndsWith(original.Suffix, output, StringComparison.Ordinal);
            Assert.Equal(original.Bytes, await File.ReadAllBytesAsync(output, token));
            Assert.True(outputs.Add(output));
        }
        Assert.Equal(3, Directory.GetFiles(outputRoot, "*", SearchOption.AllDirectories).Length);
    }

    /// <summary>Absolute request paths retain separate original files with the same display filename in different folders.</summary>
    [Fact]
    public async Task SameFilenamesInDifferentFoldersRemainDistinct()
    {
        var token = TestContext.Current.CancellationToken;
        var firstRoot = Directory.CreateDirectory(Path.Combine(_root, "first")).FullName;
        var secondRoot = Directory.CreateDirectory(Path.Combine(_root, "second")).FullName;
        var firstPath = HeaderFixtures.WriteWave(firstRoot, "sound.wav", 22050, 1, 8, 20);
        var secondPath = HeaderFixtures.WriteWave(secondRoot, "sound.wav", 11025, 1, 8, 30);
        var first = Assert.Single(AssetCatalog.Scan(firstPath, token));
        var second = Assert.Single(AssetCatalog.Scan(secondPath, token));
        var relativeRoot = Path.GetRelativePath(Environment.CurrentDirectory, _root);
        var request = new AssetExtractionRequest(first, relativeRoot, Path.Combine(relativeRoot, "registered"));
        Assert.Same(first, request.Entry);
        Assert.Equal(_root, request.SourceRoot);
        Assert.Equal(Path.Combine(_root, "registered"), request.OutputRoot);
        Assert.False(request.Overwrite);

        var firstOutput = await ExecuteAndCompareAsync(request);
        var secondOutput = await ExecuteAndCompareAsync(new AssetExtractionRequest(second, _root, request.OutputRoot));

        Assert.NotEqual(firstOutput, secondOutput);
        Assert.Equal("first", Path.GetRelativePath(request.OutputRoot, firstOutput).Split(Path.DirectorySeparatorChar)[0]);
        Assert.Equal("second", Path.GetRelativePath(request.OutputRoot, secondOutput).Split(Path.DirectorySeparatorChar)[0]);
        Assert.Equal("original.wav", Path.GetFileName(firstOutput));
        Assert.Equal("original.wav", Path.GetFileName(secondOutput));
        Assert.Equal(await File.ReadAllBytesAsync(firstPath, token), await File.ReadAllBytesAsync(firstOutput, token));
        Assert.Equal(await File.ReadAllBytesAsync(secondPath, token), await File.ReadAllBytesAsync(secondOutput, token));
    }

    /// <summary>A denied overwrite retains preexisting bytes, while explicit overwrite replaces them without changing the path.</summary>
    [Fact]
    public async Task OverwritePolicyPreservesOrReplacesTheExistingOutput()
    {
        var token = TestContext.Current.CancellationToken;
        var path = HeaderFixtures.WriteWave(_root, "sound.wav", 22050, 1, 8, 20);
        var entry = Assert.Single(AssetCatalog.Scan(path, token));
        var request = new AssetExtractionRequest(entry, _root, Path.Combine(_root, "registered"));
        var output = await ExecuteAndCompareAsync(request);
        var baselineRoot = Path.Combine(_root, "existing");
        var baselineOutput = Path.Combine(baselineRoot, Path.GetRelativePath(request.OutputRoot, output));
        await File.WriteAllBytesAsync(output, ExistingBytes, token);
        await File.WriteAllBytesAsync(baselineOutput, ExistingBytes, token);

        Assert.Throws<IOException>(() => AssetExtractor.Extract(entry, _root, baselineRoot, cancellationToken: token));
        await Assert.ThrowsAsync<IOException>(() => new OregonOperations().ExecuteAsync(request, token));
        Assert.Equal(ExistingBytes, await File.ReadAllBytesAsync(output, token));
        Assert.Equal(ExistingBytes, await File.ReadAllBytesAsync(baselineOutput, token));
        Assert.Empty(Directory.GetFiles(request.OutputRoot, "*.tmp", SearchOption.AllDirectories));

        var replacement = new AssetExtractionRequest(entry, _root, request.OutputRoot, overwrite: true);
        Assert.True(replacement.Overwrite);
        Assert.Equal(output, await ExecuteAndCompareAsync(replacement));
        Assert.Equal(await File.ReadAllBytesAsync(path, token), await File.ReadAllBytesAsync(output, token));
    }

    /// <summary>A caller canceled before admission gets its own token back and no output directory or temporary payload.</summary>
    [Fact]
    public async Task PreCanceledExtractionCreatesNoOutput()
    {
        var token = TestContext.Current.CancellationToken;
        var path = HeaderFixtures.WriteWave(_root, "sound.wav", 22050, 1, 8, 20);
        var entry = Assert.Single(AssetCatalog.Scan(path, token));
        var request = new AssetExtractionRequest(entry, _root, Path.Combine(_root, "registered"));
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        await cancellation.CancelAsync();

        var failure = await Assert.ThrowsAnyAsync<OperationCanceledException>(() =>
            new OregonOperations().ExecuteAsync(request, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.False(Directory.Exists(request.OutputRoot));
    }

    /// <summary>The real extraction job keeps its admitted source alive across navigation and releases it on either terminal path.</summary>
    /// <param name="cancelJob">Whether to cancel the independent job before allowing extraction to start.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task OwnedJobRetainsOriginalSourceAcrossReplacement(bool cancelJob)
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
        var entry = Assert.Single(content.Catalog);
        var request = new AssetExtractionRequest(entry, oldRoot, Path.Combine(_root, "registered"));
        var entered = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        using var release = new ManualResetEventSlim();
        var plan = new SequentialOperationRequest<AssetExtractionRequest, string>([request], starting: (_, _) =>
        {
            entered.TrySetResult();
            if (!release.Wait(Deadline, token)) throw new TimeoutException("The test did not release the extraction job.");
        });
        await using var jobs = new OwnedSequentialJob<AssetExtractionRequest, string>(new OregonOperations());
        var run = Task.Run(() => jobs.RunAsync(plan, lease, token), token);
        try
        {
            await entered.Task.WaitAsync(Deadline, token);
            await workspace.OpenAsync(newRoot, cancellationToken: token);
            Assert.True(snapshot.CancellationToken.IsCancellationRequested);
            Assert.False(workspace.Session.IsCurrent(snapshot));
            Assert.Same(content, await source.LoadAsync(token));
            Assert.False(run.IsCompleted);
            if (cancelJob) jobs.Cancel();
        }
        finally
        {
            release.Set();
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
            var result = Assert.Single(outcome.Results);
            Assert.Same(request, result.Input);
            Assert.Equal(await File.ReadAllBytesAsync(oldPath, token), await File.ReadAllBytesAsync(result.Result, token));
        }
    }

    /// <summary>Compares the registered result path and exact bytes with an independent call to the unchanged extractor.</summary>
    /// <param name="request">The admitted original identity, paths and overwrite policy.</param>
    /// <returns>The registered operation's output path for independent fixture assertions.</returns>
    private async Task<string> ExecuteAndCompareAsync(AssetExtractionRequest request)
    {
        var token = TestContext.Current.CancellationToken;
        var baselineRoot = Path.Combine(_root, "existing");
        var expected = AssetExtractor.Extract(request.Entry, request.SourceRoot, baselineRoot, request.Overwrite, token);
        var actual = await new OregonOperations().ExecuteAsync(request, token);
        Assert.Equal(Path.Combine(request.OutputRoot, Path.GetRelativePath(baselineRoot, expected)), actual);
        Assert.Equal(await File.ReadAllBytesAsync(expected, token), await File.ReadAllBytesAsync(actual, token));
        return actual;
    }
}
