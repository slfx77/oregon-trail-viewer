// Default-disabled source-shape probes for OtRunPartyRecoveryEvent @ 0x004165f0.
//
// Enable one probe at a time with /D OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_*.
// The active manifest symbol remains in party_recovery_event_wip.cpp.

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_GHIDRA) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_INDEX_AFTER_CALL) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_OFFSET_MACRO) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_VOLATILE_SLOT) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_OPAQUE_RUNNER) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_VOLATILE_THIS) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_REGISTER_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_RECOMPUTE_CLEAR) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_DIRECT_VOLATILE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_DIRECT_VOLATILE_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_REGISTER_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SLOT_FIRST_REGISTER_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_REGISTER_ONE_RAW) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_REGISTER_ONE_RELOAD_SLOT) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_REGISTER_SLOT) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_REGISTER_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_OUTER_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_REGISTER_SLOT_INDEX) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_STANDALONE_SELF_ASSIGN) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_STANDALONE_SELF_ASSIGN_ONE) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_STANDALONE_INT_SELF_ASSIGN) || \
    defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_STANDALONE_INT_SELF_ASSIGN_ONE)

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
struct JourneyState_004165f0_20260603 {
    char reserved_000[0xc0];
    char party_member_names[5][15];
};

struct TrailEventTextState_004165f0_20260603 {
    void* first_argument;

    void OtFormatGameMessageTextDependency_004165f0(int string_id);
};

struct TrailEventRunner_004165f0_20260603 {
    char reserved_00[6];
    short message_count;
    char reserved_08[0x22];
    int party_member_event_pending[5];

    void OtPrimeActiveTrailEventContextDependency_004165f0();
    void OtRunPartyRecoveryEventGhidra_20260603_Wip();
    void OtRunPartyRecoveryEventIndexAfterCall_20260603_Wip();
    void OtRunPartyRecoveryEventOffsetMacro_20260603_Wip();
    void OtRunPartyRecoveryEventVolatileSlot_20260603_Wip();
    void OtRunPartyRecoveryEventVolatileThis_20260603_Wip();
    void OtRunPartyRecoveryEventRegisterIndex_20260603_Wip();
    void OtRunPartyRecoveryEventRecomputeClear_20260603_Wip();
    void OtRunPartyRecoveryEventDirectVolatile_20260603_Wip();
    void OtRunPartyRecoveryEventDirectVolatileOne_20260603_Wip();
    void OtRunPartyRecoveryEventSelfAssignIndex_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignRegisterOne_20260604_Wip();
    void OtRunPartyRecoveryEventSlotFirstRegisterOne_20260604_Wip();
    void OtRunPartyRecoveryEventRegisterOneRaw_20260604_Wip();
    void OtRunPartyRecoveryEventRegisterOneReloadSlot_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignRegisterSlot_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignRegisterIndex_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignOuterIndex_20260604_Wip();
    void OtRunPartyRecoveryEventSelfAssignRegisterSlotIndex_20260604_Wip();
};

struct TrailEventRunnerOpaque_004165f0_20260603 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_004165f0();
    void OtRunPartyRecoveryEventOpaqueRunner_20260603_Wip();
};
#pragma pack(pop)

extern "C" JourneyState_004165f0_20260603* g_journeyState;
extern "C" TrailEventTextState_004165f0_20260603 g_trailEventRuntimeState;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];

void TrailEventRunner_004165f0_20260603::
    OtPrimeActiveTrailEventContextDependency_004165f0()
{
}

void TrailEventTextState_004165f0_20260603::
    OtFormatGameMessageTextDependency_004165f0(int)
{
}

void TrailEventRunnerOpaque_004165f0_20260603::
    OtPrimeActiveTrailEventContextDependency_004165f0()
{
}

#define OT_PARTY_RECOVERY_PENDING_20260603(event_, index_) \
    (*reinterpret_cast<int*>( \
        reinterpret_cast<char*>(event_) + 0x2a + static_cast<int>(index_) * 4))

#pragma optimize("s", off)
#pragma optimize("t", on)

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_GHIDRA)
// Closest direct translation of the current named Ghidra output. This keeps
// the function pointer-free calls and raw byte offsets visible to VC4.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventGhidra_20260603_Wip()
{
    short living_members;
    int member_index;
    short member_slot;

    member_slot = 0;
    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        member_index = member_slot;
        if (OT_PARTY_RECOVERY_PENDING_20260603(this, member_index) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            OT_PARTY_RECOVERY_PENDING_20260603(this, member_index) = 0;

            living_members = OtCountLivingPartyMembers_RealCpp(g_journeyState);
            if (living_members > 0 || message_count == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(message_count),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        member_slot = static_cast<short>(member_slot + 1);
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_INDEX_AFTER_CALL)
// Keeps member_index source-visible after the formatting call by using it for
// a second raw-offset clear rather than a cached flag pointer.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventIndexAfterCall_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (OT_PARTY_RECOVERY_PENDING_20260603(this, member_index) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            *reinterpret_cast<int*>(
                reinterpret_cast<char*>(this) +
                0x2a +
                member_index * 4) = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_OFFSET_MACRO)
