using System.Buffers.Binary;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Media.Images;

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

    /// <summary>Converts the original resource with the existing output policy and no cancellation request.</summary>
    public static ConversionResult Convert(ScanNode node, string outputRoot) => Convert(node, outputRoot, default);

    /// <summary>Preserves original cursor pixels and PNG density with cancellation during preparation, rendering and output.</summary>
    /// <param name="node">The original image resource and language.</param>
    /// <param name="outputRoot">The existing conversion output root.</param>
    /// <param name="cancellationToken">Cancels resource preparation, bounded pixel composition and PNG writes.</param>
    /// <returns>The unchanged output result; requested cancellation and pending resource retirement propagate.</returns>
    public static ConversionResult Convert(ScanNode node, string outputRoot, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();

        if (node.Kind != NodeKind.Cursor)
        {
            return ConversionResult.Fail(node, "Not a cursor");
        }

        try
        {
            var image = RenderImage(node, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            var container = OutputPathNames.ContainerKey(node.FilePath);
            var outDir = Path.Combine(outputRoot, "cursors", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir,
                $"cursor_{node.ResourceNameId:x4}.png");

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

    /// <summary>Writes original cursor pixels and PNG density to a caller-owned destination without a cancellation request.</summary>
    public static void RenderToPngStream(ScanNode node, Stream destination) =>
        RenderToPngStream(node, destination, default);

    /// <summary>Writes original cursor pixels and PNG density to a borrowed destination with cancellation.</summary>
    /// <param name="node">The original image resource and language.</param>
    /// <param name="destination">The caller-owned PNG destination.</param>
    /// <param name="cancellationToken">Cancels resource preparation, pixel composition and PNG writes.</param>
    public static void RenderToPngStream(ScanNode node, Stream destination, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentNullException.ThrowIfNull(destination);
        cancellationToken.ThrowIfCancellationRequested();
        if (node.Kind != NodeKind.Cursor)
        {
            throw new InvalidOperationException("Not a cursor");
        }

        var image = RenderImage(node, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        PngExporter.WriteAsync(image, destination, cancellationToken).GetAwaiter().GetResult();
        cancellationToken.ThrowIfCancellationRequested();
    }

    /// <summary>Decodes the captured resource with the original renderer without computing a cache digest.</summary>
    /// <param name="node">The original resource identity and decoding metadata.</param>
    /// <param name="cancellationToken">Cancels resource preparation and bounded pixel composition.</param>
    /// <returns>The caller-owned decoded image.</returns>
    private static DecodedImage RenderImage(ScanNode node, CancellationToken cancellationToken) =>
        PrepareImage(node, cancellationToken).RenderMask(cancellationToken);

    /// <summary>Captures the first group-selected cursor payload and its hotspot offset before releasing the module.</summary>
    /// <param name="node">The original cursor group identity and preferred language.</param>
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
        var groupBytes = module.LoadResource(PeResources.RtGroupCursor, (ushort)groupId);
        cancellationToken.ThrowIfCancellationRequested();
        var cursorId = ReadFirstCursorId(groupBytes);
        var cursorBytes = module.LoadResource(PeResources.RtCursor, cursorId);
        cancellationToken.ThrowIfCancellationRequested();
        return PreparedResourceImage.TakeMask(cursorBytes, HotspotBytes);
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
