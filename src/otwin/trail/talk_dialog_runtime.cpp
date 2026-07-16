// Product semantic WIP for OtTalkDialogProc @ 0x00421020.
//
// This is the trail landmark's modal conversation callback.  It loads the
// route/variant portrait and strings, owns the eight positioned bitmaps used
// by the dialog, and drives the optional spoken-dialog controls with the
// original four-argument Win32 stdcall ABI.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

#include <string.h>

extern "C" void* g_appInstance;
extern "C" void* g_resourceModule;
extern "C" void* g_gamePalette;
extern "C" void* g_activeRouteDescriptor;
extern "C" void* g_sharedDialogBackgroundBrush_004390c0;
extern "C" void* g_dialogFont_004390d8_00405320;
extern "C" int g_appBusyCursorActive_Product_004034d0;
extern "C" int g_waveAudioEnabled;
extern "C" int g_waveAudioAvailable;
extern "C" void* g_activeScreenDialogWindow_00404dd0;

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
extern "C" __declspec(dllimport) unsigned int __stdcall GetDialogBaseUnits();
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
extern "C" __declspec(dllimport) void* __stdcall GetDlgItem(
    void* dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    void* window,
    const char* text);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int resource_id,
    char* text,
    int text_count);
extern "C" __declspec(dllimport) void* __stdcall SetFocus(void* window);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall EndDialog(
    void* dialog,
    int result);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void* owner,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(
    int exit_code);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(
    void* dc,
    void* object);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    void* dc,
    int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(
    void* dc,
    unsigned long color);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

struct PositionedBitmap_0040b720;
extern "C" PositionedBitmap_0040b720* __fastcall
OtInitPositionedBitmap_RealCpp(PositionedBitmap_0040b720* bitmap);

struct PositionedBitmapDescriptorState_0040ba40 {
    int OtLoadIndexedBitmapFromResource_0040b870_ProductWip(
        void* module,
        short bitmap_resource_id,
        short left,
        short top,
        short width,
        short height);
    int OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        void* module,
        short descriptor_id);
};

struct PositionedBitmap_0040b7b0_Semantic {
    int OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        void* dc,
        int source_x,
        int source_y);
};

struct PositionedBitmapFree_0040b760_42pct {
    void OtFreePositionedBitmapAlt5_0040b760_42pct();
};

extern "C" void __cdecl OtResizeControl_RealCpp(
    void* dialog,
    int control_id,
    int width,
    int height);
extern "C" void __cdecl OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
    void* dialog,
    int control_id,
    int horizontal_base_units,
    int vertical_base_units);
extern "C" void __cdecl OtScaleWindowToDialogCoords_00401370_Product(
    void* parent,
    void* child,
    int horizontal_base_units,
    int vertical_base_units);
extern "C" int __cdecl OtSelectDialogCursor_0040d530_RealCpp(
    int busy,
    void* window);
extern "C" void __cdecl OtCloseWaveAudioDevice_0040d0a0_RealCpp();
extern "C" void __cdecl OtOpenWaveAudioFile_0000d110_RealCpp(
    void* owner,
    char* logical_name);
extern "C" void __cdecl OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
extern "C" void __cdecl OtStopWaveAudioDirectImport_0040d480_RealCpp();

void* __cdecl operator new(unsigned int size);
void __cdecl operator delete(void* block);

#pragma pack(push, 1)
struct TalkDialogRect_00421020 {
    int left;
    int top;
    int right;
    int bottom;
};

struct TalkDialogPoint_00421020 {
    int x;
    int y;
};

struct TalkDialogPaint_00421020 {
    char data[0x40];
};

struct TalkDialogDrawItem_00421020 {
    unsigned int control_type;
    unsigned int control_id;
    unsigned int item_id;
    unsigned int item_action;
    unsigned int item_state;
    void* item_window;
    void* dc;
    TalkDialogRect_00421020 item_rect;
    unsigned long item_data;
};

struct TalkDialogPositionedBitmap_00421020 {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;
    void* bitmap_info;
    void* indexed_pixels;
    short left;
    short top;
    short width;
    short height;
    int left_int;
    int top_int;
    int right;
    int bottom;
};

struct TalkDialogState_00421020 {
    TalkDialogPositionedBitmap_00421020 bitmaps[8];
    int talk_variant;
};

