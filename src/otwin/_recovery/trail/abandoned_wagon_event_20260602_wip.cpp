// 2026-06-02 isolated semantic recovery for
// OtRunAbandonedWagonEvent @ 0x00416e40.
//
// Default-disabled so the accepted manifest row remains owned by
// src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp until this closes.

#ifndef OTWIN_ENABLE_ABANDONED_WAGON_EVENT_20260602_WIP
#define OTWIN_ENABLE_ABANDONED_WAGON_EVENT_20260602_WIP 0
#endif

#if OTWIN_ENABLE_ABANDONED_WAGON_EVENT_20260602_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int bytes);
extern "C" short* __fastcall OtClearEventAdjustmentList_RealCpp(
    short* adjustments);
extern "C" int __fastcall OtHasEventAdjustmentEntries_RealCpp(
    const short* adjustments);
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(
    const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

void __cdecl operator delete(void* block);

#pragma pack(push, 1)
struct JourneyState_00416e40_20260602 {
    char reserved_000[0x10c];
    short recovery_days[5];
    short member_state[5];
};

struct EventAdjustmentListGlobalNew_00416e40 {
    short entries[13];

    EventAdjustmentListGlobalNew_00416e40();
    void OtApplyEventAdjustmentListDependency_00416e40();
    short OtFormatEventAdjustmentListDependency_00416e40(
        const char* person_event_text);
    int OtHasEventAdjustmentEntriesDependency_00416e40() const;
};

struct EventAdjustmentListLocalNew_00416e40 {
    short entries[13];

    static void* __cdecl operator new(unsigned int bytes);
    EventAdjustmentListLocalNew_00416e40();
    void OtApplyEventAdjustmentListDependency_00416e40();
    short OtFormatEventAdjustmentListDependency_00416e40(
        const char* person_event_text);
    int OtHasEventAdjustmentEntriesDependency_00416e40() const;
};

struct EventAdjustmentListInlineCtor_00416e40 {
    short entries[13];

    EventAdjustmentListInlineCtor_00416e40()
    {
        OtClearEventAdjustmentList_RealCpp(entries);
    }

    void OtApplyEventAdjustmentListDependency_00416e40();
    short OtFormatEventAdjustmentListDependency_00416e40(
        const char* person_event_text);
    int OtHasEventAdjustmentEntriesDependency_00416e40() const;
};

struct TrailEventTextState_00416e40_20260602 {
    void* first_argument;

    void OtFormatGameMessageTextDependency_00416e40(int string_id);
};

struct TrailEventRunner_00416e40_20260602 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_00416e40();
    void OtRunAbandonedWagonEventGlobalNew_20260602_Wip();
    void OtRunAbandonedWagonEventLocalNew_20260602_Wip();
    void OtRunAbandonedWagonEventRegisterList_20260602_Wip();
    void OtRunAbandonedWagonEventBranchMerged_20260602_Wip();
    void OtRunAbandonedWagonEventBranchMergedRegisterList_20260603_Wip();
    void OtRunAbandonedWagonEventBranchMergedZeroedRegister_20260603_Wip();
    void OtRunAbandonedWagonEventBranchMergedNoEventAlias_20260604_Wip();
    void OtRunAbandonedWagonEventBranchMergedNoEventAliasZeroed_20260604_Wip();
    void OtRunAbandonedWagonEventDirectHasZeroed_20260604_Wip();
    void OtRunAbandonedWagonEventEntriesAlias_20260604_Wip();
    void OtRunAbandonedWagonEventInlineCtorZeroed_20260604_Wip();
};
#pragma pack(pop)

extern "C" JourneyState_00416e40_20260602* g_journeyState;
extern "C" TrailEventTextState_00416e40_20260602 g_trailEventRuntimeState;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" short g_abandonedWagonFormattedAdjustmentCount_00416e40 = 0;
extern "C" const char g_abandonedWagonFoundItemsText_00416e40[] = "";

EventAdjustmentListGlobalNew_00416e40::
    EventAdjustmentListGlobalNew_00416e40()
{
    OtClearEventAdjustmentList_RealCpp(entries);
}

void EventAdjustmentListGlobalNew_00416e40::
    OtApplyEventAdjustmentListDependency_00416e40()
{
}

short EventAdjustmentListGlobalNew_00416e40::
    OtFormatEventAdjustmentListDependency_00416e40(
        const char*)
{
    return 0;
}

