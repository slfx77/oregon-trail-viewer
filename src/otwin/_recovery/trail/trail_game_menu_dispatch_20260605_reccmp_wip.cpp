// Isolated reccmp source-shape probes for FUN_00430000 / 0x00030000.
//
// This TU is default-disabled and intentionally does not define the manifest
// symbol _OtTrailGameMenuDispatch_00030000_Wip. The root drain-to-0 WIP TU still
// owns that symbol in normal candidate builds.

#ifndef OTWIN_ENABLE_TRAIL_GAME_MENU_DISPATCH_20260605_RECCMP_WIP
#define OTWIN_ENABLE_TRAIL_GAME_MENU_DISPATCH_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_TRAIL_GAME_MENU_DISPATCH_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strlen)

typedef void* HWND_00430000_20260605;
typedef void* HDC_00430000_20260605;
typedef void* HBRUSH_00430000_20260605;
typedef void* HGDIOBJ_00430000_20260605;
typedef unsigned long COLORREF_00430000_20260605;
typedef unsigned int UINT_00430000_20260605;
typedef unsigned int WPARAM_00430000_20260605;
typedef long LPARAM_00430000_20260605;
typedef long LRESULT_00430000_20260605;
typedef long LONG_00430000_20260605;

struct Rect_00430000_20260605 {
    long left;
    long top;
    long right;
    long bottom;
};

struct TrailGameScoreEntry_00430000_20260605 {
    char name[20];
    char score[11];
};

struct TrailGameScoreList_00430000_20260605 {
    int count;
    TrailGameScoreEntry_00430000_20260605 entries[10];
};

struct TrailGameDrawItem_00430000_20260605 {
    unsigned int control_type;
    unsigned int control_id;
    unsigned int item_id;
    unsigned int item_action;
    unsigned int item_state;
    HWND_00430000_20260605 item_window;
    HDC_00430000_20260605 dc;
    Rect_00430000_20260605 item_rect;
    long item_data;
};

extern "C" LONG_00430000_20260605 (__stdcall
    *PTR_GetWindowLongA_menu_dispatch_00430000_20260605)(
    HWND_00430000_20260605 window,
    int index) = 0;
extern "C" COLORREF_00430000_20260605 (__stdcall *
    PTR_GetTextColor_menu_dispatch_00430000_20260605)(
    HDC_00430000_20260605 dc) = 0;
extern "C" COLORREF_00430000_20260605 (__stdcall
    *PTR_GetBkColor_menu_dispatch_00430000_20260605)(
    HDC_00430000_20260605 dc) = 0;
extern "C" COLORREF_00430000_20260605 (__stdcall *
    PTR_GetSysColor_menu_dispatch_00430000_20260605)(
    int index) = 0;
extern "C" COLORREF_00430000_20260605 (__stdcall
    *PTR_SetTextColor_menu_dispatch_00430000_20260605)(
    HDC_00430000_20260605 dc,
    COLORREF_00430000_20260605 color) = 0;
extern "C" COLORREF_00430000_20260605 (__stdcall
    *PTR_SetBkColor_menu_dispatch_00430000_20260605)(
    HDC_00430000_20260605 dc,
    COLORREF_00430000_20260605 color) = 0;
extern "C" HBRUSH_00430000_20260605 (__stdcall
    *PTR_CreateSolidBrush_menu_dispatch_00430000_20260605)(
    COLORREF_00430000_20260605 color) = 0;
extern "C" int (__stdcall *PTR_FillRect_menu_dispatch_00430000_20260605)(
    HDC_00430000_20260605 dc,
    const Rect_00430000_20260605* rect,
    HBRUSH_00430000_20260605 brush) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_menu_dispatch_00430000_20260605)(
    HGDIOBJ_00430000_20260605 object) = 0;
