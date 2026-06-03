// Source-only semantic WIP for OtAdvanceTrailAnimationState @ 0x0042d490.
//
// Kept disabled by default so the accepted manifest row and link order remain
// stable. Define OTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260602_WIP for
// local source-shape experiments.

#if defined(OTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260602_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_0002d490 {
    char reserved_000[0x5a];
    unsigned short route_stop_flags;
};

struct JourneyRouteStopFlagsWord_0002d490 {
    char reserved_000[0x5a];
    unsigned short route_stop_flags : 16;
};

struct TrailAnimationState_0002d490 {
    char reserved_000[0x078c];
    void* progress_meter;
    char reserved_790[0x028c];
    int travel_submode;
    int river_crossing_mode;
    char reserved_a24[0x0c];
    unsigned int elapsed_ticks;
    char reserved_a34[0x14];
    unsigned int travelled_distance;
    unsigned int total_distance;
    unsigned int progress_meter_step;
    int overlay_phase;

    void OtComputeTrailProgressRangeDependency_0002d490(
        int* stop_state,
        unsigned int* progress_percent);
    int OtCheckForTrailStopTransitionDependency_0002d490(
        void* owner_window,
        int* stop_state);
    int OtHandleTrailSceneStopDependency_0002d490(void* owner_window);
    int OtAdvanceRiverCrossingStateDependency_0002d490(void* owner_window);
    int OtAdvanceTrailOverlayStartPhaseDependency_0002d490(void* owner_window);
    int OtAdvanceTrailOverlayCompletionPhaseDependency_0002d490(void* owner_window);
    int OtAdvanceTrailFlaggedTransitionPhaseDependency_0002d490(void* owner_window);
    void OtRefreshTrailStatusPanelDependency_0002d490(void* owner_window);

    void OtAdvanceTrailAnimationStateAlt1_20260602_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateAlt2_20260602_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateAlt3_20260602_RealCpp(void* owner_window);
};

struct TrailProgressMeterDependency_0002d490 {
    void OtAdvanceTrailProgressMeterDependency_0002d490(
        void* owner_window,
        unsigned int progress_percent);
};
#pragma pack(pop)

extern "C" int g_trailProgressStopPending;
extern "C" JourneyState_0002d490* g_journeyState;
extern "C" unsigned short* g_activeRouteDescriptor;
extern "C" volatile int g_advanceTrailAnimationStateSink_0002d490 = 0;

extern "C" void __fastcall OtRecomputeTrailTravelMetricsDependency_0002d490(
    TrailAnimationState_0002d490* state);
extern "C" int __fastcall OtCanAdvanceTrailAnimationDependency_0002d490(
    TrailAnimationState_0002d490* state);

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailAnimationState_0002d490::OtComputeTrailProgressRangeDependency_0002d490(
    int* stop_state,
    unsigned int* progress_percent)
{
    *stop_state = 0;
    *progress_percent = 0;
}

int TrailAnimationState_0002d490::OtCheckForTrailStopTransitionDependency_0002d490(
    void*,
    int*)
{
    return 0;
}

int TrailAnimationState_0002d490::OtHandleTrailSceneStopDependency_0002d490(void*)
{
    return 0;
}

int TrailAnimationState_0002d490::OtAdvanceRiverCrossingStateDependency_0002d490(void*)
{
    return 0;
}

int TrailAnimationState_0002d490::OtAdvanceTrailOverlayStartPhaseDependency_0002d490(void*)
{
    return 0;
}

int TrailAnimationState_0002d490::OtAdvanceTrailOverlayCompletionPhaseDependency_0002d490(void*)
{
    return 0;
}

int TrailAnimationState_0002d490::OtAdvanceTrailFlaggedTransitionPhaseDependency_0002d490(void*)
{
    return 0;
}

void TrailAnimationState_0002d490::OtRefreshTrailStatusPanelDependency_0002d490(
    void*)
{
}

void TrailProgressMeterDependency_0002d490::OtAdvanceTrailProgressMeterDependency_0002d490(
    void*,
    unsigned int)
{
    g_advanceTrailAnimationStateSink_0002d490 = 1;
}

