using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Dls;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Verifies the default-bank cache's publication, retry and cancellation policies with portable DLS input.</summary>
public sealed class SoundFontCacheStreamingTests
{
    /// <summary>Cancellation creates no cache output and a later uncanceled request produces the original bank bytes.</summary>
    [Fact]
    public void PreCanceledMissDoesNotCreateCacheAndRetrySucceeds()
    {
        using var fixture = new MidiBatchBankFixture(true);
        var directory = Path.Combine(fixture.Root, "cache");
        var cache = new SoundFontCache(directory, fixture.BankPath);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        cancellation.Cancel();

        var error = Assert.Throws<OperationCanceledException>(() => cache.GetOrCreate(cancellation.Token));

        Assert.Equal(cancellation.Token, error.CancellationToken);
        Assert.False(Directory.Exists(directory));
        Assert.Equal(cache.CachedSf2Path, cache.GetOrCreate(TestContext.Current.CancellationToken));
        Assert.True(cache.IsPrepared);
        Assert.Equal(DlsToSf2Converter.Convert(DownloadableSounds.Load(fixture.BankPath, TestContext.Current.CancellationToken)),
            File.ReadAllBytes(cache.CachedSf2Path));
        Assert.Equal(2, Directory.GetFiles(directory).Length);
    }

    /// <summary>Both in-memory and newly opened cache hits retain output bytes and timestamps, while honoring cancellation.</summary>
    [Fact]
    public void CacheHitsRetainFilesAndHonorCancellation()
    {
        using var fixture = new MidiBatchBankFixture(true);
        var directory = Path.Combine(fixture.Root, "cache");
        var cache = new SoundFontCache(directory, fixture.BankPath);
#pragma warning disable xUnit1051 // Exercise the retained parameterless API before token-aware cache hits.
        var path = cache.GetOrCreate();
#pragma warning restore xUnit1051
        var original = File.ReadAllBytes(path);
        var metadata = File.ReadAllBytes(cache.MetaPath);
        var time = new DateTime(2001, 2, 3, 4, 5, 6, DateTimeKind.Utc);
        File.SetLastWriteTimeUtc(path, time);
        File.SetLastWriteTimeUtc(cache.MetaPath, time);
        var reopened = new SoundFontCache(directory, fixture.BankPath);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        cancellation.Cancel();

        Assert.Throws<OperationCanceledException>(() => cache.GetOrCreate(cancellation.Token));
        Assert.Throws<OperationCanceledException>(() => reopened.GetOrCreate(cancellation.Token));
        Assert.Equal(path, cache.GetOrCreate(TestContext.Current.CancellationToken));
        Assert.Equal(path, reopened.GetOrCreate(TestContext.Current.CancellationToken));
        Assert.Equal(original, File.ReadAllBytes(path));
        Assert.Equal(metadata, File.ReadAllBytes(cache.MetaPath));
        Assert.Equal(time, File.GetLastWriteTimeUtc(path));
        Assert.Equal(time, File.GetLastWriteTimeUtc(cache.MetaPath));
    }

    /// <summary>A changed source publishes complete replacement bytes and updates the existing metadata format.</summary>
    [Fact]
    public void ChangedSourceReplacesCompleteBank()
    {
        using var fixture = new MidiBatchBankFixture(true);
        var directory = Path.Combine(fixture.Root, "cache");
        var cache = new SoundFontCache(directory, fixture.BankPath);
        var path = cache.GetOrCreate(TestContext.Current.CancellationToken);
        var original = File.ReadAllBytes(path);
        var sourceTime = File.GetLastWriteTimeUtc(fixture.BankPath);
        fixture.WriteBank(0);
        File.SetLastWriteTimeUtc(fixture.BankPath, sourceTime.AddSeconds(2));

        Assert.False(cache.IsPrepared);
        Assert.Equal(path, cache.GetOrCreate(TestContext.Current.CancellationToken));

        var replacement = File.ReadAllBytes(path);
        Assert.False(original.AsSpan().SequenceEqual(replacement));
        Assert.Equal(DlsToSf2Converter.Convert(DownloadableSounds.Load(fixture.BankPath, TestContext.Current.CancellationToken)), replacement);
        Assert.True(cache.IsPrepared);
        var info = new FileInfo(fixture.BankPath);
        Assert.Equal($"{info.Length}|{info.LastWriteTimeUtc:o}", File.ReadAllText(cache.MetaPath));
        Assert.Equal(2, Directory.GetFiles(directory).Length);
    }

    /// <summary>A Windows reader denying replacement preserves the previous output and metadata; releasing it permits retry.</summary>
    [Fact]
    public void FailedPublicationPreservesPreviousBankAndMetadata()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "Windows sharing rules are required to deny output replacement.");
        using var fixture = new MidiBatchBankFixture(true);
        var directory = Path.Combine(fixture.Root, "cache");
        var cache = new SoundFontCache(directory, fixture.BankPath);
        var path = cache.GetOrCreate(TestContext.Current.CancellationToken);
        var original = File.ReadAllBytes(path);
        var metadata = File.ReadAllBytes(cache.MetaPath);
        var sourceTime = File.GetLastWriteTimeUtc(fixture.BankPath);
        fixture.WriteBank(0);
        File.SetLastWriteTimeUtc(fixture.BankPath, sourceTime.AddSeconds(2));

        using (var reader = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.Read))
        {
            Assert.Throws<IOException>(() => cache.GetOrCreate(TestContext.Current.CancellationToken));
            Assert.Equal(original.Length, reader.Length);
            Assert.Equal(original, File.ReadAllBytes(path));
            Assert.Equal(metadata, File.ReadAllBytes(cache.MetaPath));
            Assert.Equal(2, Directory.GetFiles(directory).Length);
        }

        Assert.Equal(path, cache.GetOrCreate(TestContext.Current.CancellationToken));
        Assert.True(cache.IsPrepared);
        Assert.Equal(DlsToSf2Converter.Convert(DownloadableSounds.Load(fixture.BankPath, TestContext.Current.CancellationToken)), File.ReadAllBytes(path));
    }
}
