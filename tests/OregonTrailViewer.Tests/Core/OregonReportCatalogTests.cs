using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Presentation.Reports;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class OregonReportCatalogTests
{
    [Fact]
    public void EachReportKnowsTheSizeItIsWrittenAt()
    {
        AssetCatalogEntry[] assets =
        [
            new("song", "SONG.M", "LooseWav", 1_234, null, "SONG.M", null),
            new("note, with comma", "NOTE.TXT", "File", 56, null, "NOTE.TXT", null),
        ];
        var reports = OregonReportCatalog.Create(assets);
        Assert.Equal(2, reports.Count);
        foreach (var report in reports)
        {
            using var written = new MemoryStream();
            ReportContent.WriteUtf8(report, written, TestContext.Current.CancellationToken);
            Assert.Equal(written.Length, report.SizeBytes);
        }
    }

    [Fact]
    public void AnEmptySourceHasNoReports() => Assert.Empty(OregonReportCatalog.Create([]));
}
