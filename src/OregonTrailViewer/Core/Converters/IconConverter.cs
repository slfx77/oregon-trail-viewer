using System.Buffers.Binary;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;
using Slfx77.Multitool.Media.Images;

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

        if (node.Kind != NodeKind.Icon)
        {
            return ConversionResult.Fail(node, "Not an icon");
        }

        try
        {
            using var image = RenderImage(node, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            var container = OutputPathNames.ContainerKey(node.FilePath);
            var outDir = Path.Combine(outputRoot, "icons", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir,
                $"icon_{node.ResourceNameId:x4}.png");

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
        if (node.Kind != NodeKind.Icon)
        {
            throw new InvalidOperationException("Not an icon");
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

    /// <summary>Captures the first group-selected icon payload and its header offset before releasing the module.</summary>
    /// <param name="node">The original icon group identity and preferred language.</param>
    /// <param name="cancellationToken">Cancels module capture and checks between group and payload reads.</param>
    /// <returns>Owned rendering inputs that can be hashed and rendered without reopening resources.</returns>
    internal static PreparedResourceImage PrepareImage(ScanNode node, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        cancellationToken.ThrowIfCancellationRequested();
        if (node.ResourceNameId is not int groupId)
        {
            throw new InvalidOperationException("Missing resource name id");
        }

        using var module = node.OpenResources(cancellationToken);
        var groupBytes = module.LoadResource(PeResources.RtGroupIcon, (ushort)groupId);
        cancellationToken.ThrowIfCancellationRequested();
        var iconId = ReadFirstIconId(groupBytes);
        var iconBytes = module.LoadResource(PeResources.RtIcon, iconId);
        cancellationToken.ThrowIfCancellationRequested();
        return PreparedResourceImage.TakeMask(iconBytes, headerOffset: 0);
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
