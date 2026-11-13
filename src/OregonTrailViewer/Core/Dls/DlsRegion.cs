using System.Buffers.Binary;

namespace OregonTrailViewer.Core.Dls;

public readonly record struct Range8Bit(byte Min, byte Max);

/// <summary>
///     A region inside a DLS instrument: maps a key/velocity range to a wave
///     sample plus an optional articulation override.
/// </summary>
public sealed class DlsRegion
{
    public Range8Bit KeyRange { get; set; } = new(0, 127);

    public Range8Bit VelocityRange { get; set; } = new(0, 127);

    public ushort Options { get; set; }

    public ushort KeyGroup { get; set; }

    public ushort Layer { get; set; }

    public required DlsWaveLink WaveLink { get; init; }

    public required DlsWaveSample WaveSample { get; set; }

    public DlsArticulation Articulation { get; set; } = new();

    /// <summary>Reads an original region or skips a chunk without the existing required region fields.</summary>
    /// <param name="samples">The sample table providing wave references and inherited sample defaults.</param>
    /// <param name="chunk">The borrowed candidate region chunk.</param>
    /// <returns>The original region representation, or null for an unsupported or incomplete region.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="samples"/> or <paramref name="chunk"/> is null.</exception>
    public static DlsRegion? Read(IReadOnlyList<DlsSample> samples, RiffChunk chunk) =>
        Read(samples, chunk, default);

    /// <summary>Reads a region with cancellation while preserving inherited defaults and tolerant skip rules.</summary>
    /// <param name="samples">The sample table providing wave references and inherited sample defaults.</param>
    /// <param name="chunk">The borrowed candidate region chunk.</param>
    /// <param name="cancellationToken">Cancellation during searches, subordinate parsing and result publication.</param>
    /// <returns>The original region representation, or null for an unsupported or incomplete region.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="samples"/> or <paramref name="chunk"/> is null.</exception>
    public static DlsRegion? Read(IReadOnlyList<DlsSample> samples, RiffChunk chunk,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        ArgumentNullException.ThrowIfNull(samples);
        ArgumentNullException.ThrowIfNull(chunk);
        var isRegion = chunk.Header == "LIST" && (chunk.ListType == "rgn " || chunk.ListType == "rgn2");
        cancellationToken.ThrowIfCancellationRequested();
        if (!isRegion)
        {
            return null;
        }

        var children = chunk.ReadListChildren(cancellationToken);

        var waveLinkChunk = children.FindByHeader("wlnk", cancellationToken);
        if (waveLinkChunk is null) return null;
        var waveLink = DlsWaveLink.Read(waveLinkChunk, cancellationToken);

        var headerChunk = children.FindByHeader("rgnh", cancellationToken);
        if (headerChunk is null) return null;

        if (waveLink.TableIndex < 0 || waveLink.TableIndex >= samples.Count)
        {
            throw new InvalidDataException(
                $"DLS region references invalid sample index {waveLink.TableIndex} (only {samples.Count} samples)");
        }

        var wsmpChunk = children.FindByHeader("wsmp", cancellationToken);
        var waveSample = wsmpChunk is not null
            ? DlsWaveSample.Read(wsmpChunk, cancellationToken)
            : samples[waveLink.TableIndex].WaveSample;

        var headerSpan = headerChunk.Data.Span;
        cancellationToken.ThrowIfCancellationRequested();
        if (headerSpan.Length < 12)
        {
            throw new InvalidDataException("DLS rgnh chunk is truncated");
        }

        var keyMin = BinaryPrimitives.ReadUInt16LittleEndian(headerSpan[..2]);
        var keyMax = BinaryPrimitives.ReadUInt16LittleEndian(headerSpan[2..4]);
        var velMin = BinaryPrimitives.ReadUInt16LittleEndian(headerSpan[4..6]);
        var velMax = BinaryPrimitives.ReadUInt16LittleEndian(headerSpan[6..8]);
        if (velMin == 0 && velMax == 0)
        {
            velMin = 0;
            velMax = 127;
        }

        var fusOptions = BinaryPrimitives.ReadUInt16LittleEndian(headerSpan[8..10]);
        var keyGroup = BinaryPrimitives.ReadUInt16LittleEndian(headerSpan[10..12]);
        ushort layer = 0;
        if (headerSpan.Length >= 14)
        {
            layer = BinaryPrimitives.ReadUInt16LittleEndian(headerSpan[12..14]);
        }

        var region = new DlsRegion
        {
            WaveLink = waveLink,
            WaveSample = waveSample,
            KeyRange = new Range8Bit((byte)Math.Min(keyMin, (ushort)127), (byte)Math.Min(keyMax, (ushort)127)),
            VelocityRange = new Range8Bit((byte)Math.Min(velMin, (ushort)127), (byte)Math.Min(velMax, (ushort)127)),
            Options = fusOptions,
            KeyGroup = keyGroup,
            Layer = layer,
            Articulation = DlsArticulation.ReadFrom(children, cancellationToken)
        };
        cancellationToken.ThrowIfCancellationRequested();
        return region;
    }
}
