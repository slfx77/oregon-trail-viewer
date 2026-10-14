using System.Buffers.Binary;
using Slfx77.Multitool.Core.IO;

namespace OregonTrailViewer.Core;

public readonly record struct MidiHeader(int Format, int TrackCount, int Division)
{
    /// <summary>Reads the existing MIDI metadata from a path, returning null for unreadable or unsupported input.</summary>
    /// <param name="path">The original input path.</param>
    /// <returns>The recognized header, or null under the established probe policy.</returns>
    public static MidiHeader? TryRead(string path)
    {
        try
        {
            using var input = File.OpenRead(path);
            return TryRead(input, default);
        }
        catch
        {
            return null;
        }
    }

    /// <summary>Reads bounded MIDI metadata while preserving the borrowed input's position and lifetime.</summary>
    /// <param name="input">The readable, seekable original file cursor.</param>
    /// <param name="cancellationToken">Cancels metadata reads without converting cancellation into an unsupported header.</param>
    /// <returns>The recognized header, or null for ordinary invalid or unreadable input.</returns>
    internal static MidiHeader? TryRead(Stream input, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(input);
        cancellationToken.ThrowIfCancellationRequested();
        try
        {
            using var stream = new BorrowedReadOnlyRangeStream(input, 0, input.Length, cancellationToken);
            Span<byte> buffer = stackalloc byte[14];
            stream.ReadExactly(buffer);

            if (buffer[0] != (byte)'M' || buffer[1] != (byte)'T'
                                       || buffer[2] != (byte)'h' || buffer[3] != (byte)'d') return null;

            var headerSize = BinaryPrimitives.ReadUInt32BigEndian(buffer[4..8]);
            if (headerSize < 6) return null;

            var format = BinaryPrimitives.ReadUInt16BigEndian(buffer[8..10]);
            var tracks = BinaryPrimitives.ReadUInt16BigEndian(buffer[10..12]);
            var division = BinaryPrimitives.ReadInt16BigEndian(buffer[12..14]);

            return new MidiHeader(format, tracks, division);
        }
        catch (Exception error) when (error is not OperationCanceledException || !cancellationToken.IsCancellationRequested)
        {
            return null;
        }
    }
}