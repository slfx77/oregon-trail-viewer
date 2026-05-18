// Semantic trail-overlay state-machine trials.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void __cdecl OtStartTrailOverlayDependency_0042dc20_46pct(
    void* owner,
    int first_phase);

#pragma pack(push, 1)
struct TrailOverlayState_0042dc20_46pct {
    char reserved_000[0x0a30];
    unsigned int elapsed_ticks;
    unsigned int phase_interval;
    char reserved_a38[0x1c];
    int overlay_phase;

    void OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(void* owner);
    int OtAdvanceTrailOverlayStartPhaseAlt1_0042dc20_46pct(void* owner);
    int OtAdvanceTrailOverlayStartPhaseAlt2_0042dc20_46pct(void* owner);
    int OtAdvanceTrailOverlayStartPhaseAlt3_0042dc20_46pct(void* owner);
    int OtAdvanceTrailOverlayStartPhaseAlt4_0042dc20_46pct(void* owner);
};

struct TrailOverlayStartState_0042dc20 {
    char reserved_000[0x0788];
    struct LabeledBitmapDisplayDependency_0042de80* trail_stop_display;
    char reserved_78c[0x0290];
    int stop_scene_audio_enabled;
    char reserved_a20[4];
    int stop_transition_pause_pending;
    char reserved_a28[4];
    int trail_animation_active;
    unsigned int elapsed_ticks;
    unsigned int start_phase_interval;
    unsigned int completion_phase_interval;
    unsigned int flagged_phase_interval;
    unsigned int river_phase_interval;
    char reserved_a44[4];
    unsigned int travelled_distance;
    unsigned int total_distance;
    char reserved_a50[4];
    int overlay_phase;

    void OtRefreshTrailStatusPanelDependency_0042dc20(void* owner);
    void OtRefreshTrailTravelViewDependency_0042dc80(void* owner);
    void OtPauseTrailTravelDependency_0042dd40(void* owner);
    void OtRestoreTrailViewAfterRiverCrossingDependency_0042dd40(void* owner);
    int OtAdvanceTrailOverlayStartPhase_RealCpp(void* owner);
    int OtAdvanceTrailOverlayCompletionPhase_RealCpp(void* owner);
    int OtAdvanceRiverCrossingState_RealCpp(void* owner);
    void OtTrailActionGateForwarder_RealCpp(void* owner);
};

struct LabeledBitmapDisplayDependency_0042de80 {
    void OtRefreshTrailStopArtworkDependency_0042d020(void* owner);
    void OtUpdateLabeledBitmapDisplayDependency_0042de80(
        void* bitmap,
        int resource_id,
        int show_label);
};

struct TrailProgressEffectsState_0042dc80 {
    char reserved_000[0x5a];
    short route_stop_flags;

    void OtApplyTravelProgressEffectsDependency_0042dc80(unsigned int progress_percent);
    short OtShouldContinueRiverCrossingDependency_0042dd40();
};

struct TrailOverlayStartState_0042dc20_Old {
    char reserved_000[0x0a30];
    unsigned int elapsed_ticks;
    unsigned int start_phase_interval;
    char reserved_a38[0x1c];
    int overlay_phase;

    void OtRefreshTrailStatusPanelDependency_0042dc20(void* owner);
    int OtAdvanceTrailOverlayStartPhase_RealCpp(void* owner);
};
#pragma pack(pop)

extern "C" TrailProgressEffectsState_0042dc80* g_journeyState;
extern "C" int g_trailProgressStopPending;
extern "C" int g_waveAudioAvailable;
extern "C" int g_waveAudioEnabled;
extern "C" int g_midiPlaybackActive;
extern "C" unsigned int g_wavePlaybackActive;
extern "C" void* (__stdcall *PTR_GetParent_0042dd40)(void* window) = 0;
extern "C" int (__stdcall *PTR_PostMessageA_0042dd40)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam) = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtStartTrailOverlayDependency_0042dc20_46pct(
    void*,
    int)
{
}

void TrailOverlayState_0042dc20_46pct::
    OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(void*)
{
}

extern "C" void __cdecl OtDispatchTrailScenePhaseCallbacksDependency_0042dc20(
    void*,
    int)
{
}

