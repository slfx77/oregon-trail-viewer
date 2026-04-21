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
        if (Directory.Exists(_tempDir)) Directory.Delete(_tempDir, recursive: true);
    }

    [Fact]
    public void GetOrCreate_MissingDls_ThrowsFileNotFound()
    {
        var cache = new SoundFontCache(_tempDir, Path.Combine(_tempDir, "nonexistent.dls"));

        Assert.Throws<FileNotFoundException>(() => cache.GetOrCreate());
    }

    [Fact]
    public void GetOrCreate_RealGmDls_ProducesCachedSf2()
    {
        if (!OperatingSystem.IsWindows()) return;
        var gmDls = Path.Combine(
            Environment.GetFolderPath(Environment.SpecialFolder.System),
            "drivers", "gm.dls");
        if (!File.Exists(gmDls)) return;

        var cache = new SoundFontCache(_tempDir, gmDls);

        Assert.False(cache.IsPrepared);

        var path = cache.GetOrCreate();

        Assert.True(File.Exists(path));
        Assert.True(cache.IsPrepared);
        Assert.True(new FileInfo(path).Length > 1_000_000);

        var secondCall = cache.GetOrCreate();
        Assert.Equal(path, secondCall);
    }
}
