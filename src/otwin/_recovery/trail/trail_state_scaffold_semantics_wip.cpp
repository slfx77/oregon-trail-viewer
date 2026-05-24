// Readable WIP replacements for compact trail-state exact scaffolds.
//
// These symbols intentionally do not claim byte closure yet. They preserve the
// recovered behavior in source form so the remaining work is VC4 shaping rather
// than reverse-engineering what each scaffold does.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];

#pragma pack(push, 1)
struct JourneyState_00417190_Wip {
    char reserved_000[0x5a];
    unsigned short route_stop_flags;
    short miles_traveled;
    char reserved_05e[0x2a];
    short daily_miles_available;
    short miles_remaining_in_step;
    short miles_to_destination;
    short terrain_type;
    short pace;
    short delay_days;
    short oxen_count;
    short oxen_sick;
    char reserved_09a[0x12];
    short river_crossing_type;
    char reserved_0ae[0x68];
    short party_health[5];
};

struct TrailEventDialogState_00417190_Wip {
    char reserved_00[6];
    short message_count;
};

struct TrailEventTextRuntime_00417190_Wip {
    void* name_pointer;
    void* active_name_pointer;
    char reserved_08[0x08];
    short cached_pronoun_mode;
    char reserved_12[0x66];

    void OtFormatGameMessageTextDependency_00417190(int string_id);
};

struct TrailModeState_0042a790_Wip {
    char reserved_000[0xa20];
    int river_mode;
    int transition_hold;
    int special_transition_counter;
    int trail_tick_counter;
    int transition_tick_divisor;
    char reserved_a40[0x08];
    int completed_step_ticks;
    int step_tick_count;
    char reserved_a50[0x04];
    int overlay_phase;
};
#pragma pack(pop)

extern "C" JourneyState_00417190_Wip* g_journeyState;
extern "C" TrailEventTextRuntime_00417190_Wip g_trailEventRuntimeState;
extern "C" short g_trailEventChoice_00417190 = 0;
extern "C" int g_riverTravelMode_0042a790 = 0;
extern "C" int g_runtimeFeatureFlag_0042a790 = 0;
extern "C" int g_midiEnabled_0042a790 = 0;
extern "C" int g_activeTrailScene_0042a790 = 0;
extern "C" short* g_currentTrailStop_0042a790 = 0;

extern "C" void __cdecl OtAddTrailDelayDaysDependency_00417190(short days);
extern "C" void __cdecl OtPrimeActiveTrailEventContextDependency_00417190();
extern "C" void __cdecl OtRecomputeTrailTravelMetricsDependency_0042a790();
extern "C" void __cdecl OtComputeTrailProgressRangeDependency_0042a790(
    int* start,
    int* end);
extern "C" int __cdecl OtValidateTrailContinueRequestDependency_0042a790(
    void* window);
extern "C" void __cdecl OtPauseTrailMusicDependency_0042a790();
extern "C" void __cdecl OtResumeTrailMusicDependency_0042a790(int mode);
extern "C" int __cdecl OtResolveActiveTrailOverlayDependency_0042a790(
    void* window);
extern "C" void __cdecl OtRunRiverCrossingDecisionFlowDependency_0042a790(
    void* window);
extern "C" void __cdecl OtResetTrailActionStateDependency_0042a790(
    void* window);
extern "C" void __cdecl OtResumeTrailTravelViewDependency_0042a790(
    void* window,
    int continue_state,
    int progress_end);
extern "C" void __cdecl OtRefreshTrailStatusPanelDependency_0042a790(
    void* window);
extern "C" void __cdecl OtDispatchTrailScenePhaseCallbacksDependency_0042de80(
    void* window,
    int phase);
extern "C" void __cdecl OtApplyTravelProgressEffectsDependency_0042de80(
    unsigned int progress_percent);
extern "C" void* __cdecl OtLoadTrailSceneBitmapDependency_0042de80(
    int resource_id,
    int framed);
extern "C" void __cdecl OtUpdateLabeledBitmapDisplayDependency_0042de80(
    void* bitmap,
    int resource_id,
    int visible);
extern "C" void __cdecl OtRefreshTrailTravelViewDependency_0042de80(
    void* window);
extern "C" void __cdecl OtPauseTrailTravelDependency_0042de80(void* window);
extern "C" short __cdecl OtComputePartyHealthScoreDependency_00419bd0();

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailEventTextRuntime_00417190_Wip::
    OtFormatGameMessageTextDependency_00417190(int)
{
}

extern "C" void __cdecl OtAddTrailDelayDaysDependency_00417190(short)
{
}

extern "C" void __cdecl OtPrimeActiveTrailEventContextDependency_00417190()
{
}

extern "C" void __cdecl OtRecomputeTrailTravelMetricsDependency_0042a790()
{
}

extern "C" void __cdecl OtComputeTrailProgressRangeDependency_0042a790(
    int* start,
    int* end)
{
    *start = 0;
    *end = 0;
}

