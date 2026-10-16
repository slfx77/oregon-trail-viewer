using System.Buffers.Binary;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;
using Slfx77.Multitool.Media.Images;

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
    /// <summary>Converts the original resource with the existing output policy and no cancellation request.</summary>
    public static ConversionResult Convert(ScanNode node, string outputRoot) => Convert(node, outputRoot, default);

    /// <summary>Preserves the original PNG output while allowing cancellation during resource preparation and rendering.</summary>
    /// <param name="node">The original image resource and language.</param>
    /// <param name="outputRoot">The existing conversion output root.</param>
    /// <param name="cancellationToken">Cancels resource preparation and checks around image decoding and PNG encoding.</param>
    /// <returns>The unchanged output result; requested cancellation and pending resource retirement propagate.</returns>
    public static ConversionResult Convert(ScanNode node, string outputRoot, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();

        if (node.Kind != NodeKind.StandardBitmap)
        {
            return ConversionResult.Fail(node, "Not a standard bitmap");
        }

        try
        {
            using var image = RenderImage(node, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            var container = OutputPathNames.ContainerKey(node.FilePath);
            var outDir = Path.Combine(outputRoot, "images", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir,
                $"dib_{node.ResourceNameId:x4}.png");

            cancellationToken.ThrowIfCancellationRequested();
            PngExporter.WriteImage(image, outPath, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex) when (!ResourceContainer.HasPendingRetirement(ex)
                                   && !(ex is OperationCanceledException && cancellationToken.IsCancellationRequested))
        {
            return ConversionResult.Fail(node, ex.Message);
        }
    }

    /// <summary>Writes the original PNG to a caller-owned destination without a cancellation request.</summary>
    public static void RenderToPngStream(ScanNode node, Stream destination) =>
        RenderToPngStream(node, destination, default);

    /// <summary>Writes the original PNG to a borrowed destination with cancellation during preparation and rendering.</summary>
    /// <param name="node">The original image resource and language.</param>
    /// <param name="destination">The caller-owned PNG destination.</param>
    /// <param name="cancellationToken">Cancels resource preparation and checks both sides of synchronous encoding.</param>
    public static void RenderToPngStream(ScanNode node, Stream destination, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentNullException.ThrowIfNull(destination);
        cancellationToken.ThrowIfCancellationRequested();
        if (node.Kind != NodeKind.StandardBitmap)
        {
            throw new InvalidOperationException("Not a standard bitmap");
        }

        using var image = RenderImage(node, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        PngExporter.WriteImage(image, destination, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
    }

    /// <summary>Decodes the captured resource with the original renderer without computing a cache digest.</summary>
    /// <param name="node">The original resource identity and decoding metadata.</param>
    /// <param name="cancellationToken">Cancels resource preparation and checks around synchronous image decoding.</param>
    /// <returns>The caller-owned decoded image.</returns>
    private static Image<Rgba32> RenderImage(ScanNode node, CancellationToken cancellationToken) =>
        PrepareImage(node, cancellationToken).Render(cancellationToken);

    /// <summary>Captures the selected DIB with its original synthesized BMP file header before releasing the module.</summary>
    /// <param name="node">The original bitmap resource identity and preferred language.</param>
    /// <param name="cancellationToken">Cancels module capture and checks around resource and header preparation.</param>
    /// <returns>Owned rendering inputs that can be hashed and rendered without reopening resources.</returns>
    internal static PreparedResourceImage PrepareImage(ScanNode node, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        cancellationToken.ThrowIfCancellationRequested();
        if (node.ResourceNameId is not int nameId)
        {
            throw new InvalidOperationException("Missing resource name id");
        }

        using var module = node.OpenResources(cancellationToken);
        var dib = module.LoadResource(PeResources.RtBitmap, (ushort)nameId);
        cancellationToken.ThrowIfCancellationRequested();
        var bmpBytes = PrependFileHeader(dib);
        cancellationToken.ThrowIfCancellationRequested();
        return PreparedResourceImage.TakeBitmap(bmpBytes);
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
