using MeltySynth;
using OregonTrailViewer.Core.Dls;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class DlsToSf2IntegrationTests
{
    [Fact]
    public void Convert_RealGmDls_ProducesSf2LoadableByMeltySynth()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "This test requires the local Windows gm.dls bank.");
        var gmDls = GmDlsPath();
        Assert.SkipUnless(File.Exists(gmDls), "The required Windows bank is unavailable.");

        var dls = DownloadableSounds.Load(gmDls, TestContext.Current.CancellationToken);
        var sf2Bytes = DlsToSf2Converter.Convert(dls);

        Assert.True(sf2Bytes.Length > 1_000_000,
            $"Expected converted SF2 to be > 1MB for full gm.dls, got {sf2Bytes.Length}");

        using var ms = new MemoryStream(sf2Bytes);
        var soundFont = new SoundFont(ms);

        Assert.True(soundFont.Presets.Count >= 128,
            $"Expected at least 128 GM presets, got {soundFont.Presets.Count}");
        Assert.True(soundFont.Instruments.Count >= 128);
        Assert.True(soundFont.SampleHeaders.Count >= 100);
    }

    [Fact]
    public void Convert_RealGmDls_RendersMidiThroughMeltySynth()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "This test requires the local Windows gm.dls bank.");
        var gmDls = GmDlsPath();
        Assert.SkipUnless(File.Exists(gmDls), "The required Windows bank is unavailable.");

        var midiPath = FindSampleMidi();
        Assert.SkipUnless(midiPath is not null, "The required game corpus fixture is unavailable.");

        var dls = DownloadableSounds.Load(gmDls, TestContext.Current.CancellationToken);
        var sf2Bytes = DlsToSf2Converter.Convert(dls);

        using var sf2Stream = new MemoryStream(sf2Bytes);
        var soundFont = new SoundFont(sf2Stream);
        var synth = new Synthesizer(soundFont, new SynthesizerSettings(44100));
        var sequencer = new MidiFileSequencer(synth);
        var midi = new MidiFile(midiPath);
        sequencer.Play(midi, false);

        var seconds = Math.Min(5, midi.Length.TotalSeconds);
        var sampleCount = (int)(seconds * 44100);
        var left = new float[sampleCount];
        var right = new float[sampleCount];
        sequencer.Render(left, right);

        var hasAudio = false;
        for (var i = 0; i < left.Length; i++)
        {
            if (Math.Abs(left[i]) > 0.001f || Math.Abs(right[i]) > 0.001f)
            {
                hasAudio = true;
                break;
            }
        }

        Assert.True(hasAudio, "Expected non-silent PCM from MeltySynth rendering the first 5s of GRUELING.MID");
    }

    private static string GmDlsPath()
    {
        return Path.Combine(
            Environment.GetFolderPath(Environment.SpecialFolder.System),
            "drivers",
            "gm.dls");
    }

    private static string? FindSampleMidi()
    {
        var dir = new DirectoryInfo(AppContext.BaseDirectory);
        while (dir is not null)
        {
            var candidate = Path.Combine(
                dir.FullName, "Sample", "Oregon Trail CD", "OTWIN32", "GRUELING.MID");
            if (File.Exists(candidate)) return candidate;
            dir = dir.Parent;
        }

        return null;
    }
}