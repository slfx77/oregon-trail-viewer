using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Operations;
using Slfx77.Multitool.Core.Operations;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks recoverable original extraction through the registered operation and Shared job ownership.</summary>
public sealed class AssetExtractionBatchTests : IDisposable
{
    private static readonly TimeSpan Deadline = TimeSpan.FromSeconds(30);
    private static readonly byte[] FirstBytes = [1, 3, 5, 7];
    private static readonly byte[] SecondBytes = [2, 4, 6, 8, 10];
    private static readonly byte[] ExistingBytes = [91, 92, 93];
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvExtractBatch-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates a private fixture tree for source originals and published outputs.</summary>
    public AssetExtractionBatchTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes only the private fixture after admitted jobs and leases have drained.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>A missing first original records its failure while the next exact catalog entry still publishes unchanged bytes.</summary>
    [Fact]
    public async Task MissingFirstItemPreservesLaterSuccessAndOriginalRequestIdentity()
    {
        var token = TestContext.Current.CancellationToken;
        var missing = CreateEntry("missing.bin", FirstBytes);
        var valid = CreateEntry("valid.bin", SecondBytes);
        File.Delete(missing.SourcePath);
        var outputRoot = Path.Combine(_root, "output");
        var first = new AssetExtractionRequest(missing, _root, outputRoot);
        var second = new AssetExtractionRequest(valid, _root, outputRoot);
        await using var jobs = CreateJobs();

        var outcome = await jobs.RunAsync(
            new SequentialOperationRequest<AssetExtractionRequest, OperationAttempt<string>>([first, second]),
            cancellationToken: token).WaitAsync(Deadline, token);

        AssertCleanOutcome(outcome, OperationJobOutcome.Completed);
        Assert.Collection(outcome.Results,
            item => { Assert.Equal(0, item.Index); Assert.Same(first, item.Input); Assert.Same(missing, item.Input.Entry); },
            item => { Assert.Equal(1, item.Index); Assert.Same(second, item.Input); Assert.Same(valid, item.Input.Entry); });
        var failed = outcome.Results[0].Result;
        Assert.False(failed.IsSuccess);
        Assert.IsType<FileNotFoundException>(failed.Failure);
        Assert.Null(failed.Value);
        var succeeded = outcome.Results[1].Result;
        Assert.True(succeeded.IsSuccess);
        Assert.Null(succeeded.Failure);
        Assert.Equal(SecondBytes, await File.ReadAllBytesAsync(succeeded.Value!, token));
        Assert.Equal(SecondBytes, await File.ReadAllBytesAsync(valid.SourcePath, token));
        Assert.Equal(succeeded.Value, Assert.Single(Directory.GetFiles(outputRoot, "*", SearchOption.AllDirectories)));
    }

    /// <summary>Collision recovery and explicit overwrite retain the source and allow the next item to complete.</summary>
    /// <param name="overwrite">Whether the admitted batch explicitly permits replacing an existing output.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task ExistingOutputPolicyDoesNotChangeOriginalsOrStopLaterItems(bool overwrite)
    {
        var token = TestContext.Current.CancellationToken;
        var firstEntry = CreateEntry("first.bin", FirstBytes);
        var secondEntry = CreateEntry("second.bin", SecondBytes);
        var outputRoot = Path.Combine(_root, "output");
        var initial = new AssetExtractionRequest(firstEntry, _root, outputRoot);
        var existing = await new OregonOperations().ExecuteAsync(initial, token);
        await File.WriteAllBytesAsync(existing, ExistingBytes, token);
        var first = new AssetExtractionRequest(firstEntry, _root, outputRoot, overwrite);
        var second = new AssetExtractionRequest(secondEntry, _root, outputRoot, overwrite);
        await using var jobs = CreateJobs();

        var outcome = await jobs.RunAsync(
            new SequentialOperationRequest<AssetExtractionRequest, OperationAttempt<string>>([first, second]),
            cancellationToken: token).WaitAsync(Deadline, token);

        AssertCleanOutcome(outcome, OperationJobOutcome.Completed);
        Assert.Collection(outcome.Results, item => Assert.Same(first, item.Input), item => Assert.Same(second, item.Input));
        Assert.Equal(overwrite, first.Overwrite);
        Assert.Equal(overwrite, outcome.Results[0].Result.IsSuccess);
        if (overwrite)
        {
            Assert.Equal(existing, outcome.Results[0].Result.Value);
            Assert.Null(outcome.Results[0].Result.Failure);
        }
        else
        {
            Assert.IsType<IOException>(outcome.Results[0].Result.Failure);
            Assert.Null(outcome.Results[0].Result.Value);
        }
        Assert.True(outcome.Results[1].Result.IsSuccess);
        Assert.Equal(overwrite ? FirstBytes : ExistingBytes, await File.ReadAllBytesAsync(existing, token));
        Assert.Equal(SecondBytes, await File.ReadAllBytesAsync(outcome.Results[1].Result.Value!, token));
        Assert.Equal(FirstBytes, await File.ReadAllBytesAsync(firstEntry.SourcePath, token));
        Assert.Equal(SecondBytes, await File.ReadAllBytesAsync(secondEntry.SourcePath, token));
        Assert.Equal(2, Directory.GetFiles(outputRoot, "*", SearchOption.AllDirectories).Length);
        Assert.Empty(Directory.GetFiles(outputRoot, "*.tmp", SearchOption.AllDirectories));
    }