// Uses an opaque runner declaration plus raw offsets only. The intent is to
// avoid presenting party_member_event_pending as an addressable array field.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventOffsetMacro_20260603_Wip()
{
    short member_slot = 0;
    char* event_bytes = reinterpret_cast<char*>(this);

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (*reinterpret_cast<int*>(
                event_bytes + 0x2a + member_index * 4) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            *reinterpret_cast<int*>(
                event_bytes + 0x2a + member_index * 4) = 0;

            if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                *reinterpret_cast<short*>(event_bytes + 6) == 1) {
                PTR_SendMessageA_0040feb0(
                    g_trailEventDialogWindow,
                    0x477,
                    static_cast<unsigned short>(
                        *reinterpret_cast<short*>(event_bytes + 6)),
                    reinterpret_cast<long>(g_trailEventMessageBuffer));
            }
        }
        ++member_slot;
    } while (member_slot < 5);
}
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_VOLATILE_SLOT)
// Splits the volatile use to the selected slot instead of the full flag base.
// This tests whether VC4 keeps EBX as the literal one while still declining to
// cache the pending flag address across calls.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventVolatileSlot_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        volatile int* pending_slot =
            reinterpret_cast<volatile int*>(
                reinterpret_cast<char*>(this) + 0x2a + member_index * 4);
        if (*pending_slot == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            *pending_slot = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_OPAQUE_RUNNER)
// Removes the pending array from the visible runner type and addresses the flag
// slots strictly by raw offsets.
void TrailEventRunnerOpaque_004165f0_20260603::
    OtRunPartyRecoveryEventOpaqueRunner_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (OT_PARTY_RECOVERY_PENDING_20260603(this, member_index) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            OT_PARTY_RECOVERY_PENDING_20260603(this, member_index) = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_VOLATILE_THIS)
// Makes the runner pointer itself volatile so the pending-slot address should
// be less attractive to keep across calls.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventVolatileThis_20260603_Wip()
{
    TrailEventRunner_004165f0_20260603* volatile event = this;
    short member_slot = 0;

    event->OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (OT_PARTY_RECOVERY_PENDING_20260603(event, member_index) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            OT_PARTY_RECOVERY_PENDING_20260603(event, member_index) = 0;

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
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_REGISTER_INDEX)
// Gives the sign-extended index its own register local outside the loop body.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventRegisterIndex_20260603_Wip()
{
    short member_slot = 0;
    register int member_index;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        member_index = member_slot;
        if (OT_PARTY_RECOVERY_PENDING_20260603(this, member_index) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            OT_PARTY_RECOVERY_PENDING_20260603(this, member_index) = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_RECOMPUTE_CLEAR)
// Uses a pointer only for the compare and reopens the raw indexed expression
// for the post-format clear.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventRecomputeClear_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        int* pending_slot = reinterpret_cast<int*>(
            reinterpret_cast<char*>(this) + 0x2a + member_index * 4);
        if (*pending_slot == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            *reinterpret_cast<int*>(
                reinterpret_cast<char*>(this) +
                0x2a +
                member_index * 4) = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_DIRECT_VOLATILE)
// Direct volatile lvalue, without introducing a named volatile slot pointer.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventDirectVolatile_20260603_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (*reinterpret_cast<volatile int*>(
                reinterpret_cast<char*>(this) + 0x2a + member_index * 4) ==
            1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            *reinterpret_cast<volatile int*>(
                reinterpret_cast<char*>(this) + 0x2a + member_index * 4) = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_DIRECT_VOLATILE_ONE)
// Same as DirectVolatile, but exposes the original constant-one register role.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventDirectVolatileOne_20260603_Wip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (*reinterpret_cast<volatile int*>(
                reinterpret_cast<char*>(this) + 0x2a + member_index * 4) ==
            one) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            *reinterpret_cast<volatile int*>(
                reinterpret_cast<char*>(this) + 0x2a + member_index * 4) = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_INDEX)
// Carries forward the best fresh-file diagnostic: force a post-format
// sign-extension by assigning the index back to itself before clearing.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventSelfAssignIndex_20260604_Wip()
{
    short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_REGISTER_ONE)
