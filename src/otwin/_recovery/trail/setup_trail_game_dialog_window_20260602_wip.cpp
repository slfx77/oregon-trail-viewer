// 2026-06-02 isolated semantic recovery for
// OtSetupTrailGameDialogWindow @ 0x0042ee60.
//
// Default-disabled so the accepted manifest row remains owned by
// src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp until this closes.

#ifndef OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260602_WIP
#define OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260602_WIP 0
#endif

#if OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260602_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0042ee60;

#pragma pack(push, 1)
struct Rect_0042ee60 {
    int left;
    int top;
    int right;
    int bottom;
};

struct TrailGameDialogState_0042ee60 {
    char bytes[0x0a58];

    static void* __cdecl operator new(unsigned int bytes);

    TrailGameDialogState_0042ee60();
};
#pragma pack(pop)

typedef unsigned int (__stdcall *GetDialogBaseUnitsFn_0042ee60)();

extern "C" __declspec(dllimport) HWND_0042ee60 __stdcall GetParent(
    HWND_0042ee60 window);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    HWND_0042ee60 window,
    Rect_0042ee60* rect);
extern "C" __declspec(dllimport) unsigned int __stdcall GetDialogBaseUnits();
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    HWND_0042ee60 window,
    HWND_0042ee60 insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    HWND_0042ee60 window,
    const char* text,
    const char* caption,
    unsigned int type);

extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int bytes);
extern "C" int __cdecl OtConstructTrailGameDialogState_0002efa0_Wip(
    TrailGameDialogState_0042ee60* state);
extern "C" int __cdecl OtInitTrailGameDialog_0002c2e0_Wip(
    void* module,
    HWND_0042ee60 dialog);
extern "C" void __cdecl OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
    HWND_0042ee60 dialog,
    int control_id,
    int dialog_unit_width,
    int dialog_unit_height);
void __cdecl operator delete(void* block);

extern "C" TrailGameDialogState_0042ee60*
    g_trailGameDialogState_0042ee60_20260602 = 0;
extern "C" void* g_appInstance;
extern "C" const char g_setupTrailGameDialogAllocFailText_0042ee60[] =
    "Can't allocate space for travel controls";
extern "C" const char g_setupTrailGameDialogCaption_0042ee60[] = "";

#pragma optimize("s", off)
#pragma optimize("t", on)

void* __cdecl TrailGameDialogState_0042ee60::operator new(unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

TrailGameDialogState_0042ee60::TrailGameDialogState_0042ee60()
{
    OtConstructTrailGameDialogState_0002efa0_Wip(this);
}

extern "C" void __cdecl OtSetupTrailGameDialogWindowNewExpr_20260602_Wip(
    HWND_0042ee60 dialog)
{
    Rect_0042ee60 client_rect;
    register HWND_0042ee60 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60 get_dialog_base_units =
        GetDialogBaseUnits;
    int dialog_unit_width = static_cast<unsigned short>(
        get_dialog_base_units());
    int dialog_unit_height = static_cast<int>(
        get_dialog_base_units() >> 16);

    SetWindowPos(
        owner_dialog,
        0,
        client_rect.left + 10,
        client_rect.top + 10,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    int control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60* state =
        new TrailGameDialogState_0042ee60;
    g_trailGameDialogState_0042ee60_20260602 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60,
            g_setupTrailGameDialogCaption_0042ee60,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl OtSetupTrailGameDialogWindowTempsNewExpr_20260602_Wip(
    HWND_0042ee60 dialog)
{
    Rect_0042ee60 client_rect;
    register HWND_0042ee60 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    int dialog_unit_width = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units();
    register int dialog_unit_height = static_cast<int>(dialog_base_units >> 16);

    int window_x = client_rect.left + 10;
    int window_y = client_rect.top + 10;
    int window_cx = (client_rect.right - client_rect.left) - 20;
    int window_cy = (client_rect.bottom - client_rect.top) - 20;

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        window_cx,
        window_cy,
        4);

    GetClientRect(owner_dialog, &client_rect);

    int control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60* state =
        new TrailGameDialogState_0042ee60;
    g_trailGameDialogState_0042ee60_20260602 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60,
            g_setupTrailGameDialogCaption_0042ee60,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowVolatileWidthNewExpr_20260602_Wip(
    HWND_0042ee60 dialog)
{
    Rect_0042ee60 client_rect;
    register HWND_0042ee60 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60 get_dialog_base_units =
        GetDialogBaseUnits;
    volatile int dialog_unit_width = static_cast<unsigned short>(
        get_dialog_base_units());
    register int dialog_unit_height = static_cast<int>(
        get_dialog_base_units() >> 16);

    SetWindowPos(
        owner_dialog,
        0,
        client_rect.left + 10,
        client_rect.top + 10,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    int control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60* state =
        new TrailGameDialogState_0042ee60;
    g_trailGameDialogState_0042ee60_20260602 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60,
            g_setupTrailGameDialogCaption_0042ee60,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowEarlyCounterNewExpr_20260602_Wip(
    HWND_0042ee60 dialog)
{
    Rect_0042ee60 client_rect;
    register HWND_0042ee60 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    int dialog_unit_width = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units();
    register int dialog_unit_height = static_cast<int>(dialog_base_units >> 16);

    int window_x = client_rect.left + 10;
    int window_y = client_rect.top + 10;
    int window_cx = (client_rect.right - client_rect.left) - 20;
    int window_cy = (client_rect.bottom - client_rect.top) - 20;

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        window_cx,
        window_cy,
        4);

    GetClientRect(owner_dialog, &client_rect);

    control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60* state =
        new TrailGameDialogState_0042ee60;
    g_trailGameDialogState_0042ee60_20260602 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60,
            g_setupTrailGameDialogCaption_0042ee60,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl OtSetupTrailGameDialogWindowManualCtor_20260602_Wip(
    HWND_0042ee60 dialog)
{
    Rect_0042ee60 client_rect;
    register HWND_0042ee60 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60 get_dialog_base_units =
        GetDialogBaseUnits;
    int dialog_unit_width = static_cast<unsigned short>(
        get_dialog_base_units());
    int dialog_unit_height = static_cast<int>(
        get_dialog_base_units() >> 16);

    SetWindowPos(
        owner_dialog,
        0,
        client_rect.left + 10,
        client_rect.top + 10,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    int control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60* state =
        static_cast<TrailGameDialogState_0042ee60*>(
            OtAllocateNewBlock_RealCpp(sizeof(TrailGameDialogState_0042ee60)));
    if (state != 0) {
        OtConstructTrailGameDialogState_0002efa0_Wip(state);
    }
    g_trailGameDialogState_0042ee60_20260602 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60,
            g_setupTrailGameDialogCaption_0042ee60,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

#pragma optimize("", on)

#endif
