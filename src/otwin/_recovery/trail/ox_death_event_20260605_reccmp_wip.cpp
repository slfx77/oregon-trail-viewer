// Default-disabled reccmp/source-shape probes for OtRunOxDeathEvent @ 0x004164f0.
//
// Enable one probe at a time with /D OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_*.
// The accepted WIP manifest symbol remains in ox_death_event_80pct_wip.cpp.

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ACTIVE_CLONE) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ACTIVE_REGISTER_REMAINING) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_FLAG_SPLIT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_UNSIGNED_FLAGS) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_COUNT_PTR_STOP_FIRST) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_COUNT_PTR_INT_STATE) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_STATE_PAIR_PTR_FIRST) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_STATE_PAIR_COUNT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_COUNT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ORIGINAL_COUNT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_SEEDED_MASK)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma pack(push, 1)
struct JourneyState_004164f0_20260605Reccmp {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x3a];
    short oxen_count;
    short ox_sick;
};

struct TrailEventTextState_004164f0_20260605Reccmp {
    void* first_argument;

    void OtSetTrailEventTextDependency_20260605Reccmp(int string_id);
};

struct TrailEventRunner_004164f0_20260605Reccmp {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ACTIVE_CLONE)
    void OtRunOxDeathEvent_20260605_ReccmpActiveClone();
#endif
#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ACTIVE_REGISTER_REMAINING)
    void OtRunOxDeathEvent_20260605_ReccmpActiveRegisterRemaining();
#endif
#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_FLAG_SPLIT)
    void OtRunOxDeathEvent_20260605_ReccmpRegisterFlagSplit();
#endif
#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_UNSIGNED_FLAGS)
    void OtRunOxDeathEvent_20260605_ReccmpRegisterUnsignedFlags();
#endif
#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_COUNT_PTR_STOP_FIRST)
    void OtRunOxDeathEvent_20260605_ReccmpCountPtrStopFirst();
#endif
#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_COUNT_PTR_INT_STATE)
    void OtRunOxDeathEvent_20260605_ReccmpCountPtrIntState();
#endif
#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_STATE_PAIR_PTR_FIRST)
    void OtRunOxDeathEvent_20260605_ReccmpStatePairPtrFirst();
#endif
#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_STATE_PAIR_COUNT)
    void OtRunOxDeathEvent_20260605_ReccmpStatePairCount();
#endif
#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_COUNT)
    void OtRunOxDeathEvent_20260605_ReccmpRegisterCount();
#endif
#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ORIGINAL_COUNT)
    void OtRunOxDeathEvent_20260605_ReccmpOriginalCount();
#endif
#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_SEEDED_MASK)
    void OtRunOxDeathEvent_20260605_ReccmpSeededMask();
#endif
};
#pragma pack(pop)

extern "C" JourneyState_004164f0_20260605Reccmp* g_journeyState;
extern "C" TrailEventTextState_004164f0_20260605Reccmp g_trailEventRuntimeState;

#define OT_READ_JOURNEY_STATE_20260605_RECCMP \
    (*(JourneyState_004164f0_20260605Reccmp* volatile *)&g_journeyState)

void TrailEventRunner_004164f0_20260605Reccmp::
    OtPrimeActiveTrailEventContextDependency_20260605Reccmp()
{
}

void TrailEventTextState_004164f0_20260605Reccmp::
    OtSetTrailEventTextDependency_20260605Reccmp(int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ACTIVE_CLONE)
void TrailEventRunner_004164f0_20260605Reccmp::
    OtRunOxDeathEvent_20260605_ReccmpActiveClone()
{
    TrailEventRunner_004164f0_20260605Reccmp* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260605Reccmp(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260605_RECCMP) + 0x96);
    register JourneyState_004164f0_20260605Reccmp* state_journey =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register short* stop_flags = &state_journey->route_stop_flags;
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (state_journey->ox_sick != 0) {
            state_journey->ox_sick = 0;
            --oxen_remaining;
        }
    }

    *oxen_count = oxen_remaining;
    if (g_journeyState->oxen_count == 0) {
        *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) =
            static_cast<unsigned char>(
                *reinterpret_cast<unsigned char*>(
                    &g_journeyState->route_stop_flags) | 1);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}
#endif

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ACTIVE_REGISTER_REMAINING)
void TrailEventRunner_004164f0_20260605Reccmp::
    OtRunOxDeathEvent_20260605_ReccmpActiveRegisterRemaining()
{
    TrailEventRunner_004164f0_20260605Reccmp* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260605Reccmp(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260605_RECCMP) + 0x96);
    register JourneyState_004164f0_20260605Reccmp* state_journey =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register short* stop_flags = &state_journey->route_stop_flags;
    register short oxen_remaining = *oxen_count;
    --oxen_remaining;
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (state_journey->ox_sick != 0) {
            state_journey->ox_sick = 0;
            --oxen_remaining;
        }
    }

    *oxen_count = oxen_remaining;
    if (g_journeyState->oxen_count == 0) {
        *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) =
            static_cast<unsigned char>(
                *reinterpret_cast<unsigned char*>(
                    &g_journeyState->route_stop_flags) | 1);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}
