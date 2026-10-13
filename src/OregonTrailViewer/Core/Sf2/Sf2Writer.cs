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
    private const int WriteBlockSize = 65536;

    /// <summary>Serializes the bank into one exact-sized result buffer using the same layout as stream output.</summary>
    /// <param name="soundFont">The sample and metadata model, which must remain unchanged during serialization.</param>
    /// <returns>The complete RIFF SoundFont bytes.</returns>
    /// <exception cref="ArgumentNullException">The model is null.</exception>
    /// <exception cref="OverflowException">The result cannot fit a RIFF size field or a managed byte array.</exception>
    public static byte[] Write(SoundFont2 soundFont)
    {
        var layout = Prepare(soundFont, CancellationToken.None);
        var result = new byte[checked((int)((long)layout.BodySize + 8))];
        using var output = new MemoryStream(result, writable: true);
        WritePrepared(soundFont, output, layout, CancellationToken.None);
        return result;
    }

    /// <summary>Writes a bank sequentially without materializing its serialized samples or accessing output position.</summary>
    /// <param name="soundFont">The borrowed model, which must remain unchanged during serialization.</param>
    /// <param name="destination">Writable borrowed output; it is neither flushed nor closed and need not support seeking.</param>
    /// <param name="cancellationToken">Cancellation checked during layout preparation and before each bounded write.</param>
    /// <exception cref="ArgumentNullException">The model or destination is null.</exception>
    /// <exception cref="ArgumentException">The destination is not writable or sample extents cannot fit the declared layout.</exception>
    /// <exception cref="OverflowException">The bank exceeds RIFF's unsigned size fields.</exception>
    /// <exception cref="OperationCanceledException">The caller canceled; output can contain an incomplete prefix.</exception>
    /// <remarks>Metadata chunks remain buffered. Output failures propagate unchanged; the caller owns partial-output retirement.</remarks>
    public static void Write(SoundFont2 soundFont, Stream destination, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(soundFont);
        ArgumentNullException.ThrowIfNull(destination);
        if (!destination.CanWrite) throw new ArgumentException("The SoundFont destination must be writable.", nameof(destination));
        var layout = Prepare(soundFont, cancellationToken);
        WritePrepared(soundFont, destination, layout, cancellationToken);
    }

    /// <summary>Measures sample extents and prepares the existing metadata before writing any output bytes.</summary>
    /// <param name="soundFont">The unchanged sample and metadata model.</param>
    /// <param name="token">Cancellation between model entries and metadata builders.</param>
    /// <returns>Metadata and checked RIFF sizes; no serialized PCM buffer is allocated.</returns>
    private static (byte[] Info, byte[] Pdta, uint SampleBytes, uint BodySize) Prepare(SoundFont2 soundFont, CancellationToken token)
    {
        ArgumentNullException.ThrowIfNull(soundFont);
        token.ThrowIfCancellationRequested();
        var info = BuildInfoList(soundFont);
        var (sampleBytes, starts) = MeasureSamples(soundFont, token);
        token.ThrowIfCancellationRequested();
        var pdta = BuildPdtaList(soundFont, starts);
        token.ThrowIfCancellationRequested();
        var bodySize = checked((uint)(4L + info.Length + 20L + sampleBytes + pdta.Length));
        return (info, pdta, sampleBytes, bodySize);
    }

    /// <summary>Emits one measured bank without seeking, flushing or closing the borrowed stream.</summary>
    /// <param name="soundFont">The sample model used to compute the layout.</param>
    /// <param name="output">The borrowed writable stream.</param>
    /// <param name="layout">Checked sizes and buffered metadata from this model.</param>
    /// <param name="token">Cancellation before each output write.</param>
    private static void WritePrepared(SoundFont2 soundFont, Stream output,
        (byte[] Info, byte[] Pdta, uint SampleBytes, uint BodySize) layout, CancellationToken token)
    {
        WriteChunkHeader(output, "RIFF"u8, layout.BodySize, token);
        WriteBounded(output, "sfbk"u8, token);
        WriteBounded(output, layout.Info, token);
        WriteChunkHeader(output, "LIST"u8, checked(12 + layout.SampleBytes), token);
        WriteBounded(output, "sdta"u8, token);
        WriteChunkHeader(output, "smpl"u8, layout.SampleBytes, token);
        Span<byte> guard = stackalloc byte[SampleTerminatorZeroes * 2];
        guard.Clear();
        long emitted = 0;
        for (var index = 0; index < soundFont.Samples.Count; index++)
        {
            if (index > 0)
            {
                WriteBounded(output, guard, token);
                emitted += guard.Length;
            }
            var data = soundFont.Samples[index].Data;
            WriteBounded(output, data, token);
            emitted += data.Length;
        }
        // Legacy odd-byte samples used raw copy offsets but truncated word counts in the headers.
        // Preserve those accepted bytes, including the shortened final zero tail, without another PCM array.
        WriteBounded(output, guard[..checked((int)(layout.SampleBytes - emitted))], token);
        WriteBounded(output, layout.Pdta, token);
        token.ThrowIfCancellationRequested();
    }

    /// <summary>Writes a four-byte RIFF identifier and its little-endian size without touching stream position.</summary>
    /// <param name="output">The borrowed destination.</param>
    /// <param name="identifier">The four-byte chunk identifier.</param>
    /// <param name="size">The precomputed chunk body size.</param>
    /// <param name="token">Cancellation before output.</param>
    private static void WriteChunkHeader(Stream output, ReadOnlySpan<byte> identifier, uint size, CancellationToken token)
    {
        Span<byte> header = stackalloc byte[8];
        identifier.CopyTo(header);
        BinaryPrimitives.WriteUInt32LittleEndian(header[4..], size);
        token.ThrowIfCancellationRequested();
        output.Write(header);
    }

    /// <summary>Forwards existing bytes in bounded spans, checking cancellation before every write.</summary>
    /// <param name="output">The borrowed destination.</param>
    /// <param name="data">Bytes already owned by the model or metadata layout.</param>
    /// <param name="token">Cancellation before each write, including empty segments.</param>
    private static void WriteBounded(Stream output, ReadOnlySpan<byte> data, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        while (!data.IsEmpty)
        {
            var count = Math.Min(data.Length, WriteBlockSize);
            output.Write(data[..count]);
            data = data[count..];
            token.ThrowIfCancellationRequested();
        }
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

    /// <summary>Preserves word-based header offsets and validates the legacy raw-byte copy extent.</summary>
    /// <param name="soundFont">The unchanged model, including any previously accepted odd-byte sample.</param>
    /// <param name="token">Cancellation between samples.</param>
    /// <returns>The declared PCM byte count and original word offsets, including their terminal entry.</returns>
    private static (uint SampleBytes, uint[] SampleStarts) MeasureSamples(SoundFont2 soundFont, CancellationToken token)
    {
        var starts = new uint[soundFont.Samples.Count + 1];
        long totalShorts = 0;
        long copyExtent = 0;
        for (var i = 0; i < soundFont.Samples.Count; i++)
        {
            token.ThrowIfCancellationRequested();
            starts[i] = checked((uint)totalShorts);
            var sampleShorts = soundFont.Samples[i].Data.Length / 2;
            totalShorts = checked(totalShorts + sampleShorts + SampleTerminatorZeroes);
            copyExtent = checked(copyExtent + soundFont.Samples[i].Data.Length + (i == 0 ? 0 : SampleTerminatorZeroes * 2));
        }

        starts[^1] = checked((uint)totalShorts);
        var totalBytes = checked((uint)(totalShorts * 2));
        if (copyExtent > totalBytes)
            throw new ArgumentException("The sample byte extents exceed the SoundFont sample-data layout.", nameof(soundFont));
        return (totalBytes, starts);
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

    private static byte[] Ascii(string s)
    {
        return Encoding.ASCII.GetBytes(s);
    }
}
