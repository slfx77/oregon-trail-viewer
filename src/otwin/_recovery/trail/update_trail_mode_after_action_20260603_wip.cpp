// Isolated recovery candidate for OtUpdateTrailModeAfterAction.
//
// Disabled by default so it does not perturb the normal match-candidate link.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP
#define OTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_VOLATILE_RIVER_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_VOLATILE_RIVER_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ALIAS_RIVER_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ALIAS_RIVER_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_EMPTY_ASM_BARRIER_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_EMPTY_ASM_BARRIER_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_SWITCH_RIVER_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_SWITCH_RIVER_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_LOOP_EXIT_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_LOOP_EXIT_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_BRANCH_ASM_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_BRANCH_ASM_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_THREAD_LABELS_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_THREAD_LABELS_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ELSE_LABELS_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ELSE_LABELS_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_SPLIT_OVERLAY_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_SPLIT_OVERLAY_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_VOLATILE_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_VOLATILE_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_ALIAS_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_ALIAS_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_VOLATILE_TEST_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_VOLATILE_TEST_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ALIAS_TEST_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ALIAS_TEST_PROBE 0
#endif

#ifndef OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_OR_ZERO_TEST_PROBE
#define OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_OR_ZERO_TEST_PROBE 0
#endif

#if OTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP

#pragma pack(push, 1)
struct JourneyState_0042a790_20260603 {
    char reserved_000[0x5a];
    unsigned char route_stop_flags_low;
    unsigned char route_stop_flags_high;
};

struct RouteStop_0042a790_20260603 {
    short route_id;
    short stop_kind;
};

struct TrailModeState_0042a790_20260603 {
    char reserved_000[0xa20];
    int river_mode;

    int OtUpdateTrailModeAfterAction_20260603_RealCpp(void* window);

    void OtRecomputeTrailTravelMetricsDependency_20260603();
    void OtComputeTrailProgressRangeDependency_20260603(
        int* progress_start,
        int* progress_end);
    int OtValidateTrailContinueRequestDependency_20260603(void* window);
    int OtResolveActiveTrailOverlayDependency_20260603(void* window);
    void OtRunRiverCrossingDecisionFlowDependency_20260603(void* window);
    void OtResetTrailActionStateDependency_20260603(void* window);
    void OtResumeTrailTravelViewDependency_20260603(
        void* window,
        int continue_state,
        int progress_end);
    void OtRefreshTrailStatusPanelDependency_20260603(void* window);
};
#pragma pack(pop)

#if OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ALIAS_RIVER_PROBE
extern "C" char g_riverTravelMode_0042a790[];
#define OTWIN_RIVER_MODE_0042A790 (*(int*)g_riverTravelMode_0042a790)
#elif OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_VOLATILE_RIVER_PROBE
extern "C" volatile int g_riverTravelMode_0042a790;
#define OTWIN_RIVER_MODE_0042A790 g_riverTravelMode_0042a790
#else
extern "C" int g_riverTravelMode_0042a790;
#define OTWIN_RIVER_MODE_0042A790 g_riverTravelMode_0042a790
#endif

#define OTWIN_RIVER_MODE_VOLATILE_RECHECK_0042A790 \
    (*(volatile int*)&g_riverTravelMode_0042a790)
#define OTWIN_RIVER_MODE_ALIAS_RECHECK_0042A790 \
    (*(int*)(void*)&g_riverTravelMode_0042a790)

#if OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_VOLATILE_PROBE
#define OTWIN_RIVER_MODE_RECHECK_0042A790 \
    OTWIN_RIVER_MODE_VOLATILE_RECHECK_0042A790
#elif OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_ALIAS_PROBE
#define OTWIN_RIVER_MODE_RECHECK_0042A790 \
    OTWIN_RIVER_MODE_ALIAS_RECHECK_0042A790
#else
#define OTWIN_RIVER_MODE_RECHECK_0042A790 OTWIN_RIVER_MODE_0042A790
#endif

#if OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_VOLATILE_TEST_PROBE
#define OTWIN_RIVER_MODE_BRANCH_TEST_0042A790 \
    OTWIN_RIVER_MODE_VOLATILE_RECHECK_0042A790
#elif OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ALIAS_TEST_PROBE
#define OTWIN_RIVER_MODE_BRANCH_TEST_0042A790 \
    OTWIN_RIVER_MODE_ALIAS_RECHECK_0042A790
#elif OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_OR_ZERO_TEST_PROBE
#define OTWIN_RIVER_MODE_BRANCH_TEST_0042A790 \
    (OTWIN_RIVER_MODE_0042A790 | 0)
