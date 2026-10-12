using System.Buffers.Binary;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Decodes a Windows RT_GROUP_CURSOR + RT_CURSOR pair to PNG. The game
///     stores a single 32×32 1bpp hunting-rifle cursor in OREGON32.DLL.
///     Resource layout:
///       - GROUP_CURSOR: 6-byte header (reserved, type=2, count) + N × 14-byte
///         CURSORDIR entries. Each entry ends with the nID of an RT_CURSOR.
///       - RT_CURSOR: 4-byte hotspot (x, y as u16) then the standard icon
///         mask format decoded by <see cref="IconMaskDecoder"/>.
/// </summary>
public static class CursorConverter
{
    private const int HotspotBytes = 4;

    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.Cursor)
        {
            return ConversionResult.Fail(node, "Not a cursor");
        }

        try
        {
            using var image = RenderImage(node);
            var container = OutputPathNames.ContainerKey(node.FilePath);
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
        if (node.Kind != NodeKind.Cursor)
        {
            throw new InvalidOperationException("Not a cursor");
        }

        using var image = RenderImage(node);
        image.SaveAsPng(destination);
    }

    private static Image<Rgba32> RenderImage(ScanNode node)
    {
        if (node.ResourceNameId is not int groupId)
        {
            throw new InvalidOperationException("Missing resource name id");
        }

        using var module = ResourceContainer.Load(node.FilePath, node.ResourceLanguageId);
        var groupBytes = module.LoadResource(PeResources.RtGroupCursor, (ushort)groupId);
        var cursorId = ReadFirstCursorId(groupBytes);
        var cursorBytes = module.LoadResource(PeResources.RtCursor, cursorId);
        return IconMaskDecoder.Decode(cursorBytes, HotspotBytes);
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
}
