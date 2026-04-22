using System.Buffers.Binary;
using MeltySynth;

namespace OregonTrailViewer.Core.Converters;

public static class MidiToWavConverter
{
    private const int SampleRate = 44100;

    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        return Convert(node, outputRoot, SoundFontCache.DefaultInstance);
    }

    internal static ConversionResult Convert(ScanNode node, string outputRoot, SoundFontCache cache)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        ArgumentNullException.ThrowIfNull(cache);

        if (node.Kind != NodeKind.LooseMid)
        {
            return ConversionResult.Fail(node, "Not a MIDI file");
        }

        string soundFontPath;
        try
        {
            soundFontPath = cache.GetOrCreate();
        }
        catch (Exception ex)
        {
            return ConversionResult.Fail(node, $"SoundFont unavailable: {ex.Message}");
        }

        try
        {
            var outDir = Path.Combine(outputRoot, "audio");
            Directory.CreateDirectory(outDir);
            var outName = Path.GetFileNameWithoutExtension(node.FilePath) + ".wav";
            var outPath = Path.Combine(outDir, outName);

            var soundFont = new SoundFont(soundFontPath);
            var synthSettings = new SynthesizerSettings(SampleRate);
            var sequencer = new MidiFileSequencer(new Synthesizer(soundFont, synthSettings));
            var midiFile = new MidiFile(node.FilePath);
            sequencer.Play(midiFile, false);

            var totalSamples = (int)Math.Ceiling(midiFile.Length.TotalSeconds * SampleRate);
            var left = new float[totalSamples];
            var right = new float[totalSamples];
            sequencer.Render(left, right);

            WriteWav(outPath, left, right, SampleRate);
            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex)
        {
            return ConversionResult.Fail(node, ex.Message);
        }
    }

    private static void WriteWav(string path, float[] left, float[] right, int sampleRate)
    {
        var sampleCount = left.Length;
        var byteCount = sampleCount * 2 * 2;
        var fileSize = 44 + byteCount;

        using var stream = File.Create(path);
        using var writer = new BinaryWriter(stream);

        writer.Write("RIFF"u8.ToArray());
        writer.Write(fileSize - 8);
        writer.Write("WAVE"u8.ToArray());

        writer.Write("fmt "u8.ToArray());
        writer.Write(16);
        writer.Write((short)1);
        writer.Write((short)2);
        writer.Write(sampleRate);
        writer.Write(sampleRate * 4);
        writer.Write((short)4);
        writer.Write((short)16);

        writer.Write("data"u8.ToArray());
        writer.Write(byteCount);

        Span<byte> buffer = stackalloc byte[4];
        for (var i = 0; i < sampleCount; i++)
        {
            var l = (short)Math.Clamp(left[i] * 32767f, short.MinValue, short.MaxValue);
            var r = (short)Math.Clamp(right[i] * 32767f, short.MinValue, short.MaxValue);
            BinaryPrimitives.WriteInt16LittleEndian(buffer[..2], l);
            BinaryPrimitives.WriteInt16LittleEndian(buffer[2..], r);
            writer.Write(buffer);
        }
    }
}