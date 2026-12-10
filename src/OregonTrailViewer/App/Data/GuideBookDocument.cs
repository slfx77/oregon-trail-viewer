using System.ComponentModel;
using System.Runtime.InteropServices;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Layouts;
using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Data;

/// <summary>Draws captured Guide Book pages without keeping the source or creating a game window.</summary>
internal sealed class GuideBookDocument : ILayoutDocument
{
    private const uint BodyBrush = 0x0088f4fc;
    private const int CaptionHeight = 24;
    private const uint BodyTextFlags = 0x10; // DT_WORDBREAK
    private const uint CaptionTextFlags = 0x8824; // DT_END_ELLIPSIS | DT_NOPREFIX | DT_SINGLELINE | DT_VCENTER
    private readonly GuideBookLayout _book;
    private readonly GdiRect _body;
    private readonly (uint ControlId, GdiRect Bounds, DecodedImage Image)[] _buttons;

    internal GuideBookDocument(GuideBookLayout book)
    {
        _book = book;
        var units = GetDialogBaseUnits();
        var baseWidth = (int)(units & 0xffff);
        var baseHeight = (int)(units >> 16);
        if (baseWidth == 0 || baseHeight == 0)
        {
            throw new InvalidOperationException("Windows did not provide dialog base units.");
        }

        var dialog = book.Dialog.Bounds;
        Width = Normalize(dialog.Width, baseWidth, 4, 10);
        Height = Normalize(dialog.Height, baseHeight, 8, 20) + CaptionHeight;
        if (Width is <= 0 or > 2048 || Height is <= CaptionHeight or > 2048)
        {
            throw new InvalidDataException("The Guide Book dialog size is outside the supported range.");
        }

        var controls = book.Dialog.Controls.ToLookup(control => control.Id);
        GdiRect Bounds(uint controlId)
        {
            var child = controls[controlId].Single().Bounds;
            return new GdiRect
            {
                Left = Normalize(child.X, baseWidth, 4, 10),
                Top = Normalize(child.Y, baseHeight, 8, 20) + CaptionHeight,
                Right = Normalize(child.X + child.Width, baseWidth, 4, 10),
                Bottom = Normalize(child.Y + child.Height, baseHeight, 8, 20) + CaptionHeight
            };
        }

        _body = Bounds(GuideBookLayout.BodyControl);
        _buttons = book.Buttons.Select(button => (button.ControlId, Bounds(button.ControlId), button.Image)).ToArray();
    }

    public int PageCount => _book.Pages.Count;
    public int Width { get; }
    public int Height { get; }

    public byte[] Draw(int pageIndex, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var page = _book.Pages[pageIndex];
        var pixels = new byte[checked(Width * Height * 4)];
        Fill(pixels.AsSpan(0, Width * CaptionHeight * 4), GetSysColor(2));
        Fill(pixels.AsSpan(Width * CaptionHeight * 4), BodyBrush);

        foreach (var (id, bounds, image) in _buttons)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if ((id == GuideBookLayout.Previous && pageIndex == 0) ||
                (id == GuideBookLayout.Next && pageIndex == PageCount - 1))
            {
                continue;
            }

            CopyButton(pixels, bounds, image);
        }

