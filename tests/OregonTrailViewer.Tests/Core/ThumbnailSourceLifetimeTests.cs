using OregonTrailViewer.Core.Browsing;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Browsing;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises the exact source-owner controller used by the native thumbnail page.</summary>
public sealed class ThumbnailSourceLifetimeTests
{
    /// <summary>Detachment and the pending marker are visible before original cleanup can reenter.</summary>
    [Fact]
    public async Task DetachPublishesOwnershipBeforeCleanupAndBlocksEarlyReplacement()
    {
        await using var fixture = new Fixture();
        var lifetime = fixture.Lifetime;
        var release = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var input = fixture.Create(_ =>
        {
            Assert.Null(lifetime.Current);
            Assert.True(lifetime.HasPendingRetirement);
            Assert.False(lifetime.Retirement.IsCompleted);
            return new ValueTask(release.Task);
        });
        var replacement = fixture.Create();
        lifetime.Adopt(input);
        try
        {
            lifetime.Detach();
            Assert.Equal(1, input.Attempts);
            Assert.Throws<InvalidOperationException>(() => lifetime.Adopt(replacement));
            Assert.False(replacement.Completed);
        }
        finally
        {
            release.TrySetResult();
        }
        await CompleteAsync(lifetime.WaitAsync());
        lifetime.Adopt(replacement);
        Assert.Same(replacement, lifetime.Current);
        Assert.False(lifetime.HasPendingRetirement);
        Assert.Equal(1, input.Attempts);
        Assert.Equal(0, replacement.Attempts);
    }

    /// <summary>A transient detached-input failure retains its exact owner and historical task until explicit retry.</summary>
    [Fact]
    public async Task FailedCleanupRetainsOwnerUntilRetryWithoutRewritingOriginalFailure()
    {
        await using var fixture = new Fixture();
        var lifetime = fixture.Lifetime;
        var error = new IOException("First close failed.");
        var input = fixture.Create(attempt => attempt == 1 ? ValueTask.FromException(error) : ValueTask.CompletedTask);
        var replacement = fixture.Create();
        lifetime.Adopt(input);
        lifetime.Detach();
        var original = lifetime.Retirement;
        Assert.Same(error, await Assert.ThrowsAsync<IOException>(() => CompleteAsync(lifetime.WaitAsync())));
        Assert.True(lifetime.HasPendingRetirement);
        Assert.Throws<InvalidOperationException>(() => lifetime.Adopt(replacement));
        Assert.Equal(1, input.Attempts);

        await CompleteAsync(lifetime.RetryAsync());

        Assert.Equal(2, input.Attempts);
        Assert.True(input.Completed);
        Assert.False(lifetime.HasPendingRetirement);
        Assert.Same(error, await Assert.ThrowsAsync<IOException>(() => original));
        lifetime.Adopt(replacement);
        await CompleteAsync(lifetime.RetryAsync());
        Assert.Same(replacement, lifetime.Current);
        Assert.Equal(0, replacement.Attempts);
        Assert.Equal(2, input.Attempts);
    }

    /// <summary>A failed retry still attempts independent owners and never replays their successful cleanup.</summary>
    [Fact]
    public async Task RetryVisitsIndependentFailuresAndRetainsOnlyUnfinishedOwners()
    {
        await using var fixture = new Fixture();
        var lifetime = fixture.Lifetime;
        var error = new IOException("Still closing.");
        var first = fixture.Create(attempt => attempt < 3 ? ValueTask.FromException(error) : ValueTask.CompletedTask);
        var second = fixture.Create(attempt => attempt == 1 ? ValueTask.FromException(error) : ValueTask.CompletedTask);
        lifetime.RetireRejected(first);
        lifetime.RetireRejected(second);
        await Assert.ThrowsAsync<IOException>(() => CompleteAsync(lifetime.WaitAsync()));

        Assert.Same(error, await Assert.ThrowsAsync<IOException>(() => CompleteAsync(lifetime.RetryAsync())));
        Assert.True(lifetime.HasPendingRetirement);
        Assert.Equal(2, first.Attempts);
        Assert.Equal(2, second.Attempts);
        Assert.True(second.Completed);

        await CompleteAsync(lifetime.RetryAsync());
        Assert.False(lifetime.HasPendingRetirement);
        Assert.Equal(3, first.Attempts);
        Assert.Equal(2, second.Attempts);
    }

