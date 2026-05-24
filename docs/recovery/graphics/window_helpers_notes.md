// Reconstructed OTWIN32 small Win32 rendering/window helpers.
//
// Evidence:
// - tools/ghidra/otwin32/output/twentythird_graphics_decompile.c
// - tools/ghidra/otwin32/output/twentyfirst_graphics_decompile.c
// - tools/ghidra/otwin32/output/onehundredtwentyeighth_graphics_decompile.c
// - tools/ghidra/otwin32/output/fortythird_graphics_decompile.c
//
// Status:
// - Real semantic C++ reconstruction, not byte-literal stubs.
// - Win32 handles are represented as 32-bit values to preserve original
//   object offsets observed in the executable.

namespace otwin::reconstructed::graphics {

using BOOL = int;
using COLORREF = unsigned long;
using HBRUSH = unsigned long;
using HDC = unsigned long;
using HWND = unsigned long;
using UINT = unsigned int;

constexpr BOOL kFalse = 0;
constexpr int kShowWindowHide = 0;
constexpr int kShowWindowShow = 5;
constexpr UINT kSetWindowPosNoMove = 0x0002;
constexpr UINT kSetWindowPosNoZOrder = 0x0004;

constexpr COLORREF OtPaletteIndex(unsigned int index)
{
    return 0x01000000ul | (index & 0xffffu);
}

#ifndef OTWIN_RECONSTRUCTED_WINAPI
#define OTWIN_RECONSTRUCTED_WINAPI __stdcall
#endif

extern "C" {
HBRUSH OTWIN_RECONSTRUCTED_WINAPI CreateSolidBrush(COLORREF color);
HWND OTWIN_RECONSTRUCTED_WINAPI GetDlgItem(HWND dialog, int control_id);
COLORREF OTWIN_RECONSTRUCTED_WINAPI GetNearestColor(HDC dc, COLORREF color);
BOOL OTWIN_RECONSTRUCTED_WINAPI IsWindowVisible(HWND window);
BOOL OTWIN_RECONSTRUCTED_WINAPI SetWindowPos(
    HWND window,
    HWND insert_after,
    int x,
    int y,
    int width,
    int height,
    UINT flags);
BOOL OTWIN_RECONSTRUCTED_WINAPI ShowWindow(HWND window, int command);
}

struct TrailOverlayWindow {
    char reserved_00[4];
    HWND child_window; // original +0x04
};

using BlitOverlayBitmapFn = void (*)(TrailOverlayWindow* overlay, HDC dc, int source_x, int source_y);

// 00401ed0
//
// Resizes a child dialog control without moving it or changing z-order.
void OtResizeControl(HWND dialog, int control_id, int width, int height)
{
    HWND control = GetDlgItem(dialog, control_id);
    if (control != 0) {
        SetWindowPos(control, 0, 0, 0, width, height, kSetWindowPosNoMove | kSetWindowPosNoZOrder);
    }
}

// 00405db0
//
// Blits the overlay art into the current DC and shows the child window if it is
// currently hidden.
void OtShowTrailOverlayWindow(TrailOverlayWindow* overlay, HDC dc, BlitOverlayBitmapFn blit_overlay)
{
    blit_overlay(overlay, dc, 0, 0);
    if (IsWindowVisible(overlay->child_window) == kFalse) {
        ShowWindow(overlay->child_window, kShowWindowShow);
    }
}

// 00405df0
//
// Hides the trail overlay child window.
void OtHideTrailOverlayWindow(TrailOverlayWindow* overlay)
{
    ShowWindow(overlay->child_window, kShowWindowHide);
}

// 00406940
//
// Creates the brush used for trail ground fills. When the palette-backed trail
// art mode is active, the original uses palette index 0xe3 directly.
HBRUSH OtCreateTrailGroundBrush(HDC dc, int use_palette_index)
{
    const COLORREF color =
        use_palette_index != 0 ? OtPaletteIndex(0xe3) : GetNearestColor(dc, 0x0000fa3a);
    return CreateSolidBrush(color);
}

// 00406980
//
// Creates the brush used for trail sky fills. Palette-backed mode uses palette
// index 0xe2; otherwise the original asks GDI for the nearest RGB color.
HBRUSH OtCreateTrailSkyBrush(HDC dc, int use_palette_index)
{
    const COLORREF color =
        use_palette_index != 0 ? OtPaletteIndex(0xe2) : GetNearestColor(dc, 0x00fad763);
    return CreateSolidBrush(color);
}

// 0040fb50
//
// Shows a child window only if it is currently hidden.
void OtShowWindowIfHidden(HWND window)
{
    if (IsWindowVisible(window) == kFalse) {
        ShowWindow(window, kShowWindowShow);
    }
}

}  // namespace otwin::reconstructed::graphics
