// Product semantic WIP for OtTrailDivideDialogProc @ 0x0041c980.
//
// This is the modal callback used when a route offers two successors.  It
// preserves the original four-argument Win32 dialog-proc ABI and the route
// choice/toll semantics while using normal Product-owned UI state.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_activeRouteDescriptor;
extern "C" void* g_appInstance;
extern "C" void* g_gamePalette;
extern "C" void* g_journeyState;
extern "C" void* g_sharedDialogBackgroundBrush_004390c0;
extern "C" void* g_dialogFont_004390d8_00405320;
extern "C" int g_appBusyCursorActive_Product_004034d0;

extern "C" __declspec(dllimport) void* __stdcall BeginPaint(
    void* window,
    void* paint);
extern "C" __declspec(dllimport) int __stdcall EndPaint(
    void* window,
    const void* paint);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    void* dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) int __stdcall UnrealizeObject(void* object);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    void* dc);
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(
    void* instance,
    const void* cursor_name);
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* cursor);
extern "C" __declspec(dllimport) int __stdcall GetUpdateRect(
    void* window,
    void* rect,
    int erase);
extern "C" __declspec(dllimport) int __stdcall FillRect(
    void* dc,
    const void* rect,
    void* brush);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    void* window,
    void* rect);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(
    void* window,
    void* rect);
extern "C" __declspec(dllimport) void* __stdcall GetParent(void* window);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(
    void* window,
    void* point);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    void* window,
    void* insert_after,
    int x,
    int y,
    int width,
    int height,
    unsigned int flags);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(
    void* window,
    int index);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(
    void* window,
    int index,
    long value);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    void* window,
    char* text,
    int text_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    void* window,
    const char* text);
extern "C" __declspec(dllimport) int __stdcall EndDialog(
    void* dialog,
    int result);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void* owner,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(
    void* dc,
    void* object);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    void* dc,
    int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(
    void* dc,
    unsigned long color);
extern "C" __declspec(dllimport) int __stdcall DrawTextA(
    void* dc,
    const char* text,
    int text_length,
    void* rect,
    unsigned int format);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

#pragma pack(push, 1)
struct TrailDivideRect_0041c980 {
    int left;
    int top;
    int right;
    int bottom;
};

struct TrailDividePoint_0041c980 {
    int x;
    int y;
};

struct TrailDividePaint_0041c980 {
    char data[0x40];
};

struct TrailDivideDrawItem_0041c980 {
    unsigned int control_type;
    unsigned int control_id;
    unsigned int item_id;
    unsigned int item_action;
    unsigned int item_state;
    void* item_window;
    void* dc;
    TrailDivideRect_0041c980 item_rect;
    unsigned long item_data;
};

struct TrailDivideRouteState_0041c980 {
    char reserved_000[0x12];
    short stop_kind;
};

struct TrailDivideJourneyState_0041c980 {
    char reserved_000[0xa8];
    int cash;
};
#pragma pack(pop)

static const char kTrailDividePrimaryChoice_0041c980[] =
    "Take this trail";
static const char kTrailDivideAlternateChoice_0041c980[] =
    "Take the alternate trail";
static const char kTrailDivideTollMessage_0041c980[] =
    "You don't have enough money for this route.";
static const char kTrailDivideTollCaption_0041c980[] =
    "Too Expensive";

#pragma code_seg(".otsem")
#pragma optimize("s", off)
#pragma optimize("t", on)

static void OtSetTrailDivideBusyCursor_0041c980(int busy)
{
    g_appBusyCursorActive_Product_004034d0 = busy;
    SetCursor(LoadCursorA(
        0,
        (const void*)(busy != 0 ? 0x7f02 : 0x7f00)));
}

static void OtCenterTrailDivideDialog_0041c980(void* dialog)
{
    TrailDivideRect_0041c980 dialog_rect;
    TrailDivideRect_0041c980 parent_rect;
    TrailDividePoint_0041c980 center;
    void* parent = GetParent(dialog);

    GetWindowRect(dialog, &dialog_rect);
    GetClientRect(parent, &parent_rect);
    center.x = parent_rect.left +
        (parent_rect.right - parent_rect.left) / 2;
    center.y = parent_rect.top +
        (parent_rect.bottom - parent_rect.top) / 2;
    ClientToScreen(parent, &center);

    SetWindowPos(
        dialog,
        0,
        center.x + (dialog_rect.left - dialog_rect.right) / 2,
        center.y + (dialog_rect.top - dialog_rect.bottom) / 2,
        dialog_rect.right - dialog_rect.left,
        dialog_rect.bottom - dialog_rect.top,
        4);
}

