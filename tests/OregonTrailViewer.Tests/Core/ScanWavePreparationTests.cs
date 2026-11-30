using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Playback;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Playback;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises original WAVE staging, exact embedded occurrences and independent prepared-file ownership.</summary>
public sealed class ScanWavePreparationTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvWavePreparation-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates only this fixture's synthetic original sources.</summary>
    public ScanWavePreparationTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes the fixture sources after each test has retired its prepared owners.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>A multi-buffer payload is copied unchanged and survives replacement of its original path.</summary>
    [Fact]
    public async Task LooseWaveIsIndependentAndRemovedWhenItsOwnerRetires()
    {
        var token = TestContext.Current.CancellationToken;
        var path = HeaderFixtures.WriteWave(_root, "original.wav", 8000, 1, 8, 10000);
        var original = await File.ReadAllBytesAsync(path, token);
        var node = new ScanNode(NodeKind.LooseWav, "original.wav", path) { IsChecked = true };
        string preparedPath;
        await using (var prepared = await ScanWavePreparation.PrepareAsync(node, token))
        {
            preparedPath = prepared.FilePath;
            Assert.NotEqual(path, preparedPath);
            Assert.Equal(".wav", Path.GetExtension(preparedPath));
            Assert.Equal(original, await File.ReadAllBytesAsync(preparedPath, token));
            await File.WriteAllBytesAsync(path, new byte[] { 1, 2, 3 }, token);
            Assert.Equal(original, await File.ReadAllBytesAsync(preparedPath, token));
            Assert.True(node.IsChecked);
        }
        Assert.False(File.Exists(preparedPath));
        Assert.False(Directory.Exists(Path.GetDirectoryName(preparedPath)));
        Assert.Equal(new byte[] { 1, 2, 3 }, await File.ReadAllBytesAsync(path, token));
    }

    /// <summary>Named PE resources keep their exact language while prepared bytes outlive the source container.</summary>
    [Fact]
    public async Task EmbeddedNamedLanguagesRemainDistinctAfterSourceReplacement()
    {
        var token = TestContext.Current.CancellationToken;
        var english = await File.ReadAllBytesAsync(HeaderFixtures.WriteWave(_root, "english.wav", 8000, 1, 8, 100), token);
        var german = await File.ReadAllBytesAsync(HeaderFixtures.WriteWave(_root, "german.wav", 8000, 1, 8, 300), token);
        var path = Path.Combine(_root, "sounds.dll");
        var entry = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromName("sound"), 0x409);
        await File.WriteAllBytesAsync(path, PeFixtures.Build([
            (entry, english), (entry with { LanguageId = 0x407 }, german)
        ]), token);
        var englishNode = EmbeddedNode(path, 0x409);
        var germanNode = EmbeddedNode(path, 0x407);
        await using var englishPrepared = await ScanWavePreparation.PrepareAsync(englishNode, token);
        await using var germanPrepared = await ScanWavePreparation.PrepareAsync(germanNode, token);
        await File.WriteAllBytesAsync(path, new byte[] { 4, 5, 6 }, token);
        Assert.Equal(english, await File.ReadAllBytesAsync(englishPrepared.FilePath, token));
        Assert.Equal(german, await File.ReadAllBytesAsync(germanPrepared.FilePath, token));
        Assert.Equal((ushort)0x409, englishNode.ResourceLanguageId);
        Assert.Equal((ushort)0x407, germanNode.ResourceLanguageId);
        Assert.Equal("sound", germanNode.ResourceNameString);
    }

    /// <summary>Cancellation wins before either kind attempts to open its nonexistent original input.</summary>
    [Theory]
    [InlineData(NodeKind.LooseWav)]
    [InlineData(NodeKind.EmbeddedWav)]
    public async Task CanceledPreparationDoesNotReadTheSource(NodeKind kind)
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        await cancellation.CancelAsync();
        var path = Path.Combine(_root, "not-opened.wav");
        var node = kind == NodeKind.EmbeddedWav ? EmbeddedNode(path, 0x409) : new ScanNode(kind, "wave", path);
        var failure = await Assert.ThrowsAnyAsync<OperationCanceledException>(() =>
            ScanWavePreparation.PrepareAsync(node, cancellation.Token));
        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Empty(Directory.GetFileSystemEntries(_root));
    }

    /// <summary>Unrelated scanner kinds are rejected before inspecting a source path.</summary>
    [Theory]
    [InlineData(NodeKind.LooseMid)]
    [InlineData(NodeKind.Folder)]
    public async Task UnsupportedKindsAreRejectedBeforeInputAccess(NodeKind kind)
    {
        var node = new ScanNode(kind, "unsupported", Path.Combine(_root, "missing"));
        await Assert.ThrowsAsync<NotSupportedException>(() =>
            ScanWavePreparation.PrepareAsync(node, TestContext.Current.CancellationToken));
        Assert.Empty(Directory.GetFileSystemEntries(_root));
    }

    /// <summary>An incomplete embedded identity cannot fall through to a default resource occurrence.</summary>
    [Fact]
    public async Task EmbeddedIdentityIsRequiredBeforeInputAccess()
    {
        var node = new ScanNode(NodeKind.EmbeddedWav, "missing identity", Path.Combine(_root, "missing.dll"));
        await Assert.ThrowsAsync<ArgumentException>(() =>
            ScanWavePreparation.PrepareAsync(node, TestContext.Current.CancellationToken));
        Assert.Empty(Directory.GetFileSystemEntries(_root));
    }

    /// <summary>Failed input retirement preserves both errors and the prepared file until an explicit ordered retry.</summary>
    [Fact]
    public async Task FailedDisposalRetainsPreparedFileAndOriginalErrorUntilRetry()
    {
        var token = TestContext.Current.CancellationToken;
        var path = HeaderFixtures.WriteWave(_root, "retirement.wav", 8000, 1, 8, 100);
        var bytes = await File.ReadAllBytesAsync(path, token);
        await using var input = new FailingWaveInputStream(bytes);
        PreparedMediaFile? captured = null;
        try
        {
            var failure = await Assert.ThrowsAsync<AggregateException>(() => ScanWavePreparation.PrepareLooseAsync(
                input, async (source, cancellationToken) =>
                {
                    captured = await PreparedMediaFile.CreateAsync(source, ".wav", source.Length,
                        cancellationToken: cancellationToken);
                    return captured;
                }, token));

            Assert.Collection(failure.InnerExceptions,
                original => Assert.Same(input.OriginalFailure, original),
                cleanup => Assert.Same(input.CleanupFailure, cleanup));
            var retirement = Assert.IsType<MediaInputOwner>(failure.Data[ScanWavePreparation.RetirementDataKey]);
            Assert.NotNull(captured);
            Assert.True(input.CanRead);
            Assert.Equal(2, input.DisposalAttempts);
            Assert.Equal(bytes, await File.ReadAllBytesAsync(captured.FilePath, token));

            await retirement.DisposeAsync();
            Assert.False(input.CanRead);
            Assert.Equal(3, input.DisposalAttempts);
            Assert.False(File.Exists(captured.FilePath));
            Assert.False(Directory.Exists(Path.GetDirectoryName(captured.FilePath)));
            await retirement.DisposeAsync();
            Assert.Equal(3, input.DisposalAttempts);
        }
        finally
        {
            if (captured is not null) await captured.DisposeAsync();
        }
    }

    /// <summary>A failed Shared preparation keeps storage before its cursor and source without an automatic cleanup retry.</summary>
    /// <param name="canceled">Whether the unchanged preparation failure carries the caller's cancellation token.</param>
    /// <returns>Completion after explicit failed and successful retries prove source-last retirement.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task SharedStorageRetiresBeforeOriginalCursorAndSource(bool canceled)
    {
        var token = TestContext.Current.CancellationToken;
        var cleanup = new IOException("Prepared storage is still in use.");
        using var storage = new AssetExtractionInputTestStream([]) { DisposeFailure = cleanup };
        using var input = new AssetExtractionInputTestStream([1]);
        using var source = new AssetExtractionInputTestStream([]);
        var storageOwner = new MediaInputOwner(new OregonSynchronousInput(storage));
        Exception primary = canceled ? new OperationCanceledException(token) : new IOException("Original preparation failed.");
        primary.Data[PreparedMediaFile.RetirementDataKey] = storageOwner;
        primary.Data[PreparedMediaFile.CleanupFailureDataKey] = cleanup;
        try
        {
            var failure = await Record.ExceptionAsync(() => ScanWavePreparation.PrepareLooseAsync(input,
                (_, _) => Task.FromException<PreparedMediaFile>(primary), token));

            Assert.Same(primary, failure);
            Assert.Equal(0, storage.DisposeAttempts);
            Assert.Equal(0, input.DisposeAttempts);
            Assert.Equal(0, source.DisposeAttempts);
            Assert.Same(storageOwner, primary.Data[PreparedMediaFile.RetirementDataKey]);
            Assert.Same(cleanup, primary.Data[PreparedMediaFile.CleanupFailureDataKey]);
            var retirement = Assert.IsAssignableFrom<IAsyncDisposable>(primary.Data[ScanWavePreparation.RetirementDataKey]);
            var ordered = new MediaInputOwner(retirement, new OregonSynchronousInput(source));
            Assert.Same(cleanup, await Assert.ThrowsAsync<IOException>(() => ordered.DisposeAsync().AsTask()));
            Assert.Equal(0, input.DisposeAttempts);
            Assert.Equal(0, source.DisposeAttempts);

            input.Closing = () => Assert.True(storage.Closed);
            source.Closing = () => Assert.True(input.Closed);
            storage.DisposeFailure = null;
            await ordered.DisposeAsync();
            await ordered.DisposeAsync();
            Assert.Equal(2, storage.DisposeAttempts);
            Assert.Equal(1, input.DisposeAttempts);
            Assert.Equal(1, source.DisposeAttempts);
        }
        finally { storage.DisposeFailure = null; }
    }

    /// <summary>Source opening can fail before staging publishes its local marker and still retain its exact prerequisites.</summary>
    /// <param name="snapshot">Whether the source admission failure carries Shared's seekable snapshot marker.</param>
    /// <returns>Completion after a failed opening owner retires before the original source lease.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task OpeningFailureRetiresBeforeSourceWithoutStaging(bool snapshot)
    {
        using var input = new AssetExtractionInputTestStream([]) { DisposeFailure = new IOException("Opening cleanup failed.") };
        using var source = new AssetExtractionInputTestStream([]);
        var marker = snapshot ? "SeekableInputSnapshot.InputRetirement" : ResourceContainer.InputRetirementDataKey;
        var failure = new IOException("Original source admission failed.");
        failure.Data[marker] = input;
        var wrapped = new InvalidOperationException("Preview source opening failed.", failure);
        try
        {
            var retirement = Assert.IsAssignableFrom<IAsyncDisposable>(ScanWavePreparation.GetInputRetirement(wrapped));
            Assert.Same(retirement, ScanWavePreparation.GetInputRetirement(wrapped));
            var ordered = new MediaInputOwner(retirement, new OregonSynchronousInput(source));
            Assert.Equal(0, input.DisposeAttempts);
            await Assert.ThrowsAsync<IOException>(() => ordered.DisposeAsync().AsTask());
            Assert.Equal(0, source.DisposeAttempts);
            source.Closing = () => Assert.True(input.Closed);
            input.DisposeFailure = null;
            await ordered.DisposeAsync();
            await ordered.DisposeAsync();
            Assert.Equal(2, input.DisposeAttempts);
            Assert.Equal(1, source.DisposeAttempts);
            Assert.Same(input, failure.Data[marker]);
        }
        finally { input.DisposeFailure = null; }
    }

    /// <summary>Identifies one named WAVE occurrence without discarding its PE language.</summary>
    /// <param name="path">The original synthetic module.</param>
    /// <param name="language">The exact language requested by this occurrence.</param>
    /// <returns>An original embedded node accepted by the existing converter.</returns>
    private static ScanNode EmbeddedNode(string path, ushort language) => new(NodeKind.EmbeddedWav, "sound", path)
    {
        ResourceTypeId = PeResources.RtRcData,
        ResourceNameId = 0,
        ResourceNameString = "sound",
        ResourceLanguageId = language
    };
}
