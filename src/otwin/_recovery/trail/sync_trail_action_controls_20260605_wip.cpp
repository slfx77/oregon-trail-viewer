// Source-shaped WIP for OtSyncTrailActionControls @ 0x0042d080.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_SYNC_TRAIL_ACTION_CONTROLS_20260605_WIP
#define OTWIN_ENABLE_SYNC_TRAIL_ACTION_CONTROLS_20260605_WIP 0
#endif

#if OTWIN_ENABLE_SYNC_TRAIL_ACTION_CONTROLS_20260605_WIP

#pragma pack(push, 1)
struct TrailActionJourneyState_20260605 {
    char reserved_000[0x8e];
    short current_terrain;
    short ration_level;
    short pace_level;
};

struct TrailActionRouteDescriptor_20260605 {
    short route_id;
    short stop_kind;
};

struct TrailActionControlState_20260605 {
    char reserved_000[0xa1c];
    int travel_submode;
    int river_crossing_mode;
};
#pragma pack(pop)

typedef void* (__stdcall *GetDlgItemProc_20260605)(void*, int);

extern "C" __declspec(dllimport) void* __stdcall GetDlgItem(void* dialog, int item_id);
extern "C" void __stdcall OtSetControlEnabledState_WorkerPromotion_RealCpp(
    void* control,
    int enabled,
    int repaint);

extern "C" TrailActionJourneyState_20260605* g_journeyState;
extern "C" TrailActionRouteDescriptor_20260605* g_activeRouteDescriptor;
extern "C" int g_trailProgressStopPending;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __fastcall OtSyncTrailActionControls_0002d080_Wip(
    TrailActionControlState_20260605* state,
    void*,
    void* dialog,
    int repaint)
{
    register GetDlgItemProc_20260605 get_dlg_item;
    register void* owner_window;
    int caller_repaint;

    if (state->river_crossing_mode != 2 && state->river_crossing_mode != 1) {
        caller_repaint = repaint;
        owner_window = dialog;
        get_dlg_item = GetDlgItem;

        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fd4),
            1,
            caller_repaint);
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fd6),
            1,
            caller_repaint);
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fd5),
            1,
            caller_repaint);

        if (g_journeyState->ration_level == 0) {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fd7),
                1,
                caller_repaint);
        } else if (g_journeyState->ration_level == 1) {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fd8),
                1,
                caller_repaint);
        } else {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fd9),
                1,
                caller_repaint);
        }

        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fdc),
            1,
            caller_repaint);
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fdb),
            1,
            caller_repaint);
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fdd),
            1,
            caller_repaint);

        if (g_journeyState->pace_level == 0) {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fde),
                1,
                caller_repaint);
        } else if (g_journeyState->pace_level == 1) {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fdf),
                1,
                caller_repaint);
        } else {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fe0),
                1,
                caller_repaint);
        }
    } else {
        caller_repaint = repaint;
        owner_window = dialog;
        get_dlg_item = GetDlgItem;

        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fd4),
            0,
            caller_repaint);
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fd6),
            0,
            caller_repaint);
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fd5),
            0,
            caller_repaint);

        if (g_journeyState->ration_level == 0) {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fd7),
                0,
                caller_repaint);
        } else if (g_journeyState->ration_level == 1) {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fd8),
                0,
                caller_repaint);
        } else {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fd9),
                0,
                caller_repaint);
        }

        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fdc),
            0,
            caller_repaint);
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fdb),
            0,
            caller_repaint);
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fdd),
            0,
            caller_repaint);

        if (g_journeyState->pace_level == 0) {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fde),
                0,
                caller_repaint);
        } else if (g_journeyState->pace_level == 1) {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fdf),
                0,
                caller_repaint);
        } else {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fe0),
                0,
                caller_repaint);
        }
    }

    if (state->river_crossing_mode != 2 && state->river_crossing_mode != 1) {
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fe1),
            1,
            caller_repaint);
    } else {
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fe1),
            0,
            caller_repaint);
    }

    if (state->travel_submode == 1 || state->travel_submode == 2) {
        if (g_trailProgressStopPending != 0 &&
            (g_activeRouteDescriptor->stop_kind == 2 ||
             g_journeyState->current_terrain == 0)) {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fda),
                1,
                caller_repaint);
        } else {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fda),
                0,
                caller_repaint);
        }
    } else {
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fda),
            0,
            caller_repaint);
    }

    if (state->river_crossing_mode != 1 && state->river_crossing_mode != 2) {
        if (state->travel_submode == 1) {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fd2),
                1,
                caller_repaint);
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fd3),
                0,
                caller_repaint);
        } else {
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fd2),
                0,
                caller_repaint);
            OtSetControlEnabledState_WorkerPromotion_RealCpp(
                get_dlg_item(owner_window, 0x0fd3),
                1,
                caller_repaint);
        }
    } else {
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fd2),
            0,
            caller_repaint);
        OtSetControlEnabledState_WorkerPromotion_RealCpp(
            get_dlg_item(owner_window, 0x0fd3),
            0,
            caller_repaint);
    }
}

#pragma optimize("", on)

#endif