#endif

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_FLAG_SPLIT)
void TrailEventRunner_004164f0_20260605Reccmp::
    OtRunOxDeathEvent_20260605_ReccmpRegisterFlagSplit()
{
    TrailEventRunner_004164f0_20260605Reccmp* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260605Reccmp(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260605_RECCMP) + 0x96);
    register JourneyState_004164f0_20260605Reccmp* state_journey =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register short* stop_flags = &state_journey->route_stop_flags;
    register short oxen_remaining = *oxen_count;
    --oxen_remaining;
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = route_stop_flags;
    no_oxen_flag = static_cast<short>(no_oxen_flag & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (state_journey->ox_sick != 0) {
            state_journey->ox_sick = 0;
            --oxen_remaining;
        }
    }

    *oxen_count = oxen_remaining;
    if (g_journeyState->oxen_count == 0) {
        *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) =
            static_cast<unsigned char>(
                *reinterpret_cast<unsigned char*>(
                    &g_journeyState->route_stop_flags) | 1);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}
#endif

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_UNSIGNED_FLAGS)
void TrailEventRunner_004164f0_20260605Reccmp::
    OtRunOxDeathEvent_20260605_ReccmpRegisterUnsignedFlags()
{
    TrailEventRunner_004164f0_20260605Reccmp* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260605Reccmp(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260605_RECCMP) + 0x96);
    register JourneyState_004164f0_20260605Reccmp* state_journey =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register unsigned short* stop_flags =
        reinterpret_cast<unsigned short*>(&state_journey->route_stop_flags);
    register short oxen_remaining = *oxen_count;
    --oxen_remaining;
    unsigned short route_stop_flags = *stop_flags;
    unsigned short no_oxen_flag =
        static_cast<unsigned short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<unsigned short>(route_stop_flags ^ 1);
        }
        if (state_journey->ox_sick != 0) {
            state_journey->ox_sick = 0;
            --oxen_remaining;
        }
    }

    *oxen_count = oxen_remaining;
    if (g_journeyState->oxen_count == 0) {
        *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) =
            static_cast<unsigned char>(
                *reinterpret_cast<unsigned char*>(
                    &g_journeyState->route_stop_flags) | 1);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}
#endif

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_COUNT_PTR_STOP_FIRST)
void TrailEventRunner_004164f0_20260605Reccmp::
    OtRunOxDeathEvent_20260605_ReccmpCountPtrStopFirst()
{
    TrailEventRunner_004164f0_20260605Reccmp* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260605Reccmp(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260605_RECCMP) + 0x96);
    register JourneyState_004164f0_20260605Reccmp* state_journey =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register short* stop_flags =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(state_journey) + 0x5a);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (state_journey->ox_sick != 0) {
            state_journey->ox_sick = 0;
            --oxen_remaining;
        }
    }

    *oxen_count = oxen_remaining;
    if (g_journeyState->oxen_count == 0) {
        *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) =
            static_cast<unsigned char>(
                *reinterpret_cast<unsigned char*>(
                    &g_journeyState->route_stop_flags) | 1);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}
#endif

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_COUNT_PTR_INT_STATE)
void TrailEventRunner_004164f0_20260605Reccmp::
    OtRunOxDeathEvent_20260605_ReccmpCountPtrIntState()
{
    TrailEventRunner_004164f0_20260605Reccmp* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260605Reccmp(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260605_RECCMP) + 0x96);
    register int state_handle =
        reinterpret_cast<int>(OT_READ_JOURNEY_STATE_20260605_RECCMP);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(state_handle) + 0x5a);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (*reinterpret_cast<short*>(
                reinterpret_cast<char*>(state_handle) + 0x98) != 0) {
            *reinterpret_cast<short*>(
                reinterpret_cast<char*>(state_handle) + 0x98) = 0;
            --oxen_remaining;
        }
    }

    *oxen_count = oxen_remaining;
    if (g_journeyState->oxen_count == 0) {
        *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) =
            static_cast<unsigned char>(
                *reinterpret_cast<unsigned char*>(
                    &g_journeyState->route_stop_flags) | 1);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}
#endif

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_STATE_PAIR_PTR_FIRST)
void TrailEventRunner_004164f0_20260605Reccmp::
    OtRunOxDeathEvent_20260605_ReccmpStatePairPtrFirst()
{
    TrailEventRunner_004164f0_20260605Reccmp* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260605Reccmp(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260605Reccmp* count_state =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register JourneyState_004164f0_20260605Reccmp* flag_state =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register short* oxen_count =
        reinterpret_cast<short*>(reinterpret_cast<char*>(count_state) + 0x96);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(flag_state) + 0x5a);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (flag_state->ox_sick != 0) {
            flag_state->ox_sick = 0;
            --oxen_remaining;
        }
    }

    *oxen_count = oxen_remaining;
    if (g_journeyState->oxen_count == 0) {
        *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) =
            static_cast<unsigned char>(
                *reinterpret_cast<unsigned char*>(
                    &g_journeyState->route_stop_flags) | 1);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}
