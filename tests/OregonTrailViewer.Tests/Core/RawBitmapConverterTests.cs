using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class RawBitmapConverterTests : IDisposable
{
    private readonly string _outputRoot;

    public RawBitmapConverterTests()
    {
        _outputRoot = Path.Combine(Path.GetTempPath(), "OtvRawBmp_" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_outputRoot);
    }

    public void Dispose()
    {
        if (Directory.Exists(_outputRoot)) Directory.Delete(_outputRoot, true);
    }

    [Fact]
    public void Convert_RealHuntBackground_WritesNonEmptyPng()
    {
        var dll = FindOregon32Dll();
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        var node = new ScanNode(NodeKind.RawBitmap, "hunt background 0x4B00", dll)
        {
            ResourceTypeId = PeResources.RtRcData,
            ResourceNameId = 0x4B00,
            BitmapWidth = 580,
            BitmapHeight = 306
        };

        var result = RawBitmapConverter.Convert(node, _outputRoot, TestContext.Current.CancellationToken);

        Assert.True(result.Success, result.Message);
        Assert.NotNull(result.OutputPath);
        Assert.True(File.Exists(result.OutputPath));
        Assert.True(new FileInfo(result.OutputPath!).Length > 1_000,
            "Converted PNG should be more than trivially small for a 580×306 hunt background");
    }

    [Fact]
    public void Convert_RealEventImage_WritesNonEmptyPng()
    {
        var dll = FindOregon32Dll();
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        var node = new ScanNode(NodeKind.RawBitmap, "event image 0x4EEA", dll)
        {
            ResourceTypeId = PeResources.RtRcData,
            ResourceNameId = 0x4EEA,
            BitmapWidth = 300,
            BitmapHeight = 228
        };

        var result = RawBitmapConverter.Convert(node, _outputRoot, TestContext.Current.CancellationToken);

        Assert.True(result.Success, result.Message);
        Assert.True(new FileInfo(result.OutputPath!).Length > 1_000,
            "Converted PNG should be more than trivially small for a 300×228 event image");
    }

    [Fact]
    public void Convert_RealHuntTargetSprite_WritesNonEmptyPng()
    {
        var dll = FindOregon32Dll();
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        // Target 5 primary is 416×43 (8 frames of 52×43). Known from the
        // CSV plus payload-size division verified in the scanner logic.
        var node = new ScanNode(NodeKind.RawBitmap, "hunt target 5 primary 0x07D5", dll)
        {
            ResourceTypeId = PeResources.RtRcData,
            ResourceNameId = 0x07D5,
            BitmapWidth = 416,
            BitmapHeight = 43
        };

        var result = RawBitmapConverter.Convert(node, _outputRoot, TestContext.Current.CancellationToken);

        Assert.True(result.Success, result.Message);
        Assert.True(new FileInfo(result.OutputPath!).Length > 500,
            "Converted PNG should be non-trivial for an 8-frame hunt target strip");
    }

    [Fact]
    public void Convert_UnknownResourceId_Fails()
    {
        var dll = FindOregon32Dll();
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        var node = new ScanNode(NodeKind.RawBitmap, "bogus", dll)
        {
            ResourceTypeId = PeResources.RtRcData,
            ResourceNameId = 0xFFFE
        };

        var result = RawBitmapConverter.Convert(node, _outputRoot, TestContext.Current.CancellationToken);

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