#else
#define OTWIN_RIVER_MODE_BRANCH_TEST_0042A790 OTWIN_RIVER_MODE_0042A790
#endif
extern "C" int g_runtimeFeatureFlag_0042a790;
extern "C" int g_midiEnabled_0042a790;
extern "C" JourneyState_0042a790_20260603* volatile g_journeyState;
extern "C" RouteStop_0042a790_20260603* g_currentTrailStop_0042a790;

extern "C" void __cdecl OtCloseMidiAudioDeviceDependency_20260603();
extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_20260603();

#pragma optimize("s", off)
#pragma optimize("t", on)

int TrailModeState_0042a790_20260603::
    OtUpdateTrailModeAfterAction_20260603_RealCpp(void* window)
{
    register TrailModeState_0042a790_20260603* state = this;
    int progress_end;
    int progress_start;

    if (OTWIN_RIVER_MODE_0042A790 == 0 || g_midiEnabled_0042a790 == 0) {
audio_gate:
        if (g_runtimeFeatureFlag_0042a790 == 0) {
            OtCloseMidiAudioDeviceDependency_20260603();
        }
    } else {
        OtCloseWaveAudioDeviceDependency_20260603();
        if (g_runtimeFeatureFlag_0042a790 == 0) {
            OtCloseMidiAudioDeviceDependency_20260603();
            goto audio_gate;
        }
    }

    state->OtRecomputeTrailTravelMetricsDependency_20260603();
    state->OtComputeTrailProgressRangeDependency_20260603(
        &progress_start,
        &progress_end);
    register int owner_window = (int)window;
    register int continue_state =
        state->OtValidateTrailContinueRequestDependency_20260603(
            (void*)owner_window);

#if OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_LOOP_EXIT_PROBE
    do {
        if (OTWIN_RIVER_MODE_0042A790 == 0) {
            break;
        }

        if ((g_journeyState->route_stop_flags_low & 0x10) != 0) {
            state->OtResetTrailActionStateDependency_20260603(
                (void*)owner_window);
            goto post_river_mode;
        }

        if (OTWIN_RIVER_MODE_0042A790 == 0) {
            goto post_river_mode;
        }

        if (g_currentTrailStop_0042a790->stop_kind == 1 &&
            *(short*)&g_journeyState->route_stop_flags_low == 0) {
            state->OtRunRiverCrossingDecisionFlowDependency_20260603(
                (void*)owner_window);
            goto post_river_mode;
        }
    } while (0);

    if (OTWIN_RIVER_MODE_0042A790 != 0) {
        if (state->OtResolveActiveTrailOverlayDependency_20260603(
                (void*)owner_window) == 100) {
            return 100;
        }
        goto post_river_mode;
    }
#elif OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_BRANCH_ASM_PROBE
    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        __asm {
        }
        goto resolve_overlay_asm_probe;
    }

    if ((g_journeyState->route_stop_flags_low & 0x10) != 0) {
        state->OtResetTrailActionStateDependency_20260603(
            (void*)owner_window);
        goto post_river_mode;
    }

    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        __asm {
        }
        goto post_river_mode;
    }

    if (g_currentTrailStop_0042a790->stop_kind == 1 &&
        *(short*)&g_journeyState->route_stop_flags_low == 0) {
        state->OtRunRiverCrossingDecisionFlowDependency_20260603(
            (void*)owner_window);
        goto post_river_mode;
    }

resolve_overlay_asm_probe:
    if (OTWIN_RIVER_MODE_0042A790 != 0) {
        if (state->OtResolveActiveTrailOverlayDependency_20260603(
                (void*)owner_window) == 100) {
            return 100;
        }
        goto post_river_mode;
    }
#elif OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_THREAD_LABELS_PROBE
    if (OTWIN_RIVER_MODE_0042A790 != 0) {
        goto river_active_thread_labels;
    }
    goto resolve_overlay_thread_labels;

river_active_thread_labels:
    if ((g_journeyState->route_stop_flags_low & 0x10) == 0) {
        goto route_stop_thread_labels;
    }

    state->OtResetTrailActionStateDependency_20260603((void*)owner_window);
    goto post_river_mode;

route_stop_thread_labels:
    if (OTWIN_RIVER_MODE_0042A790 != 0) {
        goto current_stop_thread_labels;
    }
    goto post_river_mode;

current_stop_thread_labels:
    if (g_currentTrailStop_0042a790->stop_kind != 1 ||
        *(short*)&g_journeyState->route_stop_flags_low != 0) {
        goto resolve_overlay_thread_labels;
    }

    state->OtRunRiverCrossingDecisionFlowDependency_20260603(
        (void*)owner_window);
    goto post_river_mode;

