using OregonTrailViewer.Core.Sf2;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Builds literal synthetic banks whose predecessor output was captured before the stream writer changed.</summary>
internal static class Sf2StreamingFixture
{
    /// <summary>Recreates one model from the independent PowerShell predecessor capture.</summary>
    /// <param name="kind">The frozen empty, minimal, multi-sample or odd-length scenario.</param>
    /// <returns>A fresh bank with independently owned deterministic sample arrays.</returns>
    internal static SoundFont2 Create(string kind) => kind switch
    {
        "empty" => new SoundFont2(),
        "minimal" => CreateMinimal(),
        "multi" => CreateMulti(),
        "odd" => CreateOdd(),
        _ => throw new ArgumentException("Unknown predecessor fixture.", nameof(kind))
    };

    /// <summary>Builds a complete one-preset bank with two literal signed PCM samples.</summary>
    /// <returns>The same minimal model passed to the unchanged predecessor assembly.</returns>
    private static SoundFont2 CreateMinimal()
    {
        var font = new SoundFont2 { Name = "Minimal" };
        font.Samples.Add(new Sf2Sample { Name = "Tiny", Data = [0, 128, 255, 127] });
        var instrument = new Sf2Instrument { Name = "Instrument" };
        var zone = new Sf2InstrumentZone();
        zone.SetKeyRange(0, 127);
        zone.SetVelocityRange(0, 127);
        zone.SetSampleId(0);
        instrument.Zones.Add(zone);
        font.Instruments.Add(instrument);
        var preset = new Sf2Preset { Name = "Preset" };
        var presetZone = new Sf2PresetZone();
        presetZone.SetInstrument(0);
        preset.Zones.Add(presetZone);
        font.Presets.Add(preset);
        return font;
    }

    /// <summary>Exercises long and embedded-NUL names, ASCII fallback, padding, loop clamping and generator insertion order.</summary>
    /// <returns>A two-instrument bank with large, short and empty PCM samples.</returns>
    private static SoundFont2 CreateMulti()
    {
        var font = CreateMinimal();
        font.Name = "Pad é Bank";
        font.Engine = "EMU8000";
        font.Software = "Odd";
        font.Samples.Clear();
        font.Samples.Add(new Sf2Sample
        {
            Name = "Long sample name beyond twenty é",
            Data = Pattern(131074, 3),
            StartLoop = 11,
            EndLoop = 999999,
            SampleRate = 22050,
            OriginalPitch = 47,
            PitchCorrection = -17,
            SampleType = Sf2SampleType.Left
        });
        font.Samples.Add(new Sf2Sample
        {
            Name = "Right\0voice",
            Data = Pattern(258, 91),
            StartLoop = 300,
            EndLoop = 1,
            SampleRate = 44100,
            OriginalPitch = 84,
            PitchCorrection = 12,
            SampleType = Sf2SampleType.Right
        });
        font.Samples.Add(new Sf2Sample { Name = "Empty", StartLoop = 2, EndLoop = 7, SampleRate = 8000 });
        var instrument = font.Instruments[0];
        instrument.Name = "Instrument beyond nineteen é";
        var zone = instrument.Zones[0];
        zone.SetKeyRange(0, 60);
        zone.SetVelocityRange(2, 99);
        zone.SetGenerator(Sf2Generator.Pan, -250);
        zone.SetGenerator(Sf2Generator.SampleModes, 1);
        var secondZone = new Sf2InstrumentZone();
        secondZone.SetSampleId(1);
        secondZone.SetGenerator(Sf2Generator.Pan, 250);
        secondZone.SetKeyRange(61, 127);
        instrument.Zones.Add(secondZone);
        var secondInstrument = new Sf2Instrument { Name = "Second" };
        var emptyZone = new Sf2InstrumentZone();
        emptyZone.SetSampleId(2);
        secondInstrument.Zones.Add(emptyZone);
        font.Instruments.Add(secondInstrument);
        var preset = font.Presets[0];
        preset.Name = "Preset name beyond nineteen é";
        preset.Program = 127;
        preset.Bank = 128;
        preset.Zones[0].Generators.Add(new Sf2GenEntry(Sf2Generator.InitialAttenuation, 23));
        var nextPreset = new Sf2Preset { Name = "Second", Program = 4 };
        var nextZone = new Sf2PresetZone();
        nextZone.SetInstrument(1);
        nextPreset.Zones.Add(nextZone);
        font.Presets.Add(nextPreset);
        return font;
    }

    /// <summary>Preserves predecessor byte placement when odd sample lengths consume part of the final zero padding.</summary>
    /// <returns>A bank with five-, three- and two-byte samples in that original order.</returns>
    private static SoundFont2 CreateOdd()
    {
        var font = CreateMinimal();
        font.Name = "Odd";
        font.Samples.Clear();
        font.Samples.Add(new Sf2Sample { Name = "Five", Data = [1, 2, 3, 4, 5] });
        font.Samples.Add(new Sf2Sample { Name = "Three", Data = [6, 7, 8] });
        font.Samples.Add(new Sf2Sample { Name = "Two", Data = [9, 10] });
        return font;
    }

    /// <summary>Fills bytes using integer arithmetic independent of encoders, floating point and the writer.</summary>
    /// <param name="length">The exact fixture byte count.</param>
    /// <param name="seed">The starting byte distinguishing the sample.</param>
    /// <returns>The deterministic PCM payload used in the frozen predecessor capture.</returns>
    private static byte[] Pattern(int length, int seed)
    {
        var bytes = new byte[length];
        for (var index = 0; index < bytes.Length; index++) bytes[index] = (byte)((index * 17 + seed) & 255);
        return bytes;
    }
}
