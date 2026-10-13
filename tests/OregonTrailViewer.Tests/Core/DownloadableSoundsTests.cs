using OregonTrailViewer.Core.Dls;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class DownloadableSoundsTests
{
    [Fact]
    public void Load_RealWindowsGmDls_ReturnsPopulatedSamplesAndInstruments()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "This test requires the local Windows gm.dls bank.");
        var gmDls = Path.Combine(
            Environment.GetFolderPath(Environment.SpecialFolder.System),
            "drivers",
            "gm.dls");
        Assert.SkipUnless(File.Exists(gmDls), "The required Windows bank is unavailable.");

        var dls = DownloadableSounds.Load(gmDls, TestContext.Current.CancellationToken);

        Assert.NotEmpty(dls.Samples);
        Assert.NotEmpty(dls.Instruments);
        Assert.True(dls.Samples.Count > 100,
            $"Expected more than 100 samples in gm.dls, got {dls.Samples.Count}");
        Assert.True(dls.Instruments.Count >= 128,
            $"Expected at least 128 GM instruments, got {dls.Instruments.Count}");
    }

    [Fact]
    public void Load_RealWindowsGmDls_HasDrumKit()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "This test requires the local Windows gm.dls bank.");
        var gmDls = Path.Combine(
            Environment.GetFolderPath(Environment.SpecialFolder.System),
            "drivers",
            "gm.dls");
        Assert.SkipUnless(File.Exists(gmDls), "The required Windows bank is unavailable.");

        var dls = DownloadableSounds.Load(gmDls, TestContext.Current.CancellationToken);

        Assert.Contains(dls.Instruments, i => i.IsDrumKit);
    }

    [Fact]
    public void Load_RealWindowsGmDls_SamplesHaveAudioData()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "This test requires the local Windows gm.dls bank.");
        var gmDls = Path.Combine(
            Environment.GetFolderPath(Environment.SpecialFolder.System),
            "drivers",
            "gm.dls");
        Assert.SkipUnless(File.Exists(gmDls), "The required Windows bank is unavailable.");

        var dls = DownloadableSounds.Load(gmDls, TestContext.Current.CancellationToken);

        Assert.All(dls.Samples, sample =>
        {
            Assert.True(sample.SampleData.Length > 0, $"Sample '{sample.Name}' has empty data");
            Assert.Equal(1, sample.FormatTag);
            Assert.InRange(sample.SampleRate, 8000, 96000);
        });
    }

    [Fact]
    public void Load_RealWindowsGmDls_InstrumentsHaveRegions()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "This test requires the local Windows gm.dls bank.");
        var gmDls = Path.Combine(
            Environment.GetFolderPath(Environment.SpecialFolder.System),
            "drivers",
            "gm.dls");
        Assert.SkipUnless(File.Exists(gmDls), "The required Windows bank is unavailable.");

        var dls = DownloadableSounds.Load(gmDls, TestContext.Current.CancellationToken);

        Assert.All(dls.Instruments, i =>
        {
            Assert.NotEmpty(i.Regions);
            Assert.All(i.Regions, r =>
            {
                Assert.True(r.WaveLink.TableIndex >= 0);
                Assert.True(r.WaveLink.TableIndex < dls.Samples.Count);
            });
        });
    }
}