    /// <summary>Canceling at the first committed completion retains that result and prevents every later extraction.</summary>
    [Fact]
    public async Task CancellationRetainsFirstCommittedResultWithoutLaterOutputs()
    {
        var token = TestContext.Current.CancellationToken;
        var firstEntry = CreateEntry("first.bin", FirstBytes);
        var secondEntry = CreateEntry("second.bin", SecondBytes);
        var thirdEntry = CreateEntry("third.bin", ExistingBytes);
        var outputRoot = Path.Combine(_root, "output");
        var first = new AssetExtractionRequest(firstEntry, _root, outputRoot);
        var second = new AssetExtractionRequest(secondEntry, _root, outputRoot);
        var third = new AssetExtractionRequest(thirdEntry, _root, outputRoot);
        var started = new List<AssetExtractionRequest>();
        await using var jobs = CreateJobs();
        var plan = new SequentialOperationRequest<AssetExtractionRequest, OperationAttempt<string>>(
            [first, second, third], starting: (_, request) => started.Add(request), completed: item =>
            {
                if (item.Index == 0) jobs.Cancel();
            });

        var outcome = await jobs.RunAsync(plan, cancellationToken: token).WaitAsync(Deadline, token);

        AssertCleanOutcome(outcome, OperationJobOutcome.Canceled);
        Assert.True(outcome.CancellationRequested);
        Assert.Same(first, Assert.Single(started));
        var retained = Assert.Single(outcome.Results);
        Assert.Same(first, retained.Input);
        Assert.True(retained.Result.IsSuccess);
        Assert.Null(retained.Result.Failure);
        Assert.Equal(FirstBytes, await File.ReadAllBytesAsync(retained.Result.Value!, token));
        Assert.Equal(retained.Result.Value, Assert.Single(Directory.GetFiles(outputRoot, "*", SearchOption.AllDirectories)));
        Assert.Equal(SecondBytes, await File.ReadAllBytesAsync(secondEntry.SourcePath, token));
        Assert.Equal(ExistingBytes, await File.ReadAllBytesAsync(thirdEntry.SourcePath, token));
    }

