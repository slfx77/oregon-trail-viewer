using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Core.Presentation;

/// <summary>Decodes the original map and complete authored frames while leaving bulk image exports unchanged.</summary>
internal static class TrailMapArt
{
    internal const int MapId = 0x3B60;
    private const byte HuntTransparentIndex = 0xE1;
    private static readonly PaletteColor WagonKey = new(58, 250, 0);

    internal static DecodedImage DecodeMap(ScanNode node, CancellationToken token) =>
        RawBitmapConverter.PrepareImage(node, token).RenderIndexed(token);

    internal static DecodedImage DecodeWagon(ScanNode node, CancellationToken token) =>
        RawBitmapConverter.PrepareImage(node, token).RenderIndexedFrame(67, null, WagonKey, token);

    internal static DecodedImage DecodeRiverWagon(ScanNode node, CancellationToken token) =>
        RawBitmapConverter.PrepareImage(node, token).RenderIndexedFrame(109, null, new PaletteColor(212, 16, 168), token);

    internal static DecodedImage ComposeTravel(DecodedImage landscape, DecodedImage foreground, DecodedImage wagon,
        int miles, bool night, bool overcast)
    {
        // The original travel composite is 300 by 68, with the travel frame at (221, 34) relative to the viewport.
        const int width = 300;
        const int height = 68;
        var pixels = new byte[width * height * 4];
        var sky = night ? new PaletteColor(28, 40, 80) :
            overcast ? new PaletteColor(200, 200, 200) : new PaletteColor(99, 215, 250);
        for (var pos = 0; pos < pixels.Length; pos += 4)
        {
            var fill = pos < width * 32 * 4 ? sky : WagonKey;
            pixels[pos] = fill.R;
            pixels[pos + 1] = fill.G;
            pixels[pos + 2] = fill.B;
            pixels[pos + 3] = 255;
        }

        Draw(landscape, 0, 17, width, miles / 3);
        Draw(foreground, 0, 61, width, miles);
        Draw(wagon, 221, 34, wagon.Width, 0);
        return new DecodedImage(width, height, pixels);

        void Draw(DecodedImage image, int left, int top, int count, int scroll)
        {
            var source = image.Pixels.Span;
            for (var y = 0; y < image.Height && top + y < height; y++)
            {
                for (var x = 0; x < count && left + x < width; x++)
                {
                    var start = (y * image.Width + (x + scroll) % image.Width) * 4;
                    if (source[start + 3] != 0)
                    {
                        source.Slice(start, 4).CopyTo(pixels.AsSpan(((top + y) * width + left + x) * 4, 4));
                    }
                }
            }
        }
    }

    internal static DecodedImage DecodeHuntTarget(ScanNode node, CancellationToken token)
    {
        // Primary-sheet widths from OtSpawnRandomHuntTarget. The encoded strip has multiple frames and row padding.
        var width = node.ResourceNameId switch
        {
            0x07D0 => 37,
            0x07D1 or 0x07D2 => 39,
            0x07D3 or 0x07D6 => 58,
            0x07D4 => 56,
            0x07D5 or 0x07D7 => 52,
            0x07D8 => 33,
            0x07D9 => 25,
            _ => throw new ArgumentException("The resource is outside the primary hunting frame table.", nameof(node))
        };
        return RawBitmapConverter.PrepareImage(node, token).RenderIndexedFrame(width, HuntTransparentIndex, null, token);
    }
}
