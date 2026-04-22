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

    public static DownloadableSounds Load(string path)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        var bytes = File.ReadAllBytes(path);
        return Parse(bytes);
    }

    public static DownloadableSounds Parse(ReadOnlyMemory<byte> data)
    {
        if (data.Length < 12) throw new InvalidDataException("Not a RIFF file");
        var span = data.Span;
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
        var chunks = RiffChunk.ReadAll(body);

        var dls = new DownloadableSounds();
        ReadInfo(chunks, dls);

        var colh = chunks.FindByHeader("colh")
                   ?? throw new InvalidDataException("DLS file has no colh chunk");
        if (colh.Size < 4) throw new InvalidDataException("colh chunk truncated");
        var expectedInstruments = (int)BinaryPrimitives.ReadUInt32LittleEndian(colh.Data.Span[..4]);

        var waveList = chunks.FindList("wvpl")
                       ?? throw new InvalidDataException("DLS file has no wvpl list");
        foreach (var waveChunk in waveList.ReadListChildren())
        {
            if (waveChunk.Header != "LIST" || waveChunk.ListType != "wave") continue;
            dls.Samples.Add(DlsSample.Read(waveChunk));
        }

        var instrumentList = chunks.FindList("lins")
                             ?? throw new InvalidDataException("DLS file has no lins list");
        foreach (var instChunk in instrumentList.ReadListChildren())
        {
            if (instChunk.Header != "LIST" || instChunk.ListType != "ins ") continue;
            dls.Instruments.Add(DlsInstrument.Read(dls.Samples, instChunk));
        }

        if (dls.Instruments.Count != expectedInstruments)
        {
            // Not fatal; gm.dls is well-formed but some DLS files lie about colh. Leave it.
        }

        return dls;
    }

    private static void ReadInfo(IReadOnlyList<RiffChunk> chunks, DownloadableSounds dls)
    {
        var info = chunks.FindList("INFO");
        if (info is null) return;
        foreach (var part in info.ReadListChildren())
        {
            var text = DlsSample.DecodeAsciiz(part.Data.Span);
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
    }
}