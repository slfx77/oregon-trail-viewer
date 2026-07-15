// Isolated source-shape candidate for
// OtAdvanceTrailFlaggedTransitionPhase @ Oregon32.exe RVA 0x0002de80.
//
// This is the manifest-selected byte-closed candidate. Define the macro to 0
// only for local link-order experiments.

#ifndef OTWIN_ENABLE_ADVANCE_TRAIL_FLAGGED_TRANSITION_PHASE_20260602
#define OTWIN_ENABLE_ADVANCE_TRAIL_FLAGGED_TRANSITION_PHASE_20260602 1
#endif

#if OTWIN_ENABLE_ADVANCE_TRAIL_FLAGGED_TRANSITION_PHASE_20260602

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct LabeledBitmapDisplayDependency_0002de80 {
    void OtUpdateLabeledBitmapDisplayDependency_0002de80(
        void* bitmap,
        unsigned int resource_id,
        int show_label);
};

struct JourneyState_0002de80 {
    char reserved_000[0x5a];
    short route_stop_flags;

    void OtApplyTravelProgressEffectsDependency_0002de80(
        unsigned int progress_percent);
};

struct TrailFlaggedTransitionState_0002de80 {
    char reserved_000[0x0788];
    LabeledBitmapDisplayDependency_0002de80* trail_stop_display;
    char reserved_78c[0x0298];
    int transition_hold;
    char reserved_a28[0x04];
    int special_transition_counter;
    unsigned int trail_tick_counter;
    char reserved_a34[0x08];
    unsigned int transition_tick_divisor;
    char reserved_a40[0x08];
    unsigned int completed_step_ticks;
    unsigned int step_tick_count;
    char reserved_a50[0x04];
    int overlay_phase;

    int OtAdvanceTrailFlaggedTransitionPhase_20260602_RecoveryOracle(
        void* owner_window);
    void OtPauseTrailTravelDependency_0002de80(void* owner_window);
    void OtRefreshTrailTravelViewDependency_0002de80(void* owner_window);
    void OtRefreshTrailStatusPanelDependency_0002de80(void* owner_window);
};
#pragma pack(pop)

extern "C" JourneyState_0002de80* g_journeyState;
extern "C" unsigned short* g_currentTrailStop_0042a790;
extern "C" int g_riverTravelMode_0042a790;
extern "C" int g_runtimeFeatureFlag_0042a790;
extern "C" int g_midiEnabled_0042a790;
extern "C" int g_activeTrailScene_0042a790;

extern "C" void __cdecl OtDispatchTrailScenePhaseCallbacksDependency_0002de80(
    void* owner_window,
    int phase);
extern "C" void* __fastcall OtSelectRouteLocationBitmapResourceIdDependency_0002de80(
    unsigned short* route);
extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_0002de80();
extern "C" void __cdecl OtPlayMidiAudioDependency_0002de80(int mode);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtDispatchTrailScenePhaseCallbacksDependency_0002de80(
    void*,
    int)
{
}

extern "C" void* __fastcall OtSelectRouteLocationBitmapResourceIdDependency_0002de80(
    unsigned short*)
{
    return 0;
}

extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_0002de80()
{
}

extern "C" void __cdecl OtPlayMidiAudioDependency_0002de80(int)
{
}

void JourneyState_0002de80::OtApplyTravelProgressEffectsDependency_0002de80(
    unsigned int)
{
}

void LabeledBitmapDisplayDependency_0002de80::
    OtUpdateLabeledBitmapDisplayDependency_0002de80(
        void*,
        unsigned int,
        int)
{
}

void TrailFlaggedTransitionState_0002de80::
    OtPauseTrailTravelDependency_0002de80(void*)
{
}

void TrailFlaggedTransitionState_0002de80::
    OtRefreshTrailTravelViewDependency_0002de80(void*)
{
}

void TrailFlaggedTransitionState_0002de80::
    OtRefreshTrailStatusPanelDependency_0002de80(void*)
{
}

// Executes the flagged travel-transition phase before normal overland movement
// resumes.
int TrailFlaggedTransitionState_0002de80::
    OtAdvanceTrailFlaggedTransitionPhase_20260602_RecoveryOracle(
        void* owner_window)
{
    register TrailFlaggedTransitionState_0002de80* state = this;

    if ((state->trail_tick_counter % state->transition_tick_divisor) == 0) {
        register int one = 1;
        register void* window = owner_window;

        OtDispatchTrailScenePhaseCallbacksDependency_0002de80(window, one);
        OtDispatchTrailScenePhaseCallbacksDependency_0002de80(window, 3);
        g_journeyState->OtApplyTravelProgressEffectsDependency_0002de80(
            (state->completed_step_ticks * 100) / state->step_tick_count);
        OtDispatchTrailScenePhaseCallbacksDependency_0002de80(window, 0);

        unsigned int resource_id =
            ((unsigned int)*g_currentTrailStop_0042a790 + 0x0d) << 4;
        state->trail_stop_display->OtUpdateLabeledBitmapDisplayDependency_0002de80(
            OtSelectRouteLocationBitmapResourceIdDependency_0002de80(
                g_currentTrailStop_0042a790),
            resource_id,
            one);

        state->OtRefreshTrailTravelViewDependency_0002de80(window);

        state->trail_tick_counter = one;
        state->completed_step_ticks = one;
        state->special_transition_counter = one;
        state->overlay_phase = one;

        if (g_journeyState->route_stop_flags == 0) {
            if (g_riverTravelMode_0042a790 != 0) {
                state->transition_hold = 0;
                state->OtPauseTrailTravelDependency_0002de80(window);
            } else if (g_runtimeFeatureFlag_0042a790 != 0 &&
                       g_midiEnabled_0042a790 != 0) {
                if (g_activeTrailScene_0042a790 != 0) {
                    OtPlayMidiAudioDependency_0002de80(-1);
                } else {
                    OtCloseWaveAudioDeviceDependency_0002de80();
                    OtPlayMidiAudioDependency_0002de80(0);
                }
            }
        }

        state->OtRefreshTrailStatusPanelDependency_0002de80(window);
    }

    return 0;
}

#pragma optimize("", on)

#endif
