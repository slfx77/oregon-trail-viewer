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

    /// <summary>Reads both cursor dimension WORDs before applying the existing masked-image height policy.</summary>
    /// <param name="groupHex">A fixed twenty-byte group resource with explicit WORD fields.</param>
    /// <param name="expectedWidth">The visible width declared by the fixture.</param>
    /// <param name="expectedHeight">The visible height declared by the fixture.</param>
    [Theory]
    [InlineData("0000020001002000400001000100340100000100", 32, 32)]
    [InlineData("0000020001002001400201000100010000000100", 288, 288)]
    [InlineData("0000020001000001000201000100010000000100", 256, 256)]
    [InlineData("0000020001000000000001000100010000000100", 256, 256)]
    public void Scan_CursorGroupUsesWordDimensions(string groupHex, int expectedWidth, int expectedHeight)
    {
        var path = Path.Combine(_root, "cursors.dll");
        var group = new ResourceEntry(ResourceId.FromId(PeResources.RtGroupCursor), ResourceId.FromId(0x0960), 0x0409);
        var pixels = new ResourceEntry(ResourceId.FromId(PeResources.RtCursor), ResourceId.FromId(1), 0x0409);
        // Metadata discovery inspects only the referenced pixel resource's extent.
        File.WriteAllBytes(path, PeFixtures.Build([(group, Convert.FromHexString(groupHex)), (pixels, new byte[308])]));

        var result = GameFolderScanner.Scan(path, TestContext.Current.CancellationToken);

        var cursor = Assert.Single(result.Root.Children);
        Assert.Equal(NodeKind.Cursor, cursor.Kind);
        Assert.Equal(expectedWidth, cursor.BitmapWidth);
        Assert.Equal(expectedHeight, cursor.BitmapHeight);
        Assert.Equal(group, cursor.ResourceIdentity);
        Assert.Equal(308, cursor.SizeBytes);
    }

    /// <summary>Preserves valid bottom-up and top-down bitmap dimensions from their DIB headers.</summary>
    /// <param name="height">The signed DIB storage height.</param>
    [Theory]
    [InlineData(17)]
    [InlineData(-17)]
    public void Scan_StandardBitmapPreservesSignedHeight(int height)
    {
        var path = Path.Combine(_root, "bitmap.dll");
        var bitmap = new ResourceEntry(ResourceId.FromId(PeResources.RtBitmap), ResourceId.FromId(1), 0x0409);
        File.WriteAllBytes(path, PeFixtures.Build([(bitmap, BitmapMetadata(23, height))]));

        var result = GameFolderScanner.Scan(path, TestContext.Current.CancellationToken);

        var node = Assert.Single(result.Root.Children);
        Assert.Equal(NodeKind.StandardBitmap, node.Kind);
        Assert.Equal(23, node.BitmapWidth);
        Assert.Equal(17, node.BitmapHeight);
        Assert.Equal(bitmap, node.ResourceIdentity);
    }

    /// <summary>An unrepresentable DIB height is skipped without aborting another resource's classification.</summary>
    [Fact]
    public void Scan_MinimumBitmapHeightDoesNotHideLaterResource()
    {
        var path = Path.Combine(_root, "mixed.dll");
        var malformed = new ResourceEntry(ResourceId.FromId(PeResources.RtBitmap), ResourceId.FromId(1), 0x0409);
        var valid = new ResourceEntry(ResourceId.FromId(PeResources.RtBitmap), ResourceId.FromId(2), 0x0409);
        File.WriteAllBytes(path, PeFixtures.Build([
            (malformed, BitmapMetadata(23, int.MinValue)), (valid, BitmapMetadata(31, -19))]));

        var result = GameFolderScanner.Scan(path, TestContext.Current.CancellationToken);

        var node = Assert.Single(result.Root.Children);
        Assert.Equal(valid, node.ResourceIdentity);
        Assert.Equal(31, node.BitmapWidth);
        Assert.Equal(19, node.BitmapHeight);
    }

    /// <summary>Authors just the fixed DIB metadata inspected during scanning, without a decoder fixture.</summary>
    /// <param name="width">The positive bitmap width.</param>
    /// <param name="height">The signed storage height, including malformed boundary fixtures.</param>
    /// <returns>A forty-byte BITMAPINFOHEADER with one plane and 24-bit pixels.</returns>
    private static byte[] BitmapMetadata(int width, int height)
    {
        var header = new byte[40];
        PeFixtures.U32(header, 0, 40);
        PeFixtures.U32(header, 4, (uint)width);
        PeFixtures.U32(header, 8, unchecked((uint)height));
        header[12] = 1;
        header[14] = 24;
        return header;
    }
}
