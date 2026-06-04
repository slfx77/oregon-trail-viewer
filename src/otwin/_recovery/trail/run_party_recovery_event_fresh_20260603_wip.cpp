// Fresh default-disabled source-shape probes for OtRunPartyRecoveryEvent
// @ 0x004165f0. The accepted manifest symbol remains elsewhere.

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_EXTERN_TYPED) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_EXTERN_RAW) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_REGISTER_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_FIELD) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_BASE_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_PENDING_OFFSET) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_RELOAD_INDEX_CLEAR) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_INDEX_ALIAS) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_BASE_OFFSET_ALIAS) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SIZE_TYPED) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SIZE_RAW) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_DIRECT_SHORT_SUBSCRIPT) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SHORT_CAST_SUBSCRIPT) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_FOR_LOOP) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_INDEX_NAME_OFFSET) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_INDEX_AFTER_COUNT) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_GOTO_SKIP) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_INDEX_AND_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_BASE_SUBSCRIPT) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_BASE_RECOMPUTE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_BASE_ONE_RECOMPUTE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_ARRAY_CAST) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SPLIT_VOLATILE_BLOCKS) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_STANDALONE_INT_RAW) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_STANDALONE_INT_REGISTER) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_STANDALONE_INT_RELOAD_CLEAR) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_STANDALONE_INT_SHORT_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_METHOD_EVENT_INT) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_PENDING_VALUE_LOCAL) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_PENDING_VALUE_INT_RAW) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_CLEAR_INT_AFTER_FORMAT) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_CLEAR_BASE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_NO_GLOBAL_INT_RAW) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_REGISTER_EVENT_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_CLEAR_SHORT_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_EVENT_BASE_REGISTER) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_BOTH) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_INDEX_THEN_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_LOCAL_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_SHORT_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_SHORT_ONE)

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
struct JourneyState_004165f0_fresh {
    char reserved_000[0xc0];
    char party_member_names[5][15];
};

struct TrailEventTextState_004165f0_fresh {
    void* first_argument;

    void OtSetTrailEventTextDependency_004165f0_fresh(int string_id);
};

struct TrailEventRunner_004165f0_fresh {
    char reserved_00[6];
    short message_count;
    char reserved_08[0x22];
    int party_member_event_pending[5];

    void OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    void OtRunPartyRecoveryEventExternTyped_20260603_Wip();
    void OtRunPartyRecoveryEventExternRaw_20260603_Wip();
    void OtRunPartyRecoveryEventRegisterOne_20260603_Wip();
    void OtRunPartyRecoveryEventVolatileBaseOne_20260603_Wip();
    void OtRunPartyRecoveryEventPendingOffset_20260603_Wip();
    void OtRunPartyRecoveryEventReloadIndexClear_20260603_Wip();
    void OtRunPartyRecoveryEventIndexAlias_20260603_Wip();
    void OtRunPartyRecoveryEventBaseOffsetAlias_20260603_Wip();
    void OtRunPartyRecoveryEventSizeTyped_20260603_Wip();
    void OtRunPartyRecoveryEventSizeRaw_20260603_Wip();
    void OtRunPartyRecoveryEventDirectShortSubscript_20260603_Wip();
    void OtRunPartyRecoveryEventShortCastSubscript_20260603_Wip();
    void OtRunPartyRecoveryEventVolatileIndex_20260603_Wip();
    void OtRunPartyRecoveryEventForLoop_20260603_Wip();
    void OtRunPartyRecoveryEventIndexNameOffset_20260603_Wip();
    void OtRunPartyRecoveryEventIndexAfterCount_20260603_Wip();
    void OtRunPartyRecoveryEventGotoSkip_20260603_Wip();
    void OtRunPartyRecoveryEventIndexAndOne_20260603_Wip();
    void OtRunPartyRecoveryEventVolatileBaseSubscript_20260603_Wip();
    void OtRunPartyRecoveryEventVolatileBaseRecompute_20260603_Wip();
    void OtRunPartyRecoveryEventVolatileBaseOneRecompute_20260603_Wip();
    void OtRunPartyRecoveryEventVolatileArrayCast_20260603_Wip();
    void OtRunPartyRecoveryEventSplitVolatileBlocks_20260603_Wip();
    void OtRunPartyRecoveryEventMethodEventInt_20260604_Wip();
    void OtRunPartyRecoveryEventPendingValueLocal_20260604_Wip();
    void OtRunPartyRecoveryEventPendingValueIntRaw_20260604_Wip();
    void OtRunPartyRecoveryEventClearIntAfterFormat_20260604_Wip();
    void OtRunPartyRecoveryEventVolatileClearBase_20260604_Wip();
    void OtRunPartyRecoveryEventRegisterEventIndex_20260604_Wip();
    void OtRunPartyRecoveryEventClearShortIndex_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignIndex_20260604_Wip();
    void OtRunPartyRecoveryEventEventBaseRegister_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignRegisterIndex_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignRegisterOne_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignRegisterBoth_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignIndexThenOne_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignLocalOne_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignShortOne_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignRegisterShortOne_20260604_Wip();
};

