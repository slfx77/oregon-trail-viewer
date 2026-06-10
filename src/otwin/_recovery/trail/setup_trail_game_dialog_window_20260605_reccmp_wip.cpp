// 2026-06-05 isolated reccmp WIP for
// OtSetupTrailGameDialogWindow @ 0x0042ee60.
//
// Default-disabled. Enable with:
//   /DOTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260605_RECCMP_WIP
#define OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0042ee60_20260605;

#pragma pack(push, 1)
struct Rect_0042ee60_20260605 {
    int left;
    int top;
    int right;
    int bottom;
};

struct TrailGameDialogState_0042ee60_20260605 {
    char bytes[0x0a58];

    static void* __cdecl operator new(unsigned int bytes);

    TrailGameDialogState_0042ee60_20260605();
};

struct DialogUnitWidthSlot_0042ee60_20260605 {
    int value;
};
#pragma pack(pop)

typedef unsigned int (__stdcall *GetDialogBaseUnitsFn_0042ee60_20260605)();

extern "C" __declspec(dllimport) HWND_0042ee60_20260605 __stdcall GetParent(
    HWND_0042ee60_20260605 window);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    HWND_0042ee60_20260605 window,
    Rect_0042ee60_20260605* rect);
extern "C" __declspec(dllimport) unsigned int __stdcall GetDialogBaseUnits();
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    HWND_0042ee60_20260605 window,
    HWND_0042ee60_20260605 insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    HWND_0042ee60_20260605 window,
    const char* text,
    const char* caption,
    unsigned int type);

extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int bytes);
extern "C" int __cdecl OtConstructTrailGameDialogState_0002efa0_Wip(
    TrailGameDialogState_0042ee60_20260605* state);
extern "C" void __cdecl OtInitTrailGameDialog_0002c2e0_Wip(
    void* module,
    HWND_0042ee60_20260605 dialog);
extern "C" void __cdecl OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
    HWND_0042ee60_20260605 dialog,
    int control_id,
    int dialog_unit_width,
    int dialog_unit_height);
void __cdecl operator delete(void* block);

extern "C" TrailGameDialogState_0042ee60_20260605*
    g_trailGameDialogState_0042ee60_20260605 = 0;
extern "C" void* g_appInstance;
extern "C" const char g_setupTrailGameDialogAllocFailText_0042ee60_20260605[] =
    "Can't allocate space for travel controls";
extern "C" const char g_setupTrailGameDialogCaption_0042ee60_20260605[] = "";

#pragma optimize("s", off)
#pragma optimize("t", on)

