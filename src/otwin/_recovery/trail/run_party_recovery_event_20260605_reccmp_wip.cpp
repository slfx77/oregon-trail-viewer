// Default-disabled reccmp-guided probes for OtRunPartyRecoveryEvent
// @ 0x004165f0. The accepted manifest symbol remains elsewhere.

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_ONE_AFTER_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_RAW_ONE_AFTER_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_VOLATILE_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_ALIAS_CALL_SPLIT) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_HELPER_PENDING) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_PENDING_POINTER) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_VOLATILE_POINTER_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_VOLATILE_BASE_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_REGISTER_ONE_PLAIN) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_REVERSED_COMPARE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_NE_GOTO)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(
    const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma pack(push, 1)
struct JourneyState_004165f0_20260605_reccmp {
    char reserved_000[0xc0];
    char party_member_names[5][15];
};

struct TrailEventTextState_004165f0_20260605_reccmp {
    void* first_argument;

    void OtSetTrailEventTextDependency_004165f0_20260605_reccmp(int string_id);
};

struct TrailEventRunner_004165f0_20260605_reccmp {
    char reserved_00[6];
    short message_count;
    char reserved_08[0x22];
    int party_member_event_pending[5];

    void OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    void OtRunPartyRecoveryEventOneAfterIndex_20260605_ReccmpWip();
    void OtRunPartyRecoveryEventRawOneAfterIndex_20260605_ReccmpWip();
    void OtRunPartyRecoveryEventVolatileOne_20260605_ReccmpWip();
    void OtRunPartyRecoveryEventAliasCallSplit_20260605_ReccmpWip();
    void OtRunPartyRecoveryEventHelperPending_20260605_ReccmpWip();
    void OtRunPartyRecoveryEventPendingPointer_20260605_ReccmpWip();
    void OtRunPartyRecoveryEventVolatilePointerOne_20260605_ReccmpWip();
    void OtRunPartyRecoveryEventVolatileBaseOne_20260605_ReccmpWip();
    void OtRunPartyRecoveryEventRegisterOnePlain_20260605_ReccmpWip();
    void OtRunPartyRecoveryEventReversedCompare_20260605_ReccmpWip();
    void OtRunPartyRecoveryEventNeGoto_20260605_ReccmpWip();
};
#pragma pack(pop)

extern "C" JourneyState_004165f0_20260605_reccmp* g_journeyState;
extern "C" TrailEventTextState_004165f0_20260605_reccmp
    g_trailEventRuntimeState;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];

void TrailEventRunner_004165f0_20260605_reccmp::
    OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp()
{
}

void TrailEventTextState_004165f0_20260605_reccmp::
    OtSetTrailEventTextDependency_004165f0_20260605_reccmp(int)
{
}

#define OT_PARTY_RECOVERY_RECCMP_PENDING(event_, index_) \
    (*reinterpret_cast<int*>( \
        reinterpret_cast<char*>(event_) + 0x2a + static_cast<int>(index_) * 4))

static int OtPendingRecoveryValue_20260605_Reccmp(
    TrailEventRunner_004165f0_20260605_reccmp* event,
    int index)
{
    return event->party_member_event_pending[index];
}

#pragma optimize("s", off)
#pragma optimize("t", on)

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_ONE_AFTER_INDEX)
void TrailEventRunner_004165f0_20260605_reccmp::
    OtRunPartyRecoveryEventOneAfterIndex_20260605_ReccmpWip()
{
    short member_slot = 0;
    register int member_index;
    int one;

    one = 1;
    OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    do {
        member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_20260605_reccmp(0x2c8);
            member_index = static_cast<short>(member_index);
            party_member_event_pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                message_count == one) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_RAW_ONE_AFTER_INDEX)
void TrailEventRunner_004165f0_20260605_reccmp::
    OtRunPartyRecoveryEventRawOneAfterIndex_20260605_ReccmpWip()
{
    short member_slot = 0;
    register int member_index;
    int one;

    one = 1;
    OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    do {
        member_index = member_slot;
        if (OT_PARTY_RECOVERY_RECCMP_PENDING(this, member_index) == one) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_20260605_reccmp(0x2c8);
            member_index = static_cast<short>(member_index);
            OT_PARTY_RECOVERY_RECCMP_PENDING(this, member_index) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                message_count == one) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_VOLATILE_ONE)
