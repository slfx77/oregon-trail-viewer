using System.Buffers.Binary;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Decodes a Windows RT_GROUP_CURSOR + RT_CURSOR pair to PNG. The game
///     stores a single 32×32 1bpp hunting-rifle cursor in OREGON32.DLL; the
///     decoder is written to handle the general case (1 / 4 / 8 bpp XOR
///     image + 1bpp AND mask) so additional cursors can be added later
///     without a rewrite.
///     Resource layout:
///       - GROUP_CURSOR: 6-byte header (reserved, type=2, count) + N × 14-byte
///         CURSORDIR entries. Each entry ends with the nID of an RT_CURSOR.
///       - RT_CURSOR: 4-byte hotspot (x, y as u16) + BITMAPINFOHEADER (40)
///         + palette (2^bitcount × 4 RGBQUAD) + XOR mask pixels + AND mask.
///       - The BITMAPINFOHEADER reports biHeight = visible × 2 because the
///         XOR and AND masks are stacked. Both masks are bottom-up and
///         4-byte-row aligned.
///     PNG mapping: AND=1 → transparent, AND=0 → XOR palette color with
///     full alpha. Inverted pixels (AND=1, XOR=1) are kept transparent —
///     the real inversion requires compositing over screen content.
/// </summary>
public static class CursorConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.PeCursor)
        {
            return ConversionResult.Fail(node, "Not a PE cursor");
        }

        try
        {
            using var image = RenderImage(node);
            var container = Path.GetFileNameWithoutExtension(node.FilePath);
            var outDir = Path.Combine(outputRoot, "cursors", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir,
                $"cursor_{node.ResourceNameId:x4}.png");

            image.Save(outPath);
            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex)
        {
            return ConversionResult.Fail(node, ex.Message);
        }
    }

    public static void RenderToPngStream(ScanNode node, Stream destination)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentNullException.ThrowIfNull(destination);
        if (node.Kind != NodeKind.PeCursor)
        {
            throw new InvalidOperationException("Not a PE cursor");
        }

        using var image = RenderImage(node);
        image.SaveAsPng(destination);
    }

    private static Image<Rgba32> RenderImage(ScanNode node)
    {
        if (!OperatingSystem.IsWindows())
        {
            throw new PlatformNotSupportedException("PE resource extraction requires Windows");
        }

        if (node.ResourceNameId is not int groupId)
        {
            throw new InvalidOperationException("Missing resource name id");
        }

        using var module = PeResources.Load(node.FilePath);
        var groupBytes = PeResources.LoadResource(module, PeResources.RtGroupCursor, (ushort)groupId);
        var cursorId = ReadFirstCursorId(groupBytes);
        var cursorBytes = PeResources.LoadResource(module, PeResources.RtCursor, cursorId);
        return DecodeCursor(cursorBytes);
    }

    private static ushort ReadFirstCursorId(ReadOnlySpan<byte> group)
    {
        // header: reserved(u16), type(u16), count(u16); entries start at +6.
        // nID of the first entry is at +6 + 12.
        if (group.Length < 6 + 14)
        {
            throw new InvalidDataException("GROUP_CURSOR is too small");
        }

        var type = BinaryPrimitives.ReadUInt16LittleEndian(group[2..]);
        var count = BinaryPrimitives.ReadUInt16LittleEndian(group[4..]);
        if (type != 2 || count == 0)
        {
            throw new InvalidDataException(
                $"GROUP_CURSOR header unexpected: type={type} count={count}");
        }

        return BinaryPrimitives.ReadUInt16LittleEndian(group[(6 + 12)..]);
    }

    private static Image<Rgba32> DecodeCursor(byte[] cursor)
    {
        const int HotspotBytes = 4;
        const int HeaderBytes = 40;
        if (cursor.Length < HotspotBytes + HeaderBytes)
        {
            throw new InvalidDataException("RT_CURSOR resource is too small");
        }

        // BITMAPINFOHEADER starts after the 4-byte hotspot.
        var bi = cursor.AsSpan(HotspotBytes, HeaderBytes);
        var biSize = BinaryPrimitives.ReadUInt32LittleEndian(bi);
        var biWidth = BinaryPrimitives.ReadInt32LittleEndian(bi[4..]);
        var biStackedHeight = BinaryPrimitives.ReadInt32LittleEndian(bi[8..]);
        var biPlanes = BinaryPrimitives.ReadUInt16LittleEndian(bi[12..]);
        var biBitCount = BinaryPrimitives.ReadUInt16LittleEndian(bi[14..]);
        var biCompression = BinaryPrimitives.ReadUInt32LittleEndian(bi[16..]);

        if (biSize != HeaderBytes || biPlanes != 1 || biCompression != 0)
        {
            throw new InvalidDataException(
                $"Unsupported cursor header (size={biSize} planes={biPlanes} compression={biCompression})");
        }
        if (biBitCount is not (1 or 4 or 8 or 24 or 32))
        {
            throw new InvalidDataException($"Unsupported cursor bit depth {biBitCount}");
        }
        if (biWidth <= 0 || biStackedHeight <= 0 || biStackedHeight % 2 != 0)
        {
            throw new InvalidDataException(
                $"Invalid cursor dimensions {biWidth}x{biStackedHeight}");
        }

        var width = biWidth;
        var height = biStackedHeight / 2;
        var paletteEntries = biBitCount <= 8 ? 1 << biBitCount : 0;
        var paletteOffset = HotspotBytes + HeaderBytes;
        var xorOffset = paletteOffset + paletteEntries * 4;
        var xorStride = RowStride(width, biBitCount);
        var andStride = RowStride(width, 1);
        var andOffset = xorOffset + xorStride * height;
        if (cursor.Length < andOffset + andStride * height)
        {
            throw new InvalidDataException("RT_CURSOR payload truncated");
        }

        var palette = ReadPalette(cursor.AsSpan(paletteOffset, paletteEntries * 4), paletteEntries);
        return Compose(cursor, xorOffset, xorStride, andOffset, andStride, width, height, biBitCount, palette);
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
        byte[] cursor,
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
                var xorRow = cursor.AsSpan(xorOffset + srcRow * xorStride, xorStride);
                var andRow = cursor.AsSpan(andOffset + srcRow * andStride, andStride);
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
