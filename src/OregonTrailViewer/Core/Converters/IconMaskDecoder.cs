using System.Buffers.Binary;
using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Shared decoder for the BITMAPINFOHEADER + palette + XOR mask + AND
///     mask format used by both RT_ICON and RT_CURSOR resources. The only
///     difference between the two types at the byte level is that cursor
///     resources carry a 4-byte hotspot prefix before the header; callers
///     pass the correct header offset to skip past it.
///     Supports 1 / 4 / 8 bpp paletted + 24 / 32 bpp direct-color XOR
///     masks; AND mask is always 1bpp. Rows are bottom-up and padded to a
///     4-byte boundary. In the output PNG, AND=1 → fully transparent,
///     AND=0 → opaque XOR color.
/// </summary>
public static class IconMaskDecoder
{
    private const int HeaderBytes = 40;

    /// <summary>Decodes one mask resource into independently owned, top-left RGBA8 pixels.</summary>
    /// <param name="payload">Borrowed resource bytes, unchanged throughout decoding.</param>
    /// <param name="headerOffset">The original BITMAPINFOHEADER offset, including any cursor hotspot prefix.</param>
    /// <param name="cancellationToken">Cancels before allocation, between rows and during bounded pixel batches.</param>
    /// <returns>Owned pixels with transparent black for AND bits and opaque XOR colors otherwise.</returns>
    /// <exception cref="InvalidDataException">The header, payload extent or decoded pixel extent is invalid.</exception>
    /// <exception cref="OperationCanceledException">The caller canceled before pixel publication.</exception>
    public static DecodedImage Decode(byte[] payload, int headerOffset, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(payload);
        cancellationToken.ThrowIfCancellationRequested();
        if (headerOffset < 0 || headerOffset > payload.Length - HeaderBytes)
        {
            throw new InvalidDataException("Icon/cursor resource is too small for a BITMAPINFOHEADER");
        }

        var bi = payload.AsSpan(headerOffset, HeaderBytes);
        var biSize = BinaryPrimitives.ReadUInt32LittleEndian(bi);
        var biWidth = BinaryPrimitives.ReadInt32LittleEndian(bi[4..]);
        var biStackedHeight = BinaryPrimitives.ReadInt32LittleEndian(bi[8..]);
        var biPlanes = BinaryPrimitives.ReadUInt16LittleEndian(bi[12..]);
        var biBitCount = BinaryPrimitives.ReadUInt16LittleEndian(bi[14..]);
        var biCompression = BinaryPrimitives.ReadUInt32LittleEndian(bi[16..]);

        if (biSize != HeaderBytes || biPlanes != 1 || biCompression != 0)
        {
            throw new InvalidDataException(
                $"Unsupported icon/cursor header (size={biSize} planes={biPlanes} compression={biCompression})");
        }
        if (biBitCount is not (1 or 4 or 8 or 24 or 32))
        {
            throw new InvalidDataException($"Unsupported icon/cursor bit depth {biBitCount}");
        }
        if (biWidth <= 0 || biStackedHeight <= 0 || biStackedHeight % 2 != 0)
        {
            throw new InvalidDataException(
                $"Invalid icon/cursor dimensions {biWidth}x{biStackedHeight}");
        }

        var width = biWidth;
        var height = biStackedHeight / 2;
        var paletteEntries = biBitCount <= 8 ? 1 << biBitCount : 0;
        var paletteOffset = headerOffset + HeaderBytes;
        var xorOffset = (long)paletteOffset + paletteEntries * 4;
        var xorStride = RowStride(width, biBitCount);
        var andStride = RowStride(width, 1);
        var availableMaskBytes = payload.Length - xorOffset;
        if (availableMaskBytes < 0 || height > availableMaskBytes / (xorStride + andStride))
        {
            throw new InvalidDataException("Icon/cursor payload truncated");
        }
        var andOffset = xorOffset + xorStride * height;

        var pixelBytes = (long)width * height * 4;
        if (pixelBytes > Array.MaxLength)
        {
            throw new InvalidDataException("Icon/cursor decoded pixels exceed the managed buffer extent");
        }
        cancellationToken.ThrowIfCancellationRequested();
        var palette = payload.AsSpan(paletteOffset, paletteEntries * 4);
        return Compose(payload, (int)xorOffset, (int)xorStride, (int)andOffset, (int)andStride,
            width, height, biBitCount, palette, cancellationToken);
    }

    /// <summary>Measures padded source rows without overflowing a malformed signed-width declaration.</summary>
    private static long RowStride(int width, int bitCount)
    {
        return (((long)width * bitCount + 31) / 32) * 4;
    }

    /// <summary>Composes the admitted bottom-up masks directly into one owned straight-alpha byte surface.</summary>
    private static DecodedImage Compose(
        byte[] payload,
        int xorOffset,
        int xorStride,
        int andOffset,
        int andStride,
        int width,
        int height,
        int bitCount,
        ReadOnlySpan<byte> palette,
        CancellationToken cancellationToken)
    {
        var pixels = new byte[checked(width * height * 4)];
        for (var row = 0; row < height; row++)
        {
            cancellationToken.ThrowIfCancellationRequested();
            // Bottom-up source rows; zero-initialized destination retains exact black under AND transparency.
            var srcRow = height - 1 - row;
            var xorRow = payload.AsSpan(xorOffset + srcRow * xorStride, xorStride);
            var andRow = payload.AsSpan(andOffset + srcRow * andStride, andStride);
            var destRow = pixels.AsSpan(row * width * 4, width * 4);
            for (var col = 0; col < width; col++)
            {
                if ((col & 1023) == 0) cancellationToken.ThrowIfCancellationRequested();
                var andBit = (andRow[col >> 3] >> (7 - (col & 7))) & 1;
                if (andBit == 1)
                {
                    continue;
                }

                SampleXor(xorRow, col, bitCount, palette, destRow.Slice(col * 4, 4));
            }
        }
        cancellationToken.ThrowIfCancellationRequested();
        return new DecodedImage(width, height, pixels);
    }

    /// <summary>Expands a palette or BGR sample; reserved palette bytes and 32-bit XOR alpha remain ignored.</summary>
    private static void SampleXor(ReadOnlySpan<byte> row, int col, int bitCount, ReadOnlySpan<byte> palette,
        Span<byte> pixel)
    {
        var offset = bitCount switch
        {
            1 => ((row[col >> 3] >> (7 - (col & 7))) & 1) * 4,
            4 => ((col & 1) == 0 ? row[col >> 1] >> 4 : row[col >> 1] & 15) * 4,
            8 => row[col] * 4,
            24 => col * 3,
            32 => col * 4,
            _ => throw new InvalidDataException("Unsupported icon/cursor XOR bit depth")
        };
        var source = bitCount <= 8 ? palette : row;
        pixel[0] = source[offset + 2];
        pixel[1] = source[offset + 1];
        pixel[2] = source[offset];
        pixel[3] = 255;
    }
}
