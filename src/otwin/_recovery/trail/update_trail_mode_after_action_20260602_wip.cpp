// Isolated recovery candidates for OtUpdateTrailModeAfterAction.
//
// Keep this TU disabled by default while the function is not byte-closed so
// adding it does not perturb the normal match-candidate link order.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260602_WIP
#define OTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260602_WIP 0
#endif

#if OTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260602_WIP

#pragma pack(push, 1)
struct JourneyState_0042a790_20260602 {
    char reserved_000[0x5a];
    unsigned char route_stop_flags_low;
    unsigned char route_stop_flags_high;
};

struct RouteStop_0042a790_20260602 {
    short route_id;
    short stop_kind;
};

struct TrailModeState_0042a790_20260602 {
    char reserved_000[0xa20];
    int river_mode;

    int OtUpdateTrailModeAfterAction_20260602_RealCpp(void* window);

    void OtRecomputeTrailTravelMetricsDependency_20260602();
    void OtComputeTrailProgressRangeDependency_20260602(
        int* progress_start,
        int* progress_end);
    int OtValidateTrailContinueRequestDependency_20260602(void* window);
    int OtResolveActiveTrailOverlayDependency_20260602(void* window);
    void OtRunRiverCrossingDecisionFlowDependency_20260602(void* window);
    void OtResetTrailActionStateDependency_20260602(void* window);
    void OtResumeTrailTravelViewDependency_20260602(
        void* window,
        int continue_state,
        int progress_end);
    void OtRefreshTrailStatusPanelDependency_20260602(void* window);
};
#pragma pack(pop)

extern "C" int g_riverTravelMode_0042a790;
extern "C" int g_runtimeFeatureFlag_0042a790;
extern "C" int g_midiEnabled_0042a790;
extern "C" JourneyState_0042a790_20260602* volatile g_journeyState;
extern "C" RouteStop_0042a790_20260602* g_currentTrailStop_0042a790;

extern "C" void __cdecl OtCloseMidiAudioDeviceDependency_20260602();
extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_20260602();

#pragma optimize("s", off)
#pragma optimize("t", on)

int TrailModeState_0042a790_20260602::
    OtUpdateTrailModeAfterAction_20260602_RealCpp(void* window)
{
    register TrailModeState_0042a790_20260602* state = this;
    int progress_end;
    int progress_start;

    if (g_riverTravelMode_0042a790 == 0 || g_midiEnabled_0042a790 == 0) {
audio_gate:
        if (g_runtimeFeatureFlag_0042a790 == 0) {
            OtCloseMidiAudioDeviceDependency_20260602();
        }
    } else {
        OtCloseWaveAudioDeviceDependency_20260602();
        if (g_runtimeFeatureFlag_0042a790 == 0) {
            OtCloseMidiAudioDeviceDependency_20260602();
            goto audio_gate;
        }
    }

    state->OtRecomputeTrailTravelMetricsDependency_20260602();
    state->OtComputeTrailProgressRangeDependency_20260602(
        &progress_start,
        &progress_end);
    register int owner_window = (int)window;
    register int continue_state =
        state->OtValidateTrailContinueRequestDependency_20260602(
            (void*)owner_window);

    if (*(volatile int*)&g_riverTravelMode_0042a790 == 0) {
        goto resolve_overlay;
    }

    if ((g_journeyState->route_stop_flags_low & 0x10) != 0) {
        state->OtResetTrailActionStateDependency_20260602((void*)owner_window);
        goto post_river_mode;
    }

    if (*(volatile int*)&g_riverTravelMode_0042a790 == 0) {
        goto post_river_mode;
    }

    if (g_currentTrailStop_0042a790->stop_kind != 1 ||
        *(short*)&g_journeyState->route_stop_flags_low != 0) {
        goto resolve_overlay;
    }

    state->OtRunRiverCrossingDecisionFlowDependency_20260602(
        (void*)owner_window);
    goto post_river_mode;

resolve_overlay:
    if (g_riverTravelMode_0042a790 != 0) {
        if (state->OtResolveActiveTrailOverlayDependency_20260602(
                (void*)owner_window) == 100) {
            return 100;
        }
        goto post_river_mode;
    }

post_river_mode:
    if (g_riverTravelMode_0042a790 != 0) {
        goto refresh_status;
    }

    if (state->river_mode != 2 && state->river_mode != 1) {
        state->OtResumeTrailTravelViewDependency_20260602(
            (void*)owner_window,
            continue_state,
            progress_end);
    }

refresh_status:
    state->OtRefreshTrailStatusPanelDependency_20260602((void*)owner_window);
    return 0;
}

extern "C" void __cdecl OtCloseMidiAudioDeviceDependency_20260602()
{
}

extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_20260602()
{
}

void TrailModeState_0042a790_20260602::
    OtRecomputeTrailTravelMetricsDependency_20260602()
{
}

void TrailModeState_0042a790_20260602::
    OtComputeTrailProgressRangeDependency_20260602(int*, int*)
{
}

int TrailModeState_0042a790_20260602::
    OtValidateTrailContinueRequestDependency_20260602(void*)
{
    return 0;
}

int TrailModeState_0042a790_20260602::
    OtResolveActiveTrailOverlayDependency_20260602(void*)
{
    return 0;
}

void TrailModeState_0042a790_20260602::
    OtRunRiverCrossingDecisionFlowDependency_20260602(void*)
{
}

void TrailModeState_0042a790_20260602::
    OtResetTrailActionStateDependency_20260602(void*)
{
}

void TrailModeState_0042a790_20260602::
    OtResumeTrailTravelViewDependency_20260602(void*, int, int)
{
}

void TrailModeState_0042a790_20260602::
    OtRefreshTrailStatusPanelDependency_20260602(void*)
{
}

#pragma optimize("", on)

#endif