int EventAdjustmentListGlobalNew_00416e40::
    OtHasEventAdjustmentEntriesDependency_00416e40() const
{
    return OtHasEventAdjustmentEntries_RealCpp(entries);
}

void* __cdecl EventAdjustmentListLocalNew_00416e40::operator new(
    unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

EventAdjustmentListLocalNew_00416e40::
    EventAdjustmentListLocalNew_00416e40()
{
    OtClearEventAdjustmentList_RealCpp(entries);
}

void EventAdjustmentListLocalNew_00416e40::
    OtApplyEventAdjustmentListDependency_00416e40()
{
}

short EventAdjustmentListLocalNew_00416e40::
    OtFormatEventAdjustmentListDependency_00416e40(
        const char*)
{
    return 0;
}

int EventAdjustmentListLocalNew_00416e40::
    OtHasEventAdjustmentEntriesDependency_00416e40() const
{
    return OtHasEventAdjustmentEntries_RealCpp(entries);
}

void EventAdjustmentListInlineCtor_00416e40::
    OtApplyEventAdjustmentListDependency_00416e40()
{
}

short EventAdjustmentListInlineCtor_00416e40::
    OtFormatEventAdjustmentListDependency_00416e40(
        const char*)
{
    return 0;
}

int EventAdjustmentListInlineCtor_00416e40::
    OtHasEventAdjustmentEntriesDependency_00416e40() const
{
    return OtHasEventAdjustmentEntries_RealCpp(entries);
}

void TrailEventTextState_00416e40_20260602::
    OtFormatGameMessageTextDependency_00416e40(int)
{
}

void TrailEventRunner_00416e40_20260602::
    OtPrimeActiveTrailEventContextDependency_00416e40()
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Runs the abandoned-wagon event: build a salvage adjustment list for spare
// parts, bullets, and clothing, apply the recovered supplies, format the
// result, and post the event message when the party/dialog state allows it.
void TrailEventRunner_00416e40_20260602::
    OtRunAbandonedWagonEventGlobalNew_20260602_Wip()
{
    TrailEventRunner_00416e40_20260602* event = this;
    EventAdjustmentListGlobalNew_00416e40* adjustments =
        new EventAdjustmentListGlobalNew_00416e40;
    int message_id;

    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[3] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[4] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[5] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(21) + 20);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[1] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }

    event->OtPrimeActiveTrailEventContextDependency_00416e40();
    adjustments->OtApplyEventAdjustmentListDependency_00416e40();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_00416e40() != 0) {
        g_abandonedWagonFormattedAdjustmentCount_00416e40 =
            adjustments->OtFormatEventAdjustmentListDependency_00416e40(
                g_abandonedWagonFoundItemsText_00416e40);
        message_id = 0x2f2;
    } else {
        message_id = 0x2f3;
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
        message_id);

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }

    delete adjustments;
}

// Same semantic flow, but with a class-local operator new to test whether VC4
// can reproduce the original allocation/EH shape through a local new wrapper.
void TrailEventRunner_00416e40_20260602::
    OtRunAbandonedWagonEventLocalNew_20260602_Wip()
{
    TrailEventRunner_00416e40_20260602* event = this;
    EventAdjustmentListLocalNew_00416e40* adjustments =
        new EventAdjustmentListLocalNew_00416e40;
    int message_id;

    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[3] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[4] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[5] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(21) + 20);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[1] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }

    event->OtPrimeActiveTrailEventContextDependency_00416e40();
    adjustments->OtApplyEventAdjustmentListDependency_00416e40();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_00416e40() != 0) {
        g_abandonedWagonFormattedAdjustmentCount_00416e40 =
            adjustments->OtFormatEventAdjustmentListDependency_00416e40(
                g_abandonedWagonFoundItemsText_00416e40);
        message_id = 0x2f2;
    } else {
        message_id = 0x2f3;
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
        message_id);

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }

    delete adjustments;
}

// Same global-new semantics as the primary candidate, but requests a register
// for the live list pointer. The original keeps the constructed list in ESI.
void TrailEventRunner_00416e40_20260602::
    OtRunAbandonedWagonEventRegisterList_20260602_Wip()
{
    TrailEventRunner_00416e40_20260602* event = this;
    register EventAdjustmentListGlobalNew_00416e40* adjustments =
        new EventAdjustmentListGlobalNew_00416e40;
    int message_id;

    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[3] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[4] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[5] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(21) + 20);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[1] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }

    event->OtPrimeActiveTrailEventContextDependency_00416e40();
    adjustments->OtApplyEventAdjustmentListDependency_00416e40();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_00416e40() != 0) {
        g_abandonedWagonFormattedAdjustmentCount_00416e40 =
            adjustments->OtFormatEventAdjustmentListDependency_00416e40(
                g_abandonedWagonFoundItemsText_00416e40);
        message_id = 0x2f2;
    } else {
        message_id = 0x2f3;
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
        message_id);

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }

    delete adjustments;
}