void TrailOverlayStartState_0042dc20::OtRefreshTrailStatusPanelDependency_0042dc20(
    void*)
{
}

void TrailOverlayStartState_0042dc20::OtRefreshTrailTravelViewDependency_0042dc80(
    void*)
{
}

void TrailOverlayStartState_0042dc20::OtPauseTrailTravelDependency_0042dd40(
    void*)
{
}

void TrailOverlayStartState_0042dc20::OtRestoreTrailViewAfterRiverCrossingDependency_0042dd40(
    void*)
{
}

void TrailProgressEffectsState_0042dc80::OtApplyTravelProgressEffectsDependency_0042dc80(
    unsigned int)
{
}

short TrailProgressEffectsState_0042dc80::OtShouldContinueRiverCrossingDependency_0042dd40()
{
    return 0;
}

void LabeledBitmapDisplayDependency_0042de80::OtUpdateLabeledBitmapDisplayDependency_0042de80(
    void*,
    int,
    int)
{
}

void LabeledBitmapDisplayDependency_0042de80::OtRefreshTrailStopArtworkDependency_0042d020(
    void*)
{
}

// Advances the opening phase of the temporary trail overlay sequence.
int TrailOverlayStartState_0042dc20::OtAdvanceTrailOverlayStartPhase_RealCpp(
    void* owner)
{
    register TrailOverlayStartState_0042dc20* state = this;

    if ((state->elapsed_ticks % state->start_phase_interval) == 0) {
        int phase = state->overlay_phase;
        ++phase;
        state->overlay_phase = phase;
        if (phase == 1) {
            OtDispatchTrailScenePhaseCallbacksDependency_0042dc20(owner, phase);
            state->elapsed_ticks = 1;
        }

        state->OtRefreshTrailStatusPanelDependency_0042dc20(owner);
    }

    return 0;
}

// Advances the closing phase and commits the pending travel progress when done.
int TrailOverlayStartState_0042dc20::OtAdvanceTrailOverlayCompletionPhase_RealCpp(
    void* owner)
{
    register TrailOverlayStartState_0042dc20* state = this;

    if ((state->elapsed_ticks % state->completion_phase_interval) == 0) {
        int phase = state->overlay_phase;
        ++phase;
        state->overlay_phase = phase;
        if (phase == 3) {
            OtDispatchTrailScenePhaseCallbacksDependency_0042dc20(owner, phase);
        } else if (phase > 3) {
            g_journeyState->OtApplyTravelProgressEffectsDependency_0042dc80(
                (state->travelled_distance * 100) / state->total_distance);
            state->overlay_phase = 0;
            OtDispatchTrailScenePhaseCallbacksDependency_0042dc20(owner, 0);
            state->travelled_distance = 1;
            state->trail_animation_active = 1;
            state->OtRefreshTrailTravelViewDependency_0042dc80(owner);
        }

        state->elapsed_ticks = 1;
        state->OtRefreshTrailStatusPanelDependency_0042dc20(owner);
    }

    return 0;
}

// Advances the active river-crossing timer and posts completion when finished.
int TrailOverlayStartState_0042dc20::OtAdvanceRiverCrossingState_RealCpp(
    void* owner)
{
    register TrailOverlayStartState_0042dc20* state = this;

    if ((state->elapsed_ticks % state->river_phase_interval) == 0) {
        register void* owner_window = owner;
        state->OtPauseTrailTravelDependency_0042dd40(owner_window);
        state->OtRestoreTrailViewAfterRiverCrossingDependency_0042dd40(owner_window);
        short continue_crossing = g_journeyState->OtShouldContinueRiverCrossingDependency_0042dd40();
        int phase = 0;
        if (continue_crossing == 0) {
            PTR_PostMessageA_0042dd40(PTR_GetParent_0042dd40(owner_window), 0x47d, phase, phase);
            return 0;
        }

        OtDispatchTrailScenePhaseCallbacksDependency_0042dc20(owner_window, phase);
        state->elapsed_ticks = 1;
        state->travelled_distance = 1;
    }

    return 0;
}