    /// <summary>Overlapping browser retry requests share the original retained owner's active attempt.</summary>
    [Fact]
    public async Task OverlappingRetriesDoNotDuplicateOwnerRelease()
    {
        await using var fixture = new Fixture();
        var lifetime = fixture.Lifetime;
        var release = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var input = fixture.Create(attempt => attempt == 1
            ? ValueTask.FromException(new IOException("First close failed.")) : new ValueTask(release.Task));
        lifetime.Adopt(input);
        lifetime.Detach();
        await Assert.ThrowsAsync<IOException>(() => CompleteAsync(lifetime.WaitAsync()));
        var first = lifetime.RetryAsync();
        var second = lifetime.RetryAsync();
        try
        {
            Assert.Equal(2, input.Attempts);
            Assert.False(first.IsCompleted);
            Assert.False(second.IsCompleted);
        }
        finally
        {
            release.TrySetResult();
        }
        await CompleteAsync(Task.WhenAll(first, second));
        Assert.Equal(2, input.Attempts);
        Assert.False(lifetime.HasPendingRetirement);
    }

    /// <summary>Cleanup appended reentrantly during retry cannot be cleared by the older generation's completion.</summary>
    [Fact]
    public async Task RetryIncludesNewRetirementBeforeReopeningAdmission()
    {
        await using var fixture = new Fixture();
        var lifetime = fixture.Lifetime;
        var release = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var later = fixture.Create(_ => new ValueTask(release.Task));
        var first = fixture.Create(attempt =>
        {
            if (attempt == 1)
            {
                return ValueTask.FromException(new IOException("First close failed."));
            }
            lifetime.RetireRejected(later);
            return ValueTask.CompletedTask;
        });
        var replacement = fixture.Create();
        lifetime.Adopt(first);
        lifetime.Detach();
        await Assert.ThrowsAsync<IOException>(() => CompleteAsync(lifetime.WaitAsync()));
        var retry = lifetime.RetryAsync();
        try
        {
            Assert.Equal(1, later.Attempts);
            Assert.False(retry.IsCompleted);
            Assert.True(lifetime.HasPendingRetirement);
            Assert.Throws<InvalidOperationException>(() => lifetime.Adopt(replacement));
        }
        finally
        {
            release.TrySetResult();
        }
        await CompleteAsync(retry);
        Assert.False(lifetime.HasPendingRetirement);
        lifetime.Adopt(replacement);
        Assert.Same(replacement, lifetime.Current);
    }

    /// <summary>A stale successful drain cannot admit a replacement while a newer generation is still draining.</summary>
    [Fact]
    public async Task WaitIncludesRetirementAddedAfterItStarted()
    {
        await using var fixture = new Fixture();
        var lifetime = fixture.Lifetime;
        var firstRelease = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var secondRelease = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var first = fixture.Create(_ => new ValueTask(firstRelease.Task));
        var second = fixture.Create(_ => new ValueTask(secondRelease.Task));
        var replacement = fixture.Create();
        lifetime.Adopt(first);
        lifetime.Detach();
        var firstGeneration = lifetime.Retirement;
        var wait = lifetime.WaitAsync();
        try
        {
            lifetime.RetireRejected(second);
            firstRelease.SetResult();
            await CompleteAsync(firstGeneration);
            Assert.False(wait.IsCompleted);
            Assert.True(lifetime.HasPendingRetirement);
            Assert.Equal(1, second.Attempts);
            Assert.Throws<InvalidOperationException>(() => lifetime.Adopt(replacement));
        }
        finally
        {
            firstRelease.TrySetResult();
            secondRelease.TrySetResult();
        }
        await CompleteAsync(wait);
        Assert.False(lifetime.HasPendingRetirement);
        lifetime.Adopt(replacement);
        Assert.Same(replacement, lifetime.Current);
        Assert.Equal(1, first.Attempts);
        Assert.Equal(1, second.Attempts);
    }

