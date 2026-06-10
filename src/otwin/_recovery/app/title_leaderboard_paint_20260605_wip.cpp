// Isolated semantic recovery for FUN_0041c760 / title leaderboard paint.
//
// Default-disabled while the VC4 source shape is iterated against the original
// bytes.

#ifndef OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_WIP
#define OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_WIP 0
#endif

#if OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0041c760;
typedef void* HDC_0041c760;
typedef void* HPALETTE_0041c760;
typedef void* HGDIOBJ_0041c760;
typedef int BOOL_0041c760;

struct Rect_0041c760 {
    long left;
    long top;
    long right;
    long bottom;
};

struct PaintStruct_0041c760 {
    HDC_0041c760 hdc;
    int erase;
    Rect_0041c760 paint_rect;
    int restore;
    int inc_update;
    unsigned char rgb_reserved[32];
};

struct PositionedBitmap_0040b7b0_Semantic {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;
    void* bitmap_info;
    unsigned char* indexed_pixels;
    short x;
    short y;
    short width;
    short height;
    int x_mirror;
    int y_mirror;
    int right;
    int bottom;

    int OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        HDC_0041c760 dc,
        int source_x,
        int source_y);
};

#pragma pack(push, 1)
struct TitleLeaderboardPaintState_0041c760 {
    PositionedBitmap_0040b7b0_Semantic full_backdrop;
    PositionedBitmap_0040b7b0_Semantic list_backdrop;
    char reserved_050[0xa0];
    int leaderboard_rows;
    char reserved_0f4[0x13e];
    Rect_0041c760 fill_rect;
};
#pragma pack(pop)

extern "C" HPALETTE_0041c760 DAT_004390bc;
extern "C" HGDIOBJ_0041c760 DAT_004390c0 = 0;
extern "C" int DAT_00439e00 = 0;

extern "C" __declspec(dllimport) BOOL_0041c760 __stdcall GetUpdateRect(
    HWND_0041c760 window,
    Rect_0041c760* rect,
    BOOL_0041c760 erase);
extern "C" __declspec(dllimport) HDC_0041c760 __stdcall BeginPaint(
    HWND_0041c760 window,
    PaintStruct_0041c760* paint);
extern "C" __declspec(dllimport) int __stdcall EndPaint(
    HWND_0041c760 window,
    const PaintStruct_0041c760* paint);
extern "C" __declspec(dllimport) HPALETTE_0041c760 __stdcall SelectPalette(
    HDC_0041c760 dc,
    HPALETTE_0041c760 palette,
    int force_background);
extern "C" __declspec(dllimport) int __stdcall UnrealizeObject(
    HGDIOBJ_0041c760 object);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    HDC_0041c760 dc);
extern "C" __declspec(dllimport) HWND_0041c760 __stdcall GetDlgItem(
    HWND_0041c760 dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(
    HWND_0041c760 window,
    int command_show);
extern "C" __declspec(dllimport) int __stdcall FillRect(
    HDC_0041c760 dc,
    const Rect_0041c760* rect,
    HGDIOBJ_0041c760 brush);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtTitleLeaderboardPaint_0001c760_20260605_Wip(
    HWND_0041c760 dialog,
    TitleLeaderboardPaintState_0041c760* state)
{
    Rect_0041c760 update_rect;
    HDC_0041c760 dc;
    PaintStruct_0041c760 paint;

    if (GetUpdateRect(dialog, &update_rect, 0) == 0) {
        return;
    }

    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    if (DAT_00439e00 != 0) {
        register int row;

        ShowWindow(GetDlgItem(dialog, 0x3f2), 0);
        ShowWindow(GetDlgItem(dialog, 0x3f3), 0);

        row = 0;
        do {
            ShowWindow(GetDlgItem(dialog, row + 0x3fc), 0);
            ++row;
            ShowWindow(GetDlgItem(dialog, row + 0x405), 0);
            ShowWindow(GetDlgItem(dialog, row + 0x40f), 0);
        } while (row < 10);

        ShowWindow(GetDlgItem(dialog, 0x406), 0);
        ShowWindow(GetDlgItem(dialog, 0x410), 0);

        state->full_backdrop.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
            dc,
            0,
            0);
    } else {
        register int row;

        state->list_backdrop.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
            dc,
            0,
            0);

        ShowWindow(GetDlgItem(dialog, 0x3f2), 5);
        ShowWindow(GetDlgItem(dialog, 0x3f3), 5);

        row = 0;
        while (state->leaderboard_rows > row) {
            ShowWindow(GetDlgItem(dialog, row + 0x3fc), 5);
            ++row;
            ShowWindow(GetDlgItem(dialog, row + 0x405), 5);
            ShowWindow(GetDlgItem(dialog, row + 0x40f), 5);
        }

        ShowWindow(GetDlgItem(dialog, 0x406), 5);
        ShowWindow(GetDlgItem(dialog, 0x410), 5);
    }

    FillRect(dc, &state->fill_rect, DAT_004390c0);
    EndPaint(dialog, &paint);
}

#pragma optimize("", on)

#endif
