// Default-disabled source-shape probes for OtRunOxDeathEvent @ 0x004164f0.
//
// Enable one probe at a time with /D OTWIN_ENABLE_OX_DEATH_20260603_*.
// The active manifest symbol remains in ox_death_event_80pct_wip.cpp.

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_BASELINE) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_STATE_FIRST) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_FLAG_SPLIT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_POINTER_TRIPLET) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_GHIDRA_TEMPS) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_COUNT_TEMP) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_RAW_BYTES) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_SEEDED_MASK) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_STOP_FIRST) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_REGISTER_COUNT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_DUAL_STOP_FIRST) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_RELOAD_BEFORE_COUNT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_INT_MASK_RELOAD) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_DECOMP_RELOADS) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_SHORT_ACCUM_COPY) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_REGISTERED_GHIDRA) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_STATE_FIRST_COUNT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_CHAR_BASE_SPLIT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_COUNT_PTR_THEN_GHIDRA) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_COUNT_PTR_INT_FLAG) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_POINTERS_FIRST_INT_FLAG) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_ALIAS_ACTIVE) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_EAX_MASK_ORDER) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_COUNT_SLOT_FIRST) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_SPLIT_LIVE_RANGE) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_STATE_PAIR_THEN_COUNT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_SEED_STATE_BEFORE_COUNT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_COUNT_STATE_CAST_SLOT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_WORKER_STATE_BEFORE_COUNT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_WORKER_FLAG_BEFORE_COUNT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_WORKER_INLINE_FLAG) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_WORKER_SEEDED_AFTER_RELOAD) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260604_WORKER_GHIDRA_REGISTER) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_POINTERS) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_MASK_COPY) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_ORIGINAL_COUNT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_PLAIN_INT_STATE_POINTERS) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260605_LATE_INT_STATE)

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
struct JourneyState_004164f0_20260603 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x3a];
    short oxen_count;
    short ox_sick;
};

struct TrailEventTextState_004164f0_20260603 {
    void* first_argument;

    void OtSetTrailEventTextDependency_20260603(int string_id);
};

struct TrailEventRunner_004164f0_20260603 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_20260603();
    void OtRunOxDeathEvent_20260603_Baseline();
    void OtRunOxDeathEvent_20260603_StateFirst();
    void OtRunOxDeathEvent_20260603_FlagSplit();
    void OtRunOxDeathEvent_20260603_PointerTriplet();
    void OtRunOxDeathEvent_20260603_GhidraTemps();
    void OtRunOxDeathEvent_20260603_CountTemp();
    void OtRunOxDeathEvent_20260603_RawBytes();
    void OtRunOxDeathEvent_20260603_SeededMask();
    void OtRunOxDeathEvent_20260603_StopFirst();
    void OtRunOxDeathEvent_20260603_RegisterCount();
    void OtRunOxDeathEvent_20260603_DualStopFirst();
    void OtRunOxDeathEvent_20260604_ReloadBeforeCount();
    void OtRunOxDeathEvent_20260604_IntMaskReload();
    void OtRunOxDeathEvent_20260604_DecompReloads();
    void OtRunOxDeathEvent_20260604_ShortAccumCopy();
    void OtRunOxDeathEvent_20260604_RegisteredGhidra();
    void OtRunOxDeathEvent_20260604_StateFirstCount();
    void OtRunOxDeathEvent_20260604_CharBaseSplit();
    void OtRunOxDeathEvent_20260604_CountPtrThenGhidra();
    void OtRunOxDeathEvent_20260604_CountPtrIntFlag();
    void OtRunOxDeathEvent_20260604_PointersFirstIntFlag();
    void OtRunOxDeathEvent_20260604_Agent2AliasActive();
    void OtRunOxDeathEvent_20260604_Agent2EaxMaskOrder();
    void OtRunOxDeathEvent_20260604_Agent2CountSlotFirst();
    void OtRunOxDeathEvent_20260604_Agent2SplitLiveRange();
    void OtRunOxDeathEvent_20260604_Agent2StatePairThenCount();
    void OtRunOxDeathEvent_20260604_Agent2SeedStateBeforeCount();
    void OtRunOxDeathEvent_20260604_Agent2CountStateCastSlot();
    void OtRunOxDeathEvent_20260604_WorkerStateBeforeCount();
    void OtRunOxDeathEvent_20260604_WorkerFlagBeforeCount();
    void OtRunOxDeathEvent_20260604_WorkerInlineFlag();
    void OtRunOxDeathEvent_20260604_WorkerSeededAfterReload();
    void OtRunOxDeathEvent_20260604_WorkerGhidraRegister();
    void OtRunOxDeathEvent_20260605_IntStatePointers();
    void OtRunOxDeathEvent_20260605_IntStateMaskCopy();
    void OtRunOxDeathEvent_20260605_IntStateOriginalCount();
    void OtRunOxDeathEvent_20260605_PlainIntStatePointers();
    void OtRunOxDeathEvent_20260605_LateIntState();
};
#pragma pack(pop)