void TrailEventRunner_004165f0_20260605_reccmp::
    OtRunPartyRecoveryEventVolatileOne_20260605_ReccmpWip()
{
    short member_slot = 0;
    volatile int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_20260605_reccmp(0x2c8);
            member_index = static_cast<short>(member_index);
            party_member_event_pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                message_count == one) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_ALIAS_CALL_SPLIT)
void TrailEventRunner_004165f0_20260605_reccmp::
    OtRunPartyRecoveryEventAliasCallSplit_20260605_ReccmpWip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    do {
        int member_index = member_slot;
        int pending = party_member_event_pending[member_index];
        if (pending == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_20260605_reccmp(0x2c8);
            member_index = static_cast<short>(member_index);
            party_member_event_pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                message_count == one) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_HELPER_PENDING)
void TrailEventRunner_004165f0_20260605_reccmp::
    OtRunPartyRecoveryEventHelperPending_20260605_ReccmpWip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    do {
        int member_index = member_slot;
        if (OtPendingRecoveryValue_20260605_Reccmp(this, member_index) == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_20260605_reccmp(0x2c8);
            member_index = static_cast<short>(member_index);
            party_member_event_pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                message_count == one) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_REGISTER_ONE_PLAIN)
void TrailEventRunner_004165f0_20260605_reccmp::
    OtRunPartyRecoveryEventRegisterOnePlain_20260605_ReccmpWip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_20260605_reccmp(0x2c8);
            party_member_event_pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                message_count == one) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_REVERSED_COMPARE)
void TrailEventRunner_004165f0_20260605_reccmp::
    OtRunPartyRecoveryEventReversedCompare_20260605_ReccmpWip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    do {
        int member_index = member_slot;
        if (1 == party_member_event_pending[member_index]) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_20260605_reccmp(0x2c8);
            party_member_event_pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                1 == message_count) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_NE_GOTO)
void TrailEventRunner_004165f0_20260605_reccmp::
    OtRunPartyRecoveryEventNeGoto_20260605_ReccmpWip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] != one) {
            goto next_member;
        }
        g_trailEventRuntimeState.first_argument =
            &g_journeyState->party_member_names[member_index][0];
        g_trailEventRuntimeState.
            OtSetTrailEventTextDependency_004165f0_20260605_reccmp(0x2c8);
        member_index = static_cast<short>(member_index);
        party_member_event_pending[member_index] = 0;

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            message_count == one) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
next_member:
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_PENDING_POINTER)
void TrailEventRunner_004165f0_20260605_reccmp::
    OtRunPartyRecoveryEventPendingPointer_20260605_ReccmpWip()
{
    short member_slot = 0;
    int* pending = party_member_event_pending;

    OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    do {
        int member_index = member_slot;
        if (pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_20260605_reccmp(0x2c8);
            pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                message_count == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_VOLATILE_POINTER_ONE)
void TrailEventRunner_004165f0_20260605_reccmp::
    OtRunPartyRecoveryEventVolatilePointerOne_20260605_ReccmpWip()
{
    short member_slot = 0;
    volatile int* pending = party_member_event_pending;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    do {
        int member_index = member_slot;
        if (pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_20260605_reccmp(0x2c8);
            pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                message_count == one) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_RECCMP_VOLATILE_BASE_ONE)
void TrailEventRunner_004165f0_20260605_reccmp::
    OtRunPartyRecoveryEventVolatileBaseOne_20260605_ReccmpWip()
{
    short member_slot = 0;
    volatile char* event_base = reinterpret_cast<char*>(this);
    register int one = 1;

    reinterpret_cast<TrailEventRunner_004165f0_20260605_reccmp*>(
        const_cast<char*>(event_base))->
        OtPrimeActiveTrailEventContextDependency_004165f0_20260605_reccmp();
    do {
        int member_index = member_slot;
        if (*reinterpret_cast<volatile int*>(
                const_cast<char*>(event_base) + 0x2a + member_index * 4) ==
            one) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_20260605_reccmp(0x2c8);
            *reinterpret_cast<volatile int*>(
                const_cast<char*>(event_base) + 0x2a + member_index * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(
                    const_cast<char*>(event_base) + 6) == one) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(
                            const_cast<char*>(event_base) + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#pragma optimize("", on)

#undef OT_PARTY_RECOVERY_RECCMP_PENDING

#endif
