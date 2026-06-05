// Source-only semantic WIP for OtAdvanceTrailAnimationState @ 0x0042d490.
//
// Kept disabled by default so the accepted manifest row and link order remain
// stable. Define OTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260603_WIP for
// local source-shape experiments.

#if defined(OTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_0002d490_20260603 {
    char reserved_000[0x5a];
    unsigned short route_stop_flags;
};

struct TrailAnimationState_0002d490_20260603 {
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

    void OtComputeTrailProgressRangeDependency_20260603_2d490(
        int* stop_state,
        unsigned int* progress_percent);
    int OtCheckForTrailStopTransitionDependency_20260603_2d490(
        void* owner_window,
        int* stop_state);
    int OtHandleTrailSceneStopDependency_20260603_2d490(void* owner_window);
    int OtAdvanceRiverCrossingStateDependency_20260603_2d490(void* owner_window);
    int OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(void* owner_window);
    int OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(void* owner_window);
    int OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(void* owner_window);
    void OtRefreshTrailStatusPanelDependency_20260603_2d490(void* owner_window);

    void OtAdvanceTrailAnimationStateWip1_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip2_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip3_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip4_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip5_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip6_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip7_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip8_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip9_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip10_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip11_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip12_20260603_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip13_20260604_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip14_20260604_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip15_20260604_RealCpp(void* owner_window);
    void OtAdvanceTrailAnimationStateWip16_20260604_RealCpp(void* owner_window);
};

struct TrailProgressMeterDependency_0002d490_20260603 {
    void OtAdvanceTrailProgressMeterDependency_20260603_2d490(
        void* owner_window,
        unsigned int progress_percent);
};
#pragma pack(pop)

extern "C" int g_trailProgressStopPending;
extern "C" JourneyState_0002d490_20260603* g_journeyState;
extern "C" unsigned short* g_activeRouteDescriptor;
extern "C" volatile int g_advanceTrailAnimationStateSink_20260603_2d490 = 0;

extern "C" void __fastcall OtRecomputeTrailTravelMetricsDependency_20260603_2d490(
    TrailAnimationState_0002d490_20260603* state);
extern "C" int __fastcall OtCanAdvanceTrailAnimationDependency_20260603_2d490(
    TrailAnimationState_0002d490_20260603* state);

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailAnimationState_0002d490_20260603::
    OtComputeTrailProgressRangeDependency_20260603_2d490(
        int* stop_state,
        unsigned int* progress_percent)
{
    *stop_state = 0;
    *progress_percent = 0;
}

int TrailAnimationState_0002d490_20260603::
    OtCheckForTrailStopTransitionDependency_20260603_2d490(
        void*,
        int*)
{
    return 0;
}

int TrailAnimationState_0002d490_20260603::
    OtHandleTrailSceneStopDependency_20260603_2d490(void*)
{
    return 0;
}

int TrailAnimationState_0002d490_20260603::
    OtAdvanceRiverCrossingStateDependency_20260603_2d490(void*)
{
    return 0;
}

int TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(void*)
{
    return 0;
}

int TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(void*)
{
    return 0;
}

int TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(void*)
{
    return 0;
}

void TrailAnimationState_0002d490_20260603::
    OtRefreshTrailStatusPanelDependency_20260603_2d490(void*)
{
}

void TrailProgressMeterDependency_0002d490_20260603::
    OtAdvanceTrailProgressMeterDependency_20260603_2d490(
        void*,
        unsigned int)
{
    g_advanceTrailAnimationStateSink_20260603_2d490 = 1;
}

extern "C" void __fastcall OtRecomputeTrailTravelMetricsDependency_20260603_2d490(
    TrailAnimationState_0002d490_20260603*)
{
}

extern "C" int __fastcall OtCanAdvanceTrailAnimationDependency_20260603_2d490(
    TrailAnimationState_0002d490_20260603* state)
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

extern "C" int __cdecl OtRouteFlagWordLowByteProbe1_20260603_2d490()
{
    register unsigned short route_flags = g_journeyState->route_stop_flags;

    if ((unsigned char)(route_flags & 0x30) == 0) {
        return 1;
    }

    return 0;
}

extern "C" int __cdecl OtRouteFlagWordLowByteProbe2_20260603_2d490()
{
    register unsigned short route_flags = g_journeyState->route_stop_flags;

    if (((unsigned char)route_flags & 0x30) != 0) {
        return 0;
    }

    return 1;
}

extern "C" int __cdecl OtRouteFlagWordLowByteProbe3_20260603_2d490()
{
    unsigned short route_flags = g_journeyState->route_stop_flags;

    if ((*(unsigned char*)&route_flags & 0x30) == 0) {
        return 1;
    }

    return 0;
}

