using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Media.Images;

namespace OregonTrailViewer.Core.Converters;

public static class BitmapResourceConverter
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

        if (node.Kind != NodeKind.BitmapDescriptor)
        {
            return ConversionResult.Fail(node, "Not a bitmap descriptor");
        }

        try
        {
            var image = RenderImage(node, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            var container = OutputPathNames.ContainerKey(node.FilePath);
            var outDir = Path.Combine(outputRoot, "images", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir,
                $"descriptor_{node.ResourceNameId:x4}.png");

            cancellationToken.ThrowIfCancellationRequested();
            using (var destination = File.Create(outPath))
            {
                PngExporter.WriteAsync(image, destination, cancellationToken).GetAwaiter().GetResult();
            }
            cancellationToken.ThrowIfCancellationRequested();
            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex) when (!ResourceContainer.HasPendingRetirement(ex)
                                   && !(ex is OperationCanceledException && cancellationToken.IsCancellationRequested))
        {
            return ConversionResult.Fail(node, ex.Message);
        }
    }

    /// <summary>Writes original indexed pixels and PNG density to a caller-owned destination without a cancellation request.</summary>
    public static void RenderToPngStream(ScanNode node, Stream destination) =>
        RenderToPngStream(node, destination, default);

    /// <summary>Writes original indexed pixels and PNG density to a borrowed destination with cancellation.</summary>
    /// <param name="node">The original image resource and language.</param>
    /// <param name="destination">The caller-owned PNG destination.</param>
    /// <param name="cancellationToken">Cancels resource preparation and checks both sides of synchronous encoding.</param>
    public static void RenderToPngStream(ScanNode node, Stream destination, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentNullException.ThrowIfNull(destination);
        cancellationToken.ThrowIfCancellationRequested();
        if (node.Kind != NodeKind.BitmapDescriptor)
        {
            throw new InvalidOperationException("Not a bitmap descriptor");
        }

        var image = RenderImage(node, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        PngExporter.WriteAsync(image, destination, cancellationToken).GetAwaiter().GetResult();
        cancellationToken.ThrowIfCancellationRequested();
    }

    public static void ClearPaletteCache()
    {
        PalettedImageRenderer.ClearPaletteCache();
    }

    /// <summary>Decodes the captured resource with the original renderer without computing a cache digest.</summary>
    /// <param name="node">The original resource identity and decoding metadata.</param>
    /// <param name="cancellationToken">Cancels resource preparation and image rendering.</param>
    /// <returns>The caller-owned decoded image.</returns>
    private static DecodedImage RenderImage(ScanNode node, CancellationToken cancellationToken) =>
        PrepareImage(node, cancellationToken).RenderIndexed(cancellationToken);

    /// <summary>Captures the descriptor-selected pixels, dimensions and resolved palette before releasing the module.</summary>
    /// <param name="node">The original descriptor resource identity and preferred language.</param>
    /// <param name="cancellationToken">Cancels module capture, palette resolution and resource preparation.</param>
    /// <returns>Owned rendering inputs that can be hashed and rendered without reopening resources.</returns>
    internal static PreparedResourceImage PrepareImage(ScanNode node, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        cancellationToken.ThrowIfCancellationRequested();
        if (node.ResourceTypeId is not int typeId || node.ResourceNameId is not int descriptorId)
        {
            throw new InvalidOperationException("Missing resource type/name ids");
        }

        using var module = node.OpenResources(cancellationToken);
        var palette = PalettedImageRenderer.GetPalette(module, node, cancellationToken);
        var descriptorBytes = module.LoadResource((ushort)typeId, (ushort)descriptorId);
        cancellationToken.ThrowIfCancellationRequested();

        if (descriptorBytes.Length < 10)
        {
            throw new InvalidDataException("Descriptor resource is too small");
        }

        var width = ReadInt16(descriptorBytes, 4);
        var height = ReadInt16(descriptorBytes, 6);
        var bitmapResourceId = ReadInt16(descriptorBytes, 8);

        if (bitmapResourceId <= 0)
        {
            throw new InvalidDataException("Descriptor has no bitmap resource id");
        }

        var pixels = module.LoadResource(PeResources.RtRcData, (ushort)bitmapResourceId);
        cancellationToken.ThrowIfCancellationRequested();
        return PreparedResourceImage.TakeIndexed(pixels, width, height, palette);
    }

    private static short ReadInt16(byte[] data, int offset)
    {
        return (short)(data[offset] | (data[offset + 1] << 8));
    }
}