        DrawText(pixels, page);
        cancellationToken.ThrowIfCancellationRequested();
        return pixels;
    }

    private void CopyButton(byte[] pixels, GdiRect control, DecodedImage image)
    {
        var x0 = Math.Max(0, control.Left);
        var y0 = Math.Max(CaptionHeight, control.Top);
        var x1 = Math.Min(Width, control.Left + image.Width);
        var y1 = Math.Min(Height, control.Top + image.Height);
        var input = image.Pixels.Span;
        for (var y = y0; y < y1; y++)
        {
            for (var x = x0; x < x1; x++)
            {
                var src = ((y - control.Top) * image.Width + x - control.Left) * 4;
                var dst = (y * Width + x) * 4;
                pixels[dst] = input[src + 2];
                pixels[dst + 1] = input[src + 1];
                pixels[dst + 2] = input[src];
            }
        }
    }

    private void DrawText(byte[] pixels, GuideBookPage page)
    {
        var dc = RequireHandle(CreateCompatibleDC(0));
        nint dib = 0;
        nint font = 0;
        try
        {
            var info = new BitmapHeader
            {
                Size = (uint)Marshal.SizeOf<BitmapHeader>(),
                Width = Width,
                Height = -Height,
                Planes = 1,
                BitsPerPixel = 32
            };
            dib = RequireHandle(CreateDIBSection(dc, ref info, 0, out var data, 0, 0));
            Marshal.Copy(pixels, 0, data, pixels.Length);
            RequireHandle(SelectObject(dc, dib));
            font = RequireHandle(CreateFontW(16, 10, 0, 0, 500, 0, 0, 0, 0, 6, 0x80, 2, 0x20, "MS Sans Serif"));
            RequireHandle(SelectObject(dc, font));
            if (SetBkMode(dc, 1) == 0 || SetTextColor(dc, GetSysColor(9)) == uint.MaxValue)
            {
                throw new InvalidOperationException("Windows could not prepare the Guide Book caption.");
            }

            var caption = new GdiRect { Left = 6, Right = Width - 6, Bottom = CaptionHeight };
            if (DrawTextW(dc, "Guide book: " + page.Title, -1, ref caption, CaptionTextFlags) == 0)
            {
                throw new InvalidOperationException("Windows could not draw the Guide Book caption.");
            }

            var body = _body;
            if (SetTextColor(dc, 0) == uint.MaxValue ||
                (page.Body.Length > 0 && DrawTextW(dc, page.Body, -1, ref body, BodyTextFlags) == 0) ||
                GdiFlush() == 0)
            {
                throw new InvalidOperationException("Windows could not draw the Guide Book page.");
            }
            Marshal.Copy(data, pixels, 0, pixels.Length);
            for (var alpha = 3; alpha < pixels.Length; alpha += 4)
            {
                pixels[alpha] = 255;
            }
        }
        finally
        {
            // The private context releases its selections before their objects are deleted.
            _ = DeleteDC(dc);
            if (font != 0)
            {
                _ = DeleteObject(font);
            }

            if (dib != 0)
            {
                _ = DeleteObject(dib);
            }
        }
    }

    private static int Normalize(int coordinate, int baseUnit, int divisor, int grid) =>
        (int)Math.Round(coordinate * baseUnit / (double)divisor, MidpointRounding.AwayFromZero) * grid / baseUnit;

    private static void Fill(Span<byte> pixels, uint colorRef)
    {
        for (var i = 0; i < pixels.Length; i += 4)
        {
            pixels[i] = (byte)(colorRef >> 16);
            pixels[i + 1] = (byte)(colorRef >> 8);
            pixels[i + 2] = (byte)colorRef;
            pixels[i + 3] = 255;
        }
    }

    private static nint RequireHandle(nint handle) => handle == 0 || handle == -1
        ? throw new Win32Exception(Marshal.GetLastPInvokeError())
        : handle;

    [StructLayout(LayoutKind.Sequential)]
    private struct BitmapHeader
    {
        internal uint Size;
        internal int Width;
        internal int Height;
        internal ushort Planes;
        internal ushort BitsPerPixel;
        public uint Compression;
        public uint ImageSize;
        public int PixelsPerMetreX;
        public int PixelsPerMetreY;
        public uint UsedColors;
        public uint ImportantColors;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct GdiRect
    {
        internal int Left;
        internal int Top;
        internal int Right;
        internal int Bottom;
    }

    [DllImport("user32.dll")]
    private static extern uint GetDialogBaseUnits();

    [DllImport("user32.dll")]
    private static extern uint GetSysColor(int index);

    [DllImport("user32.dll", CharSet = CharSet.Unicode, ExactSpelling = true)]
    private static extern int DrawTextW(nint dc, string text, int length, ref GdiRect bounds, uint flags);

    [DllImport("gdi32.dll", SetLastError = true)]
    private static extern nint CreateCompatibleDC(nint source);

    [DllImport("gdi32.dll", SetLastError = true)]
    private static extern nint CreateDIBSection(nint dc, ref BitmapHeader info, uint usage, out nint pixels,
        nint section, uint offset);

    [DllImport("gdi32.dll", SetLastError = true)]
    private static extern nint SelectObject(nint dc, nint item);

    [DllImport("gdi32.dll", CharSet = CharSet.Unicode, ExactSpelling = true, SetLastError = true)]
    private static extern nint CreateFontW(int height, int width, int escapement, int orientation, int weight,
        uint italic, uint underline, uint strikeout, uint charSet, uint outputPrecision, uint clipPrecision,
        uint quality, uint pitchAndFamily, string face);

    [DllImport("gdi32.dll")]
    private static extern int SetBkMode(nint dc, int mode);

    [DllImport("gdi32.dll")]
    private static extern uint SetTextColor(nint dc, uint color);

    [DllImport("gdi32.dll")]
    private static extern int GdiFlush();

    [DllImport("gdi32.dll")]
    private static extern int DeleteDC(nint dc);

    [DllImport("gdi32.dll")]
    private static extern int DeleteObject(nint handle);
}
