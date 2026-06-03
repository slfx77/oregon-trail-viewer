// Default-disabled source-shape probes for OtRunOxDeathEvent @ 0x004164f0.
//
// Enable one probe at a time with /D OTWIN_ENABLE_OX_DEATH_20260603_*.
// The active manifest symbol remains in ox_death_event_80pct_wip.cpp.

#if defined(OTWIN_ENABLE_OX_DEATH_20260603_BASELINE) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_STATE_FIRST) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_FLAG_SPLIT) || \
    defined(OTWIN_ENABLE_OX_DEATH_20260603_POINTER_TRIPLET)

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
};
#pragma pack(pop)

extern "C" JourneyState_004164f0_20260603* g_journeyState;
extern "C" TrailEventTextState_004164f0_20260603 g_trailEventRuntimeState;

#define OT_READ_JOURNEY_STATE_20260603 \
    (*(JourneyState_004164f0_20260603* volatile *)&g_journeyState)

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

#pragma optimize("", on)

#endif