extern "C" JourneyState_004164f0_20260603* g_journeyState;
extern "C" TrailEventTextState_004164f0_20260603 g_trailEventRuntimeState;

#define OT_READ_JOURNEY_STATE_20260603 \
    (*(JourneyState_004164f0_20260603* volatile *)&g_journeyState)
#define OT_READ_JOURNEY_BYTES_20260603 \
    (*(char* volatile *)&g_journeyState)

void TrailEventRunner_004164f0_20260603::
    OtPrimeActiveTrailEventContextDependency_20260603()
{
}

void TrailEventTextState_004164f0_20260603::
    OtSetTrailEventTextDependency_20260603(int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_BASELINE)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260603_Baseline()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_STATE_FIRST)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260603_StateFirst()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* count_state =
        OT_READ_JOURNEY_STATE_20260603;
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    register short* oxen_count = &count_state->oxen_count;
    register short* stop_flags = &state_journey->route_stop_flags;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_FLAG_SPLIT)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260603_FlagSplit()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    register short* stop_flags = &state_journey->route_stop_flags;
    register short route_stop_flags = *stop_flags;
    short no_oxen_flag = route_stop_flags;
    no_oxen_flag = static_cast<short>(no_oxen_flag & 1);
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_POINTER_TRIPLET)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260603_PointerTriplet()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* count_state =
        OT_READ_JOURNEY_STATE_20260603;
    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(count_state) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    register short* stop_flags =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(state_journey) + 0x5a);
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_GHIDRA_TEMPS)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260603_GhidraTemps()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* sick_state =
        OT_READ_JOURNEY_STATE_20260603;
    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    short original_ox_count = *oxen_count;
    short oxen_remaining = static_cast<short>(original_ox_count - 1);
    register unsigned short* stop_flags =
        reinterpret_cast<unsigned short*>(
            reinterpret_cast<char*>(sick_state) + 0x5a);
    unsigned short route_stop_flags = *stop_flags;
    unsigned short no_oxen_flag =
        static_cast<unsigned short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<unsigned short>(route_stop_flags ^ 1);
        }
        if (sick_state->ox_sick != 0) {
            sick_state->ox_sick = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_COUNT_TEMP)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260603_CountTemp()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* sick_state =
        OT_READ_JOURNEY_STATE_20260603;
    register short* stop_flags =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(sick_state) + 0x5a);
    short original_ox_count = *oxen_count;
    short oxen_remaining = static_cast<short>(original_ox_count - 1);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (sick_state->ox_sick != 0) {
            sick_state->ox_sick = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_RAW_BYTES)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260603_RawBytes()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register char* count_state = OT_READ_JOURNEY_BYTES_20260603;
    register char* sick_state = OT_READ_JOURNEY_BYTES_20260603;
    register short* oxen_count =
        reinterpret_cast<short*>(count_state + 0x96);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(sick_state + 0x5a);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (*reinterpret_cast<short*>(sick_state + 0x98) != 0) {
            *reinterpret_cast<short*>(sick_state + 0x98) = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_SEEDED_MASK)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260603_SeededMask()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    register short* stop_flags = &state_journey->route_stop_flags;
    short route_stop_flags = *stop_flags;
    int no_oxen_mask = reinterpret_cast<int>(state_journey);
    *reinterpret_cast<short*>(&no_oxen_mask) = route_stop_flags;
    no_oxen_mask = static_cast<short>(no_oxen_mask);
    no_oxen_mask &= 1;
    short oxen_remaining = *oxen_count;
    --oxen_remaining;

    if (static_cast<short>(no_oxen_mask) != 0 && oxen_remaining > 0) {
        if (static_cast<short>(no_oxen_mask) != 0) {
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_STOP_FIRST)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260603_StopFirst()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    register short* stop_flags = &state_journey->route_stop_flags;
    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_REGISTER_COUNT)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260603_RegisterCount()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_DUAL_STOP_FIRST)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260603_DualStopFirst()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* count_state =
        OT_READ_JOURNEY_STATE_20260603;
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    register short* stop_flags = &state_journey->route_stop_flags;
    register short* oxen_count = &count_state->oxen_count;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_RELOAD_BEFORE_COUNT)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_ReloadBeforeCount()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags = &state_journey->route_stop_flags;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_INT_MASK_RELOAD)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_IntMaskReload()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags = &state_journey->route_stop_flags;
    short route_stop_flags = *stop_flags;
    int no_oxen_mask = reinterpret_cast<int>(state_journey);
    *reinterpret_cast<short*>(&no_oxen_mask) = route_stop_flags;
    no_oxen_mask = static_cast<short>(no_oxen_mask);
    no_oxen_mask &= 1;

    if (static_cast<short>(no_oxen_mask) != 0 && oxen_remaining > 0) {
        if (static_cast<short>(no_oxen_mask) != 0) {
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_DECOMP_RELOADS)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_DecompReloads()
{
    unsigned short route_stop_flags;
    int sick_state;
    unsigned short no_oxen_flag;
    short original_ox_count;
    short oxen_remaining;
    short* oxen_count;
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    sick_state = reinterpret_cast<int>(OT_READ_JOURNEY_STATE_20260603);
    original_ox_count =
        *reinterpret_cast<short*>(OT_READ_JOURNEY_BYTES_20260603 + 0x96);
    oxen_count =
        reinterpret_cast<short*>(OT_READ_JOURNEY_BYTES_20260603 + 0x96);
    oxen_remaining = static_cast<short>(original_ox_count - 1);
    route_stop_flags =
        *reinterpret_cast<unsigned short*>(OT_READ_JOURNEY_BYTES_20260603 + 0x5a);
    no_oxen_flag = static_cast<unsigned short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *reinterpret_cast<unsigned short*>(
                OT_READ_JOURNEY_BYTES_20260603 + 0x5a) =
                static_cast<unsigned short>(route_stop_flags ^ 1);
        }
        if (*reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) != 0) {
            *reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_SHORT_ACCUM_COPY)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_ShortAccumCopy()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    register short* stop_flags = &state_journey->route_stop_flags;
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);
    short oxen_remaining_short = *oxen_count;
    int oxen_remaining = oxen_remaining_short;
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

    *oxen_count = static_cast<short>(oxen_remaining);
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_REGISTERED_GHIDRA)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_RegisteredGhidra()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* sick_state =
        OT_READ_JOURNEY_STATE_20260603;
    register unsigned short* stop_flags =
        reinterpret_cast<unsigned short*>(
            reinterpret_cast<char*>(sick_state) + 0x5a);
    short original_ox_count = *oxen_count;
    short oxen_remaining = static_cast<short>(original_ox_count - 1);
    unsigned short route_stop_flags = *stop_flags;
    unsigned short no_oxen_flag =
        static_cast<unsigned short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<unsigned short>(route_stop_flags ^ 1);
        }
        if (sick_state->ox_sick != 0) {
            sick_state->ox_sick = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_STATE_FIRST_COUNT)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_StateFirstCount()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* sick_state =
        OT_READ_JOURNEY_STATE_20260603;
    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags = &sick_state->route_stop_flags;
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (sick_state->ox_sick != 0) {
            sick_state->ox_sick = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_CHAR_BASE_SPLIT)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_CharBaseSplit()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register char* count_base = OT_READ_JOURNEY_BYTES_20260603;
    register JourneyState_004164f0_20260603* sick_state =
        OT_READ_JOURNEY_STATE_20260603;
    short oxen_remaining =
        *reinterpret_cast<short*>(count_base + 0x96);
    count_base += 0x96;
    --oxen_remaining;
    register unsigned short* stop_flags =
        reinterpret_cast<unsigned short*>(
            reinterpret_cast<char*>(sick_state) + 0x5a);
    unsigned short route_stop_flags = *stop_flags;
    unsigned short no_oxen_flag =
        static_cast<unsigned short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<unsigned short>(route_stop_flags ^ 1);
        }
        if (sick_state->ox_sick != 0) {
            sick_state->ox_sick = 0;
            --oxen_remaining;
        }
    }

    *reinterpret_cast<short*>(count_base) = oxen_remaining;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_COUNT_PTR_THEN_GHIDRA)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_CountPtrThenGhidra()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* sick_state =
        OT_READ_JOURNEY_STATE_20260603;
    short original_ox_count = *oxen_count;
    short oxen_remaining = static_cast<short>(original_ox_count - 1);
    register unsigned short* stop_flags =
        reinterpret_cast<unsigned short*>(
            reinterpret_cast<char*>(sick_state) + 0x5a);
    unsigned short route_stop_flags = *stop_flags;
    unsigned short no_oxen_flag =
        static_cast<unsigned short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<unsigned short>(route_stop_flags ^ 1);
        }
        if (sick_state->ox_sick != 0) {
            sick_state->ox_sick = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_COUNT_PTR_INT_FLAG)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_CountPtrIntFlag()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* sick_state =
        OT_READ_JOURNEY_STATE_20260603;
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register unsigned short* stop_flags =
        reinterpret_cast<unsigned short*>(
            reinterpret_cast<char*>(sick_state) + 0x5a);
    unsigned short route_stop_flags = *stop_flags;
    int no_oxen_flag = route_stop_flags;
    no_oxen_flag &= 1;

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<unsigned short>(route_stop_flags ^ 1);
        }
        if (sick_state->ox_sick != 0) {
            sick_state->ox_sick = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_POINTERS_FIRST_INT_FLAG)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_PointersFirstIntFlag()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* sick_state =
        OT_READ_JOURNEY_STATE_20260603;
    register unsigned short* stop_flags =
        reinterpret_cast<unsigned short*>(
            reinterpret_cast<char*>(sick_state) + 0x5a);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    unsigned short route_stop_flags = *stop_flags;
    int no_oxen_flag = route_stop_flags;
    no_oxen_flag &= 1;

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<unsigned short>(route_stop_flags ^ 1);
        }
        if (sick_state->ox_sick != 0) {
            sick_state->ox_sick = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_ALIAS_ACTIVE)