extern "C" int (__stdcall *PTR_DrawTextA_menu_dispatch_00430000_20260605)(
    HDC_00430000_20260605 dc,
    const char* text,
    int count,
    Rect_00430000_20260605* rect,
    UINT_00430000_20260605 format) = 0;
extern "C" LRESULT_00430000_20260605 (__stdcall
    *PTR_SendMessageA_menu_dispatch_00430000_20260605)(
    HWND_00430000_20260605 window,
    unsigned int message,
    WPARAM_00430000_20260605 wparam,
    LPARAM_00430000_20260605 lparam) = 0;
extern "C" HWND_00430000_20260605 (__stdcall *
    PTR_GetDlgItem_menu_dispatch_00430000_20260605)(
    HWND_00430000_20260605 window,
    int control_id) = 0;
extern "C" int (__stdcall *
    PTR_EnableWindow_menu_dispatch_00430000_20260605)(
    HWND_00430000_20260605 window,
    int enabled) = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl
OtTrailGameMenuDispatch_00030000_20260605_ReccmpReadable_Wip(
    HWND_00430000_20260605 window,
    TrailGameDrawItem_00430000_20260605* draw_item)
{
    register TrailGameScoreList_00430000_20260605* score_list;
    register TrailGameDrawItem_00430000_20260605* item;
    register COLORREF_00430000_20260605 fill_color;
    COLORREF_00430000_20260605 old_bk_color;
    COLORREF_00430000_20260605 old_text_color;
    Rect_00430000_20260605* item_rect;
    HBRUSH_00430000_20260605 brush;
    unsigned int text_length;

    score_list = (TrailGameScoreList_00430000_20260605*)
        PTR_GetWindowLongA_menu_dispatch_00430000_20260605(window, 8);
    if (score_list == 0) {
        return;
    }

    item = draw_item;
    {
        register COLORREF_00430000_20260605 (__stdcall *get_text_color)(
            HDC_00430000_20260605 dc);
        get_text_color = PTR_GetTextColor_menu_dispatch_00430000_20260605;
        old_text_color = get_text_color(item->dc);
    }

    old_bk_color = PTR_GetBkColor_menu_dispatch_00430000_20260605(item->dc);
    fill_color = old_bk_color;

    if ((item->item_state & 1) != 0) {
        register COLORREF_00430000_20260605 (__stdcall *get_sys_color)(
            int index);
        PTR_SetTextColor_menu_dispatch_00430000_20260605(
            item->dc,
            (get_sys_color = PTR_GetSysColor_menu_dispatch_00430000_20260605,
             get_sys_color(14)));
        fill_color = get_sys_color(13);
        PTR_SetBkColor_menu_dispatch_00430000_20260605(item->dc, fill_color);
    }

    brush = PTR_CreateSolidBrush_menu_dispatch_00430000_20260605(fill_color);
    item_rect = &item->item_rect;
    PTR_FillRect_menu_dispatch_00430000_20260605(item->dc, item_rect, brush);
    PTR_DeleteObject_menu_dispatch_00430000_20260605(brush);

    text_length = strlen(score_list->entries[item->item_id].name);
    PTR_DrawTextA_menu_dispatch_00430000_20260605(
        item->dc,
        score_list->entries[item->item_id].name,
        (text_length < 20) ? -1 : 20,
        item_rect,
        0);

    text_length = strlen(score_list->entries[item->item_id].score);
    PTR_DrawTextA_menu_dispatch_00430000_20260605(
        item->dc,
        score_list->entries[item->item_id].score,
        (text_length < 10) ? -1 : 10,
        item_rect,
        2);

    PTR_SetTextColor_menu_dispatch_00430000_20260605(item->dc, old_text_color);
    PTR_SetBkColor_menu_dispatch_00430000_20260605(item->dc, old_bk_color);

    {
        register int (__stdcall *enable_window)(
            HWND_00430000_20260605 window,
            int enabled);
        register HWND_00430000_20260605 (__stdcall *get_dlg_item)(
            HWND_00430000_20260605 window,
            int control_id);
        LRESULT_00430000_20260605 selected_count;
        int has_selection;

        selected_count = PTR_SendMessageA_menu_dispatch_00430000_20260605(
            item->item_window,
            0x190,
            0,
            0);
        enable_window = PTR_EnableWindow_menu_dispatch_00430000_20260605;
        get_dlg_item = PTR_GetDlgItem_menu_dispatch_00430000_20260605;
        has_selection = selected_count > 0;
        enable_window(
            get_dlg_item(window, 0x130),
            has_selection);
    }
}

