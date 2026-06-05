// Isolated source-shape candidate for FUN_00430000 / 0x00030000.
//
// The manifest symbol is still owned by the root drain-to-0 WIP TU. Define
// OTWIN_ENABLE_TRAIL_GAME_MENU_DISPATCH_20260604_WIP only in a focused local
// harness; enabling it in the full candidate build would duplicate that symbol.

#if defined(OTWIN_ENABLE_TRAIL_GAME_MENU_DISPATCH_20260604_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strlen)

typedef void* HWND_00430000;
typedef void* HDC_00430000;
typedef void* HBRUSH_00430000;
typedef void* HGDIOBJ_00430000;
typedef unsigned long COLORREF_00430000;
typedef unsigned int UINT_00430000;
typedef unsigned int WPARAM_00430000;
typedef long LPARAM_00430000;
typedef long LRESULT_00430000;
typedef long LONG_00430000;

struct Rect_00430000 {
    long left;
    long top;
    long right;
    long bottom;
};

struct TrailGameScoreEntry_00430000 {
    char name[20];
    char score[11];
};

struct TrailGameScoreList_00430000 {
    int count;
    TrailGameScoreEntry_00430000 entries[10];
};

struct TrailGameDrawItem_00430000 {
    unsigned int control_type;
    unsigned int control_id;
    unsigned int item_id;
    unsigned int item_action;
    unsigned int item_state;
    HWND_00430000 item_window;
    HDC_00430000 dc;
    Rect_00430000 item_rect;
    long item_data;
};

extern "C" LONG_00430000 (__stdcall *PTR_GetWindowLongA_menu_dispatch_00430000)(
    HWND_00430000 window,
    int index) = 0;
extern "C" COLORREF_00430000 (__stdcall * volatile
    PTR_GetTextColor_menu_dispatch_00430000)(
    HDC_00430000 dc) = 0;
extern "C" COLORREF_00430000 (__stdcall *PTR_GetBkColor_menu_dispatch_00430000)(
    HDC_00430000 dc) = 0;
extern "C" COLORREF_00430000 (__stdcall * volatile
    PTR_GetSysColor_menu_dispatch_00430000)(
    int index) = 0;
extern "C" COLORREF_00430000 (__stdcall *PTR_SetTextColor_menu_dispatch_00430000)(
    HDC_00430000 dc,
    COLORREF_00430000 color) = 0;
extern "C" COLORREF_00430000 (__stdcall *PTR_SetBkColor_menu_dispatch_00430000)(
    HDC_00430000 dc,
    COLORREF_00430000 color) = 0;
extern "C" HBRUSH_00430000 (__stdcall *PTR_CreateSolidBrush_menu_dispatch_00430000)(
    COLORREF_00430000 color) = 0;
extern "C" int (__stdcall *PTR_FillRect_menu_dispatch_00430000)(
    HDC_00430000 dc,
    const Rect_00430000* rect,
    HBRUSH_00430000 brush) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_menu_dispatch_00430000)(
    HGDIOBJ_00430000 object) = 0;
extern "C" int (__stdcall *PTR_DrawTextA_menu_dispatch_00430000)(
    HDC_00430000 dc,
    const char* text,
    int count,
    Rect_00430000* rect,
    UINT_00430000 format) = 0;
extern "C" LRESULT_00430000 (__stdcall *PTR_SendMessageA_menu_dispatch_00430000)(
    HWND_00430000 window,
    unsigned int message,
    WPARAM_00430000 wparam,
    LPARAM_00430000 lparam) = 0;
extern "C" HWND_00430000 (__stdcall * volatile
    PTR_GetDlgItem_menu_dispatch_00430000)(
    HWND_00430000 window,
    int control_id) = 0;
extern "C" int (__stdcall * volatile
    PTR_EnableWindow_menu_dispatch_00430000)(
    HWND_00430000 window,
    int enabled) = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtTrailGameMenuDispatch_00030000_Wip(
    HWND_00430000 window,
    TrailGameDrawItem_00430000* draw_item)
{
    register TrailGameScoreList_00430000* score_list;
    register TrailGameDrawItem_00430000* item;
    register COLORREF_00430000 fill_color;
    COLORREF_00430000 old_bk_color;
    COLORREF_00430000 old_text_color;
    Rect_00430000* item_rect;
    HBRUSH_00430000 brush;
    unsigned int text_length;

    score_list = (TrailGameScoreList_00430000*)
        PTR_GetWindowLongA_menu_dispatch_00430000(window, 8);
    if (score_list == 0) {
        return;
    }

    item = draw_item;
    {
        register COLORREF_00430000 (__stdcall *get_text_color)(
            HDC_00430000 dc);
        get_text_color = PTR_GetTextColor_menu_dispatch_00430000;
        old_text_color = get_text_color(item->dc);
    }

    old_bk_color = PTR_GetBkColor_menu_dispatch_00430000(item->dc);
    fill_color = old_bk_color;

    if ((item->item_state & 1) != 0) {
        register COLORREF_00430000 (__stdcall *get_sys_color)(int index);
        PTR_SetTextColor_menu_dispatch_00430000(
            item->dc,
            (get_sys_color = PTR_GetSysColor_menu_dispatch_00430000,
             get_sys_color(14)));
        fill_color = get_sys_color(13);
        PTR_SetBkColor_menu_dispatch_00430000(item->dc, fill_color);
    }

    brush = PTR_CreateSolidBrush_menu_dispatch_00430000(fill_color);
    item_rect = &item->item_rect;
    PTR_FillRect_menu_dispatch_00430000(item->dc, item_rect, brush);
    PTR_DeleteObject_menu_dispatch_00430000(brush);

    text_length = strlen(score_list->entries[item->item_id].name);
    PTR_DrawTextA_menu_dispatch_00430000(
        item->dc,
        score_list->entries[item->item_id].name,
        (text_length < 20) ? -1 : 20,
        item_rect,
        0);

    text_length = strlen(score_list->entries[item->item_id].score);
    PTR_DrawTextA_menu_dispatch_00430000(
        item->dc,
        score_list->entries[item->item_id].score,
        (text_length < 10) ? -1 : 10,
        item_rect,
        2);

    PTR_SetTextColor_menu_dispatch_00430000(item->dc, old_text_color);
    PTR_SetBkColor_menu_dispatch_00430000(item->dc, old_bk_color);

    {
        register int (__stdcall *enable_window)(
            HWND_00430000 window,
            int enabled);
        register HWND_00430000 (__stdcall *get_dlg_item)(
            HWND_00430000 window,
            int control_id);
        LRESULT_00430000 selected_count;
        int has_selection;

        selected_count = PTR_SendMessageA_menu_dispatch_00430000(
            item->item_window,
            0x190,
            0,
            0);
        enable_window = PTR_EnableWindow_menu_dispatch_00430000;
        get_dlg_item = PTR_GetDlgItem_menu_dispatch_00430000;
        has_selection = selected_count > 0;
        enable_window(
            get_dlg_item(window, 0x130),
            has_selection);
    }
}

#pragma optimize("", on)

#endif