resolve_overlay_thread_labels:
    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        goto resume_travel_thread_labels;
    }

    if (state->OtResolveActiveTrailOverlayDependency_20260603(
            (void*)owner_window) == 100) {
        return 100;
    }
    goto post_river_mode;
#elif OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ELSE_LABELS_PROBE
    if (OTWIN_RIVER_MODE_0042A790 != 0) {
        if ((g_journeyState->route_stop_flags_low & 0x10) != 0) {
            state->OtResetTrailActionStateDependency_20260603(
                (void*)owner_window);
            goto post_river_mode;
        } else {
            if (OTWIN_RIVER_MODE_0042A790 == 0) {
                goto post_river_mode;
            }

            if (g_currentTrailStop_0042a790->stop_kind == 1 &&
                *(short*)&g_journeyState->route_stop_flags_low == 0) {
                state->OtRunRiverCrossingDecisionFlowDependency_20260603(
                    (void*)owner_window);
                goto post_river_mode;
            }
        }
    } else {
        goto resolve_overlay_else_labels;
    }

resolve_overlay_else_labels:
    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        goto resume_travel_thread_labels;
    }

    if (state->OtResolveActiveTrailOverlayDependency_20260603(
            (void*)owner_window) == 100) {
        return 100;
    }
    goto post_river_mode;
#elif OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_SPLIT_OVERLAY_PROBE
    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        goto resolve_overlay_split;
    }

    if ((g_journeyState->route_stop_flags_low & 0x10) != 0) {
        state->OtResetTrailActionStateDependency_20260603(
            (void*)owner_window);
        goto post_river_mode;
    }

    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        goto post_river_mode;
    }

    if (g_currentTrailStop_0042a790->stop_kind != 1) {
        goto resolve_overlay_split;
    }

    if (*(short*)&g_journeyState->route_stop_flags_low != 0) {
        goto resolve_overlay_split;
    }

    state->OtRunRiverCrossingDecisionFlowDependency_20260603(
        (void*)owner_window);
    goto post_river_mode;

resolve_overlay_split:
    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        goto resume_travel_thread_labels;
    }

    if (state->OtResolveActiveTrailOverlayDependency_20260603(
            (void*)owner_window) == 100) {
        return 100;
    }
    goto post_river_mode;
#elif OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_VOLATILE_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_ALIAS_PROBE
    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        goto resolve_overlay_mixed_recheck;
    }

    if ((g_journeyState->route_stop_flags_low & 0x10) != 0) {
        state->OtResetTrailActionStateDependency_20260603(
            (void*)owner_window);
        goto post_river_mode;
    }

    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        goto post_river_mode;
    }

    if (g_currentTrailStop_0042a790->stop_kind != 1 ||
        *(short*)&g_journeyState->route_stop_flags_low != 0) {
        goto resolve_overlay_mixed_recheck;
    }

    state->OtRunRiverCrossingDecisionFlowDependency_20260603(
        (void*)owner_window);
    goto post_river_mode;

resolve_overlay_mixed_recheck:
    if (OTWIN_RIVER_MODE_RECHECK_0042A790 == 0) {
        goto resume_travel_thread_labels;
    }

    if (state->OtResolveActiveTrailOverlayDependency_20260603(
            (void*)owner_window) == 100) {
        return 100;
    }
    goto post_river_mode;
#elif OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_VOLATILE_TEST_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ALIAS_TEST_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_OR_ZERO_TEST_PROBE
    if (OTWIN_RIVER_MODE_BRANCH_TEST_0042A790 == 0) {
        goto resolve_overlay_branch_test;
    }

    if ((g_journeyState->route_stop_flags_low & 0x10) != 0) {
        state->OtResetTrailActionStateDependency_20260603(
            (void*)owner_window);
        goto post_river_mode;
    }

    if (OTWIN_RIVER_MODE_BRANCH_TEST_0042A790 == 0) {
        goto post_river_mode;
    }

    if (g_currentTrailStop_0042a790->stop_kind != 1 ||
        *(short*)&g_journeyState->route_stop_flags_low != 0) {
        goto resolve_overlay_branch_test;
    }

    state->OtRunRiverCrossingDecisionFlowDependency_20260603(
        (void*)owner_window);
    goto post_river_mode;

resolve_overlay_branch_test:
    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        goto resume_travel_thread_labels;
    }

    if (state->OtResolveActiveTrailOverlayDependency_20260603(
            (void*)owner_window) == 100) {
        return 100;
    }
    goto post_river_mode;
