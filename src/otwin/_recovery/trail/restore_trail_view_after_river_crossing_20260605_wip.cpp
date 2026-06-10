// Isolated recovery candidate for OtRestoreTrailViewAfterRiverCrossing @ 0x0042c180.
//
// Keep this TU disabled by default while the function is not byte-closed so
// adding it does not perturb the normal match-candidate link order.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_RESTORE_TRAIL_VIEW_AFTER_RIVER_CROSSING_20260605_WIP
#define OTWIN_ENABLE_RESTORE_TRAIL_VIEW_AFTER_RIVER_CROSSING_20260605_WIP 0
#endif

#ifndef OTWIN_RESTORE_TRAIL_VIEW_MENU_TAIL_20260605_VARIANT
#define OTWIN_RESTORE_TRAIL_VIEW_MENU_TAIL_20260605_VARIANT 0
#endif

#if OTWIN_ENABLE_RESTORE_TRAIL_VIEW_AFTER_RIVER_CROSSING_20260605_WIP

extern "C" void* DAT_004390bc;
extern "C" short DAT_0043b650_0042c180_20260605 = 0;

extern "C" __declspec(dllimport) void* __stdcall GetDC(void* window);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    void* dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(void* dc);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(
    void* window,
    void* dc);
extern "C" __declspec(dllimport) void* __stdcall GetParent(void* window);
extern "C" __declspec(dllimport) void* __stdcall GetMenu(void* window);
extern "C" __declspec(dllimport) int __stdcall EnableMenuItem(
    void* menu,
    unsigned int item,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall DrawMenuBar(void* window);

typedef void* (__stdcall* GetParentFn_0042c180_20260605)(void*);
typedef void* (__stdcall* GetMenuFn_0042c180_20260605)(void*);
typedef int (__stdcall* EnableMenuItemFn_0042c180_20260605)(
    void*,
    unsigned int,
    unsigned int);

extern "C" int __cdecl OtRunSharedMessageDialog_00401e70_RealCpp(
    void* owner_window,
    const char* message,
    const char* title,
    int flags);

extern "C" void __cdecl OtSmallFn_00430730(void* block);

extern "C" const char g_restoreRiverCrossingBody_0043b70c_20260605[] = "";
extern "C" const char g_restoreRiverCrossingTitle_0043a4c4_20260605[] =
    "River Crossing";
extern "C" const char g_restoreRiverCrossingCaption_0043b89c_20260605[] = "";

#pragma pack(push, 1)
struct RiverCrossingState_0042c180_20260605 {
    void OtStopSfxAndWaveAudioDependency_20260605();
    void OtDestroyRiverCrossingStateDependency_20260605();
};

struct TrailStatusText_0042c180_20260605 {
    void OtUpdateTrailStatusTextDependency_20260605(const char* text);
};

struct TrailTravelScene_0042c180_20260605 {
    void OtRenderTrailTravelSceneDependency_20260605(
        void* dc,
        void* owner,
        unsigned int travelled_distance,
        unsigned int total_distance,
        int overlay_phase,
        int caption_id);
};

struct TrailMapProgressState_0042c180_20260605 {
    void OtResetTrailMapProgressLineDependency_20260605(
        void* map_window,
        void* dc,
        int travel_progress);
};

struct TrailRestoreViewState_0042c180_20260605 {
    char reserved_000[0x78c];
    TrailMapProgressState_0042c180_20260605* progress_meter;
    char reserved_790[0x27c];
    TrailStatusText_0042c180_20260605* diary_text;
    TrailTravelScene_0042c180_20260605* travel_scene;
    RiverCrossingState_0042c180_20260605* river_crossing;
    char reserved_a18[8];
    int river_crossing_mode;
    char reserved_a24[0x0c];
    void* render_owner;
    char reserved_a34[0x14];
    unsigned int travelled_distance;
    unsigned int total_distance;
    char reserved_a50[4];
    int overlay_phase;

    void OtRestoreTrailViewAfterRiverCrossing_20260605_RealCpp(
        void* owner_window);
    void OtSyncTrailActionControlsDependency_20260605(
        void* owner_window,
        int enabled);
    void OtComputeTrailProgressRangeDependency_20260605(
        int* start_progress,
        int* end_progress);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailRestoreViewState_0042c180_20260605::
    OtRestoreTrailViewAfterRiverCrossing_20260605_RealCpp(
        void* owner_window)
{
    int start_progress;
    int end_progress;
    register TrailRestoreViewState_0042c180_20260605* state = this;

    state->river_crossing->OtStopSfxAndWaveAudioDependency_20260605();

    register void* owner = owner_window;
    state->river_crossing_mode = 0;
    state->OtSyncTrailActionControlsDependency_20260605(owner, 1);

    OtRunSharedMessageDialog_00401e70_RealCpp(
        owner,
        g_restoreRiverCrossingBody_0043b70c_20260605,
        g_restoreRiverCrossingTitle_0043a4c4_20260605,
        0);
    state->diary_text->OtUpdateTrailStatusTextDependency_20260605(
        g_restoreRiverCrossingCaption_0043b89c_20260605);

    register RiverCrossingState_0042c180_20260605* crossing =
        state->river_crossing;
    if (crossing != 0) {
        crossing->OtDestroyRiverCrossingStateDependency_20260605();
        OtSmallFn_00430730(crossing);
    }

    state->river_crossing = 0;
    state->OtComputeTrailProgressRangeDependency_20260605(
        &start_progress,
        &end_progress);

    void* dc = GetDC(owner);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    state->travel_scene->OtRenderTrailTravelSceneDependency_20260605(
        dc,
        state->render_owner,
        state->travelled_distance,
        state->total_distance,
        state->overlay_phase,
        DAT_0043b650_0042c180_20260605);

    state->progress_meter->OtResetTrailMapProgressLineDependency_20260605(
        owner,
        dc,
        end_progress);

    ReleaseDC(owner, dc);

#if OTWIN_RESTORE_TRAIL_VIEW_MENU_TAIL_20260605_VARIANT == 1
    register GetMenuFn_0042c180_20260605 get_menu;
    register GetParentFn_0042c180_20260605 get_parent;

    EnableMenuItem(
        (get_menu = GetMenu)((get_parent = GetParent)(owner)),
        0,
        0x400);
    EnableMenuItem(get_menu(get_parent(owner)), 1, 0x400);
    EnableMenuItem(get_menu(get_parent(owner)), 2, 0x400);
    EnableMenuItem(get_menu(get_parent(owner)), 3, 0x400);
    DrawMenuBar(get_parent(owner));
#elif OTWIN_RESTORE_TRAIL_VIEW_MENU_TAIL_20260605_VARIANT == 2
    register EnableMenuItemFn_0042c180_20260605 enable_menu_item =
        EnableMenuItem;

    enable_menu_item(GetMenu(GetParent(owner)), 0, 0x400);
    enable_menu_item(GetMenu(GetParent(owner)), 1, 0x400);
    enable_menu_item(GetMenu(GetParent(owner)), 2, 0x400);
    enable_menu_item(GetMenu(GetParent(owner)), 3, 0x400);
    DrawMenuBar(GetParent(owner));
#elif OTWIN_RESTORE_TRAIL_VIEW_MENU_TAIL_20260605_VARIANT == 3
    register GetMenuFn_0042c180_20260605 get_menu = GetMenu;
    register GetParentFn_0042c180_20260605 get_parent = GetParent;

    EnableMenuItem(get_menu(get_parent(owner)), 0, 0x400);
    EnableMenuItem(get_menu(get_parent(owner)), 1, 0x400);
    EnableMenuItem(get_menu(get_parent(owner)), 2, 0x400);
    EnableMenuItem(get_menu(get_parent(owner)), 3, 0x400);
    DrawMenuBar(get_parent(owner));
#elif OTWIN_RESTORE_TRAIL_VIEW_MENU_TAIL_20260605_VARIANT == 4
    register GetParentFn_0042c180_20260605 get_parent;
    register GetMenuFn_0042c180_20260605 get_menu;

    EnableMenuItem(
        (get_menu = GetMenu)((get_parent = GetParent)(owner)),
        0,
        0x400);
    EnableMenuItem(get_menu(get_parent(owner)), 1, 0x400);
    EnableMenuItem(get_menu(get_parent(owner)), 2, 0x400);
    EnableMenuItem(get_menu(get_parent(owner)), 3, 0x400);
    DrawMenuBar(get_parent(owner));
#elif OTWIN_RESTORE_TRAIL_VIEW_MENU_TAIL_20260605_VARIANT == 5
    register GetParentFn_0042c180_20260605 get_parent;

    EnableMenuItem(GetMenu((get_parent = GetParent)(owner)), 0, 0x400);
    EnableMenuItem(GetMenu(get_parent(owner)), 1, 0x400);
    EnableMenuItem(GetMenu(get_parent(owner)), 2, 0x400);
    EnableMenuItem(GetMenu(get_parent(owner)), 3, 0x400);
    DrawMenuBar(get_parent(owner));
#elif OTWIN_RESTORE_TRAIL_VIEW_MENU_TAIL_20260605_VARIANT == 6
    register GetParentFn_0042c180_20260605 get_parent = GetParent;

    EnableMenuItem(GetMenu(get_parent(owner)), 0, 0x400);
    EnableMenuItem(GetMenu(get_parent(owner)), 1, 0x400);
    EnableMenuItem(GetMenu(get_parent(owner)), 2, 0x400);
    EnableMenuItem(GetMenu(get_parent(owner)), 3, 0x400);
    DrawMenuBar(get_parent(owner));
#elif OTWIN_RESTORE_TRAIL_VIEW_MENU_TAIL_20260605_VARIANT == 7
    register TrailRestoreViewState_0042c180_20260605* keep_state = state;

    EnableMenuItem(GetMenu((keep_state, GetParent(owner))), 0, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 1, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 2, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 3, 0x400);
    DrawMenuBar(GetParent(owner));
#else
    EnableMenuItem(GetMenu(GetParent(owner)), 0, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 1, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 2, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 3, 0x400);
    DrawMenuBar(GetParent(owner));
#endif
}

extern "C" void __cdecl OtProbeRestoreTrailViewMenuTailDirect_20260605(
    void* owner_window)
{
    register void* owner = owner_window;

    EnableMenuItem(GetMenu(GetParent(owner)), 0, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 1, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 2, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 3, 0x400);
    DrawMenuBar(GetParent(owner));
}

extern "C" void __cdecl OtProbeRestoreTrailViewMenuTailRegistered_20260605(
    void* owner_window)
{
    register void* owner = owner_window;
    register GetParentFn_0042c180_20260605 get_parent = GetParent;
    register GetMenuFn_0042c180_20260605 get_menu = GetMenu;
    register EnableMenuItemFn_0042c180_20260605 enable_menu_item =
        EnableMenuItem;

    enable_menu_item(get_menu(get_parent(owner)), 0, 0x400);
    enable_menu_item(get_menu(get_parent(owner)), 1, 0x400);
    enable_menu_item(get_menu(get_parent(owner)), 2, 0x400);
    enable_menu_item(get_menu(get_parent(owner)), 3, 0x400);
    DrawMenuBar(get_parent(owner));
}

extern "C" void __cdecl OtProbeRestoreTrailViewMenuTailComma_20260605(
    void* owner_window)
{
    register void* owner = owner_window;
    register GetParentFn_0042c180_20260605 get_parent;

    EnableMenuItem(
        GetMenu(get_parent(owner)),
        (get_parent = GetParent, 0),
        0x400);
    EnableMenuItem(GetMenu(get_parent(owner)), 1, 0x400);
    EnableMenuItem(GetMenu(get_parent(owner)), 2, 0x400);
    EnableMenuItem(GetMenu(get_parent(owner)), 3, 0x400);
    DrawMenuBar(get_parent(owner));
}

void RiverCrossingState_0042c180_20260605::
    OtStopSfxAndWaveAudioDependency_20260605()
{
}

void RiverCrossingState_0042c180_20260605::
    OtDestroyRiverCrossingStateDependency_20260605()
{
}

void TrailStatusText_0042c180_20260605::
    OtUpdateTrailStatusTextDependency_20260605(const char*)
{
}

void TrailRestoreViewState_0042c180_20260605::
    OtSyncTrailActionControlsDependency_20260605(void*, int)
{
}

void TrailRestoreViewState_0042c180_20260605::
    OtComputeTrailProgressRangeDependency_20260605(int*, int*)
{
}

void TrailTravelScene_0042c180_20260605::
    OtRenderTrailTravelSceneDependency_20260605(
        void*,
        void*,
        unsigned int,
        unsigned int,
        int,
        int)
{
}

void TrailMapProgressState_0042c180_20260605::
    OtResetTrailMapProgressLineDependency_20260605(void*, void*, int)
{
}

#pragma optimize("", on)

#endif
