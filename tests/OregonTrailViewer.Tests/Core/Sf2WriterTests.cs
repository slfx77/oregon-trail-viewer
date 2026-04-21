using MeltySynth;
using OregonTrailViewer.Core.Sf2;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class Sf2WriterTests
{
    [Fact]
    public void Write_MinimalSoundFont_EmitsValidRiffSfbkHeader()
    {
        var sf2 = MakeMinimalSoundFont();

        var bytes = Sf2Writer.Write(sf2);

        Assert.True(bytes.Length > 100);
        Assert.Equal((byte)'R', bytes[0]);
        Assert.Equal((byte)'I', bytes[1]);
        Assert.Equal((byte)'F', bytes[2]);
        Assert.Equal((byte)'F', bytes[3]);
        Assert.Equal((byte)'s', bytes[8]);
        Assert.Equal((byte)'f', bytes[9]);
        Assert.Equal((byte)'b', bytes[10]);
        Assert.Equal((byte)'k', bytes[11]);
    }

    [Fact]
    public void Write_MinimalSoundFont_LoadsInMeltySynth()
    {
        var sf2 = MakeMinimalSoundFont();

        var bytes = Sf2Writer.Write(sf2);

        using var ms = new MemoryStream(bytes);
        var soundFont = new SoundFont(ms);

        Assert.NotNull(soundFont);
        Assert.Single(soundFont.Presets);
        Assert.Single(soundFont.Instruments);
        Assert.Single(soundFont.SampleHeaders);
        Assert.Equal("TestPreset", soundFont.Presets[0].Name);
        Assert.Equal("TestInstrument", soundFont.Instruments[0].Name);
        Assert.Equal("TestSample", soundFont.SampleHeaders[0].Name);
    }

    private static SoundFont2 MakeMinimalSoundFont()
    {
        var sampleBytes = new byte[2048];
        for (var i = 0; i < sampleBytes.Length / 2; i++)
        {
            var v = (short)(Math.Sin(i * 2 * Math.PI / 64) * 16384);
            sampleBytes[i * 2] = (byte)(v & 0xFF);
            sampleBytes[i * 2 + 1] = (byte)((v >> 8) & 0xFF);
        }

        var sf2 = new SoundFont2 { Name = "Test" };

        sf2.Samples.Add(new Sf2Sample
        {
            Name = "TestSample",
            Data = sampleBytes,
            SampleRate = 44100,
            OriginalPitch = 60,
            SampleType = Sf2SampleType.Mono,
            EndLoop = (uint)(sampleBytes.Length / 2),
        });

        var instrument = new Sf2Instrument { Name = "TestInstrument" };
        var zone = new Sf2InstrumentZone();
        zone.SetKeyRange(0, 127);
        zone.SetVelocityRange(0, 127);
        zone.SetSampleId(0);
        instrument.Zones.Add(zone);
        sf2.Instruments.Add(instrument);

        var preset = new Sf2Preset { Name = "TestPreset", Program = 0, Bank = 0 };
        var pzone = new Sf2PresetZone();
        pzone.SetInstrument(0);
        preset.Zones.Add(pzone);
        sf2.Presets.Add(preset);

        return sf2;
    }
}
