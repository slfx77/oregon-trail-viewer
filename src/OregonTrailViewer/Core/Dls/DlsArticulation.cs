using System.Buffers.Binary;

namespace OregonTrailViewer.Core.Dls;

/// <summary>
///     A single DLS articulation connection block (cdl / art1 / art2 format).
///     Maps a source transform to a destination parameter with a signed 32-bit scale value.
/// </summary>
public readonly record struct DlsConnectionBlock(
    ushort Source,
    ushort Control,
    ushort Destination,
    ushort Transform,
    int Scale);

/// <summary>
///     DLS articulation data: a flat list of connection blocks that describe
///     how modulation sources drive synthesis parameters (envelopes, LFOs,
///     filters, etc.). Lives in an art1 or art2 chunk, either at the instrument
///     level (lart list) or region level (lar2 list).
/// </summary>
public sealed class DlsArticulation
{
    public List<DlsConnectionBlock> Connections { get; } = new();

    /// <summary>Reads the original lart/lar2 connection blocks in sibling and child order.</summary>
    /// <param name="siblings">The borrowed instrument or region child chunks.</param>
    /// <returns>The original complete connections, retaining tolerant malformed-tail handling.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="siblings"/> is null.</exception>
    public static DlsArticulation ReadFrom(IReadOnlyList<RiffChunk> siblings) => ReadFrom(siblings, default);

    /// <summary>Reads articulation with cancellation through sibling, child and connection iteration.</summary>
    /// <param name="siblings">The borrowed instrument or region child chunks.</param>
    /// <param name="cancellationToken">Cancellation checked during parsing and before result publication.</param>
    /// <returns>The original complete connections in their original order.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="siblings"/> is null.</exception>
    public static DlsArticulation ReadFrom(IReadOnlyList<RiffChunk> siblings, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        ArgumentNullException.ThrowIfNull(siblings);
        var result = new DlsArticulation();
        foreach (var sibling in siblings)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (sibling.Header != "LIST") continue;
            var listType = sibling.ListType;
            if (listType != "lart" && listType != "lar2") continue;
            foreach (var child in sibling.ReadListChildren(cancellationToken))
            {
                cancellationToken.ThrowIfCancellationRequested();
                if (child.Header == "art1" || child.Header == "art2")
                {
                    ReadArticulationChunk(child, result, cancellationToken);
                }
            }
        }

        cancellationToken.ThrowIfCancellationRequested();
        return result;
    }

    /// <summary>Appends complete original connections while tolerating nonstandard headers and truncated tails.</summary>
    /// <param name="chunk">The borrowed art1 or art2 payload.</param>
    /// <param name="target">The unpublished articulation model receiving connections in order.</param>
    /// <param name="cancellationToken">Cancellation before payload access and each connection.</param>
    private static void ReadArticulationChunk(RiffChunk chunk, DlsArticulation target,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var span = chunk.Data.Span;
        cancellationToken.ThrowIfCancellationRequested();
        if (span.Length < 8) return;

        var cbSize = (int)BinaryPrimitives.ReadUInt32LittleEndian(span[..4]);
        var connectionCount = (int)BinaryPrimitives.ReadUInt32LittleEndian(span[4..8]);
        // Tolerate non-standard header sizes (cbSize != 8) as long as the
        // value is within-bounds; reject obviously corrupt entries.
        if (cbSize < 8 || cbSize > span.Length) return;

        var offset = cbSize;
        for (var i = 0; i < connectionCount; i++)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (offset + 12 > span.Length) break;
            var source = BinaryPrimitives.ReadUInt16LittleEndian(span[offset..(offset + 2)]);
            var control = BinaryPrimitives.ReadUInt16LittleEndian(span[(offset + 2)..(offset + 4)]);
            var destination = BinaryPrimitives.ReadUInt16LittleEndian(span[(offset + 4)..(offset + 6)]);
            var transform = BinaryPrimitives.ReadUInt16LittleEndian(span[(offset + 6)..(offset + 8)]);
            var scale = BinaryPrimitives.ReadInt32LittleEndian(span[(offset + 8)..(offset + 12)]);
            target.Connections.Add(new DlsConnectionBlock(source, control, destination, transform, scale));
            offset += 12;
        }
        cancellationToken.ThrowIfCancellationRequested();
    }
}

/// <summary>
///     DLS Level 2 connection-source enumeration. Only the values we actually
///     use during GM conversion are named here.
/// </summary>
public enum DlsSource : ushort
{
    None = 0x0000,
    LfoFrequency = 0x0001,
    KeyOnVelocity = 0x0002,
    KeyNumber = 0x0003,
    EG1 = 0x0004,
    EG2 = 0x0005,
    PitchWheel = 0x0006,
    Polypressure = 0x0007,
    Channelpressure = 0x0008,
    Vibrato = 0x0009,
    Cc1 = 0x0081,
    Cc7 = 0x0087,
    Cc10 = 0x008A,
    Cc11 = 0x008B,
    Cc91 = 0x00DB,
    Cc93 = 0x00DD,
    RPN0 = 0x0100,
    RPN1 = 0x0101,
    RPN2 = 0x0102
}

/// <summary>
///     DLS Level 2 connection-destination enumeration. Lists the parameters our
///     DLS-to-SF2 mapping can route to.
/// </summary>
public enum DlsDestination : ushort
{
    None = 0x0000,
    Gain = 0x0001,
    Reserved = 0x0002,
    Pitch = 0x0003,
    Pan = 0x0004,
    KeyNumber = 0x0005,
    LeftGain = 0x0010,
    RightGain = 0x0011,
    CenterGain = 0x0012,
    LfeChannelGain = 0x0013,
    LeftRearGain = 0x0014,
    RightRearGain = 0x0015,
    ChorusGain = 0x0080,
    ReverbGain = 0x0081,
    LfoFrequency = 0x0104,
    LfoStartDelay = 0x0105,
    VibLfoFrequency = 0x0114,
    VibLfoStartDelay = 0x0115,
    EG1AttackTime = 0x0206,
    EG1DecayTime = 0x0207,
    EG1ReleaseTime = 0x0209,
    EG1SustainLevel = 0x020A,
    EG1DelayTime = 0x020B,
    EG1HoldTime = 0x020C,
    EG1ShutdownTime = 0x020D,
    EG2AttackTime = 0x030A,
    EG2DecayTime = 0x030B,
    EG2ReleaseTime = 0x030D,
    EG2SustainLevel = 0x030E,
    EG2DelayTime = 0x030F,
    EG2HoldTime = 0x0310,
    FilterCutoff = 0x0500,
    FilterQ = 0x0501
}
