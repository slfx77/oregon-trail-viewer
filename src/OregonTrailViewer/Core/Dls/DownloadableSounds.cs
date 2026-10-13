using System.Buffers.Binary;
using System.Text;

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

        var available = Math.Min(totalSize, data.Length - 8);
        var bodyStart = 12;
        var bodyLen = available - 4;
        var body = data.Slice(bodyStart, bodyLen);
        var chunks = RiffChunk.ReadAll(body, cancellationToken);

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