struct TrailEventRunnerVolatile_004165f0_fresh {
    char reserved_00[6];
    short message_count;
    char reserved_08[0x22];
    volatile int party_member_event_pending[5];

    void OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    void OtRunPartyRecoveryEventVolatileField_20260603_Wip();
};
#pragma pack(pop)

extern "C" JourneyState_004165f0_fresh* g_journeyState;
extern "C" TrailEventTextState_004165f0_fresh g_trailEventRuntimeState;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];

void TrailEventRunner_004165f0_fresh::
    OtPrimeActiveTrailEventContextDependency_004165f0_fresh()
{
}

void TrailEventRunnerVolatile_004165f0_fresh::
    OtPrimeActiveTrailEventContextDependency_004165f0_fresh()
{
}

void TrailEventTextState_004165f0_fresh::
    OtSetTrailEventTextDependency_004165f0_fresh(int)
{
}

#define OT_PARTY_RECOVERY_PENDING_FRESH(event_, index_) \
    (*reinterpret_cast<int*>( \
        reinterpret_cast<char*>(event_) + 0x2a + static_cast<int>(index_) * 4))

#pragma optimize("s", off)
#pragma optimize("t", on)

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_EXTERN_TYPED)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventExternTyped_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            party_member_event_pending[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_EXTERN_RAW)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventExternRaw_20260603_Wip()
{
    short member_slot;
    int member_index;

    member_slot = 0;
    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        if (OT_PARTY_RECOVERY_PENDING_FRESH(this, member_index) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            OT_PARTY_RECOVERY_PENDING_FRESH(this, member_index) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(reinterpret_cast<char*>(this) + 6) ==
                    1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(
                            reinterpret_cast<char*>(this) + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        member_slot = static_cast<short>(member_slot + 1);
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_REGISTER_ONE)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventRegisterOne_20260603_Wip()
{
    short member_slot = 0;
    register int one = 1;
    register int member_index;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_FIELD)
void TrailEventRunnerVolatile_004165f0_fresh::
    OtRunPartyRecoveryEventVolatileField_20260603_Wip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_BASE_ONE)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventVolatileBaseOne_20260603_Wip()
{
    short member_slot = 0;
    register int one = 1;
    register int member_index;
    volatile int* pending_flags = party_member_event_pending;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        if (pending_flags[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            pending_flags[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_PENDING_OFFSET)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventPendingOffset_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        int pending_offset = member_index * 4 + 0x2a;
        if (*reinterpret_cast<int*>(
                reinterpret_cast<char*>(this) + pending_offset) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            *reinterpret_cast<int*>(
                reinterpret_cast<char*>(this) + pending_offset) = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_RELOAD_INDEX_CLEAR)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventReloadIndexClear_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            member_index = member_slot;
            party_member_event_pending[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_INDEX_ALIAS)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventIndexAlias_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        int name_index = member_index;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[name_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            party_member_event_pending[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_BASE_OFFSET_ALIAS)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventBaseOffsetAlias_20260603_Wip()
{
    short member_slot = 0;
    char* event_base = reinterpret_cast<char*>(this);

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (*reinterpret_cast<int*>(
                event_base + 0x2a + member_index * 4) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            *reinterpret_cast<int*>(
                event_base + 0x2a + member_index * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(event_base + 6) == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(event_base + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SIZE_TYPED)
#pragma optimize("s", on)
#pragma optimize("t", off)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventSizeTyped_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            party_member_event_pending[member_index] = 0;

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
#pragma optimize("s", off)
#pragma optimize("t", on)
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SIZE_RAW)
#pragma optimize("s", on)
#pragma optimize("t", off)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventSizeRaw_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (OT_PARTY_RECOVERY_PENDING_FRESH(this, member_index) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            OT_PARTY_RECOVERY_PENDING_FRESH(this, member_index) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(reinterpret_cast<char*>(this) + 6) ==
                    1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(
                            reinterpret_cast<char*>(this) + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#pragma optimize("s", off)
#pragma optimize("t", on)
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_DIRECT_SHORT_SUBSCRIPT)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventDirectShortSubscript_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        if (party_member_event_pending[member_slot] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_slot][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            party_member_event_pending[member_slot] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SHORT_CAST_SUBSCRIPT)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventShortCastSubscript_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        if (party_member_event_pending[static_cast<short>(member_slot)] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[
                    static_cast<short>(member_slot)][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            party_member_event_pending[static_cast<short>(member_slot)] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_INDEX)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventVolatileIndex_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        volatile int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            party_member_event_pending[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_FOR_LOOP)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventForLoop_20260603_Wip()
{
    short member_slot;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    for (member_slot = 0; member_slot < 5; ++member_slot) {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            party_member_event_pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                message_count == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
    }
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_INDEX_NAME_OFFSET)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventIndexNameOffset_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        int name_offset = member_index * 0x0f;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) + name_offset + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            party_member_event_pending[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_INDEX_AFTER_COUNT)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventIndexAfterCount_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                message_count == 1) {
                party_member_event_pending[member_index] = 0;
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            } else {
                party_member_event_pending[member_index] = 0;
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_GOTO_SKIP)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventGotoSkip_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] != 1) {
            goto next_member;
        }

        g_trailEventRuntimeState.first_argument =
            &g_journeyState->party_member_names[member_index][0];
        g_trailEventRuntimeState.
            OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
        party_member_event_pending[member_index] = 0;

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            message_count == 1) {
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_INDEX_AND_ONE)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventIndexAndOne_20260603_Wip()
{
    short member_slot = 0;
    register int member_index;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_BASE_SUBSCRIPT)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventVolatileBaseSubscript_20260603_Wip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (reinterpret_cast<volatile int*>(
                reinterpret_cast<char*>(this) + 0x2a)[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            reinterpret_cast<volatile int*>(
                reinterpret_cast<char*>(this) + 0x2a)[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_BASE_RECOMPUTE)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventVolatileBaseRecompute_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        volatile int* pending_flags =
            reinterpret_cast<volatile int*>(
                reinterpret_cast<char*>(this) + 0x2a);
        if (pending_flags[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            pending_flags =
                reinterpret_cast<volatile int*>(
                    reinterpret_cast<char*>(this) + 0x2a);
            pending_flags[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_BASE_ONE_RECOMPUTE)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventVolatileBaseOneRecompute_20260603_Wip()
{
    short member_slot = 0;
    register int one = 1;
    register int member_index;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        volatile int* pending_flags =
            reinterpret_cast<volatile int*>(
                reinterpret_cast<char*>(this) + 0x2a);
        if (pending_flags[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            pending_flags =
                reinterpret_cast<volatile int*>(
                    reinterpret_cast<char*>(this) + 0x2a);
            pending_flags[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_ARRAY_CAST)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventVolatileArrayCast_20260603_Wip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if ((*reinterpret_cast<volatile int (*)[5]>(
                party_member_event_pending))[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            (*reinterpret_cast<volatile int (*)[5]>(
                party_member_event_pending))[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SPLIT_VOLATILE_BLOCKS)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventSplitVolatileBlocks_20260603_Wip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (reinterpret_cast<volatile int*>(
                reinterpret_cast<char*>(this) + 0x2a)[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            {
                volatile int* pending_flags =
                    reinterpret_cast<volatile int*>(
                        reinterpret_cast<char*>(this) + 0x2a);
                pending_flags[member_index] = 0;
            }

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_STANDALONE_INT_RAW)
extern "C" void __fastcall
OtRunPartyRecoveryEventStandaloneIntRaw_20260604_Wip(int event_address)
{
    short member_slot = 0;

    reinterpret_cast<TrailEventRunner_004165f0_fresh*>(event_address)->
        OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (*reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            *reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(event_address + 6) == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(event_address + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_STANDALONE_INT_REGISTER)
extern "C" void __fastcall
OtRunPartyRecoveryEventStandaloneIntRegister_20260604_Wip(int event_address)
{
    short member_slot = 0;
    register int member_index;
    register int one = 1;

    reinterpret_cast<TrailEventRunner_004165f0_fresh*>(event_address)->
        OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        if (*reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) == one) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            *reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(event_address + 6) == one) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(event_address + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_STANDALONE_INT_RELOAD_CLEAR)
extern "C" void __fastcall
OtRunPartyRecoveryEventStandaloneIntReloadClear_20260604_Wip(int event_address)
{
    short member_slot = 0;

    reinterpret_cast<TrailEventRunner_004165f0_fresh*>(event_address)->
        OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (*reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            member_index = member_slot;
            *reinterpret_cast<int*>(
                event_address + member_index * 4 + 0x2a) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(event_address + 6) == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(event_address + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_STANDALONE_INT_SHORT_INDEX)
extern "C" void __fastcall
OtRunPartyRecoveryEventStandaloneIntShortIndex_20260604_Wip(int event_address)
{
    short member_slot = 0;

    reinterpret_cast<TrailEventRunner_004165f0_fresh*>(event_address)->
        OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        if (*reinterpret_cast<int*>(
                event_address + 0x2a + member_slot * 4) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_slot * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            *reinterpret_cast<int*>(
                event_address + 0x2a + member_slot * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(event_address + 6) == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(event_address + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_METHOD_EVENT_INT)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventMethodEventInt_20260604_Wip()
{
    short member_slot = 0;
    int event_address = reinterpret_cast<int>(this);

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (*reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            *reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(event_address + 6) == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(event_address + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_PENDING_VALUE_LOCAL)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventPendingValueLocal_20260604_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        int pending_value = party_member_event_pending[member_index];
        if (pending_value == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            party_member_event_pending[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_PENDING_VALUE_INT_RAW)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventPendingValueIntRaw_20260604_Wip()
{
    short member_slot = 0;
    int event_address = reinterpret_cast<int>(this);

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        int pending_value =
            *reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4);
        if (pending_value == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            *reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(event_address + 6) == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(event_address + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_CLEAR_INT_AFTER_FORMAT)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventClearIntAfterFormat_20260604_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            {
                int event_address = reinterpret_cast<int>(this);
                *reinterpret_cast<int*>(
                    event_address + 0x2a + member_index * 4) = 0;
            }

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_VOLATILE_CLEAR_BASE)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventVolatileClearBase_20260604_Wip()
{
    short member_slot = 0;
    volatile int clear_event_address = reinterpret_cast<int>(this);

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            *reinterpret_cast<int*>(
                clear_event_address + 0x2a + member_index * 4) = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_NO_GLOBAL_INT_RAW)
#pragma optimize("g", off)
extern "C" void __fastcall
OtRunPartyRecoveryEventNoGlobalIntRaw_20260604_Wip(int event_address)
{
    short member_slot = 0;

    reinterpret_cast<TrailEventRunner_004165f0_fresh*>(event_address)->
        OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (*reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            *reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(event_address + 6) == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(event_address + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#pragma optimize("g", on)
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_REGISTER_EVENT_INDEX)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventRegisterEventIndex_20260604_Wip()
{
    register TrailEventRunner_004165f0_fresh* event = this;
    short member_slot = 0;
    register int one = 1;
    register int member_index;

    event->OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        if (event->party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            event->party_member_event_pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                event->message_count == one) {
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
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_CLEAR_SHORT_INDEX)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventClearShortIndex_20260604_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            party_member_event_pending[static_cast<short>(member_index)] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_INDEX)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventSelfAssignIndex_20260604_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            member_index = static_cast<short>(member_index);
            party_member_event_pending[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_EVENT_BASE_REGISTER)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventEventBaseRegister_20260604_Wip()
{
    register char* event_base = reinterpret_cast<char*>(this);
    short member_slot = 0;
    register int one = 1;
    register int member_index;

    reinterpret_cast<TrailEventRunner_004165f0_fresh*>(event_base)->
        OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        if (*reinterpret_cast<int*>(
                event_base + 0x2a + member_index * 4) == one) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            *reinterpret_cast<int*>(
                event_base + 0x2a + member_index * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(event_base + 6) == one) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(event_base + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_INDEX)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventSelfAssignRegisterIndex_20260604_Wip()
{
    short member_slot = 0;
    register int member_index;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
            member_index = static_cast<short>(member_index);
            party_member_event_pending[member_index] = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_ONE)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventSelfAssignRegisterOne_20260604_Wip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_BOTH)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventSelfAssignRegisterBoth_20260604_Wip()
{
    short member_slot = 0;
    register int one = 1;
    register int member_index;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_INDEX_THEN_ONE)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventSelfAssignIndexThenOne_20260604_Wip()
{
    short member_slot = 0;
    register int member_index;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_LOCAL_ONE)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventSelfAssignLocalOne_20260604_Wip()
{
    short member_slot = 0;
    int member_index;
    int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_SHORT_ONE)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventSelfAssignShortOne_20260604_Wip()
{
    short member_slot = 0;
    short one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_SHORT_ONE)
void TrailEventRunner_004165f0_fresh::
    OtRunPartyRecoveryEventSelfAssignRegisterShortOne_20260604_Wip()
{
    short member_slot = 0;
    register short one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0_fresh();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtSetTrailEventTextDependency_004165f0_fresh(0x2c8);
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

#pragma optimize("", on)

#undef OT_PARTY_RECOVERY_PENDING_FRESH

#endif