struct TalkRouteDescriptor_00421020 {
    unsigned short route_id;
    char reserved_002[0x130];
    short talk_bitmap_resource_ids[3];
};
#pragma pack(pop)

typedef char TalkBitmapSizeMustBe40_00421020[
    sizeof(TalkDialogPositionedBitmap_00421020) == 0x28 ? 1 : -1];
typedef char TalkStateSizeMustBe324_00421020[
    sizeof(TalkDialogState_00421020) == 0x144 ? 1 : -1];

static const char kTalkDialogAllocationFailure_00421020[] =
    "Can't allocate local memory";
static const char kTalkDialogProcedureName_00421020[] = "TalkDlgProc";

#pragma code_seg(".otsem")
#pragma optimize("s", off)
#pragma optimize("t", on)

static void OtSetTalkDialogBusyCursor_00421020(int busy)
{
    g_appBusyCursorActive_Product_004034d0 = busy;
    SetCursor(LoadCursorA(
        0,
        (const void*)(busy != 0 ? 0x7f02 : 0x7f00)));
}

static void OtCenterTalkDialog_00421020(void* dialog)
{
    TalkDialogRect_00421020 dialog_rect;
    TalkDialogRect_00421020 parent_rect;
    TalkDialogPoint_00421020 center;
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

static void OtLoadTalkDialogBitmap_00421020(
    TalkDialogPositionedBitmap_00421020* bitmap,
    void* module,
    short descriptor_id)
{
    ((PositionedBitmapDescriptorState_0040ba40*)bitmap)
        ->OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
            module,
            descriptor_id);
}

static void OtBlitTalkDialogBitmap_00421020(
    TalkDialogPositionedBitmap_00421020* bitmap,
    void* dc)
{
    ((PositionedBitmap_0040b7b0_Semantic*)bitmap)
        ->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
}

static TalkDialogState_00421020* OtCreateTalkDialogState_00421020(
    void* dialog,
    int talk_variant)
{
    TalkDialogState_00421020* state =
        (TalkDialogState_00421020*)operator new(
            sizeof(TalkDialogState_00421020));
    TalkRouteDescriptor_00421020* route =
        (TalkRouteDescriptor_00421020*)g_activeRouteDescriptor;
    int index;

    if (state == 0) {
        MessageBoxA(
            GetParent(dialog),
            kTalkDialogAllocationFailure_00421020,
            kTalkDialogProcedureName_00421020,
            0);
        PostQuitMessage(0);
        return 0;
    }

    memset(state, 0, sizeof(*state));
    for (index = 0; index < 8; ++index) {
        OtInitPositionedBitmap_RealCpp(
            (PositionedBitmap_0040b720*)&state->bitmaps[index]);
    }
    state->talk_variant = talk_variant;

    OtLoadTalkDialogBitmap_00421020(&state->bitmaps[6], g_resourceModule, 0x1272);
    OtLoadTalkDialogBitmap_00421020(&state->bitmaps[7], g_resourceModule, 0x1271);
    if (route != 0 && talk_variant >= 0 && talk_variant < 3) {
        ((PositionedBitmapDescriptorState_0040ba40*)&state->bitmaps[7])
            ->OtLoadIndexedBitmapFromResource_0040b870_ProductWip(
                g_resourceModule,
                route->talk_bitmap_resource_ids[talk_variant],
                0,
                0,
                0,
                0);
    }

    if (g_waveAudioEnabled != 0) {
        OtLoadTalkDialogBitmap_00421020(&state->bitmaps[0], g_appInstance, 0x282c);
        OtLoadTalkDialogBitmap_00421020(&state->bitmaps[1], g_appInstance, 0x282d);
        OtLoadTalkDialogBitmap_00421020(&state->bitmaps[2], g_appInstance, 0x282e);
        OtLoadTalkDialogBitmap_00421020(&state->bitmaps[3], g_appInstance, 0x282f);
    }
    OtLoadTalkDialogBitmap_00421020(&state->bitmaps[4], g_appInstance, 0x2826);
    OtLoadTalkDialogBitmap_00421020(&state->bitmaps[5], g_appInstance, 0x2827);

    return state;
}

