using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class SampleSmokeTests
{
    [Fact]
    public void Scan_RealOtwin32Directory_ReportsExpectedNodes()
    {
        if (!OperatingSystem.IsWindows())
        {
            return;
        }

        var samplePath = FindSampleOtwin32();
        if (samplePath is null)
        {
            return;
        }

        var result = GameFolderScanner.Scan(samplePath);

        var descendants = result.Root.Descendants().ToList();
        var midi = descendants.Count(n => n.Kind == NodeKind.LooseMid);
        var containers = descendants.Count(n => n.Kind == NodeKind.Container);
        var descriptors = descendants.Count(n => n.Kind == NodeKind.BitmapDescriptor);
        var stringTables = descendants.Count(n => n.Kind == NodeKind.StringTable);
        var rawBitmaps = descendants.Count(n => n.Kind == NodeKind.RawBitmap);

        Assert.Equal(3, midi);
        Assert.Equal(2, containers);
        Assert.True(descriptors > 0,
            $"Expected at least one positioned-bitmap descriptor inside the containers, got {descriptors}");
        Assert.True(stringTables > 0,
            $"Expected at least one string table inside the containers, got {stringTables}");
        Assert.True(rawBitmaps > 0,
            $"Expected raw RT_RCDATA hunt/location bitmaps inside OREGON32.DLL, got {rawBitmaps}");

        var huntTargets = descendants.Count(n => n.Kind == NodeKind.RawBitmap
                                                 && n.DisplayName.StartsWith("Hunt target", StringComparison.Ordinal));
        Assert.Equal(20, huntTargets);

        var cursors = descendants.Count(n => n.Kind == NodeKind.Cursor);
        Assert.True(cursors > 0,
            $"Expected at least one RT_CURSOR node (rifle cursor), got {cursors}");

        var embeddedWavs = descendants.Count(n => n.Kind == NodeKind.EmbeddedWav);
        Assert.True(embeddedWavs >= 18,
            $"Expected at least 18 embedded WAVs across the containers, got {embeddedWavs}");

        // River crossing minigame (ford/ferry/float at small rivers, separate
        // from the Columbia rafting minigame). Resource ids recovered from
        // src/otwin/reconstructed/river/river_crossing_graphics.cpp.
        var riverBackdrop = descendants.FirstOrDefault(n =>
            n.Kind == NodeKind.RawBitmap && n.ResourceNameId == 0x4E36);
        Assert.NotNull(riverBackdrop);
        Assert.Equal(300, riverBackdrop!.BitmapWidth);
        Assert.Equal(177, riverBackdrop.BitmapHeight);
    }

    private static string? FindSampleOtwin32()
    {
        var dir = new DirectoryInfo(AppContext.BaseDirectory);
        while (dir is not null)
        {
            var candidate = Path.Combine(dir.FullName, "Sample", "Oregon Trail CD", "OTWIN32");
            if (Directory.Exists(candidate))
            {
                return candidate;
            }

            dir = dir.Parent;
        }

        return null;
    }
}