    /// <summary>Replacing the browser source while the second item is blocked retains the admitted source through job drain.</summary>
    [Fact]
    public async Task SourceReplacementBetweenItemsRetainsOriginalSourceUntilJobDrain()
    {
        var token = TestContext.Current.CancellationToken;
        var oldRoot = Directory.CreateDirectory(Path.Combine(_root, "old")).FullName;
        var newRoot = Directory.CreateDirectory(Path.Combine(_root, "new")).FullName;
        var oldFirst = HeaderFixtures.WriteWave(oldRoot, "first.wav", 22050, 1, 8, 20);
        var oldSecond = HeaderFixtures.WriteWave(oldRoot, "second.wav", 11025, 1, 8, 30);
        HeaderFixtures.WriteWave(newRoot, "first.wav", 8000, 1, 8, 10);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(oldRoot, cancellationToken: token);
        await using var lease = workspace.Session.AcquireCurrent()!;
        var snapshot = lease.Snapshot;
        var source = (OregonAssetSource)snapshot.Source;
        var content = await source.LoadAsync(token);
        var firstEntry = Assert.Single(content.Catalog, entry => entry.SourcePath == oldFirst);
        var secondEntry = Assert.Single(content.Catalog, entry => entry.SourcePath == oldSecond);
        var outputRoot = Path.Combine(_root, "output");
        var first = new AssetExtractionRequest(firstEntry, oldRoot, outputRoot);
        var second = new AssetExtractionRequest(secondEntry, oldRoot, outputRoot);
        var entered = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        using var release = new ManualResetEventSlim();
        var plan = new SequentialOperationRequest<AssetExtractionRequest, OperationAttempt<string>>(
            [first, second], starting: (index, _) =>
            {
                if (index != 1) return;
                entered.TrySetResult();
                if (!release.Wait(Deadline, token)) throw new TimeoutException("The test did not release the second extraction.");
            });
        await using var jobs = CreateJobs();
        var run = Task.Run(() => jobs.RunAsync(plan, lease, token), token);
        try
        {
            await entered.Task.WaitAsync(Deadline, token);
            var committed = Assert.Single(Directory.GetFiles(outputRoot, "*", SearchOption.AllDirectories));
            Assert.Equal(await File.ReadAllBytesAsync(oldFirst, token), await File.ReadAllBytesAsync(committed, token));
            await workspace.OpenAsync(newRoot, cancellationToken: token);
            Assert.True(snapshot.CancellationToken.IsCancellationRequested);
            Assert.False(workspace.Session.IsCurrent(snapshot));
            Assert.Same(content, await source.LoadAsync(token));
            Assert.False(run.IsCompleted);
        }
        finally
        {
            release.Set();
        }

        var outcome = await run.WaitAsync(Deadline, token);
        AssertCleanOutcome(outcome, OperationJobOutcome.Completed);
        Assert.False(outcome.CancellationRequested);
        Assert.Collection(outcome.Results, item => Assert.Same(first, item.Input), item => Assert.Same(second, item.Input));
        foreach (var item in outcome.Results)
        {
            Assert.True(item.Result.IsSuccess);
            Assert.Equal(await File.ReadAllBytesAsync(item.Input.Entry.SourcePath, token),
                await File.ReadAllBytesAsync(item.Result.Value!, token));
        }
        Assert.Equal(2, Directory.GetFiles(outputRoot, "*", SearchOption.AllDirectories).Length);
        Assert.Throws<ObjectDisposedException>(() => { _ = source.LoadAsync(token); });
    }

    /// <summary>Ordinary file failures may continue, but declared pending resource retirement and cancellation must escape.</summary>
    [Fact]
    public void RecoveryPolicyRejectsPendingRetirementAndCancellation()
    {
        using var owner = new MemoryStream();
        var ordinary = new IOException("ordinary source read failure");
        var retirement = new IOException("source cleanup incomplete");
        retirement.Data[ResourceContainer.InputRetirementDataKey] = owner;

        Assert.True(AssetExtractionOperation.IsRecoverableFailure(ordinary));
        Assert.False(AssetExtractionOperation.IsRecoverableFailure(retirement));
        Assert.False(AssetExtractionOperation.IsRecoverableFailure(new InvalidOperationException("wrapped", retirement)));
        Assert.False(AssetExtractionOperation.IsRecoverableFailure(new OperationCanceledException()));
        Assert.False(AssetExtractionOperation.IsRecoverableFailure(new TimeoutException("unexpected failure")));
    }

    /// <summary>Creates and scans an original loose file before any later source mutation or deletion.</summary>
    /// <param name="name">The unique filename inside this fixture.</param>
    /// <param name="bytes">The exact expected original payload.</param>
    /// <returns>The original catalog object captured by extraction requests.</returns>
    private AssetCatalogEntry CreateEntry(string name, byte[] bytes)
    {
        var path = Path.Combine(_root, name);
        File.WriteAllBytes(path, bytes);
        return Assert.Single(AssetCatalog.Scan(path, TestContext.Current.CancellationToken));
    }

    /// <summary>Composes the registered extractor with the same recovery policy and owner used by the GUI.</summary>
    /// <returns>A private job controller whose inputs and per-item attempts remain unchanged.</returns>
    private static OwnedSequentialJob<AssetExtractionRequest, OperationAttempt<string>> CreateJobs() =>
        new(new RecoverableOperation<AssetExtractionRequest, string>(new OregonOperations(),
            AssetExtractionOperation.IsRecoverableFailure));

    /// <summary>Requires terminal execution and source retirement without hidden independent failures.</summary>
    /// <param name="outcome">The job's final accumulated accounting.</param>
    /// <param name="expected">The expected completed or canceled terminal state.</param>
    private static void AssertCleanOutcome(OperationJobResult<AssetExtractionRequest, OperationAttempt<string>> outcome,
        OperationJobOutcome expected)
    {
        Assert.Equal(expected, outcome.Outcome);
        Assert.Null(outcome.ExecutionFailure);
        Assert.Null(outcome.CancellationFailure);
        Assert.Null(outcome.CleanupFailure);
        Assert.Null(outcome.FailedInputOwner);
        Assert.Empty(outcome.PresentationFailures);
    }
}
