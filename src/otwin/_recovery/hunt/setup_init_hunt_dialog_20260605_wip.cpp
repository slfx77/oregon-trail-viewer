// Semantic recovery probe for OtSetupInitHuntDialog @ 0x00415380.

#ifndef OTWIN_ENABLE_SETUP_INIT_HUNT_DIALOG_20260605_WIP
#define OTWIN_ENABLE_SETUP_INIT_HUNT_DIALOG_20260605_WIP 0
#endif

#if OTWIN_ENABLE_SETUP_INIT_HUNT_DIALOG_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "winmm.lib")

extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(
    void* instance,
    const char* cursor_name);
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* cursor);
extern "C" __declspec(dllimport) void* __stdcall GetParent(void* window);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    void* window,
    void* rect);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    void* window,
    void* insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void* window,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int exit_code);
extern "C" __declspec(dllimport) unsigned int __stdcall timeBeginPeriod(
    unsigned int period);
extern "C" __declspec(dllimport) void* __stdcall GetDC(void* window);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    void* dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(void* dc);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(
    void* window,
    int index,
    long value);

extern void* __cdecl operator new(unsigned int bytes);
extern void __cdecl operator delete(void* block);

typedef unsigned long (__stdcall *GetDialogBaseUnitsProc_00415380)();

extern "C" GetDialogBaseUnitsProc_00415380
    PTR_GetDialogBaseUnits_00415380 = 0;
extern "C" void* g_applicationModule_00415380 = 0;
extern "C" void* g_gamePalette_00415380 = 0;

static const char g_huntSetupAllocMessage_00415380[] =
    "Can't allocate local memory";
static const char g_huntSetupCaption_00415380[] = "InitHuntDlg";

struct Rect_00415380 {
    long left;
    long top;
    long right;
    long bottom;
};

#pragma pack(push, 1)
struct PositionedBitmapDescriptor_00415380 {
    char reserved_00[0x14];
    short width;
    short height;
    char reserved_18[0x10];

    int OtLoadPositionedBitmapDescriptorDependency_00415380(
        void* module,
        unsigned int resource_id);
};

struct HuntDialogState_00415380_SetupWip {
    char reserved_000[0xa8];
    int paint_ready;
    int active;
    int cursor_zone;
    int command_pressed;
    void* dc;
    PositionedBitmapDescriptor_00415380 next_button;
    PositionedBitmapDescriptor_00415380 start_button;
    PositionedBitmapDescriptor_00415380 action_button;
    PositionedBitmapDescriptor_00415380 disabled_button;
    char reserved_15c[0x70];

    HuntDialogState_00415380_SetupWip();
};
#pragma pack(pop)

extern "C" void __cdecl OtScaleWindowToDialogCoordsDependency_00415380(
    void* dialog,
    unsigned int control_id,
    unsigned int base_unit_x,
    unsigned int base_unit_y);

extern "C" void __cdecl OtResizeControlToBitmapDependency_00415380(
    void* dialog,
    unsigned int control_id,
    int width,
    int height);

#pragma optimize("s", off)
#pragma optimize("t", on)

int PositionedBitmapDescriptor_00415380::
OtLoadPositionedBitmapDescriptorDependency_00415380(
    void*,
    unsigned int)
{
    return 1;
}

HuntDialogState_00415380_SetupWip::HuntDialogState_00415380_SetupWip()
{
}

void __cdecl OtScaleWindowToDialogCoordsDependency_00415380(
    void*,
    unsigned int,
    unsigned int,
    unsigned int)
{
}

void __cdecl OtResizeControlToBitmapDependency_00415380(
    void*,
    unsigned int,
    int,
    int)
{
}

extern "C" void __cdecl OtSetupInitHuntDialog_00015380_20260605_Wip(
    void* dialog)
{
    register unsigned int base_unit_x;
    register unsigned int base_unit_y;
    void* old_cursor;
    Rect_00415380 client_rect;
    int dialog_x;
    int dialog_y;
    HuntDialogState_00415380_SetupWip* allocated_state;
    HuntDialogState_00415380_SetupWip* state;
    register GetDialogBaseUnitsProc_00415380 get_dialog_base_units;

    old_cursor = SetCursor(LoadCursorA(0, (const char*)0x7f02));
    base_unit_x = 0;

    GetClientRect(GetParent(dialog), &client_rect);

    get_dialog_base_units = PTR_GetDialogBaseUnits_00415380;
    base_unit_x = (unsigned short)get_dialog_base_units();
    base_unit_y = (unsigned short)(get_dialog_base_units() >> 16);

    dialog_x = client_rect.left + 10;
    dialog_y = client_rect.top + 10;

    SetWindowPos(
        dialog,
        0,
        dialog_x,
        dialog_y,
        client_rect.right - client_rect.left - 20,
        client_rect.bottom - client_rect.top - 20,
        4);

    GetClientRect(dialog, &client_rect);

    OtScaleWindowToDialogCoordsDependency_00415380(
        dialog,
        0x900,
        base_unit_x,
        base_unit_y);
    OtScaleWindowToDialogCoordsDependency_00415380(
        dialog,
        0x901,
        base_unit_x,
        base_unit_y);

    allocated_state = new HuntDialogState_00415380_SetupWip;
    state = allocated_state;

    if (state == 0) {
        MessageBoxA(
            GetParent(dialog),
            g_huntSetupAllocMessage_00415380,
            g_huntSetupCaption_00415380,
            0);
        PostQuitMessage(0);
        return;
    }

    state->next_button.OtLoadPositionedBitmapDescriptorDependency_00415380(
        g_applicationModule_00415380,
        0x903);
    state->start_button.OtLoadPositionedBitmapDescriptorDependency_00415380(
        g_applicationModule_00415380,
        0x904);
    state->action_button.OtLoadPositionedBitmapDescriptorDependency_00415380(
        g_applicationModule_00415380,
        0x905);
    state->disabled_button.OtLoadPositionedBitmapDescriptorDependency_00415380(
        g_applicationModule_00415380,
        0x906);

    state->paint_ready = 0;
    state->active = 1;
    timeBeginPeriod(15);

    state->dc = GetDC(dialog);
    SelectPalette(state->dc, g_gamePalette_00415380, 0);
    RealizePalette(state->dc);

    state->command_pressed = 0;
    SetWindowLongA(dialog, 8, (long)state);

    OtResizeControlToBitmapDependency_00415380(
        dialog,
        0x900,
        state->next_button.width,
        state->next_button.height);
    OtResizeControlToBitmapDependency_00415380(
        dialog,
        0x901,
        state->action_button.width,
        state->action_button.height);

    SetCursor(old_cursor);
}

#pragma optimize("", on)

#endif