static void OtDestroyTalkDialogState_00421020(
    TalkDialogState_00421020* state)
{
    int index;

    if (state == 0) {
        return;
    }

    for (index = 7; index >= 0; --index) {
        ((PositionedBitmapFree_0040b760_42pct*)&state->bitmaps[index])
            ->OtFreePositionedBitmapAlt5_0040b760_42pct();
    }
    operator delete(state);
}

static void OtPopulateTalkDialogText_00421020(
    void* dialog,
    int talk_variant)
{
    TalkRouteDescriptor_00421020* route =
        (TalkRouteDescriptor_00421020*)g_activeRouteDescriptor;
    char text[500];
    unsigned int resource_base;

    if (route == 0) {
        return;
    }

    resource_base =
        (unsigned int)route->route_id * 0x10 +
        (unsigned int)talk_variant * 3;
    text[0] = '\0';
    LoadStringA(g_resourceModule, resource_base + 0xd2, text, sizeof(text));
    SetWindowTextA(dialog, text);

    memset(text, 0, sizeof(text));
    LoadStringA(g_resourceModule, resource_base + 0xd3, text, sizeof(text));
    SetWindowTextA(GetDlgItem(dialog, 0x1270), text);
}

static long OtInitializeTalkDialog_00421020(
    void* dialog,
    long init_param)
{
    int talk_variant = (short)init_param;
    unsigned int horizontal_base_units;
    unsigned int vertical_base_units;
    TalkDialogState_00421020* state;

    OtSetTalkDialogBusyCursor_00421020(1);
    horizontal_base_units = GetDialogBaseUnits() & 0xffff;
    vertical_base_units = GetDialogBaseUnits() >> 16;
    OtScaleWindowToDialogCoords_00401370_Product(
        GetParent(dialog),
        dialog,
        horizontal_base_units,
        vertical_base_units);
    OtCenterTalkDialog_00421020(dialog);

    if (g_waveAudioEnabled != 0) {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            dialog, 0x132, horizontal_base_units, vertical_base_units);
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            dialog, 0x133, horizontal_base_units, vertical_base_units);
    }
    OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
        dialog, 0x1270, horizontal_base_units, vertical_base_units);
    OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
        dialog, 300, horizontal_base_units, vertical_base_units);

    state = OtCreateTalkDialogState_00421020(dialog, talk_variant);
    if (state == 0) {
        OtSetTalkDialogBusyCursor_00421020(0);
        return 0;
    }

    OtPopulateTalkDialogText_00421020(dialog, talk_variant);
    SetWindowLongA(dialog, 8, (long)state);

    if (g_waveAudioEnabled != 0) {
        OtResizeControl_RealCpp(
            dialog, 0x132, state->bitmaps[0].width, state->bitmaps[0].height);
        OtResizeControl_RealCpp(
            dialog, 0x133, state->bitmaps[2].width, state->bitmaps[2].height);
    }
    OtResizeControl_RealCpp(
        dialog, 300, state->bitmaps[4].width, state->bitmaps[4].height);

    SetFocus(GetDlgItem(dialog, 300));
    SendMessageA(dialog, 0x401, 300, 0);
    OtSetTalkDialogBusyCursor_00421020(0);
    return 0;
}

static int OtTalkDialogControlBitmapIndex_00421020(unsigned int control_id)
{
    switch (control_id) {
    case 0x12c:
        return 4;
    case 0x132:
        return 0;
    case 0x133:
        return 2;
    }
    return -1;
}

static long OtDrawTalkDialogControl_00421020(
    void* dialog,
    unsigned int control_id,
    TalkDialogDrawItem_00421020* draw_item)
{
    TalkDialogState_00421020* state =
        (TalkDialogState_00421020*)GetWindowLongA(dialog, 8);
    int bitmap_index;

    if (state == 0 || draw_item == 0) {
        return 1;
    }

    SelectPalette(draw_item->dc, g_gamePalette, 0);
    RealizePalette(draw_item->dc);
    if (draw_item->item_action != 1 && draw_item->item_action != 2) {
        return 1;
    }

    bitmap_index = OtTalkDialogControlBitmapIndex_00421020(control_id);
    if (bitmap_index >= 0) {
        if ((draw_item->item_state & 1) != 0) {
            ++bitmap_index;
        }
        OtBlitTalkDialogBitmap_00421020(
            &state->bitmaps[bitmap_index],
            draw_item->dc);
    }
    return 1;
}

