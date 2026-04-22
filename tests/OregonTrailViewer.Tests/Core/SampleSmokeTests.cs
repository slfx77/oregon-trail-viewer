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
        var peContainers = descendants.Count(n => n.Kind == NodeKind.PeContainer);
        var descriptors = descendants.Count(n => n.Kind == NodeKind.PeBitmapDescriptor);
        var stringTables = descendants.Count(n => n.Kind == NodeKind.PeStringTable);
        var rawBitmaps = descendants.Count(n => n.Kind == NodeKind.PeRawBitmap);

        Assert.Equal(3, midi);
        Assert.Equal(2, peContainers);
        Assert.True(descriptors > 0,
            $"Expected at least one positioned-bitmap descriptor inside the PE containers, got {descriptors}");
        Assert.True(stringTables > 0,
            $"Expected at least one string table inside the PE containers, got {stringTables}");
        Assert.True(rawBitmaps > 0,
            $"Expected raw RT_RCDATA hunt/location bitmaps inside OREGON32.DLL, got {rawBitmaps}");

        var huntTargets = descendants.Count(n => n.Kind == NodeKind.PeRawBitmap
                                                 && n.DisplayName.StartsWith("Hunt target", StringComparison.Ordinal));
        Assert.Equal(20, huntTargets);

        var cursors = descendants.Count(n => n.Kind == NodeKind.PeCursor);
        Assert.True(cursors > 0,
            $"Expected at least one RT_CURSOR node (rifle cursor), got {cursors}");

        var embeddedWavs = descendants.Count(n => n.Kind == NodeKind.PeEmbeddedWav);
        Assert.True(embeddedWavs >= 18,
            $"Expected at least 18 embedded WAVs across the PE containers, got {embeddedWavs}");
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