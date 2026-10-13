using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class WaveAudioConverterTests : IDisposable
{
    private readonly string _dir;
    private readonly string _outDir;

    public WaveAudioConverterTests()
    {
        _dir = Path.Combine(Path.GetTempPath(), "OtvWaveConvert_" + Guid.NewGuid().ToString("N"));
        _outDir = Path.Combine(_dir, "out");
        Directory.CreateDirectory(_dir);
    }

    public void Dispose()
    {
        if (Directory.Exists(_dir)) Directory.Delete(_dir, true);
    }

    [Fact]
    public void Convert_CopiesMFileToWaveOutputWithSourceExtension()
    {
        var source = HeaderFixtures.WriteWave(_dir, "LAND1.M", 22050, 1, 8, 500);
        var node = new ScanNode(NodeKind.LooseWav, "LAND1.M", source);

        var result = WaveAudioConverter.Convert(node, _outDir, TestContext.Current.CancellationToken);

        Assert.True(result.Success, result.Message);
        Assert.Equal(Path.Combine(_outDir, "audio", "wave", "LAND1.m.wav"), result.OutputPath);
        Assert.True(File.Exists(result.OutputPath));

        var header = WaveHeader.TryRead(result.OutputPath);
        Assert.NotNull(header);
        Assert.Equal(22050, header.Value.SampleRate);
        Assert.Equal(1, header.Value.Channels);
        Assert.Equal(8, header.Value.BitsPerSample);
    }

    [Fact]
    public void Convert_DoesNotCollideMAndSFilesWithSameBaseName()
    {
        var mono = HeaderFixtures.WriteWave(_dir, "LAND1.M", 22050, 1, 8, 250);
        var stereo = HeaderFixtures.WriteWave(_dir, "LAND1.S", 22050, 2, 8, 250);

        var monoResult = WaveAudioConverter.Convert(new ScanNode(NodeKind.LooseWav, "LAND1.M", mono), _outDir, TestContext.Current.CancellationToken);
        var stereoResult = WaveAudioConverter.Convert(new ScanNode(NodeKind.LooseWav, "LAND1.S", stereo), _outDir, TestContext.Current.CancellationToken);

        Assert.True(monoResult.Success, monoResult.Message);
        Assert.True(stereoResult.Success, stereoResult.Message);
        Assert.Equal(Path.Combine(_outDir, "audio", "wave", "LAND1.m.wav"), monoResult.OutputPath);
        Assert.Equal(Path.Combine(_outDir, "audio", "wave", "LAND1.s.wav"), stereoResult.OutputPath);

        var stereoHeader = WaveHeader.TryRead(stereoResult.OutputPath!);
        Assert.NotNull(stereoHeader);
        Assert.Equal(2, stereoHeader.Value.Channels);
    }

    [Fact]
    public void Convert_RejectsInvalidWaveHeader()
    {
        var source = Path.Combine(_dir, "NOTAUDIO.M");
        File.WriteAllText(source, "not riff");
        var node = new ScanNode(NodeKind.LooseWav, "NOTAUDIO.M", source);

        var result = WaveAudioConverter.Convert(node, _outDir, TestContext.Current.CancellationToken);

        Assert.False(result.Success);
        Assert.Null(result.OutputPath);
    }
}