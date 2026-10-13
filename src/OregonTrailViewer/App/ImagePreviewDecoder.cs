using System.Runtime.InteropServices.WindowsRuntime;
using Microsoft.UI.Xaml.Media.Imaging;
using OregonTrailViewer.Core;
using Slfx77.Multitool.WinUI.Images;
using Windows.Graphics.Imaging;

namespace OregonTrailViewer;

/// <summary>Adapts existing OTV image decoders to the shared premultiplied image presentation.</summary>
/// <remarks>Container selection, palette lookup, language, frame strips and alpha remain in the game decoders.</remarks>
internal static class ImagePreviewDecoder
{
    /// <summary>Reads one exact selected source and completes native decoding before releasing its stream.</summary>
    /// <param name="node">The original scan row, including its resource identity.</param>
    /// <param name="render">An existing PNG renderer; null selects the loose bitmap file.</param>
    /// <param name="cancellationToken">The caller's source, selection and shutdown cancellation.</param>
    /// <returns>A complete UI-thread bitmap with premultiplied BGRA pixels.</returns>
    internal static async Task<WriteableBitmap> DecodeAsync(
        ScanNode node, Action<ScanNode, Stream, CancellationToken>? render, CancellationToken cancellationToken)
    {
        await using Stream stream = render is null
            ? new FileStream(node.FilePath, FileMode.Open, FileAccess.Read, FileShare.Read,
                64 * 1024, FileOptions.Asynchronous | FileOptions.SequentialScan)
            : await Task.Run(() => Render(node, render, cancellationToken), cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        using var randomAccess = stream.AsRandomAccessStream();
        var decoder = await BitmapDecoder.CreateAsync(randomAccess).AsTask(cancellationToken);
        var pixels = await decoder.GetPixelDataAsync(
            BitmapPixelFormat.Bgra8, BitmapAlphaMode.Premultiplied, new BitmapTransform(),
            ExifOrientationMode.RespectExifOrientation, ColorManagementMode.ColorManageToSRgb).AsTask(cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        return BitmapHelper.CreateFromBgra(
            checked((int)decoder.OrientedPixelWidth), checked((int)decoder.OrientedPixelHeight), pixels.DetachPixelData());
    }

    /// <summary>Runs the unchanged game renderer into one owned PNG stream, disposing failed or canceled results.</summary>
    /// <param name="node">The selected exact resource row.</param>
    /// <param name="render">The current game-specific PNG renderer.</param>
    /// <param name="cancellationToken">Cancellation checked before and after synchronous game decoding.</param>
    /// <returns>A seekable PNG stream transferred to the awaiting decode operation.</returns>
    private static MemoryStream Render(ScanNode node, Action<ScanNode, Stream, CancellationToken> render, CancellationToken cancellationToken)
    {
        var stream = new MemoryStream();
        try
        {
            cancellationToken.ThrowIfCancellationRequested();
            render(node, stream, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            stream.Position = 0;
            return stream;
        }
        catch
        {
            stream.Dispose();
            throw;
        }
    }
}
