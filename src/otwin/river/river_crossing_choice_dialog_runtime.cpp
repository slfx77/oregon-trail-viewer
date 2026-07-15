// Product semantic WIP for OtRiverCrossingChoiceDialogProc @ 0x004229e0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_appInstance;
extern "C" void* g_resourceModule;
extern "C" void* g_gamePalette;
extern "C" void* g_activeRouteDescriptor;
extern "C" void* g_journeyState;
extern "C" void* g_sharedDialogBackgroundBrush_004390c0;
extern "C" void* g_dialogFont_004390d8_00405320;
extern "C" int g_appBusyCursorActive_Product_004034d0;

extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(
    void* window,
    int index,
    long value);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(
    void* window,
    int index);
extern "C" __declspec(dllimport) int __stdcall EndDialog(
    void* dialog,
    int result);
extern "C" __declspec(dllimport) void* __stdcall GetDlgItem(
    void* dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    void* window,
    char* buffer,
    int max_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    void* window,
    const char* text);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    void* window,
    void* rect);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* module,
    unsigned int id,
    char* buffer,
    int max_count);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void* owner,
    const char* text,
    const char* caption,
    unsigned int type);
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
extern "C" __declspec(dllimport) int __stdcall FillRect(
    void* dc,
    const void* rect,
    void* brush);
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

extern "C" char* __cdecl _itoa(int value, char* buffer, int radix);
extern "C" char* __cdecl strcat(char* destination, const char* source);
extern "C" unsigned int __cdecl strlen(const char* text);
#pragma intrinsic(strlen)

#pragma pack(push, 1)
struct Rect_004229e0_ProductWip {
    int left;
    int top;
    int right;
    int bottom;
};

struct PaintStruct_004229e0_ProductWip {
    void* dc;
    int erase;
    Rect_004229e0_ProductWip paint_rect;
    int restore;
    int update;
    unsigned char reserved[32];
};

struct DrawItemStruct_004229e0_ProductWip {
    unsigned int control_type;
    unsigned int control_id;
    unsigned int item_id;
    unsigned int item_action;
    unsigned int item_state;
    void* item_window;
    void* dc;
    Rect_004229e0_ProductWip item_rect;
    unsigned long item_data;
};

struct RouteDescriptor_004229e0_ProductWip {
    short route_id;
    short route_stop_kind;
    short store_price_percent;
    short region_id;
    short river_difficulty;
    short base_width_feet;
};

struct JourneyState_004229e0_ProductWip {
    char reserved_000[0x54];
    short river_condition;
};
#pragma pack(pop)

static void OtAppendInteger_004229e0(char* text, int value)
{
    _itoa(value, text + strlen(text), 10);
}

static void OtPopulateRiverStatusText_004229e0(void* dialog)
{
    RouteDescriptor_004229e0_ProductWip* route =
        static_cast<RouteDescriptor_004229e0_ProductWip*>(
            g_activeRouteDescriptor);
    JourneyState_004229e0_ProductWip* journey =
        static_cast<JourneyState_004229e0_ProductWip*>(g_journeyState);
    char text[200];
    short depth_tenths = static_cast<short>(
        static_cast<short>((journey->river_condition * 2) / 10) +
        route->river_difficulty * 10);

    unsigned long* clear = reinterpret_cast<unsigned long*>(text);
    for (int index = 0; index < 50; ++index) {
        clear[index] = 0;
    }

    GetWindowTextA(GetDlgItem(dialog, 0x1162), text, 199);
    OtAppendInteger_004229e0(
        text,
        route->base_width_feet +
            static_cast<short>((journey->river_condition * 15) / 100));
    strcat(text, " feet across and ");
    OtAppendInteger_004229e0(text, depth_tenths / 10);
    strcat(text, ".");
    OtAppendInteger_004229e0(text, depth_tenths % 10);
    strcat(text, " feet deep in the middle.");
    SetWindowTextA(GetDlgItem(dialog, 0x1162), text);

    clear = reinterpret_cast<unsigned long*>(text);
    for (int clear_index = 0; clear_index < 50; ++clear_index) {
        clear[clear_index] = 0;
    }
    LoadStringA(
        g_resourceModule,
        (route->route_id + 0x0d) * 0x10,
        text,
        199);
    SetWindowTextA(dialog, text);
}

