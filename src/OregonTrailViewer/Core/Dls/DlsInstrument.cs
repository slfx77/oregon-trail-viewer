using System.Buffers.Binary;

namespace OregonTrailViewer.Core.Dls;

/// <summary>
///     A DLS instrument: identified by bank MSB/LSB + program, carries a list of
///     regions (key/velocity zones), an optional articulation default, and a
///     drum-or-melodic flag taken from the top bit of ulBank.
/// </summary>
public sealed class DlsInstrument
{
    public string Name { get; set; } = "Unnamed Instrument";

    public int BankMsb { get; set; }

    public int BankLsb { get; set; }

    public int Program { get; set; }

    public bool IsDrumKit { get; set; }

    public List<DlsRegion> Regions { get; } = new();

    public DlsArticulation Articulation { get; set; } = new();

    public static DlsInstrument Read(IReadOnlyList<DlsSample> samples, RiffChunk chunk)
    {
        if (chunk.Header != "LIST" || chunk.ListType != "ins ")
        {
            throw new InvalidDataException($"Expected LIST/ins chunk, got {chunk.Header}/{chunk.ListType}");
        }

        var children = chunk.ReadListChildren();
        var insh = children.FindByHeader("insh")
                   ?? throw new InvalidDataException("DLS instrument has no insh header");
        if (insh.Size < 12)
        {
            throw new InvalidDataException("DLS insh chunk is truncated");
        }

        var inshSpan = insh.Data.Span;
        var regionCount = (int)BinaryPrimitives.ReadUInt32LittleEndian(inshSpan[..4]);
        var ulBank = BinaryPrimitives.ReadUInt32LittleEndian(inshSpan[4..8]);
        var ulInstrument = BinaryPrimitives.ReadUInt32LittleEndian(inshSpan[8..12]);

        var instrument = new DlsInstrument
        {
            Program = (int)(ulInstrument & 0x7F),
            BankMsb = (int)((ulBank >> 8) & 0x7F),
            BankLsb = (int)(ulBank & 0x7F),
            IsDrumKit = ulBank >> 31 != 0,
            Articulation = DlsArticulation.ReadFrom(children)
        };

        var info = children.FindList("INFO");
        if (info is not null)
        {
            foreach (var part in info.ReadListChildren())
            {
                if (part.Header == "INAM")
                {
                    var name = DlsSample.DecodeAsciiz(part.Data.Span);
                    if (!string.IsNullOrWhiteSpace(name)) instrument.Name = name;
                    break;
                }
            }
        }

        var regionList = children.FindList("lrgn");
        if (regionList is null)
        {
            return instrument;
        }

        var regionChildren = regionList.ReadListChildren();
        var regionsRead = 0;
        foreach (var regionChunk in regionChildren)
        {
            if (regionsRead >= regionCount && regionCount > 0) break;
            var region = DlsRegion.Read(samples, regionChunk);
            if (region is not null)
            {
                instrument.Regions.Add(region);
                regionsRead++;
            }
        }

        return instrument;
    }
}