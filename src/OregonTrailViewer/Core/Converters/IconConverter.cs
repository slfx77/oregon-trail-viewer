using System.Buffers.Binary;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Decodes a Windows RT_GROUP_ICON + RT_ICON pair to PNG. Oregon Trail
///     stores its app icons (4 entries across two group directories) in
///     Oregon32.exe. Resource layout is the same as RT_CURSOR minus the
///     4-byte hotspot prefix — shared mask decoding is in
///     <see cref="IconMaskDecoder"/>.
///     Layout:
///       - GROUP_ICON: 6-byte header (reserved, type=1, count) + N × 14-byte
///         ICONDIRENTRY entries. Each entry ends with the nID of an RT_ICON.
///       - RT_ICON: BITMAPINFOHEADER + palette + XOR pixels + AND mask.
/// </summary>
public static class IconConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.Icon)
        {
            return ConversionResult.Fail(node, "Not an icon");
        }

        try
        {
            using var image = RenderImage(node);
            var container = OutputPathNames.ContainerKey(node.FilePath);
            var outDir = Path.Combine(outputRoot, "icons", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir,
                $"icon_{node.ResourceNameId:x4}.png");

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
        if (node.Kind != NodeKind.Icon)
        {
            throw new InvalidOperationException("Not an icon");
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
        var groupBytes = module.LoadResource(PeResources.RtGroupIcon, (ushort)groupId);
        var iconId = ReadFirstIconId(groupBytes);
        var iconBytes = module.LoadResource(PeResources.RtIcon, iconId);
        return IconMaskDecoder.Decode(iconBytes, headerOffset: 0);
    }

    private static ushort ReadFirstIconId(ReadOnlySpan<byte> group)
    {
        if (group.Length < 6 + 14)
        {
            throw new InvalidDataException("GROUP_ICON is too small");
        }

        var type = BinaryPrimitives.ReadUInt16LittleEndian(group[2..]);
        var count = BinaryPrimitives.ReadUInt16LittleEndian(group[4..]);
        if (type != 1 || count == 0)
        {
            throw new InvalidDataException(
                $"GROUP_ICON header unexpected: type={type} count={count}");
        }

        return BinaryPrimitives.ReadUInt16LittleEndian(group[(6 + 12)..]);
    }
}
