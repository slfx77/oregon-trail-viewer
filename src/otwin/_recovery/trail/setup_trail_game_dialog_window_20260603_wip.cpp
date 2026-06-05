// 2026-06-03 isolated semantic recovery for
// OtSetupTrailGameDialogWindow @ 0x0042ee60.
//
// Default-disabled. Enable with:
//   /DOTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP=1

#ifndef OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP
#define OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP 0
#endif

#if OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0042ee60_20260603;

#pragma pack(push, 1)
struct Rect_0042ee60_20260603 {
    int left;
    int top;
    int right;
    int bottom;
};

struct TrailGameDialogState_0042ee60_20260603 {
    char bytes[0x0a58];

    static void* __cdecl operator new(unsigned int bytes);

    TrailGameDialogState_0042ee60_20260603();
};

struct TrailGameDialogStateGlobalNew_0042ee60_20260604 {
    char bytes[0x0a58];

    TrailGameDialogStateGlobalNew_0042ee60_20260604();
};

struct DialogUnitWidthSlot_0042ee60_20260603 {
    int value;
};
#pragma pack(pop)

typedef unsigned int (__stdcall *GetDialogBaseUnitsFn_0042ee60_20260603)();

extern "C" __declspec(dllimport) HWND_0042ee60_20260603 __stdcall GetParent(
    HWND_0042ee60_20260603 window);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    HWND_0042ee60_20260603 window,
    Rect_0042ee60_20260603* rect);
extern "C" __declspec(dllimport) unsigned int __stdcall GetDialogBaseUnits();
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    HWND_0042ee60_20260603 window,
    HWND_0042ee60_20260603 insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    HWND_0042ee60_20260603 window,
    const char* text,
    const char* caption,
    unsigned int type);

extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int bytes);
extern "C" int __cdecl OtConstructTrailGameDialogState_0002efa0_Wip(
    TrailGameDialogState_0042ee60_20260603* state);
extern "C" void __cdecl OtInitTrailGameDialog_0002c2e0_Wip(
    void* module,
    HWND_0042ee60_20260603 dialog);
extern "C" void __cdecl OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
    HWND_0042ee60_20260603 dialog,
    int control_id,
    int dialog_unit_width,
    int dialog_unit_height);
void* __cdecl operator new(unsigned int bytes);
void __cdecl operator delete(void* block);

extern "C" TrailGameDialogState_0042ee60_20260603*
    g_trailGameDialogState_0042ee60_20260603 = 0;
extern "C" void* g_appInstance;
extern "C" const char g_setupTrailGameDialogAllocFailText_0042ee60_20260603[] =
    "Can't allocate space for travel controls";
extern "C" const char g_setupTrailGameDialogCaption_0042ee60_20260603[] = "";

#pragma optimize("s", off)
#pragma optimize("t", on)

