// Semantic recovery candidate for OtRunOxDeathEvent @ 0x004164f0.
//
// Guarded out by default: linking this active WIP perturbs the accepted
// write_char manifest row even though the target row is not promoted. Define
// OTWIN_ENABLE_OX_DEATH_EVENT_80PCT_WIP for one-symbol diff experiments.

#if defined(OTWIN_ENABLE_OX_DEATH_EVENT_80PCT_WIP)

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
struct JourneyState_004164f0 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x3a];
    short oxen_count;
    short ox_sick;
};

struct TrailEventTextState_004164f0 {
    void* first_argument;

    void OtSetTrailEventTextDependency_004164f0(int string_id);
};

struct TrailEventRunner_004164f0 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_004164f0();
    void OtRunOxDeathEvent_000164f0_SemanticCandidate();
};
#pragma pack(pop)

extern "C" JourneyState_004164f0* g_journeyState;
extern "C" TrailEventTextState_004164f0 g_trailEventRuntimeState;

#define OT_READ_JOURNEY_STATE_004164F0 \
    (*(JourneyState_004164f0* volatile *)&g_journeyState)

void TrailEventRunner_004164f0::OtPrimeActiveTrailEventContextDependency_004164f0()
{
}

void TrailEventTextState_004164f0::OtSetTrailEventTextDependency_004164f0(int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Runs the ox-death event: clear the sick-ox state, consume one ox, clear the
// route-stop no-oxen bit when the loss leaves oxen available, and post the
// formatted event text.
void TrailEventRunner_004164f0::OtRunOxDeathEvent_000164f0_SemanticCandidate()
{
    TrailEventRunner_004164f0* event = this;

    event->OtPrimeActiveTrailEventContextDependency_004164f0();
    g_trailEventRuntimeState.OtSetTrailEventTextDependency_004164f0(0x2e5);
    g_journeyState->ox_sick = 0;

    register JourneyState_004164f0* state_journey = OT_READ_JOURNEY_STATE_004164F0;
    JourneyState_004164f0* ox_journey = OT_READ_JOURNEY_STATE_004164F0;
    register short* oxen_count = &ox_journey->oxen_count;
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
                *reinterpret_cast<unsigned char*>(&g_journeyState->route_stop_flags) | 1);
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

#pragma optimize("", on)

#endif
