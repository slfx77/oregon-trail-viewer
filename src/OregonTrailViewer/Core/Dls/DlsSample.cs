using System.Buffers.Binary;
using System.Text;

namespace OregonTrailViewer.Core.Dls;

/// <summary>
///     A single wave sample in a DLS file (an entry in the "wvpl" list).
///     Represents the raw audio payload plus the "wsmp" articulation defaults
///     (unity note, fine tune, gain, loop points).
/// </summary>
public sealed class DlsSample
{
    public string Name { get; set; } = "Unnamed sample";

    public ushort FormatTag { get; init; }

    public int BytesPerSample { get; init; }

    public int SampleRate { get; init; }

    public ReadOnlyMemory<byte> SampleData { get; init; }

    public DlsWaveSample WaveSample { get; set; } = new();

    public static DlsSample Read(RiffChunk waveChunk)
    {
        if (waveChunk.Header != "LIST" || waveChunk.ListType != "wave")
        {
            throw new InvalidDataException($"Expected LIST/wave chunk, got {waveChunk.Header}/{waveChunk.ListType}");
        }

        var children = waveChunk.ReadListChildren();
        var fmt = children.FindByHeader("fmt ")
                  ?? throw new InvalidDataException("DLS wave has no fmt chunk");
        if (fmt.Size < 16)
        {
            throw new InvalidDataException($"DLS fmt chunk is too small ({fmt.Size} bytes)");
        }

        var fmtSpan = fmt.Data.Span;
        var formatTag = BinaryPrimitives.ReadUInt16LittleEndian(fmtSpan[..2]);
        var channels = BinaryPrimitives.ReadUInt16LittleEndian(fmtSpan[2..4]);
        if (channels != 1)
        {
            throw new NotSupportedException($"DLS samples must be mono; got {channels} channels");
        }

        var sampleRate = (int)BinaryPrimitives.ReadUInt32LittleEndian(fmtSpan[4..8]);
        var bitsPerSample = BinaryPrimitives.ReadUInt16LittleEndian(fmtSpan[14..16]);

        var data = children.FindByHeader("data")
                   ?? throw new InvalidDataException("DLS wave has no data chunk");

        var sample = new DlsSample
        {
            FormatTag = formatTag,
            BytesPerSample = bitsPerSample / 8,
            SampleRate = sampleRate,
            SampleData = data.Data
        };

        var info = children.FindList("INFO");
        if (info is not null)
        {
            foreach (var part in info.ReadListChildren())
            {
                if (part.Header == "INAM")
                {
                    sample.Name = DecodeAsciiz(part.Data.Span);
                    break;
                }
            }
        }

        var wsmp = children.FindByHeader("wsmp");
        if (wsmp is not null)
        {
            sample.WaveSample = DlsWaveSample.Read(wsmp);
        }

        return sample;
    }

    internal static string DecodeAsciiz(ReadOnlySpan<byte> bytes)
    {
        var end = bytes.IndexOf((byte)0);
        var length = end >= 0 ? end : bytes.Length;
        return Encoding.Latin1.GetString(bytes[..length]).Trim();
    }
}

/// <summary>
///     The "wsmp" chunk data: default articulation for a sample or region override.
/// </summary>
public sealed class DlsWaveSample
{
    /// <summary>MIDI note number at which the sample plays at original pitch (0-127).</summary>
    public int UnityNote { get; set; } = 60;

    /// <summary>Signed 16-bit fine-tune offset in cents.</summary>
    public short FineTune { get; set; }

    /// <summary>32-bit gain in units of 1/655360 dB.</summary>
    public int Gain { get; set; }

    public uint Options { get; set; } = 2;

    public List<DlsLoop> Loops { get; } = new();

    public static DlsWaveSample Read(RiffChunk wsmp)
    {
        if (wsmp.Header != "wsmp")
        {
            throw new InvalidDataException($"Expected wsmp chunk, got {wsmp.Header}");
        }

        var span = wsmp.Data.Span;
        if (span.Length < 20)
        {
            throw new InvalidDataException("wsmp chunk is truncated");
        }

        var result = new DlsWaveSample();
        var cbSize = BinaryPrimitives.ReadUInt32LittleEndian(span[..4]);
        result.UnityNote = BinaryPrimitives.ReadUInt16LittleEndian(span[4..6]);
        result.FineTune = BinaryPrimitives.ReadInt16LittleEndian(span[6..8]);
        result.Gain = BinaryPrimitives.ReadInt32LittleEndian(span[8..12]);
        result.Options = BinaryPrimitives.ReadUInt32LittleEndian(span[12..16]);
        var loopCount = BinaryPrimitives.ReadUInt32LittleEndian(span[16..20]);

        var offset = (int)cbSize;
        for (var i = 0; i < loopCount; i++)
        {
            if (offset + 16 > span.Length)
            {
                break;
            }

            _ = BinaryPrimitives.ReadUInt32LittleEndian(span[offset..(offset + 4)]);
            var loopType = BinaryPrimitives.ReadUInt32LittleEndian(span[(offset + 4)..(offset + 8)]);
            var loopStart = BinaryPrimitives.ReadUInt32LittleEndian(span[(offset + 8)..(offset + 12)]);
            var loopLength = BinaryPrimitives.ReadUInt32LittleEndian(span[(offset + 12)..(offset + 16)]);
            result.Loops.Add(new DlsLoop((DlsLoopType)loopType, (int)loopStart, (int)loopLength));
            offset += 16;
        }

        return result;
    }
}

public readonly record struct DlsLoop(DlsLoopType Type, int Start, int Length);

public enum DlsLoopType : uint
{
    Forward = 0,
    Release = 1
}

/// <summary>
///     A "wlnk" chunk: links a region back to an entry in the wave pool.
/// </summary>
public sealed class DlsWaveLink
{
    public int TableIndex { get; init; }

    public uint Channel { get; init; } = 1;

    public ushort Options { get; init; }

    public ushort PhaseGroup { get; init; }

    public static DlsWaveLink Read(RiffChunk wlnk)
    {
        if (wlnk.Header != "wlnk")
        {
            throw new InvalidDataException($"Expected wlnk chunk, got {wlnk.Header}");
        }

        var span = wlnk.Data.Span;
        if (span.Length < 12)
        {
            throw new InvalidDataException("wlnk chunk is truncated");
        }

        return new DlsWaveLink
        {
            Options = BinaryPrimitives.ReadUInt16LittleEndian(span[..2]),
            PhaseGroup = BinaryPrimitives.ReadUInt16LittleEndian(span[2..4]),
            Channel = BinaryPrimitives.ReadUInt32LittleEndian(span[4..8]),
            TableIndex = (int)BinaryPrimitives.ReadUInt32LittleEndian(span[8..12])
        };
    }
}