// Gates the trail-stop artwork/audio refresh while a trail stop is pending.
void TrailOverlayStartState_0042dc20::OtTrailActionGateForwarder_RealCpp(
    void* owner)
{
    if (g_trailProgressStopPending != 0 &&
        g_waveAudioEnabled != 0 &&
        stop_scene_audio_enabled != 0 &&
        g_journeyState->route_stop_flags == 0 &&
        ((g_waveAudioAvailable != 0 && g_wavePlaybackActive == 0) ||
            (g_waveAudioAvailable == 0 && g_midiPlaybackActive == 0))) {
        trail_stop_display->OtRefreshTrailStopArtworkDependency_0042d020(owner);
    }
}

/**
 * Purpose: advance the trail-overlay startup phase on interval boundaries and
 * dispatch the first-frame setup or follow-up completion phase.
 *
 * Parameters:
 * - owner: window or scene owner forwarded to the overlay phase helper.
 */
int TrailOverlayState_0042dc20_46pct::OtAdvanceTrailOverlayStartPhaseAlt1_0042dc20_46pct(
    void* owner)
{
    register TrailOverlayState_0042dc20_46pct* state = this;

    if ((state->elapsed_ticks % state->phase_interval) == 0) {
        int phase = state->overlay_phase + 1;
        state->overlay_phase = phase;
        if (phase == 1) {
            OtStartTrailOverlayDependency_0042dc20_46pct(owner, phase);
            state->elapsed_ticks = 1;
        } else {
            state->OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(owner);
        }
    }

    return 0;
}

/**
 * Purpose: advance the trail-overlay startup phase on interval boundaries and
 * dispatch the first-frame setup or follow-up completion phase.
 *
 * Parameters:
 * - owner: window or scene owner forwarded to the overlay phase helper.
 */
int TrailOverlayState_0042dc20_46pct::OtAdvanceTrailOverlayStartPhaseAlt2_0042dc20_46pct(
    void* owner)
{
    register TrailOverlayState_0042dc20_46pct* state = this;
    unsigned int remainder = state->elapsed_ticks % state->phase_interval;

    if (remainder == 0) {
        int phase = state->overlay_phase;
        ++phase;
        state->overlay_phase = phase;
        if (phase == 1) {
            OtStartTrailOverlayDependency_0042dc20_46pct(owner, phase);
            state->elapsed_ticks = phase;
        } else {
            state->OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(owner);
        }
    }

    return 0;
}

/**
 * Purpose: advance the trail-overlay startup phase on interval boundaries and
 * dispatch the first-frame setup or follow-up completion phase.
 *
 * Parameters:
 * - owner: window or scene owner forwarded to the overlay phase helper.
 */
int TrailOverlayState_0042dc20_46pct::OtAdvanceTrailOverlayStartPhaseAlt3_0042dc20_46pct(
    void* owner)
{
    register void* overlay_owner = owner;
    register TrailOverlayState_0042dc20_46pct* state = this;

    if ((state->elapsed_ticks % state->phase_interval) == 0) {
        int phase = state->overlay_phase + 1;
        state->overlay_phase = phase;
        if (phase == 1) {
            OtStartTrailOverlayDependency_0042dc20_46pct(overlay_owner, phase);
            state->elapsed_ticks = 1;
        } else {
            state->OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(overlay_owner);
        }
    }

    return 0;
}

#pragma optimize("", on)

/**
 * Purpose: advance the trail-overlay startup phase on interval boundaries and
 * dispatch the first-frame setup or follow-up completion phase.
 *
 * Parameters:
 * - owner: window or scene owner forwarded to the overlay phase helper.
 */
int TrailOverlayState_0042dc20_46pct::OtAdvanceTrailOverlayStartPhaseAlt4_0042dc20_46pct(
    void* owner)
{
    TrailOverlayState_0042dc20_46pct* state = this;

    if ((state->elapsed_ticks % state->phase_interval) == 0) {
        int phase = state->overlay_phase + 1;
        state->overlay_phase = phase;
        if (phase == 1) {
            OtStartTrailOverlayDependency_0042dc20_46pct(owner, phase);
            state->elapsed_ticks = 1;
        } else {
            state->OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(owner);
        }
    }

    return 0;
}

#pragma optimize("s", off)
#pragma optimize("t", on)
