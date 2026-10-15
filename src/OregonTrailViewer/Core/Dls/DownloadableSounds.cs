using System.Buffers.Binary;
using System.Text;
using Slfx77.Multitool.Core.IO;

namespace OregonTrailViewer.Core.Dls;

/// <summary>
///     Top-level parser for a DLS Level 1/2 file (gm.dls and similar).
///     Reads the RIFF/DLS structure into in-memory <see cref="DlsSample" /> and
///     <see cref="DlsInstrument" /> lists that a downstream SF2 writer can consume.
/// </summary>
public sealed class DownloadableSounds
{
    public string Name { get; set; } = "Unnamed DLS";

    public string? Copyright { get; set; }

    public string? Product { get; set; }

    public List<DlsSample> Samples { get; } = new();

    public List<DlsInstrument> Instruments { get; } = new();

    /// <summary>Loads the original complete DLS file and parses its borrowed sample payloads.</summary>
    /// <param name="path">The bank path read using the existing synchronous file policy.</param>
    /// <returns>The parsed model retaining its admitted byte array through sample slices.</returns>
    public static DownloadableSounds Load(string path) => Load(path, default);

    /// <summary>Loads a DLS file with cancellation around the existing read and throughout parsing.</summary>
    /// <param name="path">The bank path read using the existing synchronous file policy.</param>
    /// <param name="cancellationToken">Cancellation before and after file reading and at parser boundaries.</param>
    /// <returns>The parsed model retaining its admitted byte array through sample slices.</returns>
    public static DownloadableSounds Load(string path, CancellationToken cancellationToken)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        cancellationToken.ThrowIfCancellationRequested();
        var bytes = File.ReadAllBytes(path);
        cancellationToken.ThrowIfCancellationRequested();
        return Parse(bytes, cancellationToken);
    }

    /// <summary>Parses DLS metadata while retaining borrowed slices for encoded sample payloads.</summary>
    /// <param name="data">The complete bank memory, retained and unchanged while the parsed samples are used.</param>
    /// <returns>The original sample and instrument ordering with existing tolerant parsing rules.</returns>
    public static DownloadableSounds Parse(ReadOnlyMemory<byte> data) => Parse(data, default);

    /// <summary>Parses the existing DLS grammar with cancellation throughout chunk and model iteration.</summary>
    /// <param name="data">The complete bank memory, retained and unchanged while the parsed samples are used.</param>
    /// <param name="cancellationToken">Cancellation checked before parsing, within loops and before result publication.</param>
    /// <returns>The complete parsed model with borrowed sample payloads and unchanged defaults.</returns>
    public static DownloadableSounds Parse(ReadOnlyMemory<byte> data, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        if (data.Length < 12) throw new InvalidDataException("Not a RIFF file");
        var span = data.Span;
        cancellationToken.ThrowIfCancellationRequested();
        var bodyLength = ReadBodyLength(span, data.Length, cancellationToken);
        var body = data.Slice(12, bodyLength);
        var chunks = RiffChunk.ReadAll(body, cancellationToken);

        return ReadModel(chunks, cancellationToken);
    }

    /// <summary>Parses a borrowed seekable DLS range without allocating a complete encoded-bank array.</summary>
    /// <param name="source">Readable seekable input from its current position; retained open only by the caller.</param>
    /// <param name="cancellationToken">Cancellation for header/leaf reads and the existing model parser.</param>
    /// <returns>The same complete model, with independently owned sample payloads usable after input closure.</returns>
    /// <remarks>Ignored payloads are skipped. Sample bytes and subsequent PCM/SoundFont models still allocate complete representations.</remarks>
    /// <exception cref="ArgumentException">The input cannot be read or positioned.</exception>
    /// <exception cref="InvalidDataException">The original RIFF/DLS header or a required chunk is malformed.</exception>
    /// <exception cref="OverflowException">The remaining range exceeds the original signed-array extent.</exception>
    /// <exception cref="OperationCanceledException">The caller canceled parsing; the borrowed input remains open.</exception>
    public static DownloadableSounds Parse(Stream source, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(source);
        cancellationToken.ThrowIfCancellationRequested();
        if (!source.CanRead || !source.CanSeek)
        {
            throw new ArgumentException("DLS parsing requires a readable seekable stream.", nameof(source));
        }
        var start = source.Position;
        var length = checked((int)(source.Length - start));
        if (length < 12)
        {
            throw new InvalidDataException("Not a RIFF file");
        }
        using var input = new BorrowedReadOnlyRangeStream(source, start, length, cancellationToken);
        Span<byte> header = stackalloc byte[12];
        input.ReadExactly(header);
        cancellationToken.ThrowIfCancellationRequested();
        var bodyLength = ReadBodyLength(header, length, cancellationToken);
        var chunks = RiffChunk.ReadAll(input, 12, bodyLength, cancellationToken);
        return ReadModel(chunks, cancellationToken);
    }

    /// <summary>Validates the shared RIFF/DLS header and computes the original truncated advertised body extent.</summary>
    /// <param name="span">At least twelve original header bytes.</param>
    /// <param name="length">The entire admitted remaining input extent.</param>
    /// <param name="cancellationToken">Cancellation before header and form interpretation.</param>
    /// <returns>The original signed body length after excluding the form code.</returns>
    private static int ReadBodyLength(ReadOnlySpan<byte> span, int length, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var header = Encoding.ASCII.GetString(span[..4]);
        if (header != "RIFF")
        {
            throw new InvalidDataException($"Expected RIFF, got {header}");
        }
        var totalSize = (int)BinaryPrimitives.ReadUInt32LittleEndian(span[4..8]);
        var form = Encoding.ASCII.GetString(span[8..12]).ToLowerInvariant();
        if (form != "dls ")
        {
            throw new InvalidDataException($"Not a DLS file (form code: '{form}')");
        }
        return Math.Min(totalSize, length - 8) - 4;
    }

    /// <summary>Runs the same metadata, sample and instrument readers over original ordered chunks from either input route.</summary>
    /// <param name="chunks">Borrowed memory or stream-backed chunks retained through this complete call.</param>
    /// <param name="cancellationToken">Cancellation at the original model boundaries.</param>
    /// <returns>The model retaining only required sample data and decoded metadata.</returns>
    private static DownloadableSounds ReadModel(IReadOnlyList<RiffChunk> chunks, CancellationToken cancellationToken)
    {
        var dls = new DownloadableSounds();
        ReadInfo(chunks, dls, cancellationToken);

        var colh = chunks.FindByHeader("colh", cancellationToken)
                   ?? throw new InvalidDataException("DLS file has no colh chunk");
        if (colh.Size < 4) throw new InvalidDataException("colh chunk truncated");
        var expectedInstruments = (int)BinaryPrimitives.ReadUInt32LittleEndian(colh.Data.Span[..4]);

        var waveList = chunks.FindList("wvpl", cancellationToken)
                       ?? throw new InvalidDataException("DLS file has no wvpl list");
        foreach (var waveChunk in waveList.ReadListChildren(cancellationToken))
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (waveChunk.Header != "LIST" || waveChunk.ListType != "wave") continue;
            dls.Samples.Add(DlsSample.Read(waveChunk, cancellationToken));
        }

        var instrumentList = chunks.FindList("lins", cancellationToken)
                             ?? throw new InvalidDataException("DLS file has no lins list");
        foreach (var instChunk in instrumentList.ReadListChildren(cancellationToken))
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (instChunk.Header != "LIST" || instChunk.ListType != "ins ") continue;
            dls.Instruments.Add(DlsInstrument.Read(dls.Samples, instChunk, cancellationToken));
        }

        if (dls.Instruments.Count != expectedInstruments)
        {
            // Not fatal; gm.dls is well-formed but some DLS files lie about colh. Leave it.
        }

        cancellationToken.ThrowIfCancellationRequested();
        return dls;
    }

    /// <summary>Reads original INFO strings in order while preserving last-value and trimming behavior.</summary>
    /// <param name="chunks">The bank's borrowed top-level chunks.</param>
    /// <param name="dls">The model receiving bank-level metadata.</param>
    /// <param name="cancellationToken">Cancellation during list search and metadata iteration.</param>
    private static void ReadInfo(IReadOnlyList<RiffChunk> chunks, DownloadableSounds dls,
        CancellationToken cancellationToken)
    {
        var info = chunks.FindList("INFO", cancellationToken);
        if (info is null) return;
        foreach (var part in info.ReadListChildren(cancellationToken))
        {
            cancellationToken.ThrowIfCancellationRequested();
            var text = DlsSample.DecodeAsciiz(part.Data.Span, cancellationToken);
            switch (part.Header)
            {
                case "INAM":
                    dls.Name = text;
                    break;
                case "ICOP":
                    dls.Copyright = text;
                    break;
                case "IPRD":
                    dls.Product = text;
                    break;
            }
        }
        cancellationToken.ThrowIfCancellationRequested();
    }
}
