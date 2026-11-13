using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Media.Images;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Converts known raw RT_RCDATA indexed-bitmap resources (hunt backgrounds,
///     location animation frames, etc.) to PNG. Dimensions come from
///     <see cref="RawBitmapCatalog" /> since the descriptor chain does not cover
///     these payloads — the game loads them with hardcoded W×H.
/// </summary>
public static class RawBitmapConverter
{
    /// <summary>Converts the original resource with the existing output policy and no cancellation request.</summary>
    public static ConversionResult Convert(ScanNode node, string outputRoot) => Convert(node, outputRoot, default);

    /// <summary>Preserves the original PNG output while allowing cancellation during resource preparation and rendering.</summary>
    /// <param name="node">The original image resource and language.</param>
    /// <param name="outputRoot">The existing conversion output root.</param>
    /// <param name="cancellationToken">Cancels resource preparation and checks around image decoding and PNG encoding.</param>
    /// <returns>The unchanged output result; requested cancellation and pending resource retirement propagate.</returns>
    public static ConversionResult Convert(ScanNode node, string outputRoot, CancellationToken cancellationToken) =>
        Convert(node, outputRoot, null, cancellationToken);

    /// <summary>Converts from a borrowed audit capture without reopening its original pathname.</summary>
    /// <param name="node">The unchanged image identity, dimensions and preferred language.</param>
    /// <param name="outputRoot">The existing conversion destination.</param>
    /// <param name="module">The borrowed capture, or null for the existing node-owned input route.</param>
    /// <param name="cancellationToken">Cancels preparation, rendering and output.</param>
    /// <returns>The existing success or per-image failure result without retiring a borrowed capture.</returns>
    internal static ConversionResult Convert(ScanNode node, string outputRoot, IResourceContainer? module,
        CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();

        if (node.Kind != NodeKind.RawBitmap)
        {
            return ConversionResult.Fail(node, "Not a raw bitmap");
        }

        try
        {
            var image = PrepareImage(node, module, cancellationToken).RenderIndexed(cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            var container = OutputPathNames.ContainerKey(node.FilePath);
            var outDir = Path.Combine(outputRoot, "images", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir, BuildFileName(node));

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
        if (node.Kind != NodeKind.RawBitmap)
        {
            throw new InvalidOperationException("Not a raw bitmap");
        }

        var image = RenderImage(node, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        PngExporter.WriteAsync(image, destination, cancellationToken).GetAwaiter().GetResult();
        cancellationToken.ThrowIfCancellationRequested();
    }

    // Slug + hex id keeps the filename game-meaningful but still uniquely
    // tied to the resource — the hex suffix doubles as a search anchor when
    // grepping the manifest CSV against a filename. For named entries the
    // resource name itself is the unique suffix.
    private static string BuildFileName(ScanNode node)
    {
        if (node.ResourceNameString is not null)
        {
            var resourceName = OutputPathNames.ResourceKey(node);
            return string.IsNullOrEmpty(node.FileNameSlug)
                ? $"rcdata_{resourceName}.png"
                : $"{node.FileNameSlug}_{resourceName}.png";
        }

        var id = node.ResourceNameId ?? 0;
        return string.IsNullOrEmpty(node.FileNameSlug)
            ? $"rcdata_{id:x4}.png"
            : $"{node.FileNameSlug}_{id:x4}.png";
    }

    /// <summary>Decodes the captured resource with the original renderer without computing a cache digest.</summary>
    /// <param name="node">The original resource identity and decoding metadata.</param>
    /// <param name="cancellationToken">Cancels resource preparation and image rendering.</param>
    /// <returns>The caller-owned decoded image.</returns>
    private static DecodedImage RenderImage(ScanNode node, CancellationToken cancellationToken) =>
        PrepareImage(node, cancellationToken).RenderIndexed(cancellationToken);

    /// <summary>Captures the selected raw pixels, recorded dimensions and resolved palette before releasing the module.</summary>
    /// <param name="node">The original named or numeric raw resource, dimensions and preferred language.</param>
    /// <param name="cancellationToken">Cancels module capture, palette resolution and resource preparation.</param>
    /// <returns>Owned rendering inputs that can be hashed and rendered without reopening resources.</returns>
    internal static PreparedResourceImage PrepareImage(ScanNode node, CancellationToken cancellationToken) =>
        PrepareImage(node, null, cancellationToken);

    /// <summary>Snapshots the same pixel and palette selection from either a node input or a borrowed audit module.</summary>
    /// <param name="node">The original resource identity and decoding metadata.</param>
    /// <param name="originalModule">The already captured audit input, or null for ordinary node preparation.</param>
    /// <param name="cancellationToken">Cancels resource reads and palette preparation.</param>
    /// <returns>Owned rendering inputs independent of the borrowed module after preparation.</returns>
    private static PreparedResourceImage PrepareImage(ScanNode node, IResourceContainer? originalModule,
        CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        cancellationToken.ThrowIfCancellationRequested();
        if (node.BitmapWidth is not int width || node.BitmapHeight is not int height)
        {
            var key = node.ResourceNameString ?? $"0x{node.ResourceNameId ?? 0:X4}";
            throw new InvalidDataException(
                $"Resource {key} has no dimensions recorded on the scan node");
        }

        var borrowed = originalModule is not null && node.ResourceLanguageId is { } language
            ? new LanguageResourceContainer(originalModule, language) : originalModule;
        var module = borrowed is null ? node.OpenResources(cancellationToken)
            : new BorrowedResourceContainer(borrowed);
        return ResourceContainer.ReadOwned(module, captured =>
        {
            var palette = PalettedImageRenderer.GetPalette(captured, node, cancellationToken);
            var pixels = LoadPixels(captured, node);
            cancellationToken.ThrowIfCancellationRequested();
            return PreparedResourceImage.TakeIndexed(pixels, width, height, palette);
        });
    }

    private static byte[] LoadPixels(IResourceContainer module, ScanNode node)
    {
        if (node.ResourceNameString is string resourceName)
        {
            var entry = new ResourceEntry(
                ResourceId.FromId(PeResources.RtRcData),
                ResourceId.FromName(resourceName));
            return module.LoadResourceBytesById(entry with { LanguageId = node.ResourceLanguageId });
        }

        if (node.ResourceNameId is not int resourceId)
        {
            throw new InvalidOperationException("Missing resource name id");
        }

        return module.LoadResource(PeResources.RtRcData, (ushort)resourceId);
    }
}