// Tests whether exposing the constant one while retaining the self-assignment
// keeps the original EBX=1 role without losing scaled flag accesses.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventSelfAssignRegisterOne_20260604_Wip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SLOT_FIRST_REGISTER_ONE)
// Gives the loop slot a source-visible declaration before the constant one,
// then uses the self-assignment shape that produced scaled memory operands.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventSlotFirstRegisterOne_20260604_Wip()
{
    short member_slot;
    register int one;

    member_slot = 0;
    one = 1;
    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_REGISTER_ONE_RAW)
// Uses raw offset expressions with a source-visible one register, checking
// whether hiding the array type changes EBX/EBP assignment.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventRegisterOneRaw_20260604_Wip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (OT_PARTY_RECOVERY_PENDING_20260603(this, member_index) == one) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            member_index = static_cast<short>(member_index);
            OT_PARTY_RECOVERY_PENDING_20260603(this, member_index) = 0;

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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_REGISTER_ONE_RELOAD_SLOT)
// Reloads the index from the loop slot after formatting. This is a narrower
// test than the existing ReloadIndexClear probe because the constant one is
// source-visible and the clear still uses the typed array.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventRegisterOneReloadSlot_20260604_Wip()
{
    short member_slot = 0;
    register int one = 1;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            member_index = member_slot;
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_REGISTER_SLOT)
// Biases the short loop counter toward a register while preserving the
// self-assignment shape that avoids selected-slot pointer caching.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventSelfAssignRegisterSlot_20260604_Wip()
{
    register short member_slot = 0;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_REGISTER_INDEX)
// Gives the sign-extended member index an explicit register declaration.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventSelfAssignRegisterIndex_20260604_Wip()
{
    short member_slot = 0;
    register int member_index;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_OUTER_INDEX)
// Keeps the index local outside the loop body without a register keyword.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventSelfAssignOuterIndex_20260604_Wip()
{
    short member_slot = 0;
    int member_index;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_SELF_ASSIGN_REGISTER_SLOT_INDEX)
// Combines register pressure on the loop slot and the sign-extended index.
void TrailEventRunner_004165f0_20260603::
    OtRunPartyRecoveryEventSelfAssignRegisterSlotIndex_20260604_Wip()
{
    register short member_slot = 0;
    register int member_index;

    OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        member_index = member_slot;
        if (party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_STANDALONE_SELF_ASSIGN)
extern "C" void __fastcall
OtRunPartyRecoveryEventStandaloneSelfAssign_20260604_Wip(
    TrailEventRunner_004165f0_20260603* event)
{
    short member_slot = 0;

    event->OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (event->party_member_event_pending[member_index] == 1) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            member_index = static_cast<short>(member_index);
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
#endif

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_STANDALONE_SELF_ASSIGN_ONE)
extern "C" void __fastcall
OtRunPartyRecoveryEventStandaloneSelfAssignOne_20260604_Wip(
    TrailEventRunner_004165f0_20260603* event)
{
    short member_slot = 0;
    register int one = 1;

    event->OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (event->party_member_event_pending[member_index] == one) {
            g_trailEventRuntimeState.first_argument =
                &g_journeyState->party_member_names[member_index][0];
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            member_index = static_cast<short>(member_index);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_STANDALONE_INT_SELF_ASSIGN)
extern "C" void __fastcall
OtRunPartyRecoveryEventStandaloneIntSelfAssign_20260604_Wip(int event_address)
{
    short member_slot = 0;

    reinterpret_cast<TrailEventRunner_004165f0_20260603*>(event_address)->
        OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (*reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) == 1) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            member_index = static_cast<short>(member_index);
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

#if defined(OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260604_STANDALONE_INT_SELF_ASSIGN_ONE)
extern "C" void __fastcall
OtRunPartyRecoveryEventStandaloneIntSelfAssignOne_20260604_Wip(
    int event_address)
{
    short member_slot = 0;
    register int one = 1;

    reinterpret_cast<TrailEventRunner_004165f0_20260603*>(event_address)->
        OtPrimeActiveTrailEventContextDependency_004165f0();
    do {
        int member_index = member_slot;
        if (*reinterpret_cast<int*>(
                event_address + 0x2a + member_index * 4) == one) {
            g_trailEventRuntimeState.first_argument =
                reinterpret_cast<char*>(g_journeyState) +
                member_index * 0x0f + 0xc0;
            g_trailEventRuntimeState.
                OtFormatGameMessageTextDependency_004165f0(0x2c8);
            member_index = static_cast<short>(member_index);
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

#pragma optimize("", on)

#undef OT_PARTY_RECOVERY_PENDING_20260603

#endif