    /// <summary>Shutdown permanently closes admission while preserving its original failure after cleanup recovery.</summary>
    [Fact]
    public async Task ShutdownRetryReleasesInputsWithoutReopeningAdmission()
    {
        await using var fixture = new Fixture();
        var lifetime = fixture.Lifetime;
        var error = new IOException("Shutdown input close failed.");
        var input = fixture.Create(attempt =>
        {
            Assert.True(lifetime.IsClosed);
            Assert.Null(lifetime.Current);
            return attempt == 1 ? ValueTask.FromException(error) : ValueTask.CompletedTask;
        });
        var replacement = fixture.Create();
        lifetime.Adopt(input);
        var shutdown = lifetime.DisposeAsync().AsTask();
        Assert.Same(error, await Assert.ThrowsAsync<IOException>(() => CompleteAsync(shutdown)));
        Assert.True(lifetime.HasPendingRetirement);
        Assert.Throws<ObjectDisposedException>(() => lifetime.Adopt(replacement));

        await CompleteAsync(lifetime.RetryAsync());

        Assert.False(lifetime.HasPendingRetirement);
        Assert.True(lifetime.IsClosed);
        Assert.Equal(2, input.Attempts);
        Assert.Throws<ObjectDisposedException>(() => lifetime.Adopt(replacement));
        Assert.Same(shutdown, lifetime.DisposeAsync().AsTask());
        Assert.True(shutdown.IsFaulted);
    }

    /// <summary>A failed constructor's exact rejected owner is retained without ever publishing a current loader.</summary>
    [Fact]
    public async Task RejectedConstructionOwnerUsesTheSameRetryGate()
    {
        await using var fixture = new Fixture();
        var lifetime = fixture.Lifetime;
        var input = fixture.Create(attempt => attempt == 1
            ? ValueTask.FromException(new IOException("Untransferred lease close failed.")) : ValueTask.CompletedTask);
        lifetime.RetireRejected(input);
        Assert.Null(lifetime.Current);
        await Assert.ThrowsAsync<IOException>(() => CompleteAsync(lifetime.WaitAsync()));
        Assert.Equal(1, input.Attempts);
        await CompleteAsync(lifetime.RetryAsync());
        Assert.Equal(2, input.Attempts);
        Assert.Null(lifetime.Current);
        var live = fixture.Create();
        lifetime.Adopt(live);
        Assert.Throws<ArgumentException>(() => lifetime.RetireRejected(live));
        Assert.Same(live, lifetime.Current);
        Assert.Equal(0, live.Attempts);
    }

