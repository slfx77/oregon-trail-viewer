using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class CursorConverterTests : IDisposable
{
    private readonly string _outputRoot;

    public CursorConverterTests()
    {
        _outputRoot = Path.Combine(Path.GetTempPath(), "OtvCursor_" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_outputRoot);
    }

    public void Dispose()
    {
        if (Directory.Exists(_outputRoot)) Directory.Delete(_outputRoot, recursive: true);
    }

    [Fact]
    public void Convert_RealRifleCursor_Writes32x32Png()
    {
        var dll = FindOregon32Dll();
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        var node = new ScanNode(NodeKind.Cursor, "Cursor 0x0960", dll)
        {
            ResourceTypeId = PeResources.RtGroupCursor,
            ResourceNameId = 0x0960
        };

        var result = CursorConverter.Convert(node, _outputRoot, TestContext.Current.CancellationToken);

        Assert.True(result.Success, result.Message);
        Assert.NotNull(result.OutputPath);
        using var image = Image.Load<Rgba32>(result.OutputPath!);
        Assert.Equal(32, image.Width);
        Assert.Equal(32, image.Height);

        // The cursor is monochrome with an AND mask — there should be a mix
        // of fully opaque and fully transparent pixels.
        var opaqueCount = 0;
        var transparentCount = 0;
        image.ProcessPixelRows(accessor =>
        {
            for (var y = 0; y < accessor.Height; y++)
            {
                var row = accessor.GetRowSpan(y);
                foreach (var px in row)
                {
                    if (px.A == 0) transparentCount++;
                    else if (px.A == 255) opaqueCount++;
                }
            }
        });
        Assert.True(opaqueCount > 0, "Expected some opaque cursor pixels");
        Assert.True(transparentCount > 0, "Expected AND-masked transparent pixels");
    }

    [Fact]
    public void Convert_WrongKind_Fails()
    {
        var node = new ScanNode(NodeKind.LooseBmp, "bogus", Path.Combine(_outputRoot, "nowhere.bmp"));
        var result = CursorConverter.Convert(node, _outputRoot, TestContext.Current.CancellationToken);
        Assert.False(result.Success);
    }

    private static string? FindOregon32Dll()
    {
        var dir = new DirectoryInfo(AppContext.BaseDirectory);
        while (dir is not null)
        {
            var candidate = Path.Combine(
                dir.FullName, "Sample", "Oregon Trail CD", "OTWIN32", "OREGON32.DLL");
            if (File.Exists(candidate)) return candidate;
            dir = dir.Parent;
        }

        return null;
    }
}
