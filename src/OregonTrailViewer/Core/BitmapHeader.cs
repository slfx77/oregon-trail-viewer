using System.Buffers.Binary;

namespace OregonTrailViewer.Core;

public readonly record struct BitmapHeader(int Width, int Height, int BitsPerPixel)
{
    public static BitmapHeader? TryRead(string path)
    {
        try
        {
            using var stream = File.OpenRead(path);
            Span<byte> buffer = stackalloc byte[30];
            if (stream.Read(buffer) != 30) return null;
            if (buffer[0] != (byte)'B' || buffer[1] != (byte)'M') return null;

            var infoHeaderSize = BinaryPrimitives.ReadInt32LittleEndian(buffer[14..18]);
            if (infoHeaderSize < 12) return null;

            int width, height, bpp;
            if (infoHeaderSize == 12)
            {
                width = BinaryPrimitives.ReadUInt16LittleEndian(buffer[18..20]);
                height = BinaryPrimitives.ReadUInt16LittleEndian(buffer[20..22]);
                bpp = BinaryPrimitives.ReadUInt16LittleEndian(buffer[24..26]);
            }
            else
            {
                width = BinaryPrimitives.ReadInt32LittleEndian(buffer[18..22]);
                height = BinaryPrimitives.ReadInt32LittleEndian(buffer[22..26]);
                bpp = BinaryPrimitives.ReadUInt16LittleEndian(buffer[28..30]);
            }

            return new BitmapHeader(width, Math.Abs(height), bpp);
        }
        catch
        {
            return null;
        }
    }
}