void* __cdecl TrailGameDialogState_0042ee60_20260605::operator new(
    unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

TrailGameDialogState_0042ee60_20260605::
    TrailGameDialogState_0042ee60_20260605()
{
    OtConstructTrailGameDialogState_0002efa0_Wip(this);
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowBestPrefix_20260605_ReccmpWip(
    HWND_0042ee60_20260605 dialog)
{
    Rect_0042ee60_20260605 client_rect;
    DialogUnitWidthSlot_0042ee60_20260605 dialog_unit_width;
    register HWND_0042ee60_20260605 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260605 get_dialog_base_units =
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

    register TrailGameDialogState_0042ee60_20260605* state =
        new TrailGameDialogState_0042ee60_20260605;
    g_trailGameDialogState_0042ee60_20260605 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260605,
            g_setupTrailGameDialogCaption_0042ee60_20260605,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowPlainState_20260605_ReccmpWip(
    HWND_0042ee60_20260605 dialog)
{
    Rect_0042ee60_20260605 client_rect;
    DialogUnitWidthSlot_0042ee60_20260605 dialog_unit_width;
    register HWND_0042ee60_20260605 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260605 get_dialog_base_units =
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

    TrailGameDialogState_0042ee60_20260605* state =
        new TrailGameDialogState_0042ee60_20260605;
    g_trailGameDialogState_0042ee60_20260605 = state;

    if (state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260605,
            g_setupTrailGameDialogCaption_0042ee60_20260605,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowRegisterResult_20260605_ReccmpWip(
    HWND_0042ee60_20260605 dialog)
{
    Rect_0042ee60_20260605 client_rect;
    DialogUnitWidthSlot_0042ee60_20260605 dialog_unit_width;
    register HWND_0042ee60_20260605 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260605 get_dialog_base_units =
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

    register TrailGameDialogState_0042ee60_20260605* initialized_state = 0;
    initialized_state = new TrailGameDialogState_0042ee60_20260605;
    g_trailGameDialogState_0042ee60_20260605 = initialized_state;

    if (initialized_state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260605,
            g_setupTrailGameDialogCaption_0042ee60_20260605,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowRegisterCopy_20260605_ReccmpWip(
    HWND_0042ee60_20260605 dialog)
{
    Rect_0042ee60_20260605 client_rect;
    DialogUnitWidthSlot_0042ee60_20260605 dialog_unit_width;
    register HWND_0042ee60_20260605 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260605 get_dialog_base_units =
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

    register TrailGameDialogState_0042ee60_20260605* allocated_state =
        new TrailGameDialogState_0042ee60_20260605;
    register TrailGameDialogState_0042ee60_20260605* initialized_state =
        allocated_state;
    g_trailGameDialogState_0042ee60_20260605 = initialized_state;

    if (initialized_state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260605,
            g_setupTrailGameDialogCaption_0042ee60_20260605,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowZeroInitResult_20260605_ReccmpWip(
    HWND_0042ee60_20260605 dialog)
{
    Rect_0042ee60_20260605 client_rect;
    DialogUnitWidthSlot_0042ee60_20260605 dialog_unit_width;
    register HWND_0042ee60_20260605 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260605 get_dialog_base_units =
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

    TrailGameDialogState_0042ee60_20260605* initialized_state = 0;
    initialized_state = new TrailGameDialogState_0042ee60_20260605;
    g_trailGameDialogState_0042ee60_20260605 = initialized_state;

    if (initialized_state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260605,
            g_setupTrailGameDialogCaption_0042ee60_20260605,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowIntResult_20260605_ReccmpWip(
    HWND_0042ee60_20260605 dialog)
{
    Rect_0042ee60_20260605 client_rect;
    DialogUnitWidthSlot_0042ee60_20260605 dialog_unit_width;
    register HWND_0042ee60_20260605 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260605 get_dialog_base_units =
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

    TrailGameDialogState_0042ee60_20260605* state =
        new TrailGameDialogState_0042ee60_20260605;
    int initialized_state = reinterpret_cast<int>(state);
    g_trailGameDialogState_0042ee60_20260605 =
        reinterpret_cast<TrailGameDialogState_0042ee60_20260605*>(
            initialized_state);

    if (initialized_state == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260605,
            g_setupTrailGameDialogCaption_0042ee60_20260605,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

extern "C" void __cdecl
OtSetupTrailGameDialogWindowStoreExpression_20260605_ReccmpWip(
    HWND_0042ee60_20260605 dialog)
{
    Rect_0042ee60_20260605 client_rect;
    DialogUnitWidthSlot_0042ee60_20260605 dialog_unit_width;
    register HWND_0042ee60_20260605 owner_dialog = dialog;
    register int control_id;

    GetClientRect(GetParent(owner_dialog), &client_rect);

    register GetDialogBaseUnitsFn_0042ee60_20260605 get_dialog_base_units =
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

    if ((g_trailGameDialogState_0042ee60_20260605 =
             new TrailGameDialogState_0042ee60_20260605) == 0) {
        MessageBoxA(
            owner_dialog,
            g_setupTrailGameDialogAllocFailText_0042ee60_20260605,
            g_setupTrailGameDialogCaption_0042ee60_20260605,
            0);
    } else {
        OtInitTrailGameDialog_0002c2e0_Wip(g_appInstance, owner_dialog);
    }
}

#pragma optimize("", on)

#endif
