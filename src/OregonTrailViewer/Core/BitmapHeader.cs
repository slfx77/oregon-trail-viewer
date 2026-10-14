using System.Buffers.Binary;
using Slfx77.Multitool.Core.IO;

namespace OregonTrailViewer.Core;

public readonly record struct BitmapHeader(int Width, int Height, int BitsPerPixel)
{
    /// <summary>Reads the existing bitmap metadata from a path, returning null for unreadable or unsupported input.</summary>
    /// <param name="path">The original input path.</param>
    /// <returns>The recognized header, or null under the established probe policy.</returns>
    public static BitmapHeader? TryRead(string path)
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

    /// <summary>Reads bounded bitmap metadata while preserving the borrowed input's position and lifetime.</summary>
    /// <param name="input">The readable, seekable original file cursor.</param>
    /// <param name="cancellationToken">Cancels metadata reads without converting cancellation into an unsupported header.</param>
    /// <returns>The recognized header, or null for ordinary invalid or unreadable input.</returns>
    internal static BitmapHeader? TryRead(Stream input, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(input);
        cancellationToken.ThrowIfCancellationRequested();
        try
        {
            using var stream = new BorrowedReadOnlyRangeStream(input, 0, input.Length, cancellationToken);
            Span<byte> buffer = stackalloc byte[30];
            stream.ReadExactly(buffer);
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
        catch (Exception error) when (error is not OperationCanceledException || !cancellationToken.IsCancellationRequested)
        {
            return null;
        }
    }
}