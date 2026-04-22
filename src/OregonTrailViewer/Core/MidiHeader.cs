using System.Buffers.Binary;

namespace OregonTrailViewer.Core;

public readonly record struct MidiHeader(int Format, int TrackCount, int Division)
{
    public static MidiHeader? TryRead(string path)
    {
        try
        {
            using var stream = File.OpenRead(path);
            Span<byte> buffer = stackalloc byte[14];
            if (stream.Read(buffer) != 14) return null;

            if (buffer[0] != (byte)'M' || buffer[1] != (byte)'T'
                                       || buffer[2] != (byte)'h' || buffer[3] != (byte)'d') return null;

            var headerSize = BinaryPrimitives.ReadUInt32BigEndian(buffer[4..8]);
            if (headerSize < 6) return null;

            var format = BinaryPrimitives.ReadUInt16BigEndian(buffer[8..10]);
            var tracks = BinaryPrimitives.ReadUInt16BigEndian(buffer[10..12]);
            var division = BinaryPrimitives.ReadInt16BigEndian(buffer[12..14]);

            return new MidiHeader(format, tracks, division);
        }
        catch
        {
            return null;
        }
    }
}