static void OtPlayTalkDialogAudio_00421020(
    void* dialog,
    TalkDialogState_00421020* state)
{
    TalkRouteDescriptor_00421020* route =
        (TalkRouteDescriptor_00421020*)g_activeRouteDescriptor;
    char clip_name[20];
    unsigned int resource_id;

    if (state == 0 || route == 0 ||
        g_waveAudioEnabled == 0 || g_waveAudioAvailable == 0) {
        return;
    }

    memset(clip_name, 0, sizeof(clip_name));
    resource_id =
        (unsigned int)route->route_id * 0x10 +
        (unsigned int)state->talk_variant * 3 + 0xd4;
    LoadStringA(g_resourceModule, resource_id, clip_name, 0x13);
    OtOpenWaveAudioFile_0000d110_RealCpp(
        g_activeScreenDialogWindow_00404dd0,
        clip_name);
    OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
}

static long OtHandleTalkDialogCommand_00421020(
    void* dialog,
    unsigned int control_id)
{
    TalkDialogState_00421020* state =
        (TalkDialogState_00421020*)GetWindowLongA(dialog, 8);

    switch (control_id) {
    case 300:
        if (g_waveAudioEnabled != 0 && g_waveAudioAvailable != 0) {
            OtCloseWaveAudioDevice_0040d0a0_RealCpp();
        }
        EndDialog(dialog, 1);
        break;

    case 0x132:
        OtPlayTalkDialogAudio_00421020(dialog, state);
        break;

    case 0x133:
        if (g_waveAudioEnabled != 0 && g_waveAudioAvailable != 0) {
            OtStopWaveAudioDirectImport_0040d480_RealCpp();
        }
        break;
    }
    return 1;
}

extern "C" long __stdcall OtTalkDialogProc_00421020_ProductWip(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam)
{
    TalkDialogPaint_00421020 paint;
    TalkDialogRect_00421020 update_rect;
    TalkDialogState_00421020* state;
    void* dc;

    switch (message) {
    case 2:
        state = (TalkDialogState_00421020*)GetWindowLongA(dialog, 8);
        OtDestroyTalkDialogState_00421020(state);
        OtSetTalkDialogBusyCursor_00421020(0);
        return 1;

    case 0x0f:
        OtSetTalkDialogBusyCursor_00421020(1);
        dc = BeginPaint(dialog, &paint);
        SelectPalette(dc, g_gamePalette, 0);
        UnrealizeObject(g_gamePalette);
        RealizePalette(dc);
        state = (TalkDialogState_00421020*)GetWindowLongA(dialog, 8);
        if (state != 0) {
            OtBlitTalkDialogBitmap_00421020(&state->bitmaps[6], dc);
            OtBlitTalkDialogBitmap_00421020(&state->bitmaps[7], dc);
        }
        EndPaint(dialog, &paint);
        OtSetTalkDialogBusyCursor_00421020(0);
        return 1;

    case 0x14:
        SelectPalette((void*)wparam, g_gamePalette, 0);
        RealizePalette((void*)wparam);
        if (GetUpdateRect(dialog, &update_rect, 0) != 0) {
            FillRect(
                (void*)wparam,
                &update_rect,
                g_sharedDialogBackgroundBrush_004390c0);
        }
        return 1;

    case 0x20:
        return OtSelectDialogCursor_0040d530_RealCpp(
            g_appBusyCursorActive_Product_004034d0,
            (void*)wparam);

    case 0x2b:
        return OtDrawTalkDialogControl_00421020(
            dialog,
            wparam & 0xffff,
            (TalkDialogDrawItem_00421020*)lparam);

    case 0x110:
        return OtInitializeTalkDialog_00421020(dialog, lparam);

    case 0x111:
        return OtHandleTalkDialogCommand_00421020(
            dialog,
            wparam & 0xffff);

    case 0x138:
        SelectPalette((void*)wparam, g_gamePalette, 0);
        RealizePalette((void*)wparam);
        SetBkMode((void*)wparam, 1);
        SetTextColor((void*)wparam, 0);
        SelectObject((void*)wparam, g_dialogFont_004390d8_00405320);
        return (long)g_sharedDialogBackgroundBrush_004390c0;
    }

    return 0;
}

#pragma code_seg()
#pragma optimize("", on)
