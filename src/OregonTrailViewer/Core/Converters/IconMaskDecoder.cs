using System.Buffers.Binary;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Shared decoder for the BITMAPINFOHEADER + palette + XOR mask + AND
///     mask format used by both RT_ICON and RT_CURSOR resources. The only
///     difference between the two types at the byte level is that cursor
///     resources carry a 4-byte hotspot prefix before the header; callers
///     pass the correct <paramref name="headerOffset"/> to skip past it.
///     Supports 1 / 4 / 8 bpp paletted + 24 / 32 bpp direct-color XOR
///     masks; AND mask is always 1bpp. Rows are bottom-up and padded to a
///     4-byte boundary. In the output PNG, AND=1 → fully transparent,
///     AND=0 → opaque XOR color.
/// </summary>
public static class IconMaskDecoder
{
    private const int HeaderBytes = 40;

    public static Image<Rgba32> Decode(byte[] payload, int headerOffset)
    {
        ArgumentNullException.ThrowIfNull(payload);
        if (payload.Length < headerOffset + HeaderBytes)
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
        var xorOffset = paletteOffset + paletteEntries * 4;
        var xorStride = RowStride(width, biBitCount);
        var andStride = RowStride(width, 1);
        var andOffset = xorOffset + xorStride * height;
        if (payload.Length < andOffset + andStride * height)
        {
            throw new InvalidDataException("Icon/cursor payload truncated");
        }

        var palette = ReadPalette(payload.AsSpan(paletteOffset, paletteEntries * 4), paletteEntries);
        return Compose(payload, xorOffset, xorStride, andOffset, andStride, width, height, biBitCount, palette);
    }

    private static int RowStride(int width, int bitCount)
    {
        return ((width * bitCount + 31) / 32) * 4;
    }

    private static Rgba32[] ReadPalette(ReadOnlySpan<byte> bytes, int entries)
    {
        var palette = new Rgba32[entries];
        for (var i = 0; i < entries; i++)
        {
            // RGBQUAD is B, G, R, reserved.
            var off = i * 4;
            palette[i] = new Rgba32(bytes[off + 2], bytes[off + 1], bytes[off], 255);
        }

        return palette;
    }

    private static Image<Rgba32> Compose(
        byte[] payload,
        int xorOffset,
        int xorStride,
        int andOffset,
        int andStride,
        int width,
        int height,
        int bitCount,
        Rgba32[] palette)
    {
        var image = new Image<Rgba32>(width, height);
        image.ProcessPixelRows(accessor =>
        {
            for (var row = 0; row < height; row++)
            {
                // Bottom-up rows.
                var srcRow = height - 1 - row;
                var xorRow = payload.AsSpan(xorOffset + srcRow * xorStride, xorStride);
                var andRow = payload.AsSpan(andOffset + srcRow * andStride, andStride);
                var destRow = accessor.GetRowSpan(row);
                for (var col = 0; col < width; col++)
                {
                    var andBit = (andRow[col >> 3] >> (7 - (col & 7))) & 1;
                    if (andBit == 1)
                    {
                        destRow[col] = new Rgba32(0, 0, 0, 0);
                        continue;
                    }

                    destRow[col] = SampleXor(xorRow, col, bitCount, palette);
                }
            }
        });
        return image;
    }

    private static Rgba32 SampleXor(ReadOnlySpan<byte> row, int col, int bitCount, Rgba32[] palette)
    {
        switch (bitCount)
        {
            case 1:
                {
                    var bit = (row[col >> 3] >> (7 - (col & 7))) & 1;
                    return palette[bit];
                }
            case 4:
                {
                    var b = row[col >> 1];
                    var nib = (col & 1) == 0 ? (b >> 4) : (b & 0x0F);
                    return palette[nib];
                }
            case 8:
                {
                    return palette[row[col]];
                }
            case 24:
                {
                    var off = col * 3;
                    return new Rgba32(row[off + 2], row[off + 1], row[off], 255);
                }
            case 32:
                {
                    var off = col * 4;
                    return new Rgba32(row[off + 2], row[off + 1], row[off], 255);
                }
            default:
                return new Rgba32(0, 0, 0, 0);
        }
    }
}