extern "C" void __cdecl
OtTrailGameMenuDispatch_00030000_20260605_ReccmpBranchCounts_Wip(
    HWND_00430000_20260605 window,
    TrailGameDrawItem_00430000_20260605* draw_item)
{
    register TrailGameScoreList_00430000_20260605* score_list;
    register TrailGameDrawItem_00430000_20260605* item;
    register COLORREF_00430000_20260605 fill_color;
    COLORREF_00430000_20260605 saved_bk_slot;
    COLORREF_00430000_20260605 saved_text_slot;
    Rect_00430000_20260605* item_rect;
    HBRUSH_00430000_20260605 brush;
    unsigned int text_length;
    int draw_count;

    score_list = (TrailGameScoreList_00430000_20260605*)
        PTR_GetWindowLongA_menu_dispatch_00430000_20260605(window, 8);
    if (score_list == 0) {
        return;
    }

    item = draw_item;
    {
        register COLORREF_00430000_20260605 (__stdcall *get_text_color)(
            HDC_00430000_20260605 dc);
        get_text_color = PTR_GetTextColor_menu_dispatch_00430000_20260605;
        saved_bk_slot = get_text_color(item->dc);
    }

    saved_text_slot = PTR_GetBkColor_menu_dispatch_00430000_20260605(item->dc);
    fill_color = saved_text_slot;

    if ((item->item_state & 1) != 0) {
        register COLORREF_00430000_20260605 (__stdcall *get_sys_color)(
            int index);
        PTR_SetTextColor_menu_dispatch_00430000_20260605(
            item->dc,
            (get_sys_color = PTR_GetSysColor_menu_dispatch_00430000_20260605,
             get_sys_color(14)));
        fill_color = get_sys_color(13);
        PTR_SetBkColor_menu_dispatch_00430000_20260605(item->dc, fill_color);
    }

    brush = PTR_CreateSolidBrush_menu_dispatch_00430000_20260605(fill_color);
    item_rect = &item->item_rect;
    PTR_FillRect_menu_dispatch_00430000_20260605(item->dc, item_rect, brush);
    PTR_DeleteObject_menu_dispatch_00430000_20260605(brush);

    text_length = strlen(score_list->entries[item->item_id].name);
    if (text_length < 20) {
        draw_count = -1;
    } else {
        draw_count = 20;
    }
    PTR_DrawTextA_menu_dispatch_00430000_20260605(
        item->dc,
        score_list->entries[item->item_id].name,
        draw_count,
        item_rect,
        0);

    text_length = strlen(score_list->entries[item->item_id].score);
    if (text_length < 10) {
        draw_count = -1;
    } else {
        draw_count = 10;
    }
    PTR_DrawTextA_menu_dispatch_00430000_20260605(
        item->dc,
        score_list->entries[item->item_id].score,
        draw_count,
        item_rect,
        2);

    PTR_SetTextColor_menu_dispatch_00430000_20260605(item->dc, saved_bk_slot);
    PTR_SetBkColor_menu_dispatch_00430000_20260605(item->dc, saved_text_slot);

    {
        register int (__stdcall *enable_window)(
            HWND_00430000_20260605 window,
            int enabled);
        register HWND_00430000_20260605 (__stdcall *get_dlg_item)(
            HWND_00430000_20260605 window,
            int control_id);
        LRESULT_00430000_20260605 selected_count;

        selected_count = PTR_SendMessageA_menu_dispatch_00430000_20260605(
            item->item_window,
            0x190,
            0,
            0);
        enable_window = PTR_EnableWindow_menu_dispatch_00430000_20260605;
        get_dlg_item = PTR_GetDlgItem_menu_dispatch_00430000_20260605;
        enable_window(
            get_dlg_item(window, 0x130),
            selected_count > 0);
    }
}

