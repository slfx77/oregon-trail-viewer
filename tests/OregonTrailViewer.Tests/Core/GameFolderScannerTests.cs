using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class GameFolderScannerTests : IDisposable
{
    private readonly string _root;

    public GameFolderScannerTests()
    {
        _root = Path.Combine(Path.GetTempPath(), "OtvScan_" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_root);
    }

    public void Dispose()
    {
        if (Directory.Exists(_root))
        {
            Directory.Delete(_root, true);
        }
    }

    [Fact]
    public void Scan_ClassifiesLooseBmpAndMidi()
    {
        File.WriteAllText(Path.Combine(_root, "LOGO.BMP"), "BM" + new string('\0', 100));
        File.WriteAllText(Path.Combine(_root, "SONG.MID"), "MThd" + new string('\0', 100));
        File.WriteAllText(Path.Combine(_root, "readme.txt"), "ignored");

        var result = GameFolderScanner.Scan(_root, TestContext.Current.CancellationToken);

        var kinds = result.Root.Descendants().Select(n => n.Kind).ToList();
        Assert.Contains(NodeKind.LooseBmp, kinds);
        Assert.Contains(NodeKind.LooseMid, kinds);
        Assert.DoesNotContain(NodeKind.Unsupported, kinds);
    }

    [Fact]
    public void Scan_ClassifiesMAndSFilesByWaveHeader()
    {
        HeaderFixtures.WriteWave(_root, "LAND1.M", 22050, 1, 8, 1000);
        HeaderFixtures.WriteWave(_root, "LAND1.S", 22050, 2, 8, 1000);
        File.WriteAllText(Path.Combine(_root, "NOTAUDIO.M"), "not wave");

        var result = GameFolderScanner.Scan(_root, TestContext.Current.CancellationToken);

        var waves = result.Root.Descendants().Where(n => n.Kind == NodeKind.LooseWav).ToList();
        Assert.Equal(["LAND1.M", "LAND1.S"], waves.Select(n => n.DisplayName).Order().ToArray());
        Assert.All(waves, node => Assert.Contains("22050 Hz", node.Detail));
        Assert.Contains(waves, node => node.Detail.Contains("mono"));
        Assert.Contains(waves, node => node.Detail.Contains("stereo"));
    }

    [Fact]
    public void Scan_SkipsFoldersWithNoConvertibleContent()
    {
        var empty = Path.Combine(_root, "empty");
        Directory.CreateDirectory(empty);
        File.WriteAllText(Path.Combine(empty, "notes.txt"), "ignored");

        var useful = Path.Combine(_root, "useful");
        Directory.CreateDirectory(useful);
        File.WriteAllText(Path.Combine(useful, "image.bmp"), "BM");

        var result = GameFolderScanner.Scan(_root, TestContext.Current.CancellationToken);

        var folders = result.Root.Children.Select(c => c.DisplayName).ToList();
        Assert.Contains("useful", folders);
        Assert.DoesNotContain("empty", folders);
    }

    [Fact]
    public void Scan_ThrowsWhenRootMissing()
    {
        Assert.Throws<DirectoryNotFoundException>(() => GameFolderScanner.Scan(Path.Combine(_root, "nonexistent"), TestContext.Current.CancellationToken));
    }

    [Fact]
    public void Scan_MarksPeContainersButSkipsUnsupportedPeLikeFiles()
    {
        File.WriteAllBytes(Path.Combine(_root, "fake.exe"), [(byte)'Z', (byte)'Z', 0, 0]);

        var result = GameFolderScanner.Scan(_root, TestContext.Current.CancellationToken);

        Assert.Empty(result.Root.Children);
    }
}