// Avoids carrying the message id in a local so VC4 can try to merge the
// identical format-message tail from the two event-text branches.
void TrailEventRunner_00416e40_20260602::
    OtRunAbandonedWagonEventBranchMerged_20260602_Wip()
{
    TrailEventRunner_00416e40_20260602* event = this;
    EventAdjustmentListGlobalNew_00416e40* adjustments =
        new EventAdjustmentListGlobalNew_00416e40;

    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[3] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[4] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[5] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(21) + 20);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[1] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }

    event->OtPrimeActiveTrailEventContextDependency_00416e40();
    adjustments->OtApplyEventAdjustmentListDependency_00416e40();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_00416e40() != 0) {
        g_abandonedWagonFormattedAdjustmentCount_00416e40 =
            adjustments->OtFormatEventAdjustmentListDependency_00416e40(
                g_abandonedWagonFoundItemsText_00416e40);
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f2);
    } else {
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f3);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }

    delete adjustments;
}

// Combines the best branch-merged message tail with an explicit register hint
// for the live adjustment-list pointer.
void TrailEventRunner_00416e40_20260602::
    OtRunAbandonedWagonEventBranchMergedRegisterList_20260603_Wip()
{
    TrailEventRunner_00416e40_20260602* event = this;
    register EventAdjustmentListGlobalNew_00416e40* adjustments =
        new EventAdjustmentListGlobalNew_00416e40;

    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[3] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[4] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[5] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(21) + 20);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[1] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }

    event->OtPrimeActiveTrailEventContextDependency_00416e40();
    adjustments->OtApplyEventAdjustmentListDependency_00416e40();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_00416e40() != 0) {
        g_abandonedWagonFormattedAdjustmentCount_00416e40 =
            adjustments->OtFormatEventAdjustmentListDependency_00416e40(
                g_abandonedWagonFoundItemsText_00416e40);
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f2);
    } else {
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f3);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }

    delete adjustments;
}

// Tries to occupy the first callee-saved register with the final list pointer
// before the generated new-expression cleanup state assigns it.
void TrailEventRunner_00416e40_20260602::
    OtRunAbandonedWagonEventBranchMergedZeroedRegister_20260603_Wip()
{
    TrailEventRunner_00416e40_20260602* event = this;
    register EventAdjustmentListGlobalNew_00416e40* adjustments = 0;
    adjustments = new EventAdjustmentListGlobalNew_00416e40;

    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[3] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[4] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[5] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(21) + 20);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[1] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }

    event->OtPrimeActiveTrailEventContextDependency_00416e40();
    adjustments->OtApplyEventAdjustmentListDependency_00416e40();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_00416e40() != 0) {
        g_abandonedWagonFormattedAdjustmentCount_00416e40 =
            adjustments->OtFormatEventAdjustmentListDependency_00416e40(
                g_abandonedWagonFoundItemsText_00416e40);
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f2);
    } else {
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f3);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }

    delete adjustments;
}

// Mirrors the branch-merged candidate, but does not materialize a separate
// source-level event pointer. This matches the wagon-fire shape that let VC4
// keep the raw allocation in EDI and the durable adjustment list in ESI.
void TrailEventRunner_00416e40_20260602::
    OtRunAbandonedWagonEventBranchMergedNoEventAlias_20260604_Wip()
{
    EventAdjustmentListGlobalNew_00416e40* adjustments =
        new EventAdjustmentListGlobalNew_00416e40;

    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[3] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[4] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[5] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(21) + 20);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[1] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }

    OtPrimeActiveTrailEventContextDependency_00416e40();
    adjustments->OtApplyEventAdjustmentListDependency_00416e40();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_00416e40() != 0) {
        g_abandonedWagonFormattedAdjustmentCount_00416e40 =
            adjustments->OtFormatEventAdjustmentListDependency_00416e40(
                g_abandonedWagonFoundItemsText_00416e40);
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f2);
    } else {
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f3);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }

    delete adjustments;
}

