// Semantic recovery candidate for OtRunPartyRecoveryEvent @ 0x004165f0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_004165f0 {
    char reserved_000[0xc0];
    char party_member_names[5][15];
};

struct TrailEventTextState_004165f0 {
    void* first_argument;

    void OtSetTrailEventTextDependency_004165f0(int string_id);
};

struct TrailEventRunner_004165f0 {
    char reserved_00[6];
    short message_count;
    char reserved_08[0x22];
    int party_member_event_pending[5];

    void OtPrimeActiveTrailEventContextDependency_004165f0();
};
#pragma pack(pop)

extern "C" JourneyState_004165f0* g_journeyState;
extern "C" TrailEventTextState_004165f0 g_trailEventRuntimeState;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

void TrailEventRunner_004165f0::OtPrimeActiveTrailEventContextDependency_004165f0()
{
}

void TrailEventTextState_004165f0::OtSetTrailEventTextDependency_004165f0(int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Emits each queued "member is well again" message, then clears the member's
// pending recovery flag so the notice is only shown once.
extern "C" void __fastcall OtRunPartyRecoveryEvent_000165f0_SemanticCandidate(
    TrailEventRunner_004165f0* event)
{
    short member_slot = 0;

    event->OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (event->party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.OtSetTrailEventTextDependency_004165f0(0x2c8);
            event->party_member_event_pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                event->message_count == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(event->message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}

#pragma optimize("", on)