#endif

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_STATE_PAIR_COUNT)
void TrailEventRunner_004164f0_20260605Reccmp::
    OtRunOxDeathEvent_20260605_ReccmpStatePairCount()
{
    TrailEventRunner_004164f0_20260605Reccmp* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260605Reccmp(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260605Reccmp* count_state =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register JourneyState_004164f0_20260605Reccmp* flag_state =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    short oxen_remaining = count_state->oxen_count;
    register short* oxen_count =
        reinterpret_cast<short*>(reinterpret_cast<char*>(count_state) + 0x96);
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(flag_state) + 0x5a);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (flag_state->ox_sick != 0) {
            flag_state->ox_sick = 0;
            --oxen_remaining;
        }
    }

    *oxen_count = oxen_remaining;
    if (g_journeyState->oxen_count == 0) {
        *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) =
            static_cast<unsigned char>(
                *reinterpret_cast<unsigned char*>(
                    &g_journeyState->route_stop_flags) | 1);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}
#endif

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_COUNT)
void TrailEventRunner_004164f0_20260605Reccmp::
    OtRunOxDeathEvent_20260605_ReccmpRegisterCount()
{
    TrailEventRunner_004164f0_20260605Reccmp* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260605Reccmp(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260605Reccmp* count_state =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register JourneyState_004164f0_20260605Reccmp* flag_state =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register short oxen_remaining = count_state->oxen_count;
    register short* oxen_count =
        reinterpret_cast<short*>(reinterpret_cast<char*>(count_state) + 0x96);
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(flag_state) + 0x5a);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (flag_state->ox_sick != 0) {
            flag_state->ox_sick = 0;
            --oxen_remaining;
        }
    }

    *oxen_count = oxen_remaining;
    if (g_journeyState->oxen_count == 0) {
        *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) =
            static_cast<unsigned char>(
                *reinterpret_cast<unsigned char*>(
                    &g_journeyState->route_stop_flags) | 1);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}
#endif

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ORIGINAL_COUNT)
void TrailEventRunner_004164f0_20260605Reccmp::
    OtRunOxDeathEvent_20260605_ReccmpOriginalCount()
{
    TrailEventRunner_004164f0_20260605Reccmp* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260605Reccmp(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260605Reccmp* count_state =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register JourneyState_004164f0_20260605Reccmp* flag_state =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    short original_ox_count = count_state->oxen_count;
    register short* oxen_count =
        reinterpret_cast<short*>(reinterpret_cast<char*>(count_state) + 0x96);
    short oxen_remaining = static_cast<short>(original_ox_count - 1);
    register unsigned short* stop_flags =
        reinterpret_cast<unsigned short*>(
            reinterpret_cast<char*>(flag_state) + 0x5a);
    unsigned short route_stop_flags = *stop_flags;
    unsigned short no_oxen_flag =
        static_cast<unsigned short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<unsigned short>(route_stop_flags ^ 1);
        }
        if (flag_state->ox_sick != 0) {
            flag_state->ox_sick = 0;
            oxen_remaining = static_cast<short>(original_ox_count - 2);
        }
    }

    *oxen_count = oxen_remaining;
    if (g_journeyState->oxen_count == 0) {
        *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) =
            static_cast<unsigned char>(
                *reinterpret_cast<unsigned char*>(
                    &g_journeyState->route_stop_flags) | 1);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}
#endif

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_SEEDED_MASK)
void TrailEventRunner_004164f0_20260605Reccmp::
    OtRunOxDeathEvent_20260605_ReccmpSeededMask()
{
    TrailEventRunner_004164f0_20260605Reccmp* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260605Reccmp();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260605Reccmp(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260605Reccmp* count_state =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    register JourneyState_004164f0_20260605Reccmp* flag_state =
        OT_READ_JOURNEY_STATE_20260605_RECCMP;
    short oxen_remaining = count_state->oxen_count;
    register short* oxen_count =
        reinterpret_cast<short*>(reinterpret_cast<char*>(count_state) + 0x96);
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(flag_state) + 0x5a);
    short route_stop_flags = *stop_flags;
    register int no_oxen_flag = reinterpret_cast<int>(flag_state);
    *reinterpret_cast<short*>(&no_oxen_flag) = route_stop_flags;
    no_oxen_flag &= 1;

    if (static_cast<short>(no_oxen_flag) != 0 && oxen_remaining > 0) {
        if (static_cast<short>(no_oxen_flag) != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (flag_state->ox_sick != 0) {
            flag_state->ox_sick = 0;
            --oxen_remaining;
        }
    }

    *oxen_count = oxen_remaining;
    if (g_journeyState->oxen_count == 0) {
        *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) =
            static_cast<unsigned char>(
                *reinterpret_cast<unsigned char*>(
                    &g_journeyState->route_stop_flags) | 1);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}
#endif

#pragma optimize("", on)

#endif