extern "C" void __fastcall OtRecomputeTrailTravelMetricsDependency_0002d490(
    TrailAnimationState_0002d490*)
{
}

extern "C" int __fastcall OtCanAdvanceTrailAnimationDependency_0002d490(
    TrailAnimationState_0002d490* state)
{
    if (g_trailProgressStopPending == 0 &&
        g_journeyState->route_stop_flags == 0 &&
        state->river_crossing_mode != 2 &&
        state->travel_submode != 1 &&
        state->travelled_distance < state->total_distance) {
        return 1;
    }

    return 0;
}

// Advances the trail timer state: recompute movement bounds, dispatch the
// active trail/river submode, update tick counters, and refresh HUD/progress.
void TrailAnimationState_0002d490::OtAdvanceTrailAnimationStateAlt1_20260602_RealCpp(
    void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490* state = this;
    register void* window;
    int can_advance;
    unsigned int travelled;

    OtRecomputeTrailTravelMetricsDependency_0002d490(state);
    state->OtComputeTrailProgressRangeDependency_0002d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0) {
        int river_mode = state->river_crossing_mode;
        if (river_mode != 2 &&
            river_mode != 1 &&
            state->travelled_distance < state->total_distance) {
            window = owner_window;
            state->OtCheckForTrailStopTransitionDependency_0002d490(
                window,
                &stop_state);
        } else {
            window = owner_window;
        }
    } else {
        window = owner_window;
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_0002d490(window);
        } else {
            register unsigned short route_flags =
                ((JourneyRouteStopFlagsWord_0002d490*)g_journeyState)->
                    route_stop_flags;
            if ((route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_0002d490(
                        window);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_0002d490(
                        window);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_0002d490(
                    window);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_0002d490(window);
    }

    can_advance = OtCanAdvanceTrailAnimationDependency_0002d490(state);
    if (can_advance != 0) {
        travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_0002d490(window);
        }
    }

    ++state->elapsed_ticks;

    can_advance = OtCanAdvanceTrailAnimationDependency_0002d490(state);
    if (can_advance != 0 && state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_0002d490(
                window,
                progress_percent);
    }
}

// Same semantics as Alt1, but keeps the first gating expression close to the
// Ghidra short-circuit form.
void TrailAnimationState_0002d490::OtAdvanceTrailAnimationStateAlt2_20260602_RealCpp(
    void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490* state = this;
    register void* window = owner_window;

    OtRecomputeTrailTravelMetricsDependency_0002d490(state);
    state->OtComputeTrailProgressRangeDependency_0002d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_0002d490(
            window,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_0002d490(window);
        } else {
            register unsigned short route_flags =
                ((JourneyRouteStopFlagsWord_0002d490*)g_journeyState)->
                    route_stop_flags;
            if ((route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_0002d490(
                        window);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_0002d490(
                        window);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_0002d490(
                    window);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_0002d490(window);
    }

    if (OtCanAdvanceTrailAnimationDependency_0002d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_0002d490(window);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_0002d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_0002d490(
                window,
                progress_percent);
    }
}

// Same semantics as Alt2, but asks VC4 to keep the owner window out of a
// register until the first transition helper needs it.
void TrailAnimationState_0002d490::OtAdvanceTrailAnimationStateAlt3_20260602_RealCpp(
    void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490* state = this;

    OtRecomputeTrailTravelMetricsDependency_0002d490(state);
    state->OtComputeTrailProgressRangeDependency_0002d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_0002d490(
            owner_window,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_0002d490(owner_window);
        } else {
            register unsigned short route_flags =
                ((JourneyRouteStopFlagsWord_0002d490*)g_journeyState)->
                    route_stop_flags;
            if ((route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_0002d490(
                        owner_window);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_0002d490(
                        owner_window);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_0002d490(
                    owner_window);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_0002d490(owner_window);
    }

    if (OtCanAdvanceTrailAnimationDependency_0002d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_0002d490(owner_window);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_0002d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_0002d490(
                owner_window,
                progress_percent);
    }
}

#pragma optimize("", on)

#endif
