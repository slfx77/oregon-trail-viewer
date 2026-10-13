using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class SoundFontCacheTests : IDisposable
{
    private readonly string _tempDir;

    public SoundFontCacheTests()
    {
        _tempDir = Path.Combine(Path.GetTempPath(), "OtvSfCache_" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_tempDir);
    }

    public void Dispose()
    {
        if (Directory.Exists(_tempDir)) Directory.Delete(_tempDir, true);
    }

    [Fact]
    public void GetOrCreate_MissingDls_ThrowsFileNotFound()
    {
        var cache = new SoundFontCache(_tempDir, Path.Combine(_tempDir, "nonexistent.dls"));

        Assert.Throws<FileNotFoundException>(() => cache.GetOrCreate(TestContext.Current.CancellationToken));
    }

    [Fact]
    public void GetOrCreate_RealGmDls_ProducesCachedSf2()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "This test requires the local Windows gm.dls bank.");
        var gmDls = Path.Combine(
            Environment.GetFolderPath(Environment.SpecialFolder.System),
            "drivers", "gm.dls");
        Assert.SkipUnless(File.Exists(gmDls), "The required Windows bank is unavailable.");

        var cache = new SoundFontCache(_tempDir, gmDls);

        Assert.False(cache.IsPrepared);

        var path = cache.GetOrCreate(TestContext.Current.CancellationToken);

        Assert.True(File.Exists(path));
        Assert.True(cache.IsPrepared);
        Assert.True(new FileInfo(path).Length > 1_000_000);

        var secondCall = cache.GetOrCreate(TestContext.Current.CancellationToken);
        Assert.Equal(path, secondCall);
    }
}