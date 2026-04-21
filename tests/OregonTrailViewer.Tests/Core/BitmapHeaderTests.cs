using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class BitmapHeaderTests : IDisposable
{
    private readonly string _dir;

    public BitmapHeaderTests()
    {
        _dir = Path.Combine(Path.GetTempPath(), "OtvBmp_" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_dir);
    }

    public void Dispose()
    {
        if (Directory.Exists(_dir)) Directory.Delete(_dir, recursive: true);
    }

    [Fact]
    public void TryRead_ReturnsDimensionsAndBpp()
    {
        var path = HeaderFixtures.WriteBitmap(_dir, "test.bmp", 42, 46, 8);

        var header = BitmapHeader.TryRead(path);

        Assert.NotNull(header);
        Assert.Equal(42, header.Value.Width);
        Assert.Equal(46, header.Value.Height);
        Assert.Equal(8, header.Value.BitsPerPixel);
    }

    [Fact]
    public void TryRead_HandlesNegativeHeightTopDown()
    {
        var path = HeaderFixtures.WriteBitmap(_dir, "topdown.bmp", 16, -16, 24);

        var header = BitmapHeader.TryRead(path);

        Assert.NotNull(header);
        Assert.Equal(16, header.Value.Height);
    }

    [Fact]
    public void TryRead_ReturnsNullOnNonBmp()
    {
        var path = Path.Combine(_dir, "not.bmp");
        File.WriteAllBytes(path, [0x00, 0x01, 0x02, 0x03, 0x04]);

        var header = BitmapHeader.TryRead(path);

        Assert.Null(header);
    }

    [Fact]
    public void TryRead_ReturnsNullOnTruncated()
    {
        var path = Path.Combine(_dir, "trunc.bmp");
        File.WriteAllBytes(path, [(byte)'B', (byte)'M']);

        var header = BitmapHeader.TryRead(path);

        Assert.Null(header);
    }
}
