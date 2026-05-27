// Extra semantic recovery candidates for OtRunPartyRecoveryEvent @ 0x004165f0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_004165f0_extra {
    char reserved_000[0xc0];
    char party_member_names[5][15];
};

struct TrailEventTextState_004165f0_extra {
    void* first_argument;

    void OtSetTrailEventTextDependency_004165f0_extra(int string_id);
};

struct TrailEventRunner_004165f0_extra {
    char reserved_00[6];
    short message_count;
    char reserved_08[0x22];
    int party_member_event_pending[5];

    void OtPrimeActiveTrailEventContextDependency_004165f0_extra();
};
#pragma pack(pop)

extern "C" JourneyState_004165f0_extra* g_journeyState;
extern "C" TrailEventTextState_004165f0_extra g_trailEventRuntimeState;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

void TrailEventRunner_004165f0_extra::OtPrimeActiveTrailEventContextDependency_004165f0_extra()
{
}

void TrailEventTextState_004165f0_extra::OtSetTrailEventTextDependency_004165f0_extra(int)
{
}

static void __fastcall OtSendPartyRecoveryMessage_004165f0(
    TrailEventRunner_004165f0_extra* event)
{
    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __fastcall OtRunPartyRecoveryEvent_000165f0_ExtraIndexOuter(
    TrailEventRunner_004165f0_extra* event)
{
    short slot = 0;
    int member_index;

    event->OtPrimeActiveTrailEventContextDependency_004165f0_extra();
    do {
        member_index = slot;
        if (event->party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.OtSetTrailEventTextDependency_004165f0_extra(0x2c8);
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
        ++slot;
    } while (slot < 5);
}

extern "C" void __fastcall OtRunPartyRecoveryEvent_000165f0_ExtraVolatileFlags(
    TrailEventRunner_004165f0_extra* event)
{
    short slot = 0;

    event->OtPrimeActiveTrailEventContextDependency_004165f0_extra();
    do {
        int member_index = slot;
        volatile int* pending_flags = event->party_member_event_pending;
        if (pending_flags[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.OtSetTrailEventTextDependency_004165f0_extra(0x2c8);
            pending_flags[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                event->message_count == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(event->message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++slot;
    } while (slot < 5);
}

extern "C" void __fastcall OtRunPartyRecoveryEvent_000165f0_ExtraByteOffsetFlags(
    TrailEventRunner_004165f0_extra* event)
{
    short slot = 0;
    char* event_bytes = reinterpret_cast<char*>(event);

    event->OtPrimeActiveTrailEventContextDependency_004165f0_extra();
    do {
        int member_index = slot;
        if (*reinterpret_cast<int*>(event_bytes + 0x2a + member_index * 4) == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.OtSetTrailEventTextDependency_004165f0_extra(0x2c8);
            *reinterpret_cast<int*>(event_bytes + 0x2a + member_index * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                event->message_count == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(event->message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++slot;
    } while (slot < 5);
}

extern "C" void __fastcall OtRunPartyRecoveryEvent_000165f0_ExtraNoSharedSend(
    TrailEventRunner_004165f0_extra* event)
{
    short slot = 0;

    event->OtPrimeActiveTrailEventContextDependency_004165f0_extra();
    do {
        int member_index = slot;
        if (event->party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.OtSetTrailEventTextDependency_004165f0_extra(0x2c8);
            event->party_member_event_pending[member_index] = 0;
            OtSendPartyRecoveryMessage_004165f0(event);
        }
        ++slot;
    } while (slot < 5);
}

#pragma optimize("g", off)
extern "C" void __fastcall OtRunPartyRecoveryEvent_000165f0_ExtraGlobalOptOff(
    TrailEventRunner_004165f0_extra* event)
{
    short slot = 0;

    event->OtPrimeActiveTrailEventContextDependency_004165f0_extra();
    do {
        int member_index = slot;
        if (event->party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.OtSetTrailEventTextDependency_004165f0_extra(0x2c8);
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
        ++slot;
    } while (slot < 5);
}
#pragma optimize("g", on)

extern "C" void __fastcall OtRunPartyRecoveryEvent_000165f0_ExtraRegisterByteOffset(
    TrailEventRunner_004165f0_extra* event)
{
    short slot = 0;

    event->OtPrimeActiveTrailEventContextDependency_004165f0_extra();
    do {
        register int member_index = slot;
        if (*reinterpret_cast<int*>(
                reinterpret_cast<char*>(event) + 0x2a + member_index * 4) == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.OtSetTrailEventTextDependency_004165f0_extra(0x2c8);
            *reinterpret_cast<int*>(
                reinterpret_cast<char*>(event) + 0x2a + member_index * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                event->message_count == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(event->message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++slot;
    } while (slot < 5);
}

extern "C" void __fastcall OtRunPartyRecoveryEvent_000165f0_ExtraSplitFlagAccess(
    TrailEventRunner_004165f0_extra* event)
{
    short slot = 0;

    event->OtPrimeActiveTrailEventContextDependency_004165f0_extra();
    do {
        int member_index = slot;
        if (event->party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.OtSetTrailEventTextDependency_004165f0_extra(0x2c8);
            reinterpret_cast<int*>(
                reinterpret_cast<char*>(event) + 0x2a)[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                event->message_count == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(event->message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++slot;
    } while (slot < 5);
}

extern "C" void __fastcall OtRunPartyRecoveryEvent_000165f0_ExtraShortSubscript(
    TrailEventRunner_004165f0_extra* event)
{
    short slot = 0;

    event->OtPrimeActiveTrailEventContextDependency_004165f0_extra();
    do {
        if (event->party_member_event_pending[slot] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[slot][0];
            g_trailEventRuntimeState.OtSetTrailEventTextDependency_004165f0_extra(0x2c8);
            event->party_member_event_pending[slot] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                event->message_count == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(event->message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++slot;
    } while (slot < 5);
}

#pragma optimize("", on)
