using System.Buffers.Binary;
using System.Text;

namespace OregonTrailViewer.Core.Sf2;

/// <summary>
///     Writes a <see cref="SoundFont2" /> in-memory model to a valid SF2 file.
///     Implements the subset of the SoundFont 2.04 spec needed to round-trip
///     GM-style banks through MeltySynth: INFO/sdta/pdta lists with phdr,
///     pbag, pmod, pgen, inst, ibag, imod, igen, shdr sub-chunks.
/// </summary>
public static class Sf2Writer
{
    private const int SampleTerminatorZeroes = 46;

    public static byte[] Write(SoundFont2 soundFont)
    {
        ArgumentNullException.ThrowIfNull(soundFont);

        var info = BuildInfoList(soundFont);

        var (sdta, sampleOffsets) = BuildSampleData(soundFont);

        var pdta = BuildPdtaList(soundFont, sampleOffsets);

        using var ms = new MemoryStream();
        using var writer = new BinaryWriter(ms);

        var bodySize = 4 + info.Length + sdta.Length + pdta.Length;
        writer.Write(Ascii("RIFF"));
        writer.Write((uint)bodySize);
        writer.Write(Ascii("sfbk"));
        writer.Write(info);
        writer.Write(sdta);
        writer.Write(pdta);
        return ms.ToArray();
    }

    private static byte[] BuildInfoList(SoundFont2 soundFont)
    {
        using var ms = new MemoryStream();
        using var writer = new BinaryWriter(ms);

        writer.Write(Ascii("LIST"));
        var sizePos = ms.Position;
        writer.Write(0u);
        writer.Write(Ascii("INFO"));

        // ifil: SoundFont version (major 2, minor 4)
        WriteChunk(writer, "ifil", 4, writer =>
        {
            writer.Write((ushort)2);
            writer.Write((ushort)4);
        });

        WriteZString(writer, "isng", soundFont.Engine);
        WriteZString(writer, "INAM", soundFont.Name);
        WriteZString(writer, "ISFT", soundFont.Software);

        var list = ms.ToArray();
        var listSize = list.Length - 8;
        BinaryPrimitives.WriteUInt32LittleEndian(list.AsSpan((int)sizePos, 4), (uint)listSize);
        return list;
    }

    private static (byte[] Chunk, uint[] SampleStarts) BuildSampleData(SoundFont2 soundFont)
    {
        var starts = new uint[soundFont.Samples.Count + 1];
        var totalShorts = 0;
        for (var i = 0; i < soundFont.Samples.Count; i++)
        {
            starts[i] = (uint)totalShorts;
            var sampleShorts = soundFont.Samples[i].Data.Length / 2;
            totalShorts += sampleShorts + SampleTerminatorZeroes;
        }

        starts[^1] = (uint)totalShorts;

        var totalBytes = totalShorts * 2;
        var smplData = new byte[totalBytes];
        var offset = 0;
        foreach (var data in soundFont.Samples.Select(s => s.Data))
        {
            Array.Copy(data, 0, smplData, offset, data.Length);
            offset += data.Length + SampleTerminatorZeroes * 2;
        }

        using var ms = new MemoryStream();
        using var writer = new BinaryWriter(ms);
        writer.Write(Ascii("LIST"));
        writer.Write((uint)(4 + 8 + totalBytes));
        writer.Write(Ascii("sdta"));
        writer.Write(Ascii("smpl"));
        writer.Write((uint)totalBytes);
        writer.Write(smplData);
        PadEven(writer);
        return (ms.ToArray(), starts);
    }