    /// <summary>The real browser lease keeps a replaced source alive and retries that same original source after a failed close.</summary>
    [Fact]
    [System.Diagnostics.CodeAnalysis.SuppressMessage("Reliability", "CA2000:Dispose objects before losing scope",
        Justification = "Source owns no separate resource: its CleanupInput belongs to Fixture, and BrowserSession retains published Source wrappers through the original lease drain and cleanup retry.")]
    public async Task ReplacedBrowserSourceRetainsItsExactLeaseThroughCleanupRetry()
    {
        await using var fixture = new Fixture();
        await using var session = new BrowserSession();
        var token = TestContext.Current.CancellationToken;
        var originalClose = fixture.Create(attempt => attempt == 1
            ? ValueTask.FromException(new IOException("Original source close failed.")) : ValueTask.CompletedTask);
        var replacementClose = fixture.Create();
        await session.ReplaceAsync(new Source("original", originalClose), token);
        var original = session.Current!;
        var lease = original.AcquireLease();
        var input = fixture.Create(_ => lease.DisposeAsync());
        fixture.Lifetime.Adopt(input);

        await session.ReplaceAsync(new Source("replacement", replacementClose), token);

        Assert.True(original.CancellationToken.IsCancellationRequested);
        Assert.False(session.IsCurrent(original));
        Assert.Equal(0, originalClose.Attempts);
        fixture.Lifetime.Detach();
        await Assert.ThrowsAsync<IOException>(() => CompleteAsync(fixture.Lifetime.WaitAsync()));
        Assert.Equal(1, originalClose.Attempts);
        Assert.False(originalClose.Completed);
        Assert.Equal(0, replacementClose.Attempts);
        await CompleteAsync(fixture.Lifetime.RetryAsync());
        Assert.True(originalClose.Completed);
        Assert.Equal(2, originalClose.Attempts);
        Assert.Equal(2, input.Attempts);
        Assert.Equal("replacement", session.Current!.Source.Id);
        Assert.Equal(0, replacementClose.Attempts);
    }

    /// <summary>Repeated display rebinds drain one loader while preserving the actual browser opening for its successor.</summary>
    [Fact]
    [System.Diagnostics.CodeAnalysis.SuppressMessage("Reliability", "CA2000:Dispose objects before losing scope",
        Justification = "The source delegates cleanup to Fixture; BrowserSession owns its published wrapper, and fixture-owned inputs retain the original and replacement browser leases through loader retirement.")]
    public async Task SameSourceRebindDrainsOneLoaderWithoutReplacingTheBrowserOpening()
    {
        await using var fixture = new Fixture();
        await using var session = new BrowserSession();
        var sourceClose = fixture.Create();
        await session.ReplaceAsync(new Source("same-opening", sourceClose), TestContext.Current.CancellationToken);
        var snapshot = session.Current!;
        var lease = snapshot.AcquireLease();
        var release = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var original = fixture.Create(async _ =>
        {
            await release.Task;
            await lease.DisposeAsync();
        });
        fixture.Lifetime.Adopt(original);
        try
        {
            fixture.Lifetime.Detach();
            var retirement = fixture.Lifetime.Retirement;
            fixture.Lifetime.Detach();

            Assert.Same(retirement, fixture.Lifetime.Retirement);
            Assert.False(retirement.IsCompleted);
            Assert.Equal(1, original.Attempts);
            Assert.Same(snapshot, session.Current);
            Assert.False(snapshot.CancellationToken.IsCancellationRequested);
            Assert.Equal(0, sourceClose.Attempts);
        }
        finally
        {
            release.TrySetResult();
        }

        await CompleteAsync(fixture.Lifetime.WaitAsync());
        var replacementLease = snapshot.AcquireLease();
        var replacement = fixture.Create(_ => replacementLease.DisposeAsync());
        fixture.Lifetime.Adopt(replacement);
        try
        {
            Assert.Same(replacement, fixture.Lifetime.Current);
            Assert.Same(snapshot, session.Current);
            Assert.False(snapshot.CancellationToken.IsCancellationRequested);
            Assert.Equal(0, sourceClose.Attempts);
        }
        finally
        {
            fixture.Lifetime.Detach();
            await CompleteAsync(fixture.Lifetime.WaitAsync());
        }

        Assert.Equal(1, original.Attempts);
        Assert.Equal(1, replacement.Attempts);
        Assert.Equal(0, sourceClose.Attempts);
    }

    /// <summary>Bounds waits so a regression fails the focused case instead of stalling the test process.</summary>
    /// <param name="operation">The actual controller operation being observed.</param>
    /// <returns>The unchanged result or a bounded wait failure.</returns>
    private static Task CompleteAsync(Task operation) => operation.WaitAsync(TimeSpan.FromSeconds(5), TestContext.Current.CancellationToken);