// Same no-event-alias shape, but forces the source-level adjustment-list
// variable to exist before the new-expression so VC4 has a chance to assign it
// to ESI before choosing a raw allocation temporary.
void TrailEventRunner_00416e40_20260602::
    OtRunAbandonedWagonEventBranchMergedNoEventAliasZeroed_20260604_Wip()
{
    register EventAdjustmentListGlobalNew_00416e40* adjustments = 0;
    adjustments = new EventAdjustmentListGlobalNew_00416e40;

    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[3] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[4] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[5] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(21) + 20);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[1] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }

    OtPrimeActiveTrailEventContextDependency_00416e40();
    adjustments->OtApplyEventAdjustmentListDependency_00416e40();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_00416e40() != 0) {
        g_abandonedWagonFormattedAdjustmentCount_00416e40 =
            adjustments->OtFormatEventAdjustmentListDependency_00416e40(
                g_abandonedWagonFoundItemsText_00416e40);
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f2);
    } else {
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f3);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }

    delete adjustments;
}

// Keeps the current best zeroed/no-event-alias allocation shape, but uses the
// free has-entries dependency call shape from the matched wagon-fire source.
void TrailEventRunner_00416e40_20260602::
    OtRunAbandonedWagonEventDirectHasZeroed_20260604_Wip()
{
    register EventAdjustmentListGlobalNew_00416e40* adjustments = 0;
    adjustments = new EventAdjustmentListGlobalNew_00416e40;

    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[3] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[4] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[5] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(21) + 20);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[1] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }

    OtPrimeActiveTrailEventContextDependency_00416e40();
    adjustments->OtApplyEventAdjustmentListDependency_00416e40();
    if (OtHasEventAdjustmentEntries_RealCpp(adjustments->entries) != 0) {
        g_abandonedWagonFormattedAdjustmentCount_00416e40 =
            adjustments->OtFormatEventAdjustmentListDependency_00416e40(
                g_abandonedWagonFoundItemsText_00416e40);
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f2);
    } else {
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f3);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }

    delete adjustments;
}

// Carries the offset-zero entries pointer as the source-level durable value.
// This checks whether VC4 will reuse ESI for the stores/calls/delete while the
// compiler-managed new expression keeps its EH cleanup frame.
void TrailEventRunner_00416e40_20260602::
    OtRunAbandonedWagonEventEntriesAlias_20260604_Wip()
{
    EventAdjustmentListGlobalNew_00416e40* adjustments =
        new EventAdjustmentListGlobalNew_00416e40;
    register short* entries = adjustments->entries;

    if (OtRandomBelow_RealCpp(2) != 0) {
        entries[3] = static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        entries[4] = static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        entries[5] = static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        entries[2] = static_cast<short>(OtRandomBelow_RealCpp(21) + 20);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        entries[1] = static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }

    OtPrimeActiveTrailEventContextDependency_00416e40();
    reinterpret_cast<EventAdjustmentListGlobalNew_00416e40*>(entries)->
        OtApplyEventAdjustmentListDependency_00416e40();
    if (OtHasEventAdjustmentEntries_RealCpp(entries) != 0) {
        g_abandonedWagonFormattedAdjustmentCount_00416e40 =
            reinterpret_cast<EventAdjustmentListGlobalNew_00416e40*>(entries)->
                OtFormatEventAdjustmentListDependency_00416e40(
                    g_abandonedWagonFoundItemsText_00416e40);
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f2);
    } else {
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f3);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }

    delete reinterpret_cast<EventAdjustmentListGlobalNew_00416e40*>(entries);
}

// Uses an inline constructor body to perturb only the constructor call site
// around the compiler-managed new expression.
void TrailEventRunner_00416e40_20260602::
    OtRunAbandonedWagonEventInlineCtorZeroed_20260604_Wip()
{
    register EventAdjustmentListInlineCtor_00416e40* adjustments = 0;
    adjustments = new EventAdjustmentListInlineCtor_00416e40;

    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[3] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[4] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[5] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(21) + 20);
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[1] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    }

    OtPrimeActiveTrailEventContextDependency_00416e40();
    adjustments->OtApplyEventAdjustmentListDependency_00416e40();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_00416e40() != 0) {
        g_abandonedWagonFormattedAdjustmentCount_00416e40 =
            adjustments->OtFormatEventAdjustmentListDependency_00416e40(
                g_abandonedWagonFoundItemsText_00416e40);
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f2);
    } else {
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00416e40(
            0x2f3);
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }

    delete adjustments;
}

#pragma optimize("", on)

#endif