    private static byte[] BuildPdtaList(SoundFont2 soundFont, uint[] sampleStarts)
    {
        using var ms = new MemoryStream();
        using var writer = new BinaryWriter(ms);

        writer.Write(Ascii("LIST"));
        var sizePos = ms.Position;
        writer.Write(0u);
        writer.Write(Ascii("pdta"));

        // Preset bag + generator + modulator tables. Two flat lists run in
        // parallel per preset: one entry per zone, plus a terminal sentinel.
        var pbag = new List<(ushort Gen, ushort Mod)>();
        var pgen = new List<Sf2GenEntry>();
        var phdr = new List<(string Name, ushort Program, ushort Bank, ushort BagIndex)>();

        foreach (var preset in soundFont.Presets)
        {
            phdr.Add((preset.Name, preset.Program, preset.Bank, (ushort)pbag.Count));
            foreach (var zone in preset.Zones)
            {
                pbag.Add(((ushort)pgen.Count, 0));
                foreach (var gen in zone.Generators)
                {
                    pgen.Add(gen);
                }
            }
        }

        // Terminal entries
        phdr.Add(("EOP", 0, 0, (ushort)pbag.Count));
        pbag.Add(((ushort)pgen.Count, 0));
        pgen.Add(new Sf2GenEntry(0, 0));

        WriteChunk(writer, "phdr", (uint)(phdr.Count * 38), w =>
        {
            foreach (var (name, program, bank, bagIndex) in phdr)
            {
                WriteFixedString(w, name, 20);
                w.Write(program);
                w.Write(bank);
                w.Write(bagIndex);
                w.Write(0u); // library
                w.Write(0u); // genre
                w.Write(0u); // morphology
            }
        });

        WriteChunk(writer, "pbag", (uint)(pbag.Count * 4), w =>
        {
            foreach (var (gen, mod) in pbag)
            {
                w.Write(gen);
                w.Write(mod);
            }
        });

        // No preset modulators
        WriteChunk(writer, "pmod", 10, w => { w.Write(new byte[10]); });

        WriteChunk(writer, "pgen", (uint)(pgen.Count * 4), w =>
        {
            foreach (var gen in pgen)
            {
                w.Write((ushort)gen.Type);
                w.Write(gen.Value);
            }
        });

        // Instrument bag + generator + modulator tables.
        var ibag = new List<(ushort Gen, ushort Mod)>();
        var igen = new List<Sf2GenEntry>();
        var inst = new List<(string Name, ushort BagIndex)>();

        foreach (var instrument in soundFont.Instruments)
        {
            inst.Add((instrument.Name, (ushort)ibag.Count));
            foreach (var zone in instrument.Zones)
            {
                ibag.Add(((ushort)igen.Count, 0));
                foreach (var gen in zone.Generators)
                {
                    igen.Add(gen);
                }
            }
        }

        inst.Add(("EOI", (ushort)ibag.Count));
        ibag.Add(((ushort)igen.Count, 0));
        igen.Add(new Sf2GenEntry(0, 0));

        WriteChunk(writer, "inst", (uint)(inst.Count * 22), w =>
        {
            foreach (var (name, bagIndex) in inst)
            {
                WriteFixedString(w, name, 20);
                w.Write(bagIndex);
            }
        });

        WriteChunk(writer, "ibag", (uint)(ibag.Count * 4), w =>
        {
            foreach (var (gen, mod) in ibag)
            {
                w.Write(gen);
                w.Write(mod);
            }
        });

        WriteChunk(writer, "imod", 10, w => { w.Write(new byte[10]); });

        WriteChunk(writer, "igen", (uint)(igen.Count * 4), w =>
        {
            foreach (var gen in igen)
            {
                w.Write((ushort)gen.Type);
                w.Write(gen.Value);
            }
        });

        // Sample headers (shdr)
        var shdrCount = soundFont.Samples.Count + 1;
        WriteChunk(writer, "shdr", (uint)(shdrCount * 46), w =>
        {
            for (var i = 0; i < soundFont.Samples.Count; i++)
            {
                var sample = soundFont.Samples[i];
                var start = sampleStarts[i];
                var end = start + (uint)(sample.Data.Length / 2);
                WriteFixedString(w, sample.Name, 20);
                w.Write(start);
                w.Write(end);
                var loopStart = Math.Clamp(sample.StartLoop + start, start, end);
                var loopEnd = Math.Clamp(sample.EndLoop + start, start, end);
                w.Write(loopStart);
                w.Write(loopEnd);
                w.Write(sample.SampleRate);
                w.Write(sample.OriginalPitch);
                w.Write((byte)sample.PitchCorrection);
                w.Write((ushort)0); // sampleLink
                w.Write((ushort)sample.SampleType);
            }

            // Terminal EOS
            WriteFixedString(w, "EOS", 20);
            w.Write(0u);
            w.Write(0u);
            w.Write(0u);
            w.Write(0u);
            w.Write(0u);
            w.Write((byte)0);
            w.Write((byte)0);
            w.Write((ushort)0);
            w.Write((ushort)0);
        });

        var list = ms.ToArray();
        var listSize = list.Length - 8;
        BinaryPrimitives.WriteUInt32LittleEndian(list.AsSpan((int)sizePos, 4), (uint)listSize);
        return list;
    }

    private static void WriteChunk(BinaryWriter writer, string header, uint size, Action<BinaryWriter> body)
    {
        writer.Write(Ascii(header));
        writer.Write(size);
        body(writer);
        if (size % 2 == 1) writer.Write((byte)0);
    }

    private static void WriteZString(BinaryWriter writer, string header, string value)
    {
        var bytes = Encoding.ASCII.GetBytes(value);
        var paddedLen = bytes.Length + 1;
        if (paddedLen % 2 == 1) paddedLen++;
        writer.Write(Ascii(header));
        writer.Write((uint)paddedLen);
        writer.Write(bytes);
        writer.Write(new byte[paddedLen - bytes.Length]);
    }

    private static void WriteFixedString(BinaryWriter writer, string value, int length)
    {
        var bytes = Encoding.ASCII.GetBytes(value);
        var buf = new byte[length];
        var copyLen = Math.Min(bytes.Length, length - 1);
        Array.Copy(bytes, 0, buf, 0, copyLen);
        writer.Write(buf);
    }

    private static void PadEven(BinaryWriter writer)
    {
        if (writer.BaseStream.Length % 2 == 1) writer.Write((byte)0);
    }

    private static byte[] Ascii(string s)
    {
        return Encoding.ASCII.GetBytes(s);
    }
}