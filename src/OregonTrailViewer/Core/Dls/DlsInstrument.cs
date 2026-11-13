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

    /// <summary>Reads the original instrument defaults and ordered regions against the borrowed sample table.</summary>
    /// <param name="samples">The original sample table used by region wave links.</param>
    /// <param name="chunk">The retained LIST/ins chunk.</param>
    /// <returns>The instrument with existing region-count and missing-list tolerance.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="samples"/> or <paramref name="chunk"/> is null.</exception>
    public static DlsInstrument Read(IReadOnlyList<DlsSample> samples, RiffChunk chunk) =>
        Read(samples, chunk, default);

    /// <summary>Reads an instrument with cancellation through metadata, articulation and region parsing.</summary>
    /// <param name="samples">The original sample table used by region wave links.</param>
    /// <param name="chunk">The retained LIST/ins chunk.</param>
    /// <param name="cancellationToken">Cancellation checked during iteration and before publishing the instrument.</param>
    /// <returns>The instrument with original defaults, ordering and tolerant parsing behavior.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="samples"/> or <paramref name="chunk"/> is null.</exception>
    public static DlsInstrument Read(IReadOnlyList<DlsSample> samples, RiffChunk chunk,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        ArgumentNullException.ThrowIfNull(samples);
        ArgumentNullException.ThrowIfNull(chunk);
        var isInstrument = chunk.Header == "LIST" && chunk.ListType == "ins ";
        cancellationToken.ThrowIfCancellationRequested();
        if (!isInstrument)
        {
            throw new InvalidDataException($"Expected LIST/ins chunk, got {chunk.Header}/{chunk.ListType}");
        }

        var children = chunk.ReadListChildren(cancellationToken);
        var insh = children.FindByHeader("insh", cancellationToken)
                   ?? throw new InvalidDataException("DLS instrument has no insh header");
        if (insh.Size < 12)
        {
            throw new InvalidDataException("DLS insh chunk is truncated");
        }

        var inshSpan = insh.Data.Span;
        cancellationToken.ThrowIfCancellationRequested();
        var regionCount = (int)BinaryPrimitives.ReadUInt32LittleEndian(inshSpan[..4]);
        var ulBank = BinaryPrimitives.ReadUInt32LittleEndian(inshSpan[4..8]);
        var ulInstrument = BinaryPrimitives.ReadUInt32LittleEndian(inshSpan[8..12]);

        var instrument = new DlsInstrument
        {
            Program = (int)(ulInstrument & 0x7F),
            BankMsb = (int)((ulBank >> 8) & 0x7F),
            BankLsb = (int)(ulBank & 0x7F),
            IsDrumKit = ulBank >> 31 != 0,
            Articulation = DlsArticulation.ReadFrom(children, cancellationToken)
        };

        var info = children.FindList("INFO", cancellationToken);
        if (info is not null)
        {
            foreach (var part in info.ReadListChildren(cancellationToken))
            {
                cancellationToken.ThrowIfCancellationRequested();
                if (part.Header == "INAM")
                {
                    var name = DlsSample.DecodeAsciiz(part.Data.Span, cancellationToken);
                    if (!string.IsNullOrWhiteSpace(name)) instrument.Name = name;
                    break;
                }
            }
        }

        var regionList = children.FindList("lrgn", cancellationToken);
        if (regionList is null)
        {
            cancellationToken.ThrowIfCancellationRequested();
            return instrument;
        }

        var regionChildren = regionList.ReadListChildren(cancellationToken);
        var regionsRead = 0;
        foreach (var regionChunk in regionChildren)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (regionsRead >= regionCount && regionCount > 0) break;
            var region = DlsRegion.Read(samples, regionChunk, cancellationToken);
            if (region is not null)
            {
                instrument.Regions.Add(region);
                regionsRead++;
            }
        }

        cancellationToken.ThrowIfCancellationRequested();
        return instrument;
    }
}