void* __cdecl TrailGameDialogState_0042ee60_20260603::operator new(
    unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

TrailGameDialogState_0042ee60_20260603::TrailGameDialogState_0042ee60_20260603()
{
    OtConstructTrailGameDialogState_0002efa0_Wip(this);
}

TrailGameDialogStateGlobalNew_0042ee60_20260604::
    TrailGameDialogStateGlobalNew_0042ee60_20260604()
{
    OtConstructTrailGameDialogState_0002efa0_Wip(
        reinterpret_cast<TrailGameDialogState_0042ee60_20260603*>(this));
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowBaseUnitsLocalWidth_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    register HWND_0042ee60_20260603 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int base_units = get_dialog_base_units();
    int dialog_unit_width = static_cast<unsigned short>(base_units);
    base_units = get_dialog_base_units();
    register int dialog_unit_height = static_cast<int>(base_units >> 16);

    SetWindowPos(
        owner_dialog,
        0,
        client_rect.left + 10,
        client_rect.top + 10,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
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

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowExplicitInitResult_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    register HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    int dialog_unit_width = static_cast<unsigned short>(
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

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    register TrailGameDialogState_0042ee60_20260603* initialized_state = state;
    g_trailGameDialogState_0042ee60_20260603 = initialized_state;

    if (initialized_state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowTempsNewExpr_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    register HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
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

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowUnsignedHeight_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    register HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    int dialog_unit_width = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units();
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units >> 16);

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

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlot_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units();
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units >> 16);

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
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowDirectBaseUnits_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    register HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    unsigned int dialog_base_units = GetDialogBaseUnits();
    int dialog_unit_width = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = GetDialogBaseUnits();
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units >> 16);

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

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowOwnerAuto_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    int dialog_unit_width = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units();
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units >> 16);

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

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotRegisterWindow_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units();
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units >> 16);

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    int control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotLateHeight_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units() >> 16;

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units);

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    int control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotLateHeightRegisterControl_20260604_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units() >> 16;

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units);

    control_id = 0x1068;

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotLateHeightRegisterControlPost_20260604_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units() >> 16;

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units);

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotLateHeightPlainState_20260604_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units() >> 16;

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units);

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotLateHeightZeroState_20260604_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units() >> 16;

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units);

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    TrailGameDialogState_0042ee60_20260603* state = 0;
    state = new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotLateHeightGlobalNewZeroState_20260604_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units() >> 16;

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units);

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    TrailGameDialogStateGlobalNew_0042ee60_20260604* state = 0;
    state = new TrailGameDialogStateGlobalNew_0042ee60_20260604;
    g_trailGameDialogState_0042ee60_20260603 =
        reinterpret_cast<TrailGameDialogState_0042ee60_20260603*>(state);

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotLateHeightPlainInitState_20260604_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units() >> 16;

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units);

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    TrailGameDialogState_0042ee60_20260603* initialized_state = state;
    g_trailGameDialogState_0042ee60_20260603 = initialized_state;

    if (initialized_state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotLateHeightZeroInitState_20260604_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units() >> 16;

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units);

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    TrailGameDialogState_0042ee60_20260603* initialized_state = 0;
    initialized_state = new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = initialized_state;

    if (initialized_state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotLateHeightIntResult_20260604_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units() >> 16;

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units);

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    int initialized_state = reinterpret_cast<int>(state);
    g_trailGameDialogState_0042ee60_20260603 =
        reinterpret_cast<TrailGameDialogState_0042ee60_20260603*>(
            initialized_state);

    if (initialized_state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotLateHeightZeroIntResult_20260604_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units() >> 16;

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units);

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    int initialized_state = 0;
    initialized_state = reinterpret_cast<int>(
        new TrailGameDialogState_0042ee60_20260603);
    g_trailGameDialogState_0042ee60_20260603 =
        reinterpret_cast<TrailGameDialogState_0042ee60_20260603*>(
            initialized_state);

    if (initialized_state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotLateHeightGlobalStoreExpr_20260604_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units() >> 16;

    register int window_x = client_rect.left + 10;
    register int window_y = client_rect.top + 10;
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units);

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    if ((g_trailGameDialogState_0042ee60_20260603 =
             new TrailGameDialogState_0042ee60_20260603) == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotExpressions_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units();
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units >> 16);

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
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotPositionTemps_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units();
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units >> 16);

    int window_x = client_rect.left + 10;
    int window_y = client_rect.top + 10;

    SetWindowPos(
        owner_dialog,
        0,
        window_x,
        window_y,
        (client_rect.right - client_rect.left) - 20,
        (client_rect.bottom - client_rect.top) - 20,
        4);

    GetClientRect(owner_dialog, &client_rect);

    int control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowWidthSlotSizeTemps_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    DialogUnitWidthSlot_0042ee60_20260603 dialog_unit_width;
    register HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    unsigned int dialog_base_units = get_dialog_base_units();
    dialog_unit_width.value = static_cast<unsigned short>(dialog_base_units);
    dialog_base_units = get_dialog_base_units();
    register int dialog_unit_height =
        static_cast<unsigned short>(dialog_base_units >> 16);

    int window_cx = (client_rect.right - client_rect.left) - 20;
    int window_cy = (client_rect.bottom - client_rect.top) - 20;

    SetWindowPos(
        owner_dialog,
        0,
        client_rect.left + 10,
        client_rect.top + 10,
        window_cx,
        window_cy,
        4);

    GetClientRect(owner_dialog, &client_rect);

    int control_id = 0x1068;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x107b);

    control_id = 0x0fd2;
    do {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            owner_dialog,
            control_id,
            dialog_unit_width.value,
            dialog_unit_height);
        ++control_id;
    } while (control_id <= 0x0fe1);

    register TrailGameDialogState_0042ee60_20260603* state =
        new TrailGameDialogState_0042ee60_20260603;
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowManualConstruct_20260603_Wip(
    HWND_0042ee60_20260603 dialog)
{
    Rect_0042ee60_20260603 client_rect;
    register HWND_0042ee60_20260603 owner_dialog = dialog;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260603 get_dialog_base_units =
        GetDialogBaseUnits;
    int dialog_unit_width = static_cast<unsigned short>(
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

    TrailGameDialogState_0042ee60_20260603* state =
        static_cast<TrailGameDialogState_0042ee60_20260603*>(
            OtAllocateNewBlock_RealCpp(sizeof(TrailGameDialogState_0042ee60_20260603)));
    if (state != 0) {
        state = reinterpret_cast<TrailGameDialogState_0042ee60_20260603*>(
            OtConstructTrailGameDialogState_0002efa0_Wip(state));
    }
    g_trailGameDialogState_0042ee60_20260603 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260603,
            g_setupTrailGameDialogCaption_0042ee60_20260603,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

#pragma optimize("", on)

#endif