#pragma optimize("a", on)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_Agent2AliasActive()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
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
#pragma optimize("a", off)
#endif

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_EAX_MASK_ORDER)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_Agent2EaxMaskOrder()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags = &state_journey->route_stop_flags;
    short route_stop_flags = *stop_flags;
    int no_oxen_flag = reinterpret_cast<int>(state_journey);
    *reinterpret_cast<short*>(&no_oxen_flag) = route_stop_flags;
    no_oxen_flag = static_cast<short>(no_oxen_flag);
    no_oxen_flag &= 1;

    if (static_cast<short>(no_oxen_flag) != 0 && oxen_remaining > 0) {
        if (static_cast<short>(no_oxen_flag) != 0) {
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_COUNT_SLOT_FIRST)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_Agent2CountSlotFirst()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* count_state =
        OT_READ_JOURNEY_STATE_20260603;
    register short* oxen_count = &count_state->oxen_count;
    register JourneyState_004164f0_20260603* sick_state =
        OT_READ_JOURNEY_STATE_20260603;
    short original_ox_count = *oxen_count;
    short oxen_remaining = static_cast<short>(original_ox_count - 1);
    register short* stop_flags = &sick_state->route_stop_flags;
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (sick_state->ox_sick != 0) {
            sick_state->ox_sick = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_SPLIT_LIVE_RANGE)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_Agent2SplitLiveRange()
{
    TrailEventRunner_004164f0_20260603* event = this;
    short* oxen_count;
    short oxen_remaining;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    {
        register short* count_slot =
            reinterpret_cast<short*>(
                reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
        register JourneyState_004164f0_20260603* state_journey =
            OT_READ_JOURNEY_STATE_20260603;
        register short* stop_flags = &state_journey->route_stop_flags;
        short route_stop_flags = *stop_flags;
        short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

        oxen_count = count_slot;
        oxen_remaining = *count_slot;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_STATE_PAIR_THEN_COUNT)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_Agent2StatePairThenCount()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* count_state =
        OT_READ_JOURNEY_STATE_20260603;
    register JourneyState_004164f0_20260603* flag_state =
        OT_READ_JOURNEY_STATE_20260603;
    short oxen_remaining = count_state->oxen_count;
    register short* oxen_count = &count_state->oxen_count;
    --oxen_remaining;
    register short* stop_flags = &flag_state->route_stop_flags;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_SEED_STATE_BEFORE_COUNT)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_Agent2SeedStateBeforeCount()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    int no_oxen_flag = reinterpret_cast<int>(state_journey);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags = &state_journey->route_stop_flags;
    short route_stop_flags = *stop_flags;
    *reinterpret_cast<short*>(&no_oxen_flag) = route_stop_flags;
    no_oxen_flag = static_cast<short>(no_oxen_flag);
    no_oxen_flag &= 1;

    if (static_cast<short>(no_oxen_flag) != 0 && oxen_remaining > 0) {
        if (static_cast<short>(no_oxen_flag) != 0) {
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_COUNT_STATE_CAST_SLOT)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_Agent2CountStateCastSlot()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* count_state =
        OT_READ_JOURNEY_STATE_20260603;
    register JourneyState_004164f0_20260603* flag_state =
        OT_READ_JOURNEY_STATE_20260603;
    short oxen_remaining = count_state->oxen_count;
    count_state = reinterpret_cast<JourneyState_004164f0_20260603*>(
        reinterpret_cast<char*>(count_state) + 0x96);
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(flag_state) + 0x5a);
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

    *reinterpret_cast<short*>(count_state) = oxen_remaining;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_WORKER_STATE_BEFORE_COUNT)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_WorkerStateBeforeCount()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* count_state =
        OT_READ_JOURNEY_STATE_20260603;
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(count_state) + 0x96);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(state_journey) + 0x5a);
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_WORKER_FLAG_BEFORE_COUNT)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_WorkerFlagBeforeCount()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    register short* stop_flags =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(state_journey) + 0x5a);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);
    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_WORKER_INLINE_FLAG)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_WorkerInlineFlag()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    register short* stop_flags = &state_journey->route_stop_flags;
    short route_stop_flags = *stop_flags;
    short oxen_remaining = *oxen_count;
    --oxen_remaining;

    if ((route_stop_flags & 1) != 0 && oxen_remaining > 0) {
        if ((route_stop_flags & 1) != 0) {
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_WORKER_SEEDED_AFTER_RELOAD)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_WorkerSeededAfterReload()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register JourneyState_004164f0_20260603* state_journey =
        OT_READ_JOURNEY_STATE_20260603;
    register short* stop_flags = &state_journey->route_stop_flags;
    short route_stop_flags = *stop_flags;
    int no_oxen_flag = reinterpret_cast<int>(state_journey);
    *reinterpret_cast<short*>(&no_oxen_flag) = route_stop_flags;
    no_oxen_flag &= 1;
    short oxen_remaining = *oxen_count;
    --oxen_remaining;

    if (static_cast<short>(no_oxen_flag) != 0 && oxen_remaining > 0) {
        if (static_cast<short>(no_oxen_flag) != 0) {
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260604_WORKER_GHIDRA_REGISTER)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260604_WorkerGhidraRegister()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0_20260603* count_state =
        OT_READ_JOURNEY_STATE_20260603;
    register JourneyState_004164f0_20260603* sick_state =
        OT_READ_JOURNEY_STATE_20260603;
    short original_ox_count = count_state->oxen_count;
    register short* oxen_count = &count_state->oxen_count;
    short oxen_remaining = static_cast<short>(original_ox_count - 1);
    register unsigned short* stop_flags =
        reinterpret_cast<unsigned short*>(&sick_state->route_stop_flags);
    unsigned short route_stop_flags = *stop_flags;
    unsigned short no_oxen_flag =
        static_cast<unsigned short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<unsigned short>(route_stop_flags ^ 1);
        }
        if (sick_state->ox_sick != 0) {
            sick_state->ox_sick = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_POINTERS)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260605_IntStatePointers()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register int sick_state =
        reinterpret_cast<int>(OT_READ_JOURNEY_STATE_20260603);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(sick_state) + 0x5a);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (*reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) != 0) {
            *reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_MASK_COPY)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260605_IntStateMaskCopy()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register int sick_state =
        reinterpret_cast<int>(OT_READ_JOURNEY_STATE_20260603);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(sick_state) + 0x5a);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = route_stop_flags;
    no_oxen_flag = static_cast<short>(no_oxen_flag & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (*reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) != 0) {
            *reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_ORIGINAL_COUNT)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260605_IntStateOriginalCount()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    register int sick_state =
        reinterpret_cast<int>(OT_READ_JOURNEY_STATE_20260603);
    short original_ox_count = *oxen_count;
    short oxen_remaining = static_cast<short>(original_ox_count - 1);
    register short* stop_flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(sick_state) + 0x5a);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (*reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) != 0) {
            *reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_PLAIN_INT_STATE_POINTERS)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260605_PlainIntStatePointers()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    int sick_state = reinterpret_cast<int>(OT_READ_JOURNEY_STATE_20260603);
    short oxen_remaining = *oxen_count;
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(sick_state) + 0x5a);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (*reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) != 0) {
            *reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) = 0;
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

#if defined(OTWIN_ENABLE_OX_DEATH_20260605_LATE_INT_STATE)
void TrailEventRunner_004164f0_20260603::
    OtRunOxDeathEvent_20260605_LateIntState()
{
    TrailEventRunner_004164f0_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_20260603(0x2e5);
    g_journeyState->ox_sick = 0;

    register short* oxen_count =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(OT_READ_JOURNEY_STATE_20260603) + 0x96);
    short oxen_remaining = *oxen_count;
    register int sick_state =
        reinterpret_cast<int>(OT_READ_JOURNEY_STATE_20260603);
    --oxen_remaining;
    register short* stop_flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(sick_state) + 0x5a);
    short route_stop_flags = *stop_flags;
    short no_oxen_flag = static_cast<short>(route_stop_flags & 1);

    if (no_oxen_flag != 0 && oxen_remaining > 0) {
        if (no_oxen_flag != 0) {
            *stop_flags = static_cast<short>(route_stop_flags ^ 1);
        }
        if (*reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) != 0) {
            *reinterpret_cast<short*>(
                reinterpret_cast<char*>(sick_state) + 0x98) = 0;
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
