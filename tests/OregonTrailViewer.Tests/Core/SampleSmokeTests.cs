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

        Assert.Equal(3, midi);
        Assert.Equal(2, peContainers);
        Assert.True(descriptors > 0,
            $"Expected at least one positioned-bitmap descriptor inside the PE containers, got {descriptors}");
        Assert.True(stringTables > 0,
            $"Expected at least one string table inside the PE containers, got {stringTables}");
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
