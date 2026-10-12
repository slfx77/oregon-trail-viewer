using System.Buffers.Binary;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Extracts standard Windows DIB resources (RT_BITMAP, type 2) to PNG.
///     Unlike the game's custom paletted RT_RCDATA format, RT_BITMAP bodies
///     are well-formed BITMAPINFOHEADER + palette + pixels with no header
///     quirks — we prepend the 14-byte BITMAPFILEHEADER that <c>.bmp</c>
///     files carry on disk and hand the result to ImageSharp's decoder.
/// </summary>
public static class StandardBitmapConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.StandardBitmap)
        {
            return ConversionResult.Fail(node, "Not a standard bitmap");
        }

        try
        {
            using var image = RenderImage(node);
            var container = OutputPathNames.ContainerKey(node.FilePath);
            var outDir = Path.Combine(outputRoot, "images", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir,
                $"dib_{node.ResourceNameId:x4}.png");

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
        if (node.Kind != NodeKind.StandardBitmap)
        {
            throw new InvalidOperationException("Not a standard bitmap");
        }

        using var image = RenderImage(node);
        image.SaveAsPng(destination);
    }

    private static Image<Rgba32> RenderImage(ScanNode node)
    {
        if (node.ResourceNameId is not int nameId)
        {
            throw new InvalidOperationException("Missing resource name id");
        }

        using var module = ResourceContainer.Load(node.FilePath, node.ResourceLanguageId);
        var dib = module.LoadResource(PeResources.RtBitmap, (ushort)nameId);
        var bmpBytes = PrependFileHeader(dib);
        using var ms = new MemoryStream(bmpBytes);
        return Image.Load<Rgba32>(ms);
    }

    private static byte[] PrependFileHeader(byte[] dib)
    {
        // BITMAPFILEHEADER is 14 bytes: "BM", fileSize(u32), reserved(u32),
        // dataOffset(u32). dataOffset = 14 + biSize + paletteBytes.
        const int FileHeaderBytes = 14;
        if (dib.Length < 40)
        {
            throw new InvalidDataException("RT_BITMAP resource is too small to contain a BITMAPINFOHEADER");
        }

        var biSize = (int)BinaryPrimitives.ReadUInt32LittleEndian(dib);
        var biBitCount = BinaryPrimitives.ReadUInt16LittleEndian(dib.AsSpan(14));
        var biClrUsed = (int)BinaryPrimitives.ReadUInt32LittleEndian(dib.AsSpan(32));
        int paletteEntries;
        if (biBitCount > 8)
        {
            paletteEntries = 0;
        }
        else
        {
            paletteEntries = biClrUsed == 0 ? 1 << biBitCount : biClrUsed;
        }
        var dataOffset = FileHeaderBytes + biSize + paletteEntries * 4;
        var totalSize = FileHeaderBytes + dib.Length;

        var bmp = new byte[totalSize];
        bmp[0] = (byte)'B';
        bmp[1] = (byte)'M';
        BinaryPrimitives.WriteUInt32LittleEndian(bmp.AsSpan(2), (uint)totalSize);
        BinaryPrimitives.WriteUInt32LittleEndian(bmp.AsSpan(6), 0);
        BinaryPrimitives.WriteUInt32LittleEndian(bmp.AsSpan(10), (uint)dataOffset);
        Array.Copy(dib, 0, bmp, FileHeaderBytes, dib.Length);
        return bmp;
    }
}