static long OtDrawTrailDivideChoice_0041c980(
    unsigned int control_id,
    TrailDivideDrawItem_0041c980* draw_item)
{
    char text[80];

    SelectPalette(draw_item->dc, g_gamePalette, 0);
    RealizePalette(draw_item->dc);
    FillRect(
        draw_item->dc,
        &draw_item->item_rect,
        g_sharedDialogBackgroundBrush_004390c0);
    SelectObject(draw_item->dc, g_dialogFont_004390d8_00405320);
    SetBkMode(draw_item->dc, 1);
    SetTextColor(draw_item->dc, 0);

    text[0] = '\0';
    GetWindowTextA(draw_item->item_window, text, sizeof(text));
    if (text[0] == '\0') {
        SetWindowTextA(
            draw_item->item_window,
            control_id == 0x1132
                ? kTrailDividePrimaryChoice_0041c980
                : kTrailDivideAlternateChoice_0041c980);
        GetWindowTextA(draw_item->item_window, text, sizeof(text));
    }

    if ((draw_item->item_state & 1) != 0) {
        ++draw_item->item_rect.left;
        ++draw_item->item_rect.top;
    }
    DrawTextA(
        draw_item->dc,
        text,
        -1,
        &draw_item->item_rect,
        0x25);
    return 1;
}

static long OtCommitTrailDivideChoice_0041c980(
    void* dialog,
    unsigned int control_id)
{
    short* result = (short*)GetWindowLongA(dialog, 8);

    if (result == 0) {
        return 0;
    }

    if (control_id == 0x1132) {
        TrailDivideRouteState_0041c980* route =
            (TrailDivideRouteState_0041c980*)g_activeRouteDescriptor;
        TrailDivideJourneyState_0041c980* journey =
            (TrailDivideJourneyState_0041c980*)g_journeyState;

        *result = 0;
        if (route != 0 && route->stop_kind == 0x11) {
            if (journey == 0 || journey->cash < 500) {
                MessageBoxA(
                    dialog,
                    kTrailDivideTollMessage_0041c980,
                    kTrailDivideTollCaption_0041c980,
                    0);
                return 1;
            }
            journey->cash -= 500;
        }
        EndDialog(dialog, 1);
        return 1;
    }

    if (control_id == 0x1135) {
        *result = 1;
        EndDialog(dialog, 1);
        return 1;
    }

    return 1;
}

extern "C" long __stdcall OtTrailDivideDialogProc_0041c980_ProductWip(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam)
{
    switch (message) {
    case 0x0002:
        SetWindowLongA(dialog, 8, 0);
        OtSetTrailDivideBusyCursor_0041c980(0);
        return 1;

    case 0x000f: {
        TrailDividePaint_0041c980 paint;
        void* dc;

        OtSetTrailDivideBusyCursor_0041c980(1);
        dc = BeginPaint(dialog, &paint);
        SelectPalette(dc, g_gamePalette, 0);
        UnrealizeObject(g_gamePalette);
        RealizePalette(dc);
        EndPaint(dialog, &paint);
        OtSetTrailDivideBusyCursor_0041c980(0);
        return 1;
    }

    case 0x0014: {
        TrailDivideRect_0041c980 rect;
        void* dc = (void*)wparam;

        SelectPalette(dc, g_gamePalette, 0);
        RealizePalette(dc);
        if (GetUpdateRect(dialog, &rect, 0) != 0) {
            FillRect(dc, &rect, g_sharedDialogBackgroundBrush_004390c0);
        }
        return 1;
    }

    case 0x0020:
        SetCursor(LoadCursorA(
            0,
            (const void*)(
                g_appBusyCursorActive_Product_004034d0 != 0
                    ? 0x7f02
                    : 0x7f00)));
        return 1;

    case 0x002b:
        return OtDrawTrailDivideChoice_0041c980(
            wparam & 0xffff,
            (TrailDivideDrawItem_0041c980*)lparam);

    case 0x0110:
        OtSetTrailDivideBusyCursor_0041c980(1);
        SetWindowLongA(dialog, 8, lparam);
        OtCenterTrailDivideDialog_0041c980(dialog);
        OtSetTrailDivideBusyCursor_0041c980(0);
        return 0;

    case 0x0111:
        return OtCommitTrailDivideChoice_0041c980(
            dialog,
            wparam & 0xffff);

    case 0x0138: {
        void* dc = (void*)wparam;
        SelectPalette(dc, g_gamePalette, 0);
        RealizePalette(dc);
        SetBkMode(dc, 1);
        SetTextColor(dc, 0);
        SelectObject(dc, g_dialogFont_004390d8_00405320);
        return (long)g_sharedDialogBackgroundBrush_004390c0;
    }
    }

    return 0;
}

#pragma optimize("", on)
#pragma code_seg()