    /// <summary>Owns test cleanup even when an assertion fails before an input transfers to the production controller.</summary>
    private sealed class Fixture : IAsyncDisposable
    {
        private readonly List<CleanupInput> _inputs = [];
        internal ThumbnailSourceLifetime<CleanupInput> Lifetime { get; } = new();

        /// <summary>Returns a borrowed probe whose final cleanup remains covered by this fixture until transfer succeeds.</summary>
        /// <param name="release">Optional external input behavior, indexed by actual disposal attempt.</param>
        /// <returns>The borrowed input retained by this fixture and, once admitted, the production controller.</returns>
        internal CleanupInput Create(Func<int, ValueTask>? release = null)
        {
            var input = new CleanupInput(release ?? (_ => ValueTask.CompletedTask));
            _inputs.Add(input);
            return input;
        }

        /// <summary>Finishes retained cleanup, then releases only probes whose ownership never completed.</summary>
        /// <returns>Completion after all test inputs have successfully retired.</returns>
        public async ValueTask DisposeAsync()
        {
            try
            {
                await CompleteAsync(Lifetime.DisposeAsync().AsTask());
            }
            catch
            {
                await CompleteAsync(Lifetime.RetryAsync());
            }
            foreach (var input in _inputs)
            {
                if (!input.Completed)
                {
                    await input.DisposeAsync();
                }
            }
        }
    }

    /// <summary>Controls only an external input's disposal; all retention, generation and retry decisions are production code.</summary>
    /// <param name="release">The external operation run for each actual disposal attempt.</param>
    private sealed class CleanupInput(Func<int, ValueTask> release) : IAsyncDisposable
    {
        /// <summary>Gets how many attempts reached the external owner.</summary>
        internal int Attempts { get; private set; }
        /// <summary>Gets whether the exact owner already retired successfully.</summary>
        internal bool Completed { get; private set; }

        /// <summary>Fails if production releases a completed owner again instead of forgetting it.</summary>
        /// <returns>The controlled cleanup outcome.</returns>
        public async ValueTask DisposeAsync()
        {
            Assert.False(Completed, "An already retired owner was disposed twice.");
            Attempts++;
            await release(Attempts);
            Completed = true;
        }
    }

    /// <summary>Supplies the actual BrowserSession boundary without a catalog, renderer or copied lifetime implementation.</summary>
    /// <param name="id">The original source identity.</param><param name="cleanup">The fixture-owned external source cleanup.</param>
    private sealed class Source(string id, CleanupInput cleanup) : IAssetSource
    {
        /// <summary>Gets the exact original identity.</summary>
        public string Id => id;
        /// <summary>Gets the source label.</summary>
        public string DisplayName => id;
        /// <summary>Gets the source's path comparison.</summary>
        public StringComparer PathComparer => StringComparer.Ordinal;
        /// <summary>Rejects payload work outside this source-retirement check.</summary>
        /// <param name="prefix">Unused prefix.</param><param name="cancellationToken">Unused read cancellation.</param>
        /// <returns>No enumeration; calling this method is a test error.</returns>
        public IAsyncEnumerable<AssetEntry> EnumerateAsync(string? prefix = null, CancellationToken cancellationToken = default)
            => throw new InvalidOperationException("This lifetime check does not enumerate assets.");
        /// <summary>Rejects payload work outside this source-retirement check.</summary>
        /// <param name="reference">Unused payload identity.</param><param name="cancellationToken">Unused read cancellation.</param>
        /// <returns>No stream; calling this method is a test error.</returns>
        public ValueTask<Stream> OpenReadAsync(AssetReference reference, CancellationToken cancellationToken = default)
            => throw new InvalidOperationException("This lifetime check does not read payloads.");
        /// <summary>Delegates to the exact external source owner retained by the fixture.</summary>
        /// <returns>The original source's controlled cleanup result.</returns>
        public ValueTask DisposeAsync() => cleanup.DisposeAsync();
    }
}