extern "C" int __cdecl OtValidateTrailContinueRequestDependency_0042a790(
    void*)
{
    return 0;
}

extern "C" void __cdecl OtPauseTrailMusicDependency_0042a790()
{
}

extern "C" void __cdecl OtResumeTrailMusicDependency_0042a790(int)
{
}

extern "C" int __cdecl OtResolveActiveTrailOverlayDependency_0042a790(void*)
{
    return 0;
}

extern "C" void __cdecl OtRunRiverCrossingDecisionFlowDependency_0042a790(
    void*)
{
}

extern "C" void __cdecl OtResetTrailActionStateDependency_0042a790(void*)
{
}

extern "C" void __cdecl OtResumeTrailTravelViewDependency_0042a790(
    void*,
    int,
    int)
{
}

extern "C" void __cdecl OtRefreshTrailStatusPanelDependency_0042a790(void*)
{
}

extern "C" void __cdecl OtDispatchTrailScenePhaseCallbacksDependency_0042de80(
    void*,
    int)
{
}

extern "C" void __cdecl OtApplyTravelProgressEffectsDependency_0042de80(
    unsigned int)
{
}

extern "C" void* __cdecl OtLoadTrailSceneBitmapDependency_0042de80(int, int)
{
    return 0;
}

extern "C" void __cdecl OtUpdateLabeledBitmapDisplayDependency_0042de80(
    void*,
    int,
    int)
{
}

extern "C" void __cdecl OtRefreshTrailTravelViewDependency_0042de80(void*)
{
}

extern "C" void __cdecl OtPauseTrailTravelDependency_0042de80(void*)
{
}

extern "C" short __cdecl OtComputePartyHealthScoreDependency_00419bd0()
{
    return 1;
}

// Runs the generic broken-wagon-part repair flow, then returns the updated
// supply count for the specific spare part type.
extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_Wip(
    TrailEventDialogState_00417190_Wip* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    short repair_probability = 0;
    int result_text_id = 3;

    OtPrimeActiveTrailEventContextDependency_00417190();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417190(0x306);
    g_trailEventChoice_00417190 = -1;

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        dialog->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)dialog->message_count,
            (long)g_trailEventMessageBuffer);
    }

    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        result_text_id = 0;
        OtAddTrailDelayDaysDependency_00417190(1);
        if (g_journeyState->river_crossing_type == 1) {
            repair_probability = 75;
        } else if (g_journeyState->river_crossing_type == 2) {
            repair_probability = 50;
        }
    }

    if (OtRandomBelow_RealCpp(100) < repair_probability) {
        result_text_id = 0x303;
    } else if (supply_count == 0) {
        result_text_id += 0x305;
        g_journeyState->route_stop_flags =
            (unsigned short)(g_journeyState->route_stop_flags | shortage_flag);
    } else {
        --supply_count;
        result_text_id += 0x304;
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417190(
        result_text_id);
    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        dialog->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)dialog->message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

// Applies a percentage of the current trail step and recomputes how far the
// party can travel next based on oxen, terrain, pace, health, weather, and
// active stop flags.
extern "C" void __cdecl OtApplyTrailStepProgress_00019bd0_Wip(
    JourneyState_00417190_Wip* journey,
    int progress_percent)
{
    short remaining = journey->miles_remaining_in_step;
    short oxen_available;
    short weather_allowance;
    int travel_delta;
    int next_allowance;
    short effective_oxen;
    short index;

    if (remaining < journey->daily_miles_available) {
        journey->daily_miles_available = remaining;
    }

    travel_delta = journey->daily_miles_available * progress_percent;
    journey->miles_traveled =
        (short)(journey->miles_traveled + (short)(travel_delta / 100));
    journey->miles_remaining_in_step =
        (short)(remaining - (short)(travel_delta / 100));

    weather_allowance = (short)(4000 - journey->miles_to_destination);
    if (weather_allowance < 0) {
        weather_allowance = 0;
    }

    oxen_available = 10;
    for (index = 0; index < 5; ++index) {
        short health = journey->party_health[index];
        if (health != 0 && health != 0x0f) {
            --oxen_available;
        }
    }

    effective_oxen = journey->oxen_count;
    if (journey->oxen_sick != 0) {
        --effective_oxen;
    }
    if (effective_oxen > 4) {
        effective_oxen = 4;
    }
    if (effective_oxen < 1) {
        journey->route_stop_flags =
            (unsigned short)(journey->route_stop_flags | 1);
        return;
    }

    if (journey->oxen_count < 9) {
        next_allowance = journey->oxen_count * 250;
    } else {
        next_allowance = 2400;
    }

    next_allowance =
        (next_allowance * 100) / OtComputePartyHealthScoreDependency_00419bd0();
    if (next_allowance > 125) {
        next_allowance = 125;
    }

    if (journey->terrain_type < 6) {
        remaining = 20;
    } else {
        remaining = 12;
    }

    next_allowance =
        (((remaining * (journey->pace + 2) * weather_allowance *
           effective_oxen * oxen_available) /
          320000) *
         next_allowance) /
        100;
    if (next_allowance < 1 && weather_allowance != 0) {
        next_allowance = 1;
    }
    if (journey->route_stop_flags != 0) {
        next_allowance = 0;
    }
    journey->daily_miles_available = (short)next_allowance;
}