extern "C" void __cdecl
OtTrailGameMenuDispatch_00030000_20260605_ReccmpSplitDrawCalls_Wip(
    HWND_00430000_20260605 window,
    TrailGameDrawItem_00430000_20260605* draw_item)
{
    register TrailGameScoreList_00430000_20260605* score_list;
    register TrailGameDrawItem_00430000_20260605* item;
    register COLORREF_00430000_20260605 fill_color;
    COLORREF_00430000_20260605 old_text_color;
    COLORREF_00430000_20260605 old_bk_color;
    Rect_00430000_20260605* item_rect;
    HBRUSH_00430000_20260605 brush;

    score_list = (TrailGameScoreList_00430000_20260605*)
        PTR_GetWindowLongA_menu_dispatch_00430000_20260605(window, 8);
    if (score_list == 0) {
        return;
    }

    item = draw_item;
    old_text_color = PTR_GetTextColor_menu_dispatch_00430000_20260605(item->dc);
    old_bk_color = PTR_GetBkColor_menu_dispatch_00430000_20260605(item->dc);
    fill_color = old_bk_color;

    if ((item->item_state & 1) != 0) {
        register COLORREF_00430000_20260605 (__stdcall *get_sys_color)(
            int index);
        get_sys_color = PTR_GetSysColor_menu_dispatch_00430000_20260605;
        PTR_SetTextColor_menu_dispatch_00430000_20260605(
            item->dc,
            get_sys_color(14));
        fill_color = get_sys_color(13);
        PTR_SetBkColor_menu_dispatch_00430000_20260605(item->dc, fill_color);
    }

    item_rect = &item->item_rect;
    brush = PTR_CreateSolidBrush_menu_dispatch_00430000_20260605(fill_color);
    PTR_FillRect_menu_dispatch_00430000_20260605(item->dc, item_rect, brush);
    PTR_DeleteObject_menu_dispatch_00430000_20260605(brush);

    if (strlen(score_list->entries[item->item_id].name) < 20) {
        PTR_DrawTextA_menu_dispatch_00430000_20260605(
            item->dc,
            score_list->entries[item->item_id].name,
            -1,
            item_rect,
            0);
    } else {
        PTR_DrawTextA_menu_dispatch_00430000_20260605(
            item->dc,
            score_list->entries[item->item_id].name,
            20,
            item_rect,
            0);
    }

    if (strlen(score_list->entries[item->item_id].score) < 10) {
        PTR_DrawTextA_menu_dispatch_00430000_20260605(
            item->dc,
            score_list->entries[item->item_id].score,
            -1,
            item_rect,
            2);
    } else {
        PTR_DrawTextA_menu_dispatch_00430000_20260605(
            item->dc,
            score_list->entries[item->item_id].score,
            10,
            item_rect,
            2);
    }

    PTR_SetTextColor_menu_dispatch_00430000_20260605(item->dc, old_text_color);
    PTR_SetBkColor_menu_dispatch_00430000_20260605(item->dc, old_bk_color);

    {
        HWND_00430000_20260605 button;
        LRESULT_00430000_20260605 selected_count;

        selected_count = PTR_SendMessageA_menu_dispatch_00430000_20260605(
            item->item_window,
            0x190,
            0,
            0);
        button = PTR_GetDlgItem_menu_dispatch_00430000_20260605(window, 0x130);
        PTR_EnableWindow_menu_dispatch_00430000_20260605(
            button,
            selected_count > 0);
    }
}

#pragma optimize("", on)

#endif
