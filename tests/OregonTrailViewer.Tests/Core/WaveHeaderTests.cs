using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class WaveHeaderTests : IDisposable
{
    private readonly string _dir;

    public WaveHeaderTests()
    {
        _dir = Path.Combine(Path.GetTempPath(), "OtvWav_" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_dir);
    }

    public void Dispose()
    {
        if (Directory.Exists(_dir)) Directory.Delete(_dir, recursive: true);
    }

    [Fact]
    public void TryRead_ReturnsFormatAndDuration()
    {
        var path = HeaderFixtures.WriteWave(_dir, "sample.wav", 22050, 1, 8, 500);

        var header = WaveHeader.TryRead(path);

        Assert.NotNull(header);
        Assert.Equal(22050, header.Value.SampleRate);
        Assert.Equal(1, header.Value.Channels);
        Assert.Equal(8, header.Value.BitsPerSample);
        Assert.InRange(header.Value.DurationMs, 490, 510);
    }

    [Fact]
    public void TryRead_ReadsStereo16BitAt44k()
    {
        var path = HeaderFixtures.WriteWave(_dir, "stereo.wav", 44100, 2, 16, 1000);

        var header = WaveHeader.TryRead(path);

        Assert.NotNull(header);
        Assert.Equal(44100, header.Value.SampleRate);
        Assert.Equal(2, header.Value.Channels);
        Assert.Equal(16, header.Value.BitsPerSample);
    }

    [Fact]
    public void TryRead_ReturnsNullOnNonRiff()
    {
        var path = Path.Combine(_dir, "not.wav");
        File.WriteAllText(path, "this is not wave");

        var header = WaveHeader.TryRead(path);

        Assert.Null(header);
    }
}