#elif OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_VOLATILE_RIVER_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ALIAS_RIVER_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_EMPTY_ASM_BARRIER_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_SWITCH_RIVER_PROBE
#if OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_SWITCH_RIVER_PROBE
    switch (OTWIN_RIVER_MODE_0042A790) {
    case 0:
        goto resolve_overlay;
    }
#else
    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        goto resolve_overlay;
    }
#endif

    if ((g_journeyState->route_stop_flags_low & 0x10) != 0) {
        state->OtResetTrailActionStateDependency_20260603(
            (void*)owner_window);
        goto post_river_mode;
    }

#if OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_SWITCH_RIVER_PROBE
    switch (OTWIN_RIVER_MODE_0042A790) {
    case 0:
        goto post_river_mode;
    }
#else
    if (OTWIN_RIVER_MODE_0042A790 == 0) {
        goto post_river_mode;
    }
#endif

    if (g_currentTrailStop_0042a790->stop_kind != 1 ||
        *(short*)&g_journeyState->route_stop_flags_low != 0) {
        goto resolve_overlay;
    }

    state->OtRunRiverCrossingDecisionFlowDependency_20260603(
        (void*)owner_window);
    goto post_river_mode;

resolve_overlay:
#if OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_EMPTY_ASM_BARRIER_PROBE
    __asm {
    }
#endif
    if (OTWIN_RIVER_MODE_0042A790 != 0) {
        if (state->OtResolveActiveTrailOverlayDependency_20260603(
                (void*)owner_window) == 100) {
            return 100;
        }
        goto post_river_mode;
    }
#else
    if (OTWIN_RIVER_MODE_0042A790 != 0) {
        if ((g_journeyState->route_stop_flags_low & 0x10) != 0) {
            state->OtResetTrailActionStateDependency_20260603(
                (void*)owner_window);
            goto post_river_mode;
        }

        if (OTWIN_RIVER_MODE_0042A790 == 0) {
            goto post_river_mode;
        }

        if (g_currentTrailStop_0042a790->stop_kind == 1 &&
            *(short*)&g_journeyState->route_stop_flags_low == 0) {
            state->OtRunRiverCrossingDecisionFlowDependency_20260603(
                (void*)owner_window);
            goto post_river_mode;
        }
    }

    if (OTWIN_RIVER_MODE_0042A790 != 0) {
        if (state->OtResolveActiveTrailOverlayDependency_20260603(
                (void*)owner_window) == 100) {
            return 100;
        }
        goto post_river_mode;
    }
#endif

post_river_mode:
#if OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_EMPTY_ASM_BARRIER_PROBE
    __asm {
    }
#endif
    if (OTWIN_RIVER_MODE_RECHECK_0042A790 != 0) {
        goto refresh_status;
    }

#if OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_THREAD_LABELS_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ELSE_LABELS_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_SPLIT_OVERLAY_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_VOLATILE_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_ALIAS_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_VOLATILE_TEST_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ALIAS_TEST_PROBE || \
    OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_OR_ZERO_TEST_PROBE
resume_travel_thread_labels:
#endif
    if (state->river_mode != 2 && state->river_mode != 1) {
        state->OtResumeTrailTravelViewDependency_20260603(
            (void*)owner_window,
            continue_state,
            progress_end);
    }

refresh_status:
    state->OtRefreshTrailStatusPanelDependency_20260603((void*)owner_window);
    return 0;
}

extern "C" void __cdecl OtCloseMidiAudioDeviceDependency_20260603()
{
}

extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_20260603()
{
}

void TrailModeState_0042a790_20260603::
    OtRecomputeTrailTravelMetricsDependency_20260603()
{
}

void TrailModeState_0042a790_20260603::
    OtComputeTrailProgressRangeDependency_20260603(int*, int*)
{
}

int TrailModeState_0042a790_20260603::
    OtValidateTrailContinueRequestDependency_20260603(void*)
{
    return 0;
}

int TrailModeState_0042a790_20260603::
    OtResolveActiveTrailOverlayDependency_20260603(void*)
{
    return 0;
}

void TrailModeState_0042a790_20260603::
    OtRunRiverCrossingDecisionFlowDependency_20260603(void*)
{
}

void TrailModeState_0042a790_20260603::
    OtResetTrailActionStateDependency_20260603(void*)
{
}

void TrailModeState_0042a790_20260603::
    OtResumeTrailTravelViewDependency_20260603(void*, int, int)
{
}

void TrailModeState_0042a790_20260603::
    OtRefreshTrailStatusPanelDependency_20260603(void*)
{
}

#pragma optimize("", on)

#endif
