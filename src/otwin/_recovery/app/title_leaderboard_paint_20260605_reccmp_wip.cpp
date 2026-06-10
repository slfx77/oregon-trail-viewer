// Isolated semantic recovery for FUN_0041c760 / title leaderboard paint.
// Default-disabled; enable one symbol at a time while comparing against VC4.

#ifndef OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_WIP
#define OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_WIP 0
#endif

#ifndef OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_SHARED_ROW_PROBE
#define OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_SHARED_ROW_PROBE 0
#endif

#ifndef OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_ROW_ID_PROBE
#define OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_ROW_ID_PROBE 0
#endif

#ifndef OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_GETPTR_PROBE
#define OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_GETPTR_PROBE 0
#endif

#ifndef OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_PTR_ORDER_PROBE
#define OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_PTR_ORDER_PROBE 0
#endif

#ifndef OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_SHOWPTR_PROBE
#define OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_SHOWPTR_PROBE 0
#endif

#if OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_WIP || \
    OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_SHARED_ROW_PROBE || \
    OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_ROW_ID_PROBE || \
    OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_GETPTR_PROBE || \
    OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_PTR_ORDER_PROBE || \
    OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_SHOWPTR_PROBE

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0041c760_20260605_Reccmp;
typedef void* HDC_0041c760_20260605_Reccmp;
typedef void* HPALETTE_0041c760_20260605_Reccmp;
typedef void* HGDIOBJ_0041c760_20260605_Reccmp;
typedef int BOOL_0041c760_20260605_Reccmp;
typedef HWND_0041c760_20260605_Reccmp (__stdcall *GetDlgItemProc_0041c760_20260605_Reccmp)(
    HWND_0041c760_20260605_Reccmp dialog,
    int control_id);
typedef int (__stdcall *ShowWindowProc_0041c760_20260605_Reccmp)(
    HWND_0041c760_20260605_Reccmp window,
    int command_show);

struct Rect_0041c760_20260605_Reccmp {
    long left;
    long top;
    long right;
    long bottom;
};

struct PaintStruct_0041c760_20260605_Reccmp {
    HDC_0041c760_20260605_Reccmp hdc;
    int erase;
    Rect_0041c760_20260605_Reccmp paint_rect;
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
        HDC_0041c760_20260605_Reccmp dc,
        int source_x,
        int source_y);
};

#pragma pack(push, 1)
struct TitleLeaderboardPaintState_0041c760_20260605_Reccmp {
    PositionedBitmap_0040b7b0_Semantic full_backdrop;
    PositionedBitmap_0040b7b0_Semantic list_backdrop;
    char reserved_050[0xa0];
    int leaderboard_rows;
    char reserved_0f4[0x13e];
    Rect_0041c760_20260605_Reccmp fill_rect;
};
#pragma pack(pop)

extern "C" HPALETTE_0041c760_20260605_Reccmp DAT_004390bc;
extern "C" HGDIOBJ_0041c760_20260605_Reccmp DAT_004390c0 = 0;
extern "C" int DAT_00439e00 = 0;

extern "C" __declspec(dllimport) BOOL_0041c760_20260605_Reccmp __stdcall GetUpdateRect(
    HWND_0041c760_20260605_Reccmp window,
    Rect_0041c760_20260605_Reccmp* rect,
    BOOL_0041c760_20260605_Reccmp erase);
extern "C" __declspec(dllimport) HDC_0041c760_20260605_Reccmp __stdcall BeginPaint(
    HWND_0041c760_20260605_Reccmp window,
    PaintStruct_0041c760_20260605_Reccmp* paint);
extern "C" __declspec(dllimport) int __stdcall EndPaint(
    HWND_0041c760_20260605_Reccmp window,
    const PaintStruct_0041c760_20260605_Reccmp* paint);
extern "C" __declspec(dllimport) HPALETTE_0041c760_20260605_Reccmp __stdcall SelectPalette(
    HDC_0041c760_20260605_Reccmp dc,
    HPALETTE_0041c760_20260605_Reccmp palette,
    int force_background);
extern "C" __declspec(dllimport) int __stdcall UnrealizeObject(
    HGDIOBJ_0041c760_20260605_Reccmp object);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    HDC_0041c760_20260605_Reccmp dc);