static int OtHandleRiverChoiceCommand_004229e0(
    void* dialog,
    unsigned int control_id)
{
    short* selected_choice = reinterpret_cast<short*>(
        GetWindowLongA(dialog, 8));

    switch (control_id) {
    case 0x12d:
        if (selected_choice != 0) {
            *selected_choice = -1;
        }
        EndDialog(dialog, 0);
        return 1;
    case 0x131:
        MessageBoxA(
            dialog,
            "Choose whether to ford, caulk and float, take the ferry, hire a guide, or wait for conditions to change.",
            "River crossing help",
            0x40);
        return 1;
    case 0x1168:
        if (selected_choice != 0) {
            *selected_choice = 100;
        }
        EndDialog(dialog, 1);
        return 1;
    case 0x1169:
        if (selected_choice != 0) {
            *selected_choice = 101;
        }
        EndDialog(dialog, 1);
        return 1;
    case 0x116a:
        if (selected_choice != 0) {
            *selected_choice = 102;
        }
        EndDialog(dialog, 1);
        return 1;
    case 0x116b:
        if (selected_choice != 0) {
            *selected_choice = 103;
        }
        EndDialog(dialog, 1);
        return 1;
    case 0x116c:
        if (selected_choice != 0) {
            *selected_choice = 104;
        }
        EndDialog(dialog, 1);
        return 1;
    default:
        return 0;
    }
}

static int OtDrawRiverChoiceControl_004229e0(
    DrawItemStruct_004229e0_ProductWip* draw_item)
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
    GetWindowTextA(draw_item->item_window, text, sizeof(text));
    DrawTextA(
        draw_item->dc,
        text,
        -1,
        &draw_item->item_rect,
        0x25);
    return 1;
}

#pragma code_seg(".otsem")
#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" long __stdcall
OtRiverCrossingChoiceDialogProc_004229e0_ProductWip(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam)
{
    switch (message) {
    case 0x0002:
        g_appBusyCursorActive_Product_004034d0 = 0;
        SetCursor(LoadCursorA(0, (const void*)0x7f00));
        return 1;

    case 0x000f: {
        PaintStruct_004229e0_ProductWip paint;
        g_appBusyCursorActive_Product_004034d0 = 1;
        SetCursor(LoadCursorA(0, (const void*)0x7f02));
        void* dc = BeginPaint(dialog, &paint);
        SelectPalette(dc, g_gamePalette, 0);
        UnrealizeObject(g_gamePalette);
        RealizePalette(dc);
        EndPaint(dialog, &paint);
        g_appBusyCursorActive_Product_004034d0 = 0;
        SetCursor(LoadCursorA(0, (const void*)0x7f00));
        return 1;
    }

    case 0x0014: {
        Rect_004229e0_ProductWip client_rect;
        SelectPalette(reinterpret_cast<void*>(wparam), g_gamePalette, 0);
        RealizePalette(reinterpret_cast<void*>(wparam));
        GetClientRect(dialog, &client_rect);
        return FillRect(
            reinterpret_cast<void*>(wparam),
            &client_rect,
            g_sharedDialogBackgroundBrush_004390c0) != 0;
    }

    case 0x0020:
        SetCursor(LoadCursorA(
            0,
            (const void*)(g_appBusyCursorActive_Product_004034d0 != 0
                              ? 0x7f02
                              : 0x7f00)));
        return 1;

    case 0x002b:
        return OtDrawRiverChoiceControl_004229e0(
            reinterpret_cast<DrawItemStruct_004229e0_ProductWip*>(lparam));

    case 0x0110:
        g_appBusyCursorActive_Product_004034d0 = 1;
        SetCursor(LoadCursorA(0, (const void*)0x7f02));
        SetWindowLongA(dialog, 8, lparam);
        OtPopulateRiverStatusText_004229e0(dialog);
        g_appBusyCursorActive_Product_004034d0 = 0;
        SetCursor(LoadCursorA(0, (const void*)0x7f00));
        return 1;

    case 0x0111:
        return OtHandleRiverChoiceCommand_004229e0(
            dialog,
            wparam & 0xffff);

    case 0x0138:
        SelectPalette(reinterpret_cast<void*>(wparam), g_gamePalette, 0);
        RealizePalette(reinterpret_cast<void*>(wparam));
        SetBkMode(reinterpret_cast<void*>(wparam), 1);
        SetTextColor(reinterpret_cast<void*>(wparam), 0);
        SelectObject(
            reinterpret_cast<void*>(wparam),
            g_dialogFont_004390d8_00405320);
        return reinterpret_cast<long>(
            g_sharedDialogBackgroundBrush_004390c0);
    }

    return 0;
}

#pragma optimize("", on)
#pragma code_seg()
