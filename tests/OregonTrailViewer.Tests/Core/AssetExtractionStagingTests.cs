// SPDX-License-Identifier: 0BSD
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Operations;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Operations;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises original extraction's publication boundary and actual failed-input retry contract.</summary>
public sealed class AssetExtractionStagingTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvExtractStaging-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates only the private fixture directory.</summary>
    public AssetExtractionStagingTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes this fixture after its streams and retained owners have closed.</summary>
    public void Dispose() => Directory.Delete(_root, recursive: true);

    /// <summary>Copies a fragmented source to EOF despite stale metadata and closes it before replacing the old output.</summary>
    [Fact]
    public async Task ForwardOnlyInputClosesBeforePublicationAndCopiesToEof()
    {
        var token = TestContext.Current.CancellationToken;
        var entry = CreateEntry();
        var outputRoot = Path.Combine(_root, "output");
        byte[] previous = [91, 92, 93];
        var output = AssetExtractor.Extract(entry, _root, outputRoot, false,
            _ => new MemoryStream(previous, writable: false), token);
        var bytes = Enumerable.Range(0, 192 * 1024).Select(index => (byte)index).ToArray();
        using var source = new AssetExtractionInputTestStream(bytes);
        var observed = false;
        source.Closing = () =>
        {
            Assert.Equal(previous, File.ReadAllBytes(output));
            observed = true;
        };

        var actual = AssetExtractor.Extract(entry, _root, outputRoot, true, _ => source, token);

        Assert.True(observed);
        Assert.True(source.Closed);
        Assert.Equal(output, actual);
        Assert.Equal(bytes.Length, source.BytesRead);
        Assert.InRange(source.MaximumRequested, 1, 128 * 1024);
        Assert.Equal(bytes, await File.ReadAllBytesAsync(actual, token));
        Assert.Empty(Directory.GetFiles(outputRoot, "*.tmp", SearchOption.AllDirectories));
    }

    /// <summary>Retains both the exact read failure and an unfinished close owner without publishing partial bytes.</summary>
    [Fact]
    public async Task OriginalReadFailureRetainsSeparateCleanupAndRetryableInput()
    {
        var token = TestContext.Current.CancellationToken;
        var original = new IOException("Original extraction read failed.");
        var cleanup = new IOException("Original cursor close failed.");
        using var source = new AssetExtractionInputTestStream([1, 2, 3])
            { ReadFailure = original, DisposeFailure = cleanup };
        try
        {
            var failure = Assert.Throws<IOException>(() => AssetExtractor.Extract(CreateEntry(), _root,
                Path.Combine(_root, "output"), false, _ => source, token));

            Assert.Same(original, failure);
            Assert.Same(cleanup, failure.Data[ResourceContainer.InputCleanupFailureDataKey]);
            Assert.True(ResourceContainer.HasPendingRetirement(failure));
            Assert.False(AssetExtractionOperation.IsRecoverableFailure(failure));
            Assert.False(AssetExtractionOperation.IsRecoverableFailure(
                new AggregateException(failure, new IOException("Temporary output cleanup also failed."))));
            Assert.False(source.Closed);
            Assert.Empty(Directory.GetFiles(Path.Combine(_root, "output"), "*", SearchOption.AllDirectories));
            var retirement = Assert.IsAssignableFrom<IAsyncDisposable>(AssetExtractionOperation.GetRetirement(failure));
            Assert.Same(retirement, AssetExtractionOperation.GetRetirement(failure));
            source.DisposeFailure = null;
            await retirement.DisposeAsync();
            Assert.True(source.Closed);
        }
        finally { source.DisposeFailure = null; }
    }

    /// <summary>Cancellation keeps its original token while a failed close remains explicitly retryable.</summary>
    [Fact]
    public async Task CancellationRetainsOriginalTokenAndUnfinishedCursor()
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        var cleanup = new IOException("Canceled extraction cursor close failed.");
        using var source = new AssetExtractionInputTestStream([1, 2, 3, 4]) { DisposeFailure = cleanup };
        Task? cancellationRequest = null;
        source.AfterRead = count =>
        {
            if (count > 0 && cancellationRequest is null) cancellationRequest = cancellation.CancelAsync();
        };
        try
        {
            var failure = Assert.ThrowsAny<OperationCanceledException>(() => AssetExtractor.Extract(CreateEntry(),
                _root, Path.Combine(_root, "output"), false, _ => source, cancellation.Token));

            Assert.NotNull(cancellationRequest);
            await cancellationRequest;
            Assert.Equal(cancellation.Token, failure.CancellationToken);
            Assert.Same(cleanup, failure.Data[ResourceContainer.InputCleanupFailureDataKey]);
            Assert.True(ResourceContainer.HasPendingRetirement(failure));
            Assert.Empty(Directory.GetFiles(Path.Combine(_root, "output"), "*", SearchOption.AllDirectories));
            var retirement = Assert.IsAssignableFrom<IAsyncDisposable>(AssetExtractionOperation.GetRetirement(failure));
            source.DisposeFailure = null;
            await retirement.DisposeAsync();
            Assert.True(source.Closed);
        }
        finally { source.DisposeFailure = null; }
    }

    /// <summary>Ordinary read failure closes its source, retains the original error and removes only its own temporary.</summary>
    [Fact]
    public async Task OrdinaryFailureLeavesUnrelatedTemporaryAndRemainsRecoverable()
    {
        var token = TestContext.Current.CancellationToken;
        var outputRoot = Directory.CreateDirectory(Path.Combine(_root, "output")).FullName;
        var unrelated = Path.Combine(outputRoot, "unrelated.tmp");
        byte[] previous = [4, 5, 6];
        await File.WriteAllBytesAsync(unrelated, previous, token);
        var original = new IOException("Original extraction read failed.");
        using var source = new AssetExtractionInputTestStream([1]) { ReadFailure = original };

        var failure = Assert.Throws<IOException>(() => AssetExtractor.Extract(CreateEntry(), _root, outputRoot,
            false, _ => source, token));

        Assert.Same(original, failure);
        Assert.True(source.Closed);
        Assert.False(ResourceContainer.HasPendingRetirement(failure));
        Assert.True(AssetExtractionOperation.IsRecoverableFailure(failure));
        Assert.True(AssetExtractionOperation.IsRecoverableFailure(
            new AggregateException(failure, new IOException("Temporary output cleanup also failed."))));
        Assert.Null(AssetExtractionOperation.GetRetirement(failure));
        Assert.Equal(unrelated, Assert.Single(Directory.GetFiles(outputRoot, "*", SearchOption.AllDirectories)));
        Assert.Equal(previous, await File.ReadAllBytesAsync(unrelated, token));
    }

    /// <summary>Successful copying cannot publish after failed close; the retained source retires before its parent.</summary>
    [Fact]
    public async Task CloseFailurePreventsOverwriteAndRetiresBeforeParentWithoutReplay()
    {
        var token = TestContext.Current.CancellationToken;
        var entry = CreateEntry();
        var outputRoot = Path.Combine(_root, "output");
        byte[] previous = [91, 92, 93];
        var output = AssetExtractor.Extract(entry, _root, outputRoot, false,
            _ => new MemoryStream(previous, writable: false), token);
        var cleanup = new IOException("Completed extraction cursor close failed.");
        using var source = new AssetExtractionInputTestStream([1, 2, 3]) { DisposeFailure = cleanup };
        using var parent = new AssetExtractionInputTestStream([]);
        try
        {
            var failure = Assert.Throws<IOException>(() => AssetExtractor.Extract(entry, _root, outputRoot,
                true, _ => source, token));

            Assert.Same(cleanup, failure);
            Assert.True(ResourceContainer.HasPendingRetirement(failure));
            Assert.Equal(previous, await File.ReadAllBytesAsync(output, token));
            var retirement = Assert.IsAssignableFrom<IAsyncDisposable>(AssetExtractionOperation.GetRetirement(failure));
            var ordered = new MediaInputOwner(retirement, new OregonSynchronousInput(parent));
            var retryFailure = await Assert.ThrowsAsync<IOException>(() => ordered.DisposeAsync().AsTask());
            Assert.Same(cleanup, retryFailure);
            Assert.False(source.Closed);
            Assert.Equal(0, parent.DisposeAttempts);

            parent.Closing = () => Assert.True(source.Closed);
            source.DisposeFailure = null;
            await ordered.DisposeAsync();
            var attempts = source.DisposeAttempts;
            await ordered.DisposeAsync();
            Assert.True(source.Closed);
            Assert.True(parent.Closed);
            Assert.Equal(attempts, source.DisposeAttempts);
            Assert.Equal(1, parent.DisposeAttempts);
            Assert.Equal(previous, await File.ReadAllBytesAsync(output, token));
            Assert.Empty(Directory.GetFiles(outputRoot, "*.tmp", SearchOption.AllDirectories));
        }
        finally { source.DisposeFailure = null; }
    }

    /// <summary>Shared's exact output marker precedes original input cleanup even inside a completed aggregate.</summary>
    /// <param name="wrapper">Zero for the original error, one for an aggregate, or two for an ordinary wrapper.</param>
    /// <returns>Completion after output-before-input-before-source retries without redoing successful cleanup.</returns>
    [Theory]
    [InlineData(0)]
    [InlineData(1)]
    [InlineData(2)]
    public async Task SharedOutputRetirementPrecedesOriginalOwners(int wrapper)
    {
        var cleanup = new IOException("Staged output is still open.");
        using var output = new AssetExtractionInputTestStream([]) { DisposeFailure = cleanup };
        using var input = new AssetExtractionInputTestStream([]);
        using var source = new AssetExtractionInputTestStream([]);
        var outputOwner = new MediaInputOwner(new OregonSynchronousInput(output));
        var primary = new IOException("Original export failed.");
        primary.Data[StagedStreamExport.OutputRetirementDataKey] = outputOwner;
        primary.Data[ResourceContainer.InputRetirementDataKey] = input;
        Exception failure = wrapper switch
        {
            1 => new AggregateException(primary, new IOException("Independent failure.")),
            2 => new IOException("Publication wrapped the original failure.", primary),
            _ => primary
        };
        try
        {
            Assert.True(ResourceContainer.HasPendingRetirement(failure));
            Assert.False(AssetExtractionOperation.IsRecoverableFailure(failure));
            var retirement = Assert.IsAssignableFrom<IAsyncDisposable>(AssetExtractionOperation.GetRetirement(failure));
            Assert.Same(retirement, AssetExtractionOperation.GetRetirement(failure));
            var ordered = new MediaInputOwner(retirement, new OregonSynchronousInput(source));
            Assert.Equal(0, output.DisposeAttempts);
            Assert.Same(cleanup, await Assert.ThrowsAsync<IOException>(() => ordered.DisposeAsync().AsTask()));
            Assert.Equal(0, input.DisposeAttempts);
            Assert.Equal(0, source.DisposeAttempts);

            input.Closing = () => Assert.True(output.Closed);
            source.Closing = () => Assert.True(input.Closed);
            output.DisposeFailure = null;
            await ordered.DisposeAsync();
            await ordered.DisposeAsync();
            Assert.Equal(2, output.DisposeAttempts);
            Assert.Equal(1, input.DisposeAttempts);
            Assert.Equal(1, source.DisposeAttempts);
            Assert.Same(outputOwner, primary.Data[StagedStreamExport.OutputRetirementDataKey]);
            Assert.Same(input, primary.Data[ResourceContainer.InputRetirementDataKey]);
        }
        finally { output.DisposeFailure = null; }
    }

    /// <summary>Creates one exact original identity whose deliberately stale size must not truncate EOF copying.</summary>
    /// <returns>The source-relative loose entry used with an explicitly provided fixture cursor.</returns>
    private AssetCatalogEntry CreateEntry() => new("original-id", "source.bin", "file", 1, null,
        Path.Combine(_root, "source.bin"), null);
}
