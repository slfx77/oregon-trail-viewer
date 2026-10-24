using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Operations;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Operations;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks primary failure identity, retained installed output and ordered staging/source cleanup.</summary>
public sealed class BatchConversionStagingTests : IDisposable
{
    private static readonly byte[] PreparedPayload = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11];
    private static readonly byte[] PreparedSentinel = [0x53, 0x41, 0x46, 0x45];
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvStageRetirement-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates an isolated root for synthetic source and installed output files.</summary>
    public BatchConversionStagingTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes fixtures after all workers and explicit staging retries have drained.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Failed cleanup cannot replace an observer failure or remove its already-confirmed output.</summary>
    /// <param name="cancel">Whether the exact primary failure is cooperative cancellation.</param>
    /// <returns>Original failure propagation followed by two explicit attempts on the same retained stage owner.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task PrimaryFailureRetainsItsIdentityAndInstalledOutput(bool cancel)
    {
        var token = TestContext.Current.CancellationToken;
        var first = WaveNode("first.wav");
        var second = WaveNode("second.wav");
        var originalBytes = await File.ReadAllBytesAsync(first.FilePath, token);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        Exception primary = cancel ? new OperationCanceledException(cancellation.Token) : new IOException("Original observer failure.");
        var deletion = new StageDeletion(1, 2);
        var bridge = new BatchConversionRetirement(deletion.Delete);
        var output = Path.Combine(_root, "output");
        var receipts = new List<ConversionResult>();
        Exception? failure = null;
        try
        {
            failure = await Record.ExceptionAsync(() => new BatchConverter(output, bridge).RunAsync(
                [first, second], new ConversionOptions(_root), null, group =>
                {
                    receipts.AddRange(group);
                    if (cancel) cancellation.Cancel();
                    throw primary;
                }, cancellation.Token));

            Assert.Same(primary, failure);
            Assert.NotNull(failure);
            Assert.Same(deletion.Failure, failure.Data[BatchConverter.StagingCleanupFailureDataKey]);
            var owner = Assert.IsAssignableFrom<IAsyncDisposable>(failure.Data[BatchConverter.StagingRetirementDataKey]);
            Assert.Equal(1, deletion.Attempts);
            Assert.True(Directory.Exists(deletion.FailedPath));
            var receipt = Assert.Single(receipts);
            Assert.Same(first, receipt.Source);
            Assert.True(receipt.Success);
            Assert.Equal(receipt.OutputPath, Assert.Single(Directory.GetFiles(output, "*", SearchOption.AllDirectories)));
            Assert.Equal(originalBytes, await File.ReadAllBytesAsync(receipt.OutputPath!, token));

            Assert.Same(deletion.Failure, await Assert.ThrowsAsync<IOException>(() => RetireAsync(owner)));
            Assert.True(Directory.Exists(deletion.FailedPath));
            await owner.DisposeAsync();
            await owner.DisposeAsync();
            Assert.Equal(3, deletion.Attempts);
            Assert.False(Directory.Exists(deletion.FailedPath));
            Assert.Equal(originalBytes, await File.ReadAllBytesAsync(receipt.OutputPath!, token));
        }
        finally
        {
            deletion.FailuresRemaining = 0;
            if (failure?.Data[BatchConverter.StagingRetirementDataKey] is IAsyncDisposable owner)
                await owner.DisposeAsync();
        }
    }

    /// <summary>Cleanup-only failure still fails registered execution after its installed output has been confirmed.</summary>
    /// <returns>The original cleanup exception and a retry owner that never republishes the installed result.</returns>
    [Fact]
    public async Task CleanupOnlyFailureStillFailsAndKeepsConfirmedOutput()
    {
        var token = TestContext.Current.CancellationToken;
        var node = WaveNode("single.wav");
        var bytes = await File.ReadAllBytesAsync(node.FilePath, token);
        var deletion = new StageDeletion(1, 1, new DirectoryNotFoundException("A nested entry disappeared but the private stage remains."));
        var bridge = new BatchConversionRetirement(deletion.Delete);
        var receipts = new List<ConversionResult>();
        var request = new BatchConversionRequest([node], Path.Combine(_root, "output"), new ConversionOptions(_root),
            null, receipts.AddRange, bridge);
        Exception? failure = null;
        try
        {
            failure = await Record.ExceptionAsync(() => new OregonOperations().ExecuteAsync(request, token));

            Assert.Same(deletion.Failure, failure);
            Assert.NotNull(failure);
            Assert.Null(failure.Data[BatchConverter.StagingCleanupFailureDataKey]);
            var owner = Assert.IsAssignableFrom<IAsyncDisposable>(failure.Data[BatchConverter.StagingRetirementDataKey]);
            var receipt = Assert.Single(receipts);
            Assert.Same(node, receipt.Source);
            Assert.True(receipt.Success);
            Assert.Equal(bytes, await File.ReadAllBytesAsync(receipt.OutputPath!, token));
            Assert.True(Directory.Exists(deletion.FailedPath));
            await owner.DisposeAsync();
            await owner.DisposeAsync();
            Assert.Equal(2, deletion.Attempts);
            Assert.False(Directory.Exists(deletion.FailedPath));
            Assert.Single(receipts);
        }
        finally
        {
            deletion.FailuresRemaining = 0;
            if (failure?.Data[BatchConverter.StagingRetirementDataKey] is IAsyncDisposable owner)
                await owner.DisposeAsync();
        }
    }

    /// <summary>The actual registry and job preserve failed staging ahead of the original source through cancellation or faults.</summary>
    /// <param name="cancel">Whether the second group observes the job's cooperative token rather than a progress fault.</param>
    /// <returns>Terminal accounting with a failed owner, followed by an explicit single cleanup retry and source release.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task SharedJobRetainsFailedStageBeforeSourceLease(bool cancel)
    {
        var token = TestContext.Current.CancellationToken;
        var first = WaveNode("first.wav");
        var second = WaveNode("second.wav");
        var bytes = await File.ReadAllBytesAsync(first.FilePath, token);
        var replacement = Directory.CreateDirectory(Path.Combine(_root, "replacement")).FullName;
        var output = Path.Combine(_root, "output");
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var lease = workspace.Session.AcquireCurrent()!;
        var deletion = new StageDeletion(2, 1);
        var bridge = new BatchConversionRetirement(deletion.Delete);
        var inputOwner = new MediaInputOwner(bridge, lease);
        try
        {
            var source = (OregonAssetSource)lease.Snapshot.Source;
            var content = await source.LoadAsync(token);
            await using var jobs = new OwnedSequentialJob<BatchConversionRequest, IReadOnlyList<ConversionResult>>(new OregonOperations());
            var primary = new IOException("Original second-group progress failure.");
            var receipts = new List<ConversionResult>();
            var progress = new ConverterCancellationProgress(value =>
            {
                if (!ReferenceEquals(value.Current, second)) return;
                if (cancel) jobs.Cancel();
                else throw primary;
            });
            var request = new BatchConversionRequest([first, second], output, new ConversionOptions(_root),
                progress, receipts.AddRange, bridge);
            var plan = new SequentialOperationRequest<BatchConversionRequest, IReadOnlyList<ConversionResult>>([request]);
            var result = await jobs.RunAsync(plan, inputOwner, token);

            Assert.Equal(OperationJobOutcome.Faulted, result.Outcome);
            Assert.Equal(cancel, result.CancellationRequested);
            if (cancel) Assert.Null(result.ExecutionFailure);
            else Assert.Same(primary, result.ExecutionFailure);
            Assert.Null(result.CancellationFailure);
            Assert.Same(deletion.Failure, result.CleanupFailure);
            Assert.Same(inputOwner, result.FailedInputOwner);
            Assert.Equal(2, deletion.Attempts);
            Assert.True(Directory.Exists(deletion.FailedPath));
            var receipt = Assert.Single(receipts);
            Assert.Same(first, receipt.Source);
            Assert.True(receipt.Success);
            Assert.Equal(receipt.OutputPath, Assert.Single(Directory.GetFiles(output, "*", SearchOption.AllDirectories)));
            Assert.Equal(bytes, await File.ReadAllBytesAsync(receipt.OutputPath!, token));

            await workspace.OpenAsync(replacement, cancellationToken: token);
            Assert.Same(content, await source.LoadAsync(token));
            await inputOwner.DisposeAsync();
            await inputOwner.DisposeAsync();
            Assert.Equal(3, deletion.Attempts);
            Assert.False(Directory.Exists(deletion.FailedPath));
            Assert.Throws<ObjectDisposedException>(() => { _ = source.LoadAsync(token); });
            Assert.Equal(bytes, await File.ReadAllBytesAsync(receipt.OutputPath!, token));
        }
        finally
        {
            deletion.FailuresRemaining = 0;
            await inputOwner.DisposeAsync();
        }
    }

    /// <summary>Pending Shared output cleanup cannot be bypassed by group-directory removal or source replacement.</summary>
    /// <param name="cancel">Whether the unchanged marked execution failure is cooperative cancellation.</param>
    /// <returns>The same retained owner draining output, original cursor, private directory and source in order.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task SharedOutputRetiresBeforeGroupDirectoryAndSource(bool cancel)
    {
        var token = TestContext.Current.CancellationToken;
        var node = WaveNode("pending.wav");
        var replacement = Directory.CreateDirectory(Path.Combine(_root, "replacement")).FullName;
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        using var output = new AssetExtractionInputTestStream([])
            { DisposeFailure = new IOException("Shared output cleanup remains pending.") };
        using var cursor = new AssetExtractionInputTestStream([]);
        var outputOwner = new MediaInputOwner(new OregonSynchronousInput(output));
        Exception primary = new IOException("Original conversion failed.");
        CancellationToken executionToken = default;
        var deletion = new StageDeletion(int.MaxValue, 0);
        var bridge = new BatchConversionRetirement(deletion.Delete);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var lease = workspace.Session.AcquireCurrent()!;
        var inputOwner = new MediaInputOwner(bridge, lease);
        try
        {
            var source = (OregonAssetSource)lease.Snapshot.Source;
            var content = await source.LoadAsync(token);
            var operation = new CapturingBatchOperation(deliveredToken =>
            {
                executionToken = deliveredToken;
                if (cancel) primary = new OperationCanceledException(deliveredToken);
                primary.Data[StagedStreamExport.OutputRetirementDataKey] = outputOwner;
                primary.Data[ResourceContainer.InputRetirementDataKey] = cursor;
            });
            await using var jobs = new OwnedSequentialJob<BatchConversionRequest, IReadOnlyList<ConversionResult>>(operation);
            var progress = new ConverterCancellationProgress(_ =>
            {
                if (cancel) cancellation.Cancel();
                throw primary;
            });
            var request = new BatchConversionRequest([node], Path.Combine(_root, "output"),
                new ConversionOptions(_root), progress, null, bridge);
            var plan = new SequentialOperationRequest<BatchConversionRequest, IReadOnlyList<ConversionResult>>([request]);
            var result = await jobs.RunAsync(plan, inputOwner, cancellation.Token);

            Assert.Equal(OperationJobOutcome.Faulted, result.Outcome);
            Assert.Equal(cancel, result.CancellationRequested);
            if (cancel)
            {
                Assert.Null(result.ExecutionFailure);
                Assert.Equal(executionToken, Assert.IsType<OperationCanceledException>(primary).CancellationToken);
            }
            else Assert.Same(primary, result.ExecutionFailure);
            Assert.Same(primary, result.CleanupFailure);
            Assert.Same(inputOwner, result.FailedInputOwner);
            Assert.Equal(0, output.DisposeAttempts);
            Assert.Equal(0, cursor.DisposeAttempts);
            Assert.Equal(0, deletion.Attempts);
            var retirement = Assert.IsAssignableFrom<IAsyncDisposable>(primary.Data[BatchConverter.StagingRetirementDataKey]);
            Assert.Same(retirement, AssetExtractionOperation.GetRetirement(primary));
            Assert.Same(outputOwner, primary.Data[StagedStreamExport.OutputRetirementDataKey]);
            Assert.Same(cursor, primary.Data[ResourceContainer.InputRetirementDataKey]);

            await workspace.OpenAsync(replacement, cancellationToken: token);
            Assert.Same(content, await source.LoadAsync(token));
            await Assert.ThrowsAsync<IOException>(() => inputOwner.DisposeAsync().AsTask());
            Assert.Equal(0, cursor.DisposeAttempts);
            Assert.Equal(0, deletion.Attempts);
            Assert.Same(content, await source.LoadAsync(token));

            cursor.Closing = () => Assert.True(output.Closed);
            output.DisposeFailure = null;
            await inputOwner.DisposeAsync();
            await inputOwner.DisposeAsync();
            Assert.Equal(2, output.DisposeAttempts);
            Assert.Equal(1, cursor.DisposeAttempts);
            Assert.Equal(1, deletion.Attempts);
            Assert.Throws<ObjectDisposedException>(() => { _ = source.LoadAsync(token); });
        }
        finally
        {
            output.DisposeFailure = null;
            await inputOwner.DisposeAsync();
        }
    }

    /// <summary>A bounded final-copy failure keeps old output and retains a failed prepared-input close for explicit retry.</summary>
    /// <param name="cancel">Whether the original failure is cancellation after the first real read.</param>
    /// <returns>The original failure and exact retry owner without publishing or replaying output.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task PreparedCopyFailurePreservesDestinationAndExactRetryOwner(bool cancel)
    {
        var token = TestContext.Current.CancellationToken;
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        var destination = Path.Combine(_root, "prepared.bin");
        await File.WriteAllBytesAsync(destination, PreparedSentinel, token);
        var primary = new IOException("Original prepared input read failure.");
        var closeFailure = new IOException("Prepared input close remains pending.");
        var input = new AssetExtractionInputTestStream(PreparedPayload)
            { FragmentBytes = 3, DisposeFailure = closeFailure };
        var triggered = false;
        input.AfterRead = count =>
        {
            if (count <= 0 || triggered)
            {
                return;
            }
            triggered = true;
            if (cancel)
            {
                cancellation.Cancel();
            }
            else
            {
                input.ReadFailure = primary;
            }
        };
        try
        {
            var failure = await Record.ExceptionAsync(() => BatchConverter.PublishPreparedOutputAsync(
                input, destination, true, cancellation.Token));

            Assert.NotNull(failure);
            if (cancel)
            {
                Assert.Equal(cancellation.Token,
                    Assert.IsAssignableFrom<OperationCanceledException>(failure).CancellationToken);
            }
            else
            {
                Assert.Same(primary, failure);
            }
            Assert.True(triggered);
            Assert.InRange(input.MaximumRequested, 1, 65536);
            Assert.Equal(3, input.BytesRead);
            Assert.Equal(1, input.DisposeAttempts);
            Assert.False(input.Closed);
            Assert.Same(closeFailure, failure.Data[ResourceContainer.InputCleanupFailureDataKey]);
            Assert.Same(input, failure.Data[ResourceContainer.InputRetirementDataKey]);
            Assert.Equal(PreparedSentinel, await File.ReadAllBytesAsync(destination, token));
            Assert.Equal(destination, Assert.Single(Directory.GetFiles(_root, "*", SearchOption.AllDirectories)));

            var retirement = Assert.IsAssignableFrom<IAsyncDisposable>(AssetExtractionOperation.GetRetirement(failure));
            input.DisposeFailure = null;
            await retirement.DisposeAsync();
            await retirement.DisposeAsync();
            Assert.True(input.Closed);
            Assert.Equal(2, input.DisposeAttempts);
            Assert.Equal(PreparedSentinel, await File.ReadAllBytesAsync(destination, token));
        }
        finally
        {
            input.DisposeFailure = null;
            await input.DisposeAsync();
        }
    }

    /// <summary>A complete copy is not installed when its original prepared cursor cannot close.</summary>
    /// <returns>The exact close exception and one retained cursor, whose retry never republishes the file.</returns>
    [Fact]
    public async Task PreparedInputCloseMustSucceedBeforePublication()
    {
        var token = TestContext.Current.CancellationToken;
        var destination = Path.Combine(_root, "close.bin");
        await File.WriteAllBytesAsync(destination, PreparedSentinel, token);
        var primary = new IOException("Original prepared close failure.");
        var input = new AssetExtractionInputTestStream(PreparedPayload) { DisposeFailure = primary };
        try
        {
            var failure = await Assert.ThrowsAsync<IOException>(() =>
                BatchConverter.PublishPreparedOutputAsync(input, destination, true, token));

            Assert.Same(primary, failure);
            Assert.Equal(PreparedPayload.Length, input.BytesRead);
            Assert.Equal(1, input.DisposeAttempts);
            Assert.False(input.Closed);
            Assert.Same(input, failure.Data[ResourceContainer.InputRetirementDataKey]);
            Assert.Equal(PreparedSentinel, await File.ReadAllBytesAsync(destination, token));
            Assert.Equal(destination, Assert.Single(Directory.GetFiles(_root, "*", SearchOption.AllDirectories)));

            var retirement = Assert.IsAssignableFrom<IAsyncDisposable>(AssetExtractionOperation.GetRetirement(failure));
            input.DisposeFailure = null;
            await retirement.DisposeAsync();
            Assert.True(input.Closed);
            Assert.Equal(2, input.DisposeAttempts);
            Assert.Equal(PreparedSentinel, await File.ReadAllBytesAsync(destination, token));
        }
        finally
        {
            input.DisposeFailure = null;
            await input.DisposeAsync();
        }
    }

    /// <summary>Creates an original loose WAVE node with a stable physical source identity.</summary>
    /// <param name="name">The source filename within the isolated fixture.</param>
    /// <returns>The original converter node.</returns>
    private ScanNode WaveNode(string name) => new(NodeKind.LooseWav, name,
        HeaderFixtures.WriteWave(_root, name, 8000, 1, 8, 20));

    /// <summary>Awaits exactly one fresh retirement attempt through the assertion runner's Task contract.</summary>
    /// <param name="owner">The same retained owner whose next cleanup attempt is being asserted.</param>
    /// <returns>Completion or the original failure of this retirement attempt.</returns>
    private static async Task RetireAsync(IAsyncDisposable owner) => await owner.DisposeAsync();

    /// <summary>Observes the job's actual linked token before forwarding the unchanged request to the registered operation.</summary>
    /// <param name="capture">The fixture's observation, invoked once before conversion begins.</param>
    private sealed class CapturingBatchOperation(Action<CancellationToken> capture)
        : IExecutableOperation<BatchConversionRequest, IReadOnlyList<ConversionResult>>
    {
        /// <summary>Captures the delivered token without changing registry dispatch or cancellation propagation.</summary>
        /// <param name="request">The original captured conversion request.</param>
        /// <param name="cancellationToken">The exact token supplied by OwnedSequentialJob.</param>
        /// <returns>The registered operation's original execution task.</returns>
        public Task<IReadOnlyList<ConversionResult>> ExecuteAsync(BatchConversionRequest request,
            CancellationToken cancellationToken = default)
        {
            capture(cancellationToken);
            return new OregonOperations().ExecuteAsync(request, cancellationToken);
        }
    }

    /// <summary>Fails selected actual batch-stage deletions before performing the same recursive filesystem deletion.</summary>
    /// <param name="failOnAttempt">The first deletion attempt that reports the retained failure.</param>
    /// <param name="failures">The bounded number of deliberately unsuccessful attempts.</param>
    /// <param name="failure">The exact simulated failure, or null for an ordinary I/O failure.</param>
    private sealed class StageDeletion(int failOnAttempt, int failures, IOException? failure = null)
    {
        /// <summary>Gets the exact failure instance preserved by converter and job accounting.</summary>
        internal IOException Failure { get; } = failure ?? new IOException("Synthetic staging cleanup failure.");

        /// <summary>Gets the number of actual deletion attempts, excluding the bridge's first diagnostic report.</summary>
        internal int Attempts { get; private set; }

        /// <summary>Gets or sets remaining injected failures, allowing unconditional fixture cleanup after assertions.</summary>
        internal int FailuresRemaining { get; set; } = failures;

        /// <summary>Gets the exact private stage retained by the latest unsuccessful deletion attempt.</summary>
        internal string? FailedPath { get; private set; }

        /// <summary>Observes the exact owned stage and keeps its directory intact when cleanup fails.</summary>
        /// <param name="path">The private path supplied by the production staging owner.</param>
        internal void Delete(string path)
        {
            Attempts++;
            if (Attempts >= failOnAttempt && FailuresRemaining > 0)
            {
                FailuresRemaining--;
                FailedPath = path;
                throw Failure;
            }
            Directory.Delete(path, true);
        }
    }
}
