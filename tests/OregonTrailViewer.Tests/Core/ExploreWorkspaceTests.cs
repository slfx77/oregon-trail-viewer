using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Assets;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class ExploreWorkspaceTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvExplore-" + Guid.NewGuid().ToString("N"));
    public ExploreWorkspaceTests() => Directory.CreateDirectory(_root);
    public void Dispose() => Directory.Delete(_root, true);

    [Fact]
    public async Task SharedSourceReadsDistinctResourceNamesAndLanguages()
    {
        var token = TestContext.Current.CancellationToken;
        var numeric = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        var named = new ResourceEntry(ResourceId.FromName("../type"), ResourceId.FromName("../name"), 0x409);
        var path = Path.Combine(_root, "resource.dll");
        await File.WriteAllBytesAsync(path, PeFixtures.Build([(numeric, [1]), (numeric with { LanguageId = 0x407 }, [2]), (named, [3])]), token);
        await using var source = new OregonAssetSource(path);
        var entries = new List<AssetEntry>();
        await foreach (var entry in source.EnumerateAsync(cancellationToken: token)) entries.Add(entry);
        Assert.Equal(3, entries.Select(e => e.Reference).Distinct().Count());
        var payloads = new List<int>();
        foreach (var entry in entries)
        {
            await using var stream = await source.OpenReadAsync(entry.Reference, token);
            payloads.Add(stream.ReadByte());
        }
        Assert.Equal([1, 2, 3], payloads.Order());
        await Assert.ThrowsAsync<ArgumentException>(async () => await source.OpenReadAsync(new AssetReference("foreign", entries[0].Reference.Path), token));
        await Assert.ThrowsAnyAsync<OperationCanceledException>(async () => await source.OpenReadAsync(entries[0].Reference, new CancellationToken(true)));
    }

    [Fact]
    public async Task ReplacingSourceKeepsTheCapturedBatchOnItsOriginalSourceAndPaths()
    {
        var token = TestContext.Current.CancellationToken;
        var oldRoot = Directory.CreateDirectory(Path.Combine(_root, "old")).FullName;
        var oldNested = Directory.CreateDirectory(Path.Combine(oldRoot, "nested")).FullName;
        var newRoot = Directory.CreateDirectory(Path.Combine(_root, "new")).FullName;
        HeaderFixtures.WriteWave(oldNested, "sound.wav", 22050, 1, 8, 20);
        HeaderFixtures.WriteWave(newRoot, "sound.wav", 11025, 1, 8, 30);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(oldRoot, cancellationToken: token);
        await using var jobLease = workspace.Session.AcquireCurrent();
        var original = jobLease!.Snapshot;
        var content = await ((OregonAssetSource)original.Source).LoadAsync(token);
        var selected = content.Scan.Root.Descendants().Where(node => node.IsConvertible).ToArray();
        await workspace.OpenAsync(newRoot, cancellationToken: token);
        Assert.True(original.CancellationToken.IsCancellationRequested);
        Assert.False(workspace.Session.IsCurrent(original));
        var result = Assert.Single(await new BatchConverter(Path.Combine(_root, "output")).RunAsync(selected,
            new ConversionOptions(oldRoot), cancellationToken: token));
        Assert.True(result.Success, result.Message);
        Assert.Contains("nested", result.OutputPath!, StringComparison.Ordinal);
        Assert.Equal(await File.ReadAllBytesAsync(selected[0].FilePath, token), await File.ReadAllBytesAsync(result.OutputPath!, token));
        await using var retained = await original.Source.OpenReadAsync(new AssetReference(original.Source.Id, content.Catalog[0].Id), token);
        Assert.Equal(content.Catalog[0].SizeBytes, retained.Length);
    }

    [Fact]
    public async Task RefreshInvalidOpenAndThrowingRetirementPreserveSourceOwnership()
    {
        var token = TestContext.Current.CancellationToken;
        await File.WriteAllTextAsync(Path.Combine(_root, "asset.txt"), "payload", token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var original = workspace.Session.Current!;
        await workspace.OpenAsync(_root, cancellationToken: token);
        Assert.Same(original, workspace.Session.Current);
        await Assert.ThrowsAsync<FileNotFoundException>(() => workspace.OpenAsync(Path.Combine(_root, "missing"), cancellationToken: token));
        Assert.Same(original, workspace.Session.Current);
        await using var lease = workspace.Session.AcquireCurrent();
        using var registration = original.CancellationToken.Register(() => throw new InvalidOperationException("retirement callback"));
        await Assert.ThrowsAsync<AggregateException>(() => workspace.OpenAsync(_root, refresh: true, cancellationToken: token));
        Assert.NotSame(original, workspace.Session.Current);
        var source = (OregonAssetSource)workspace.Session.Current!.Source;
        Assert.Single((await source.LoadAsync(token)).Catalog);
    }

    /// <summary>A failed root-owned cleanup remains retryable while source admission stays closed.</summary>
    [Fact]
    public async Task FailedWorkspaceRetirementRetriesSourceAndKeepsAdmissionClosed()
    {
        var token = TestContext.Current.CancellationToken;
        var original = new IOException("First source retirement failed.");
        var source = new RetirementSource(attempt => attempt == 1
            ? ValueTask.FromException(original) : ValueTask.CompletedTask);
        await using var workspace = new ExploreWorkspace();
        await workspace.Session.ReplaceAsync(source, token);

        var failure = await Assert.ThrowsAsync<IOException>(() => workspace.DisposeAsync().AsTask());

        Assert.Same(original, failure);
        Assert.Equal(1, source.DisposeCount);
        Assert.Null(workspace.Session.Current);
        await Assert.ThrowsAsync<ObjectDisposedException>(() => workspace.OpenAsync(_root, cancellationToken: token));
        await workspace.DisposeAsync();
        Assert.Equal(2, source.DisposeCount);
        await workspace.DisposeAsync();
        Assert.Equal(2, source.DisposeCount);
    }

    /// <summary>A queued close cannot report success after an earlier close fails without retrying the retained source.</summary>
    [Fact]
    public async Task OverlappingWorkspaceRetirementRetriesAfterTheFirstFailure()
    {
        var token = TestContext.Current.CancellationToken;
        var original = new IOException("Pending source retirement failed.");
        var release = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var source = new RetirementSource(attempt => attempt == 1
            ? new ValueTask(release.Task) : ValueTask.CompletedTask);
        await using var workspace = new ExploreWorkspace();
        await workspace.Session.ReplaceAsync(source, token);
        try
        {
            var first = workspace.DisposeAsync().AsTask();
            var second = workspace.DisposeAsync().AsTask();
            Assert.False(first.IsCompleted);
            Assert.False(second.IsCompleted);
            Assert.Equal(1, source.DisposeCount);

            release.SetException(original);
            var failure = await Assert.ThrowsAsync<IOException>(() => first);
            Assert.Same(original, failure);
            await second.WaitAsync(TimeSpan.FromSeconds(5), token);
            Assert.Equal(2, source.DisposeCount);
            await workspace.DisposeAsync();
            Assert.Equal(2, source.DisposeCount);
        }
        finally
        {
            release.TrySetResult();
        }
    }

    /// <summary>Controls only source retirement, rejecting unrelated enumeration and payload access.</summary>
    /// <param name="retire">The behavior for each observed disposal attempt.</param>
    private sealed class RetirementSource(Func<int, ValueTask> retire) : IAssetSource
    {
        /// <summary>Gets the stable test source identity.</summary>
        public string Id => "retirement";

        /// <summary>Gets the source's display label.</summary>
        public string DisplayName => "Retirement";

        /// <summary>Gets the source's invariant path comparison.</summary>
        public StringComparer PathComparer => StringComparer.Ordinal;

        /// <summary>Gets the number of actual cleanup attempts.</summary>
        public int DisposeCount { get; private set; }

        /// <summary>Rejects enumeration because these checks exercise ownership only.</summary>
        /// <param name="prefix">The unused catalog prefix.</param>
        /// <param name="cancellationToken">The unused enumeration token.</param>
        /// <returns>No result; every invocation fails.</returns>
        public IAsyncEnumerable<AssetEntry> EnumerateAsync(string? prefix = null,
            CancellationToken cancellationToken = default) => throw new InvalidOperationException("Unexpected enumeration.");

        /// <summary>Rejects payload reads because these checks exercise ownership only.</summary>
        /// <param name="reference">The unused asset identity.</param>
        /// <param name="cancellationToken">The unused read token.</param>
        /// <returns>No result; every invocation fails.</returns>
        public ValueTask<Stream> OpenReadAsync(AssetReference reference, CancellationToken cancellationToken = default) =>
            throw new InvalidOperationException("Unexpected payload read.");

        /// <summary>Runs the test's exact behavior while counting actual source cleanup attempts.</summary>
        /// <returns>Completion or the test-controlled retirement failure.</returns>
        public ValueTask DisposeAsync() => retire(++DisposeCount);
    }
}
