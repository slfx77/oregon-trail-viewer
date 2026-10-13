using System.Buffers.Binary;
using OregonTrailViewer.Core.Sf2;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Owns a synthetic two-note MIDI and explicit SoundFont without requiring a machine sound bank.</summary>
internal sealed class MidiPlaybackFixture : IDisposable
{
    private static readonly byte[] MidiBytes =
    [
        0x4d, 0x54, 0x68, 0x64, 0, 0, 0, 6, 0, 0, 0, 1, 0, 96,
        0x4d, 0x54, 0x72, 0x6b, 0, 0, 0, 20,
        0, 0x90, 60, 100, 48, 0x80, 60, 0,
        0, 0x90, 67, 80, 48, 0x80, 67, 0, 0, 0xff, 0x2f, 0
    ];

    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvMidiPlayback-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates isolated valid source files whose original bank can be replaced after admission.</summary>
    public MidiPlaybackFixture()
    {
        Directory.CreateDirectory(_root);
        MidiPath = Path.Combine(_root, "prepared.mid");
        BankPath = Path.Combine(_root, "bank.sf2");
        WriteBank(16000);
        File.WriteAllBytes(MidiPath, MidiBytes);
    }

    /// <summary>The caller-retained immutable primary input used by provider cursors.</summary>
    public string MidiPath { get; }

    /// <summary>The explicit source bank whose later replacement must not alter an admitted decoder.</summary>
    public string BankPath { get; }

    /// <summary>Replaces the original bank with a valid looping tone at the specified sample amplitude.</summary>
    /// <param name="amplitude">The signed PCM peak used to distinguish otherwise identical bank bytes.</param>
    public void WriteBank(short amplitude)
    {
        var font = new SoundFont2 { Name = "Synthetic playback bank" };
        var samples = new byte[2048];
        for (var index = 0; index < samples.Length / 2; index++)
            BinaryPrimitives.WriteInt16LittleEndian(samples.AsSpan(index * 2),
                (short)(Math.Sin(index * Math.PI / 32) * amplitude));
        font.Samples.Add(new Sf2Sample { Name = "Loop", Data = samples, EndLoop = 1024 });
        var instrument = new Sf2Instrument { Name = "Instrument" };
        var zone = new Sf2InstrumentZone();
        zone.SetKeyRange(0, 127);
        zone.SetVelocityRange(0, 127);
        zone.SetGenerator(Sf2Generator.SampleModes, 1);
        zone.SetSampleId(0);
        instrument.Zones.Add(zone);
        font.Instruments.Add(instrument);
        var preset = new Sf2Preset { Name = "Preset" };
        var presetZone = new Sf2PresetZone();
        presetZone.SetInstrument(0);
        preset.Zones.Add(presetZone);
        font.Presets.Add(preset);
        File.WriteAllBytes(BankPath, Sf2Writer.Write(font));
    }

    /// <summary>Removes only this fixture's private directory after every decoder has retired.</summary>
    public void Dispose() => Directory.Delete(_root, true);
}
