namespace OregonTrailViewer.Core.Sf2;

/// <summary>
///     Standard SF2 generator enumeration (SoundFont 2.04 spec).
///     Only values we actually emit during DLS-to-SF2 conversion are named.
/// </summary>
public enum Sf2Generator : ushort
{
    StartAddrsOffset = 0,
    EndAddrsOffset = 1,
    StartloopAddrsOffset = 2,
    EndloopAddrsOffset = 3,
    StartAddrsCoarseOffset = 4,
    ModLfoToPitch = 5,
    VibLfoToPitch = 6,
    ModEnvToPitch = 7,
    InitialFilterFc = 8,
    InitialFilterQ = 9,
    ModLfoToFilterFc = 10,
    ModEnvToFilterFc = 11,
    EndAddrsCoarseOffset = 12,
    ModLfoToVolume = 13,
    ChorusEffectsSend = 15,
    ReverbEffectsSend = 16,
    Pan = 17,
    DelayModLfo = 21,
    FreqModLfo = 22,
    DelayVibLfo = 23,
    FreqVibLfo = 24,
    DelayModEnv = 25,
    AttackModEnv = 26,
    HoldModEnv = 27,
    DecayModEnv = 28,
    SustainModEnv = 29,
    ReleaseModEnv = 30,
    KeyNumToModEnvHold = 31,
    KeyNumToModEnvDecay = 32,
    DelayVolEnv = 33,
    AttackVolEnv = 34,
    HoldVolEnv = 35,
    DecayVolEnv = 36,
    SustainVolEnv = 37,
    ReleaseVolEnv = 38,
    KeyNumToVolEnvHold = 39,
    KeyNumToVolEnvDecay = 40,
    Instrument = 41,
    KeyRange = 43,
    VelRange = 44,
    StartloopAddrsCoarseOffset = 45,
    KeyNum = 46,
    Velocity = 47,
    InitialAttenuation = 48,
    EndloopAddrsCoarseOffset = 50,
    CoarseTune = 51,
    FineTune = 52,
    SampleId = 53,
    SampleModes = 54,
    ScaleTuning = 56,
    ExclusiveClass = 57,
    OverridingRootKey = 58
}

public enum Sf2SampleType : ushort
{
    Mono = 1,
    Right = 2,
    Left = 4,
    Linked = 8,
    RomMono = 0x8001
}

public enum Sf2SampleMode : short
{
    NoLoop = 0,
    ContinuousLoop = 1,
    NoLoopReserved = 2,
    LoopThenRelease = 3
}

public readonly record struct Sf2GenEntry(Sf2Generator Type, short Value);

public sealed class Sf2Sample
{
    public string Name { get; set; } = "Sample";

    public byte[] Data { get; init; } = [];

    public uint StartLoop { get; set; }

    public uint EndLoop { get; set; }

    public uint SampleRate { get; set; } = 44100;

    public byte OriginalPitch { get; set; } = 60;

    public sbyte PitchCorrection { get; set; }

    public Sf2SampleType SampleType { get; set; } = Sf2SampleType.Mono;
}

public sealed class Sf2InstrumentZone
{
    public List<Sf2GenEntry> Generators { get; } = new();

    public void SetGenerator(Sf2Generator type, short value)
    {
        for (var i = 0; i < Generators.Count; i++)
        {
            if (Generators[i].Type == type)
            {
                Generators[i] = new Sf2GenEntry(type, value);
                return;
            }
        }

        Generators.Add(new Sf2GenEntry(type, value));
    }

    public void SetKeyRange(byte min, byte max)
    {
        var packed = (short)((max << 8) | min);
        SetGenerator(Sf2Generator.KeyRange, packed);
    }

    public void SetVelocityRange(byte min, byte max)
    {
        var packed = (short)((max << 8) | min);
        SetGenerator(Sf2Generator.VelRange, packed);
    }

    public void SetSampleId(ushort id)
    {
        SetGenerator(Sf2Generator.SampleId, (short)id);
    }
}

public sealed class Sf2Instrument
{
    public string Name { get; set; } = "Instrument";

    public List<Sf2InstrumentZone> Zones { get; } = new();
}

public sealed class Sf2PresetZone
{
    public List<Sf2GenEntry> Generators { get; } = new();

    public void SetInstrument(ushort id)
    {
        for (var i = 0; i < Generators.Count; i++)
        {
            if (Generators[i].Type == Sf2Generator.Instrument)
            {
                Generators[i] = new Sf2GenEntry(Sf2Generator.Instrument, (short)id);
                return;
            }
        }

        Generators.Add(new Sf2GenEntry(Sf2Generator.Instrument, (short)id));
    }
}

public sealed class Sf2Preset
{
    public string Name { get; set; } = "Preset";

    public ushort Program { get; set; }

    public ushort Bank { get; set; }

    public List<Sf2PresetZone> Zones { get; } = new();
}

public sealed class SoundFont2
{
    public string Name { get; set; } = "OregonTrailViewer";

    public string Engine { get; set; } = "EMU8000";

    public string Software { get; set; } = "OregonTrailViewer";

    public List<Sf2Sample> Samples { get; } = new();

    public List<Sf2Instrument> Instruments { get; } = new();

    public List<Sf2Preset> Presets { get; } = new();
}