// Refreshes cached pronoun strings used by event-message formatting.
extern "C" void __cdecl OtPrepareMessagePronounSet_0001aac0_Wip(
    TrailEventTextRuntime_00417190_Wip* runtime,
    short requested_mode)
{
    short mode;

    if (requested_mode < 0 || requested_mode >= 3) {
        return;
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) >= 2 &&
        requested_mode == 1) {
        mode = 2;
    } else {
        mode = requested_mode;
    }

    if (runtime->cached_pronoun_mode != mode) {
        runtime->cached_pronoun_mode = mode;
        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) == 1 &&
            requested_mode == 1) {
            runtime->active_name_pointer = (char*)runtime + 0x1c;
        } else {
            runtime->active_name_pointer = runtime->name_pointer;
        }
    }
}

// Recomputes trail mode after a button/menu action and either resumes normal
// travel, starts the river flow, or keeps the overlay transition paused.
extern "C" int __cdecl OtUpdateTrailModeAfterAction_0002a790_Wip(
    TrailModeState_0042a790_Wip* state,
    void* window)
{
    int progress_start;
    int progress_end;
    int continue_state;

    if (g_riverTravelMode_0042a790 != 0 && g_midiEnabled_0042a790 != 0) {
        OtResumeTrailMusicDependency_0042a790(0);
        if (g_runtimeFeatureFlag_0042a790 == 0) {
            OtPauseTrailMusicDependency_0042a790();
        }
    } else if (g_runtimeFeatureFlag_0042a790 == 0) {
        OtPauseTrailMusicDependency_0042a790();
    }

    OtRecomputeTrailTravelMetricsDependency_0042a790();
    OtComputeTrailProgressRangeDependency_0042a790(&progress_start, &progress_end);
    continue_state = OtValidateTrailContinueRequestDependency_0042a790(window);

    if (g_riverTravelMode_0042a790 != 0) {
        if ((g_journeyState->route_stop_flags & 0x10) == 0) {
            if (g_currentTrailStop_0042a790[1] == 1 &&
                g_journeyState->route_stop_flags == 0) {
                OtRunRiverCrossingDecisionFlowDependency_0042a790(window);
            } else if (OtResolveActiveTrailOverlayDependency_0042a790(window) ==
                       100) {
                return 100;
            }
        } else {
            OtResetTrailActionStateDependency_0042a790(window);
        }
    }

    if (state->river_mode != 2 && state->river_mode != 1) {
        OtResumeTrailTravelViewDependency_0042a790(
            window,
            continue_state,
            progress_end);
    }

    OtRefreshTrailStatusPanelDependency_0042a790(window);
    return 0;
}

// Executes the flagged travel-transition phase before normal overland movement
// resumes.
extern "C" int __cdecl OtAdvanceTrailFlaggedTransitionPhase_0002de80_Wip(
    TrailModeState_0042a790_Wip* state,
    void* window)
{
    int resource_id;
    void* scene_bitmap;

    if ((state->trail_tick_counter % state->transition_tick_divisor) != 0) {
        return 0;
    }

    OtDispatchTrailScenePhaseCallbacksDependency_0042de80(window, 1);
    OtDispatchTrailScenePhaseCallbacksDependency_0042de80(window, 3);
    OtApplyTravelProgressEffectsDependency_0042de80(
        (unsigned int)((state->completed_step_ticks * 100) /
                       state->step_tick_count));
    OtDispatchTrailScenePhaseCallbacksDependency_0042de80(window, 0);

    resource_id = (*g_currentTrailStop_0042a790 + 0x0d) * 0x10;
    scene_bitmap = OtLoadTrailSceneBitmapDependency_0042de80(resource_id, 1);
    OtUpdateLabeledBitmapDisplayDependency_0042de80(scene_bitmap, resource_id, 1);
    OtRefreshTrailTravelViewDependency_0042de80(window);

    state->trail_tick_counter = 1;
    state->completed_step_ticks = 1;
    state->special_transition_counter = 1;
    state->overlay_phase = 1;

    if (g_journeyState->route_stop_flags == 0) {
        if (g_riverTravelMode_0042a790 == 0) {
            if (g_runtimeFeatureFlag_0042a790 != 0 && g_midiEnabled_0042a790 != 0) {
                if (g_activeTrailScene_0042a790 == 0) {
                    OtResumeTrailMusicDependency_0042a790(0);
                } else {
                    OtResumeTrailMusicDependency_0042a790(-1);
                }
            }
        } else {
            state->transition_hold = 0;
            OtPauseTrailTravelDependency_0042de80(window);
        }
    }

    OtRefreshTrailStatusPanelDependency_0042a790(window);
    return 0;
}

#pragma optimize("", on)