extern "C" int __cdecl OtRouteFlagWordLowByteProbe4_20260603_2d490()
{
    register unsigned short route_flags =
        *(volatile unsigned short*)((char*)g_journeyState + 0x5a);

    if ((unsigned char)(route_flags & 0x30) == 0) {
        return 1;
    }

    return 0;
}

extern "C" int __cdecl OtRouteFlagWordLowByteProbe5_20260603_2d490()
{
    register unsigned short route_flags;

    if (((unsigned char)(route_flags = g_journeyState->route_stop_flags) &
         0x30) == 0) {
        return 1;
    }

    return 0;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe1_20260604_2d490()
{
    register unsigned short route_flags = g_journeyState->route_stop_flags;
    int result = 0;

    if ((route_flags & 0x30) != 0) {
        result = 1;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe2_20260604_2d490()
{
    register unsigned short route_flags = g_journeyState->route_stop_flags;
    int result = 1;

    if ((route_flags & 0x30) != 0) {
        result = 0;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe3_20260604_2d490()
{
    register unsigned short route_flags;
    int result = 0;

    route_flags = g_journeyState->route_stop_flags;
    if (((unsigned char)route_flags & 0x30) != 0) {
        result = 1;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe4_20260604_2d490()
{
    register unsigned short route_flags =
        *(unsigned short*)((char*)g_journeyState + 0x5a);
    int result = 0;

    if (((unsigned char)route_flags & 0x30) != 0) {
        result = 1;
    }

    return result;
}

static __inline int OtRouteFlagLowMaskSet_20260604_2d490(
    unsigned short route_flags)
{
    return (route_flags & 0x30) != 0;
}

static __inline int OtRouteFlagLowMaskClear_20260604_2d490(
    unsigned short route_flags)
{
    return (route_flags & 0x30) == 0;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe5_20260604_2d490()
{
    int result = 0;

    if (OtRouteFlagLowMaskSet_20260604_2d490(
            g_journeyState->route_stop_flags)) {
        result = 1;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe6_20260604_2d490()
{
    int result = 1;

    if (OtRouteFlagLowMaskSet_20260604_2d490(
            g_journeyState->route_stop_flags)) {
        result = 0;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe7_20260604_2d490()
{
    int result = 0;

    if (OtRouteFlagLowMaskClear_20260604_2d490(
            g_journeyState->route_stop_flags)) {
        result = 1;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe8_20260604_2d490()
{
    register unsigned short route_flags;
    int result = 0;

    if ((route_flags = g_journeyState->route_stop_flags) & 0x30) {
        result = 1;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe9_20260604_2d490()
{
    register unsigned short route_flags;
    int result = 1;

    if ((route_flags = g_journeyState->route_stop_flags) & 0x30) {
        result = 0;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe10_20260604_2d490()
{
    register unsigned short route_flags;
    int result = 0;

    if (((unsigned char)(route_flags = g_journeyState->route_stop_flags) &
         0x30) == 0) {
        result = 1;
    }

    return result;
}

static __inline int OtRouteFlagLowByteClear_20260604_2d490(
    unsigned char route_flags_low)
{
    return (route_flags_low & 0x30) == 0;
}

static __inline int OtRouteFlagLowByteSet_20260604_2d490(
    unsigned char route_flags_low)
{
    return (route_flags_low & 0x30) != 0;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe11_20260604_2d490()
{
    register unsigned short route_flags = g_journeyState->route_stop_flags;
    register unsigned char route_flags_low = (unsigned char)route_flags;
    int result = 0;

    if ((route_flags_low & 0x30) != 0) {
        result = 1;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe12_20260604_2d490()
{
    unsigned short route_flags = g_journeyState->route_stop_flags;
    int result = 0;

    if ((*(unsigned char*)&route_flags & 0x30) != 0) {
        result = 1;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe13_20260604_2d490()
{
    register unsigned short route_flags = g_journeyState->route_stop_flags;
    int result = 0;

    if (OtRouteFlagLowByteSet_20260604_2d490((unsigned char)route_flags)) {
        result = 1;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe14_20260604_2d490()
{
    register unsigned short route_flags = g_journeyState->route_stop_flags;
    int result = 0;

    if (!OtRouteFlagLowByteClear_20260604_2d490((unsigned char)route_flags)) {
        result = 1;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe15_20260604_2d490()
{
    register unsigned short route_flags = g_journeyState->route_stop_flags;
    int result = 0;

    if (!!((unsigned char)route_flags & 0x30)) {
        result = 1;
    }

    return result;
}

extern "C" int __cdecl OtRouteFlagWordLowByteBranchProbe16_20260604_2d490()
{
    register unsigned short route_flags = g_journeyState->route_stop_flags;
    int result = 1;

    if (OtRouteFlagLowByteSet_20260604_2d490((unsigned char)route_flags)) {
        result = 0;
    }

    return result;
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip1_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register unsigned short route_flags =
                *(unsigned short*)((char*)g_journeyState + 0x5a);
            if (((unsigned char)route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip2_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            unsigned short route_flags = g_journeyState->route_stop_flags;
            unsigned char route_flags_low = (unsigned char)route_flags;
            if ((route_flags_low & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip3_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register unsigned short route_flags;
            route_flags = g_journeyState->route_stop_flags;
            if ((route_flags & 0xffcf) == route_flags) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip4_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            unsigned short* flags = &g_journeyState->route_stop_flags;
            unsigned short route_flags = *flags;
            if (((unsigned char)route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip5_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register short route_flags = *(short*)((char*)g_journeyState + 0x5a);
            if ((route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip6_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register short route_flags = g_journeyState->route_stop_flags;
            if (((char)route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip7_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register volatile unsigned short route_flags =
                ((volatile JourneyState_0002d490_20260603*)g_journeyState)->
                    route_stop_flags;
            if (((unsigned char)route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip8_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register unsigned short route_flags =
                ((volatile JourneyState_0002d490_20260603*)g_journeyState)->
                    route_stop_flags;
            if (((unsigned char)route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip9_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register unsigned short route_flags = g_journeyState->route_stop_flags;
            if ((unsigned char)(route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip10_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register unsigned short route_flags = g_journeyState->route_stop_flags;
            if (((unsigned char)route_flags & 0x30) != 0) {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            } else {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip11_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register unsigned short route_flags =
                *(volatile unsigned short*)((char*)g_journeyState + 0x5a);
            if (((unsigned char)route_flags & 0x30) != 0) {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            } else {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip12_20260603_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register unsigned short route_flags =
                *(volatile unsigned short*)((char*)g_journeyState + 0x5a);
            if ((unsigned char)(route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip13_20260604_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            unsigned short route_flags = g_journeyState->route_stop_flags;
            if ((*(unsigned char*)&route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip14_20260604_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register unsigned short route_flags =
                g_journeyState->route_stop_flags;
            if (OtRouteFlagLowByteClear_20260604_2d490(
                    (unsigned char)route_flags)) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip15_20260604_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register unsigned short route_flags =
                g_journeyState->route_stop_flags;
            register unsigned char route_flags_low =
                (unsigned char)route_flags;
            if (!((route_flags_low & 0x30) != 0)) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}

#pragma optimize("t", off)
void TrailAnimationState_0002d490_20260603::
    OtAdvanceTrailAnimationStateWip16_20260604_RealCpp(void* owner_window)
{
    int stop_state;
    unsigned int progress_percent;
    register TrailAnimationState_0002d490_20260603* state = this;
    register void* owner = owner_window;

    OtRecomputeTrailTravelMetricsDependency_20260603_2d490(state);
    state->OtComputeTrailProgressRangeDependency_20260603_2d490(
        &stop_state,
        &progress_percent);

    if (g_trailProgressStopPending == 0 &&
        state->river_crossing_mode != 2 &&
        state->river_crossing_mode != 1 &&
        state->travelled_distance < state->total_distance) {
        state->OtCheckForTrailStopTransitionDependency_20260603_2d490(
            owner,
            &stop_state);
    }

    if (g_trailProgressStopPending == 0 ||
        state->river_crossing_mode == 2 ||
        state->river_crossing_mode == 1 ||
        g_journeyState->route_stop_flags != 0 ||
        state->total_distance <= state->travelled_distance) {
        if (state->river_crossing_mode == 2) {
            state->OtAdvanceRiverCrossingStateDependency_20260603_2d490(owner);
        } else {
            register unsigned short route_flags =
                *(unsigned short*)((char*)g_journeyState + 0x5a);
            if (((unsigned char)route_flags & 0x30) == 0) {
                if (state->overlay_phase < 2) {
                    state->OtAdvanceTrailOverlayStartPhaseDependency_20260603_2d490(
                        owner);
                } else {
                    state->OtAdvanceTrailOverlayCompletionPhaseDependency_20260603_2d490(
                        owner);
                }
            } else {
                state->OtAdvanceTrailFlaggedTransitionPhaseDependency_20260603_2d490(
                    owner);
            }
        }
    } else if (*g_activeRouteDescriptor != 0x11) {
        state->OtHandleTrailSceneStopDependency_20260603_2d490(owner);
    }

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0) {
        unsigned int travelled = state->travelled_distance + 1;
        state->travelled_distance = travelled;
        if (state->total_distance <= travelled) {
            state->OtRefreshTrailStatusPanelDependency_20260603_2d490(owner);
        }
    }

    ++state->elapsed_ticks;

    if (OtCanAdvanceTrailAnimationDependency_20260603_2d490(state) != 0 &&
        state->progress_meter_step > 0) {
        static_cast<TrailProgressMeterDependency_0002d490_20260603*>(
            state->progress_meter)
            ->OtAdvanceTrailProgressMeterDependency_20260603_2d490(
                owner,
                progress_percent);
    }
}
#pragma optimize("t", on)

#pragma optimize("", on)

#endif
