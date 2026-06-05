// Isolated semantic recovery for FUN_00430180 / trail-game leaderboard
// initialization.
//
// Default-disabled. Enable focused probes with:
//   /DOTWIN_ENABLE_TRAIL_GAME_MODAL_TRANSITION_20260604_WIP=1 /GX

#ifndef OTWIN_ENABLE_TRAIL_GAME_MODAL_TRANSITION_20260604_WIP
#define OTWIN_ENABLE_TRAIL_GAME_MODAL_TRANSITION_20260604_WIP 0
#endif

#if OTWIN_ENABLE_TRAIL_GAME_MODAL_TRANSITION_20260604_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(memset)

typedef void* HWND_00430180_20260604;
typedef void* HDC_00430180_20260604;
typedef long LONG_00430180_20260604;
typedef long LRESULT_00430180_20260604;
typedef unsigned int WPARAM_00430180_20260604;
typedef long LPARAM_00430180_20260604;

#pragma pack(push, 1)
struct Rect_00430180_20260604 {
    long left;
    long top;
    long right;
    long bottom;
};

struct Point_00430180_20260604 {
    long x;
    long y;
};

struct TextMetricA_00430180_20260604 {
    long tmHeight;
    long tmAscent;
    long tmDescent;
    long tmInternalLeading;
    long tmExternalLeading;
    long tmAveCharWidth;
    long tmMaxCharWidth;
    long tmWeight;
    unsigned char tmItalic;
    unsigned char tmUnderlined;
    unsigned char tmStruckOut;
    unsigned char tmFirstChar;
    unsigned char tmLastChar;
    unsigned char tmDefaultChar;
    unsigned char tmBreakChar;
    unsigned char tmPitchAndFamily;
    unsigned char tmCharSet;
    long tmOverhang;
    long tmDigitizedAspectX;
    long tmDigitizedAspectY;
};

struct TrailGameListEntry_0042fc30 {
    char primary[20];
    char secondary[11];
};

struct TrailGameScoreList_0042fc30 {
    int count;
    TrailGameListEntry_0042fc30 entries[10];

    static void* __cdecl operator new(unsigned int bytes);

    TrailGameScoreList_0042fc30();
    int LoadScoreListTrailMicro6();
};
#pragma pack(pop)

extern "C" __declspec(dllimport) int __stdcall GetWindowRect(
    HWND_00430180_20260604 window,
    Rect_00430180_20260604* rect);
extern "C" __declspec(dllimport) HWND_00430180_20260604 __stdcall GetParent(
    HWND_00430180_20260604 window);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    HWND_00430180_20260604 window,
    Rect_00430180_20260604* rect);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(
    HWND_00430180_20260604 window,
    Point_00430180_20260604* point);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    HWND_00430180_20260604 window,
    HWND_00430180_20260604 insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    HWND_00430180_20260604 window,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) LONG_00430180_20260604 __stdcall SetWindowLongA(
    HWND_00430180_20260604 window,
    int index,
    LONG_00430180_20260604 new_long);
extern "C" __declspec(dllimport) HDC_00430180_20260604 __stdcall GetDC(
    HWND_00430180_20260604 window);
extern "C" __declspec(dllimport) int __stdcall GetTextMetricsA(
    HDC_00430180_20260604 dc,
    TextMetricA_00430180_20260604* metrics);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(
    HWND_00430180_20260604 window,
    HDC_00430180_20260604 dc);
extern "C" __declspec(dllimport) int __stdcall GetSystemMetrics(int index);
extern "C" __declspec(dllimport) HWND_00430180_20260604 __stdcall CreateWindowExA(
    unsigned long extended_style,
    const char* class_name,
    const char* window_name,
    unsigned long style,
    int x,
    int y,
    int width,
    int height,
    HWND_00430180_20260604 parent,
    void* menu,
    void* instance,
    void* param);
extern "C" __declspec(dllimport) LRESULT_00430180_20260604 __stdcall SendMessageA(
    HWND_00430180_20260604 window,
    unsigned int message,
    WPARAM_00430180_20260604 wparam,
    LPARAM_00430180_20260604 lparam);

extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int bytes);
void __cdecl operator delete(void* block);

extern "C" void* g_appInstance;
extern "C" const char g_trailGameModalListBoxClass_20260604[] = "LISTBOX";
extern "C" const char g_trailGameModalAllocFailText_20260604[] =
    "Can't allocate memory for the list box.";
extern "C" const char g_trailGameModalEmptyCaption_20260604[] = "";

#pragma optimize("s", off)
#pragma optimize("t", on)

void* __cdecl TrailGameScoreList_0042fc30::operator new(unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

TrailGameScoreList_0042fc30::TrailGameScoreList_0042fc30()
{
    memset(entries, 0, sizeof(entries));
}

extern "C" void __cdecl OtTrailGameModalTransition_00030180_20260604_Wip(
    HWND_00430180_20260604 window)
{
    Rect_00430180_20260604 window_rect;
    Rect_00430180_20260604 parent_rect;
    Point_00430180_20260604 center;
    TextMetricA_00430180_20260604 metrics;

    GetWindowRect(window, &window_rect);
    GetClientRect(GetParent(window), &parent_rect);

    center.x = parent_rect.left + (parent_rect.right - parent_rect.left) / 2;
    center.y = parent_rect.top + (parent_rect.bottom - parent_rect.top) / 2;

    ClientToScreen(GetParent(window), &center);
    SetWindowPos(
        window,
        0,
        center.x + (window_rect.left - window_rect.right) / 2,
        center.y + (window_rect.top - window_rect.bottom) / 2,
        window_rect.right - window_rect.left,
        window_rect.bottom - window_rect.top,
        4);

    register TrailGameScoreList_0042fc30* score_list =
        new TrailGameScoreList_0042fc30;

    if (score_list != 0) {
        score_list->LoadScoreListTrailMicro6();
    } else {
        MessageBoxA(
            GetParent(window),
            g_trailGameModalAllocFailText_20260604,
            g_trailGameModalEmptyCaption_20260604,
            0);
    }

    SetWindowLongA(window, 8, (LONG_00430180_20260604)score_list);

    HDC_00430180_20260604 dc = GetDC(window);
    GetTextMetricsA(dc, &metrics);
    ReleaseDC(window, dc);

    int scroll_width = GetSystemMetrics(7);
    HWND_00430180_20260604 listbox = CreateWindowExA(
        0,
        g_trailGameModalListBoxClass_20260604,
        g_trailGameModalEmptyCaption_20260604,
        0x50a00018,
        10,
        10,
        ((-10 - scroll_width) * 2 - window_rect.left) + window_rect.right,
        metrics.tmHeight * 10,
        window,
        (void*)0x1f4,
        g_appInstance,
        0);

    register int index = 0;
    if (score_list->count > index) {
        do {
            ++index;
            SendMessageA(listbox, 0x180, 0, 0);
        } while (score_list->count > index);
    }
}

#pragma optimize("", on)

#endif
