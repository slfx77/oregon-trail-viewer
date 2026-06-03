// Attempt 2 isolated semantic WIP for OtRunWagonFireEvent @ 0x00418040.
//
// Default-disabled so normal match builds keep the manifest-owned broad WIP
// symbol in src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp.

#ifndef OTWIN_ENABLE_RUN_WAGON_FIRE_EVENT_20260603_ATTEMPT2_WIP
#define OTWIN_ENABLE_RUN_WAGON_FIRE_EVENT_20260603_ATTEMPT2_WIP 0
#endif

#if OTWIN_ENABLE_RUN_WAGON_FIRE_EVENT_20260603_ATTEMPT2_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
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
struct JourneyState_00418040_20260603_Attempt2 {
    char reserved_000[0x9a];
    short clothing;
    short bullets;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short food_whole;
    short food_fraction;
};

struct EventAdjustmentList_00418040_20260603_Attempt2 {
    short entries[13];

    EventAdjustmentList_00418040_20260603_Attempt2();
    void OtApplyLossEventAdjustmentListDependency_20260603_Attempt2();
    short OtFormatEventAdjustmentListDependency_20260603_Attempt2(
        const char* person_event_text);
};

struct TrailEventTextState_00418040_20260603_Attempt2 {
    void OtFormatGameMessageTextDependency_20260603_Attempt2(int string_id);
};

struct TrailEventRunner_00418040_20260603_Attempt2 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_20260603_Attempt2();
    void OtRunWagonFireEvent_20260603_Attempt2_Wip();
};
#pragma pack(pop)

extern "C" JourneyState_00418040_20260603_Attempt2* g_journeyState;
extern "C" TrailEventTextState_00418040_20260603_Attempt2 g_trailEventRuntimeState;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" short g_wagonFireFormattedAdjustmentCount_20260603_Attempt2 = 0;
extern "C" const char g_wagonFireDestroyedItemsText_20260603_Attempt2[] = "";

EventAdjustmentList_00418040_20260603_Attempt2::
    EventAdjustmentList_00418040_20260603_Attempt2()
{
    OtClearEventAdjustmentList_RealCpp(entries);
}

void EventAdjustmentList_00418040_20260603_Attempt2::
    OtApplyLossEventAdjustmentListDependency_20260603_Attempt2()
{
}

short EventAdjustmentList_00418040_20260603_Attempt2::
    OtFormatEventAdjustmentListDependency_20260603_Attempt2(
        const char*)
{
    return 0;
}

void TrailEventTextState_00418040_20260603_Attempt2::
    OtFormatGameMessageTextDependency_20260603_Attempt2(int)
{
}

void TrailEventRunner_00418040_20260603_Attempt2::
    OtPrimeActiveTrailEventContextDependency_20260603_Attempt2()
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Rolls which supplies burn in the wagon fire, applies the clamped losses, and
// posts the formatted event message when any loss survived clamping.
void TrailEventRunner_00418040_20260603_Attempt2::
    OtRunWagonFireEvent_20260603_Attempt2_Wip()
{
    TrailEventRunner_00418040_20260603_Attempt2* event = this;
    EventAdjustmentList_00418040_20260603_Attempt2* adjustments =
        new EventAdjustmentList_00418040_20260603_Attempt2;

    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[3] =
            static_cast<short>(OtRandomBelow_RealCpp(
                g_journeyState->wagon_wheels + 1));
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[6] =
            static_cast<short>(OtRandomBelow_RealCpp(
                static_cast<short>(
                    g_journeyState->food_whole +
                    g_journeyState->food_fraction) +
                1));
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[4] =
            static_cast<short>(OtRandomBelow_RealCpp(
                g_journeyState->wagon_axles + 1));
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[5] =
            static_cast<short>(OtRandomBelow_RealCpp(
                g_journeyState->wagon_tongues + 1));
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(
                g_journeyState->bullets + 1));
    }
    if (OtRandomBelow_RealCpp(2) != 0) {
        adjustments->entries[1] =
            static_cast<short>(OtRandomBelow_RealCpp(
                g_journeyState->clothing + 1));
    }

    event->OtPrimeActiveTrailEventContextDependency_20260603_Attempt2();
    adjustments->OtApplyLossEventAdjustmentListDependency_20260603_Attempt2();
    if (OtHasEventAdjustmentEntries_RealCpp(adjustments->entries) != 0) {
        g_wagonFireFormattedAdjustmentCount_20260603_Attempt2 =
            adjustments->OtFormatEventAdjustmentListDependency_20260603_Attempt2(
                g_wagonFireDestroyedItemsText_20260603_Attempt2);
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603_Attempt2(
            0x33c);

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
    }

    delete adjustments;
}

#pragma optimize("", on)

#endif