extern "C" __declspec(dllimport) HWND_0041c760_20260605_Reccmp __stdcall GetDlgItem(
    HWND_0041c760_20260605_Reccmp dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(
    HWND_0041c760_20260605_Reccmp window,
    int command_show);
extern "C" __declspec(dllimport) int __stdcall FillRect(
    HDC_0041c760_20260605_Reccmp dc,
    const Rect_0041c760_20260605_Reccmp* rect,
    HGDIOBJ_0041c760_20260605_Reccmp brush);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

#pragma optimize("s", off)
#pragma optimize("t", on)

#if OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_WIP

extern "C" void __cdecl OtTitleLeaderboardPaint_0001c760_20260605_ReccmpWip(
    HWND_0041c760_20260605_Reccmp dialog,
    TitleLeaderboardPaintState_0041c760_20260605_Reccmp* state)
{
    Rect_0041c760_20260605_Reccmp update_rect;
    HDC_0041c760_20260605_Reccmp dc;
    PaintStruct_0041c760_20260605_Reccmp paint;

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

#endif

#if OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_SHARED_ROW_PROBE

extern "C" void __cdecl OtTitleLeaderboardPaint_0001c760_20260605_ReccmpSharedRowProbe(
    HWND_0041c760_20260605_Reccmp dialog,
    TitleLeaderboardPaintState_0041c760_20260605_Reccmp* state)
{
    register int row;
    Rect_0041c760_20260605_Reccmp update_rect;
    HDC_0041c760_20260605_Reccmp dc;
    PaintStruct_0041c760_20260605_Reccmp paint;

    if (GetUpdateRect(dialog, &update_rect, 0) == 0) {
        return;
    }

    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    if (DAT_00439e00 != 0) {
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

#endif

#if OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_ROW_ID_PROBE

extern "C" void __cdecl OtTitleLeaderboardPaint_0001c760_20260605_ReccmpRowIdProbe(
    HWND_0041c760_20260605_Reccmp dialog,
    TitleLeaderboardPaintState_0041c760_20260605_Reccmp* state)
{
    Rect_0041c760_20260605_Reccmp update_rect;
    HDC_0041c760_20260605_Reccmp dc;
    PaintStruct_0041c760_20260605_Reccmp paint;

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
        row = 0;
        ShowWindow(GetDlgItem(dialog, row + 0x3f3), 0);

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
        row = 0;
        ShowWindow(GetDlgItem(dialog, row + 0x3f3), 5);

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

#endif

#if OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_GETPTR_PROBE

extern "C" void __cdecl OtTitleLeaderboardPaint_0001c760_20260605_ReccmpGetPtrProbe(
    HWND_0041c760_20260605_Reccmp dialog,
    TitleLeaderboardPaintState_0041c760_20260605_Reccmp* state)
{
    Rect_0041c760_20260605_Reccmp update_rect;
    HDC_0041c760_20260605_Reccmp dc;
    PaintStruct_0041c760_20260605_Reccmp paint;

    if (GetUpdateRect(dialog, &update_rect, 0) == 0) {
        return;
    }

    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    if (DAT_00439e00 != 0) {
        register GetDlgItemProc_0041c760_20260605_Reccmp get_dialog_item;
        register int row;

        get_dialog_item = GetDlgItem;
        ShowWindow(get_dialog_item(dialog, 0x3f2), 0);
        ShowWindow(get_dialog_item(dialog, 0x3f3), 0);

        row = 0;
        do {
            ShowWindow(get_dialog_item(dialog, row + 0x3fc), 0);
            ++row;
            ShowWindow(get_dialog_item(dialog, row + 0x405), 0);
            ShowWindow(get_dialog_item(dialog, row + 0x40f), 0);
        } while (row < 10);

        ShowWindow(get_dialog_item(dialog, 0x406), 0);
        ShowWindow(get_dialog_item(dialog, 0x410), 0);

        state->full_backdrop.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
            dc,
            0,
            0);
    } else {
        register GetDlgItemProc_0041c760_20260605_Reccmp get_dialog_item;
        register int row;

        state->list_backdrop.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
            dc,
            0,
            0);

        get_dialog_item = GetDlgItem;
        ShowWindow(get_dialog_item(dialog, 0x3f2), 5);
        ShowWindow(get_dialog_item(dialog, 0x3f3), 5);

        row = 0;
        while (state->leaderboard_rows > row) {
            ShowWindow(get_dialog_item(dialog, row + 0x3fc), 5);
            ++row;
            ShowWindow(get_dialog_item(dialog, row + 0x405), 5);
            ShowWindow(get_dialog_item(dialog, row + 0x40f), 5);
        }

        ShowWindow(get_dialog_item(dialog, 0x406), 5);
        ShowWindow(get_dialog_item(dialog, 0x410), 5);
    }

    FillRect(dc, &state->fill_rect, DAT_004390c0);
    EndPaint(dialog, &paint);
}

#endif

#if OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_PTR_ORDER_PROBE

extern "C" void __cdecl OtTitleLeaderboardPaint_0001c760_20260605_ReccmpPtrOrderProbe(
    HWND_0041c760_20260605_Reccmp dialog,
    TitleLeaderboardPaintState_0041c760_20260605_Reccmp* state)
{
    Rect_0041c760_20260605_Reccmp update_rect;
    HDC_0041c760_20260605_Reccmp dc;
    PaintStruct_0041c760_20260605_Reccmp paint;

    if (GetUpdateRect(dialog, &update_rect, 0) == 0) {
        return;
    }

    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    if (DAT_00439e00 != 0) {
        register GetDlgItemProc_0041c760_20260605_Reccmp get_dialog_item;
        register ShowWindowProc_0041c760_20260605_Reccmp show_window;
        register int row;

        get_dialog_item = GetDlgItem;
        show_window = ShowWindow;
        show_window(get_dialog_item(dialog, 0x3f2), 0);
        show_window(get_dialog_item(dialog, 0x3f3), 0);

        row = 0;
        do {
            show_window(get_dialog_item(dialog, row + 0x3fc), 0);
            ++row;
            show_window(get_dialog_item(dialog, row + 0x405), 0);
            show_window(get_dialog_item(dialog, row + 0x40f), 0);
        } while (row < 10);

        show_window(get_dialog_item(dialog, 0x406), 0);
        show_window(get_dialog_item(dialog, 0x410), 0);

        state->full_backdrop.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
            dc,
            0,
            0);
    } else {
        register GetDlgItemProc_0041c760_20260605_Reccmp get_dialog_item;
        register ShowWindowProc_0041c760_20260605_Reccmp show_window;
        register int row;

        state->list_backdrop.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
            dc,
            0,
            0);

        get_dialog_item = GetDlgItem;
        show_window = ShowWindow;
        show_window(get_dialog_item(dialog, 0x3f2), 5);
        show_window(get_dialog_item(dialog, 0x3f3), 5);

        row = 0;
        while (state->leaderboard_rows > row) {
            show_window(get_dialog_item(dialog, row + 0x3fc), 5);
            ++row;
            show_window(get_dialog_item(dialog, row + 0x405), 5);
            show_window(get_dialog_item(dialog, row + 0x40f), 5);
        }

        show_window(get_dialog_item(dialog, 0x406), 5);
        show_window(get_dialog_item(dialog, 0x410), 5);
    }

    FillRect(dc, &state->fill_rect, DAT_004390c0);
    EndPaint(dialog, &paint);
}

#endif

#if OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_SHOWPTR_PROBE

extern "C" void __cdecl OtTitleLeaderboardPaint_0001c760_20260605_ReccmpShowPtrProbe(
    HWND_0041c760_20260605_Reccmp dialog,
    TitleLeaderboardPaintState_0041c760_20260605_Reccmp* state)
{
    Rect_0041c760_20260605_Reccmp update_rect;
    HDC_0041c760_20260605_Reccmp dc;
    PaintStruct_0041c760_20260605_Reccmp paint;

    if (GetUpdateRect(dialog, &update_rect, 0) == 0) {
        return;
    }

    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    if (DAT_00439e00 != 0) {
        register ShowWindowProc_0041c760_20260605_Reccmp show_window;
        register int row;

        show_window = ShowWindow;
        show_window(GetDlgItem(dialog, 0x3f2), 0);
        show_window(GetDlgItem(dialog, 0x3f3), 0);

        row = 0;
        do {
            show_window(GetDlgItem(dialog, row + 0x3fc), 0);
            ++row;
            show_window(GetDlgItem(dialog, row + 0x405), 0);
            show_window(GetDlgItem(dialog, row + 0x40f), 0);
        } while (row < 10);

        show_window(GetDlgItem(dialog, 0x406), 0);
        show_window(GetDlgItem(dialog, 0x410), 0);

        state->full_backdrop.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
            dc,
            0,
            0);
    } else {
        register ShowWindowProc_0041c760_20260605_Reccmp show_window;
        register int row;

        state->list_backdrop.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
            dc,
            0,
            0);

        show_window = ShowWindow;
        show_window(GetDlgItem(dialog, 0x3f2), 5);
        show_window(GetDlgItem(dialog, 0x3f3), 5);

        row = 0;
        while (state->leaderboard_rows > row) {
            show_window(GetDlgItem(dialog, row + 0x3fc), 5);
            ++row;
            show_window(GetDlgItem(dialog, row + 0x405), 5);
            show_window(GetDlgItem(dialog, row + 0x40f), 5);
        }

        show_window(GetDlgItem(dialog, 0x406), 5);
        show_window(GetDlgItem(dialog, 0x410), 5);
    }

    FillRect(dc, &state->fill_rect, DAT_004390c0);
    EndPaint(dialog, &paint);
}

#endif

#pragma optimize("", on)

#endif
