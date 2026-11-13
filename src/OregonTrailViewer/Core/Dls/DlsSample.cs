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

    /// <summary>Gets the waveform format tag; directly constructed samples default to the previously implicit PCM format.</summary>
    public ushort FormatTag { get; init; } = 1;

    public int BytesPerSample { get; init; }

    public int SampleRate { get; init; }

    public ReadOnlyMemory<byte> SampleData { get; init; }

    public DlsWaveSample WaveSample { get; set; } = new();

    /// <summary>Reads the original sample metadata and borrows its encoded data slice.</summary>
    /// <param name="waveChunk">The retained LIST/wave chunk.</param>
    /// <returns>The original sample defaults, optional name and loop metadata.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="waveChunk"/> is null.</exception>
    public static DlsSample Read(RiffChunk waveChunk) => Read(waveChunk, default);

    /// <summary>Reads a supported mono PCM sample with cancellation during chunk searches and metadata iteration.</summary>
    /// <param name="waveChunk">The retained LIST/wave chunk whose sample payload remains borrowed.</param>
    /// <param name="cancellationToken">Cancellation checked before parsing and result publication.</param>
    /// <returns>The original sample defaults, optional name and loop metadata.</returns>
    /// <exception cref="NotSupportedException">The encoded format is not mono PCM with eight-bit or sixteen-bit samples.</exception>
    /// <exception cref="InvalidDataException">Required metadata, the sample rate, block alignment or complete-frame extent is invalid.</exception>
    /// <exception cref="ArgumentNullException"><paramref name="waveChunk"/> is null.</exception>
    public static DlsSample Read(RiffChunk waveChunk, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        ArgumentNullException.ThrowIfNull(waveChunk);
        var isWave = waveChunk.Header == "LIST" && waveChunk.ListType == "wave";
        cancellationToken.ThrowIfCancellationRequested();
        if (!isWave)
        {
            throw new InvalidDataException($"Expected LIST/wave chunk, got {waveChunk.Header}/{waveChunk.ListType}");
        }

        var children = waveChunk.ReadListChildren(cancellationToken);
        var fmt = children.FindByHeader("fmt ", cancellationToken)
                  ?? throw new InvalidDataException("DLS wave has no fmt chunk");
        if (fmt.Size < 16)
        {
            throw new InvalidDataException($"DLS fmt chunk is too small ({fmt.Size} bytes)");
        }

        var fmtSpan = fmt.Data.Span;
        cancellationToken.ThrowIfCancellationRequested();
        var formatTag = BinaryPrimitives.ReadUInt16LittleEndian(fmtSpan[..2]);
        var channels = BinaryPrimitives.ReadUInt16LittleEndian(fmtSpan[2..4]);
        if (channels != 1)
        {
            throw new NotSupportedException($"DLS samples must be mono; got {channels} channels");
        }

        var encodedSampleRate = BinaryPrimitives.ReadUInt32LittleEndian(fmtSpan[4..8]);
        if (encodedSampleRate > int.MaxValue)
        {
            throw new InvalidDataException("The DLS sample rate exceeds the supported integer representation.");
        }
        var sampleRate = (int)encodedSampleRate;
        var blockAlign = BinaryPrimitives.ReadUInt16LittleEndian(fmtSpan[12..14]);
        var bitsPerSample = BinaryPrimitives.ReadUInt16LittleEndian(fmtSpan[14..16]);
        if (bitsPerSample is not (8 or 16))
        {
            throw new NotSupportedException($"DLS PCM samples must contain eight or sixteen bits; got {bitsPerSample}.");
        }
        var bytesPerSample = bitsPerSample / 8;
        if (blockAlign != bytesPerSample)
        {
            throw new InvalidDataException("The DLS PCM block alignment does not match its mono sample width.");
        }

        var data = children.FindByHeader("data", cancellationToken)
                   ?? throw new InvalidDataException("DLS wave has no data chunk");
        ValidatePcm(formatTag, bytesPerSample, sampleRate, data.Size);
        cancellationToken.ThrowIfCancellationRequested();

        var sample = new DlsSample
        {
            FormatTag = formatTag,
            BytesPerSample = bytesPerSample,
            SampleRate = sampleRate,
            SampleData = data.Data
        };

        var info = children.FindList("INFO", cancellationToken);
        if (info is not null)
        {
            foreach (var part in info.ReadListChildren(cancellationToken))
            {
                cancellationToken.ThrowIfCancellationRequested();
                if (part.Header == "INAM")
                {
                    sample.Name = DecodeAsciiz(part.Data.Span, cancellationToken);
                    break;
                }
            }
        }

        var wsmp = children.FindByHeader("wsmp", cancellationToken);
        if (wsmp is not null)
        {
            sample.WaveSample = DlsWaveSample.Read(wsmp, cancellationToken);
        }

        cancellationToken.ThrowIfCancellationRequested();
        return sample;
    }

    /// <summary>Admits the implemented PCM interpretation before a sample payload is read or copied.</summary>
    /// <param name="formatTag">The explicit encoded tag, or the PCM default of a directly constructed sample.</param>
    /// <param name="bytesPerSample">One unsigned byte or two signed little-endian bytes per mono frame.</param>
    /// <param name="sampleRate">The positive sample rate already represented as an integer.</param>
    /// <param name="sampleBytes">The declared payload length, excluding RIFF padding.</param>
    /// <exception cref="NotSupportedException">The format tag or sample width requires an unimplemented decoder.</exception>
    /// <exception cref="InvalidDataException">The rate is nonpositive or the payload ends within a PCM frame.</exception>
    internal static void ValidatePcm(ushort formatTag, int bytesPerSample, int sampleRate, int sampleBytes)
    {
        if (formatTag != 1)
        {
            throw new NotSupportedException($"Unsupported DLS waveform format tag: {formatTag}.");
        }
        if (bytesPerSample is not (1 or 2))
        {
            throw new NotSupportedException($"Unsupported DLS bytes-per-sample: {bytesPerSample}.");
        }
        if (sampleRate <= 0)
        {
            throw new InvalidDataException("The DLS sample rate must be positive.");
        }
        if (sampleBytes % bytesPerSample != 0)
        {
            throw new InvalidDataException("The DLS PCM payload ends within a sample frame.");
        }
    }

    /// <summary>Decodes the original zero-terminated Latin-1 metadata and trims surrounding whitespace.</summary>
    /// <param name="bytes">The borrowed metadata bytes.</param>
    /// <returns>The original decoded string representation.</returns>
    internal static string DecodeAsciiz(ReadOnlySpan<byte> bytes) => DecodeAsciiz(bytes, default);

    /// <summary>Preserves metadata decoding with cancellation around scanning, decoding and publication.</summary>
    /// <param name="bytes">The borrowed metadata bytes.</param>
    /// <param name="cancellationToken">Cancellation checked around synchronous string operations.</param>
    /// <returns>The original decoded and trimmed string.</returns>
    internal static string DecodeAsciiz(ReadOnlySpan<byte> bytes, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var end = bytes.IndexOf((byte)0);
        var length = end >= 0 ? end : bytes.Length;
        cancellationToken.ThrowIfCancellationRequested();
        var text = Encoding.Latin1.GetString(bytes[..length]).Trim();
        cancellationToken.ThrowIfCancellationRequested();
        return text;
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

    /// <summary>Reads the original wave defaults and complete loop records from a wsmp chunk.</summary>
    /// <param name="wsmp">The borrowed wave-sample metadata chunk.</param>
    /// <returns>The defaults and loops, preserving tolerant truncated-loop handling.</returns>
    /// <exception cref="InvalidDataException">The chunk or its declared header extent is invalid.</exception>
    /// <exception cref="ArgumentNullException"><paramref name="wsmp"/> is null.</exception>
    public static DlsWaveSample Read(RiffChunk wsmp) => Read(wsmp, default);

    /// <summary>Reads wave defaults with cancellation before each loop and result publication.</summary>
    /// <param name="wsmp">The borrowed wave-sample metadata chunk.</param>
    /// <param name="cancellationToken">Cancellation for header and loop parsing.</param>
    /// <returns>The defaults and complete loops in their original order.</returns>
    /// <exception cref="InvalidDataException">The chunk or its declared header extent is invalid.</exception>
    /// <exception cref="ArgumentNullException"><paramref name="wsmp"/> is null.</exception>
    public static DlsWaveSample Read(RiffChunk wsmp, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        ArgumentNullException.ThrowIfNull(wsmp);
        if (wsmp.Header != "wsmp")
        {
            throw new InvalidDataException($"Expected wsmp chunk, got {wsmp.Header}");
        }

        var span = wsmp.Data.Span;
        cancellationToken.ThrowIfCancellationRequested();
        if (span.Length < 20)
        {
            throw new InvalidDataException("wsmp chunk is truncated");
        }

        var result = new DlsWaveSample();
        var cbSize = BinaryPrimitives.ReadUInt32LittleEndian(span[..4]);
        if (cbSize < 20 || cbSize > (uint)span.Length)
        {
            throw new InvalidDataException("The wsmp header extent is outside its chunk.");
        }
        result.UnityNote = BinaryPrimitives.ReadUInt16LittleEndian(span[4..6]);
        result.FineTune = BinaryPrimitives.ReadInt16LittleEndian(span[6..8]);
        result.Gain = BinaryPrimitives.ReadInt32LittleEndian(span[8..12]);
        result.Options = BinaryPrimitives.ReadUInt32LittleEndian(span[12..16]);
        var loopCount = BinaryPrimitives.ReadUInt32LittleEndian(span[16..20]);

        var offset = (int)cbSize;
        for (var i = 0; i < loopCount; i++)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (span.Length - offset < 16)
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

        cancellationToken.ThrowIfCancellationRequested();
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

    /// <summary>Reads the original wave-table reference and channel metadata.</summary>
    /// <param name="wlnk">The borrowed wave-link chunk.</param>
    /// <returns>The original wave-link fields.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="wlnk"/> is null.</exception>
    public static DlsWaveLink Read(RiffChunk wlnk) => Read(wlnk, default);

    /// <summary>Reads a wave link with cancellation before parsing and result publication.</summary>
    /// <param name="wlnk">The borrowed wave-link chunk.</param>
    /// <param name="cancellationToken">Cancellation for this synchronous header parse.</param>
    /// <returns>The original wave-link fields.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="wlnk"/> is null.</exception>
    public static DlsWaveLink Read(RiffChunk wlnk, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        ArgumentNullException.ThrowIfNull(wlnk);
        if (wlnk.Header != "wlnk")
        {
            throw new InvalidDataException($"Expected wlnk chunk, got {wlnk.Header}");
        }

        var span = wlnk.Data.Span;
        cancellationToken.ThrowIfCancellationRequested();
        if (span.Length < 12)
        {
            throw new InvalidDataException("wlnk chunk is truncated");
        }

        var result = new DlsWaveLink
        {
            Options = BinaryPrimitives.ReadUInt16LittleEndian(span[..2]),
            PhaseGroup = BinaryPrimitives.ReadUInt16LittleEndian(span[2..4]),
            Channel = BinaryPrimitives.ReadUInt32LittleEndian(span[4..8]),
            TableIndex = (int)BinaryPrimitives.ReadUInt32LittleEndian(span[8..12])
        };
        cancellationToken.ThrowIfCancellationRequested();
        return result;
    }
}
