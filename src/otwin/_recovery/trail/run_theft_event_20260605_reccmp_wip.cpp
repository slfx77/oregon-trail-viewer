// Reccmp-guided semantic WIP for OtRunTheftEvent @ 0x00417de0.
//
// Default-disabled so normal match builds keep the manifest-owned broad WIP
// symbol. Focused probes enable this TU with /GX to reproduce the original
// compiler-managed new/EH frame around the adjustment-list constructor.

#ifndef OTWIN_ENABLE_RUN_THEFT_EVENT_20260605_RECCMP_WIP
#define OTWIN_ENABLE_RUN_THEFT_EVENT_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_RUN_THEFT_EVENT_20260605_RECCMP_WIP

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

extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);
extern "C" int (__cdecl *PTR_wsprintfA_00417de0)(
    char* buffer,
    const char* format,
    ...) = 0;
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

void __cdecl operator delete(void* block);

#pragma pack(push, 1)
struct JourneyState_00417de0_20260605 {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
    char reserved_05b[0x3b];
    short oxen_count;
    short ox_sick;
    short clothing;
    short bullets;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short food_from_plants;
    short food_from_hunting;
    int cash_cents;
};

struct EventAdjustmentList_00417de0_20260605 {
    short entries[13];

    static void* __cdecl operator new(unsigned int bytes);
    EventAdjustmentList_00417de0_20260605();
    void OtApplyLossEventAdjustmentListDependency_20260605();
    int OtHasEventAdjustmentEntriesDependency_20260605() const;
};

struct TrailEventTextState_00417de0_20260605 {
    void* first_argument;

    void OtFormatGameMessageTextDependency_20260605(int string_id);
};

struct TrailEventRunner_00417de0_20260605 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_20260605();
    void OtRunTheftEventLateSlot_20260605_ReccmpWip();
    void OtRunTheftEventJourneyFirst_20260605_ReccmpWip();
    void OtRunTheftEventSlotPointer_20260605_ReccmpWip();
};
#pragma pack(pop)

extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int bytes);
extern "C" JourneyState_00417de0_20260605* g_journeyState;
extern "C" TrailEventTextState_00417de0_20260605 g_trailEventRuntimeState;
extern "C" void* g_appInstance;
extern "C" void* g_trailEventTextArgument;
extern "C" char g_trailEventMessageBuffer[];
extern "C" void* g_trailEventDialogWindow;
extern "C" const char g_theftCountFormat_00417de0[] = "";

void* __cdecl EventAdjustmentList_00417de0_20260605::operator new(
    unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

EventAdjustmentList_00417de0_20260605::
    EventAdjustmentList_00417de0_20260605()
{
    OtClearEventAdjustmentList_RealCpp(entries);
}

void EventAdjustmentList_00417de0_20260605::
    OtApplyLossEventAdjustmentListDependency_20260605()
{
}

int EventAdjustmentList_00417de0_20260605::
    OtHasEventAdjustmentEntriesDependency_20260605() const
{
    return OtHasEventAdjustmentEntries_RealCpp(entries);
}

void TrailEventTextState_00417de0_20260605::
    OtFormatGameMessageTextDependency_20260605(int)
{
}

void TrailEventRunner_00417de0_20260605::
    OtPrimeActiveTrailEventContextDependency_20260605()
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

#define OTWIN_THEFT_COMMON_TAIL_20260605() \
    adjustments->OtApplyLossEventAdjustmentListDependency_20260605(); \
    if (adjustments->OtHasEventAdjustmentEntriesDependency_20260605() == 0) { \
        item_slot = 7; \
        adjustments->entries[7] = \
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1); \
        adjustments->OtApplyLossEventAdjustmentListDependency_20260605(); \
        if (g_journeyState->cash_cents < 100) { \
            --adjustments->entries[7]; \
            g_journeyState->cash_cents += 100; \
            if (adjustments->entries[7] < 1) { \
                suppress_message = 1; \
            } \
        } \
    } \
    if (suppress_message == 0) { \
        event->OtPrimeActiveTrailEventContextDependency_20260605(); \
        LoadStringA( \
            g_appInstance, \
            (adjustments->entries[item_slot] > 1) + 900 + item_slot * 2, \
            unit_text, \
            0x27); \
        PTR_wsprintfA_00417de0( \
            quantity_text, \
            g_theftCountFormat_00417de0, \
            static_cast<int>(adjustments->entries[item_slot]), \
            unit_text); \
        g_trailEventTextArgument = quantity_text; \
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605( \
            0x338); \
        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 || \
            event->message_count == 1) { \
            PTR_SendMessageA_0040feb0( \
                g_trailEventDialogWindow, \
                0x477, \
                static_cast<unsigned short>(event->message_count), \
                reinterpret_cast<long>(g_trailEventMessageBuffer)); \
        } \
    } \
    delete adjustments

// Prior best shape from the 2026-06-04 notes, renamed into the assigned TU.
void TrailEventRunner_00417de0_20260605::
    OtRunTheftEventLateSlot_20260605_ReccmpWip()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417de0_20260605* event = this;
    int suppress_message = 0;
    short item_slot;
    EventAdjustmentList_00417de0_20260605* adjustments =
        new EventAdjustmentList_00417de0_20260605;

    switch (static_cast<short>(OtRandomBelow_RealCpp(4))) {
    case 0:
        item_slot = 0;
        adjustments->entries[0] =
            static_cast<short>(OtRandomBelow_RealCpp(
                g_journeyState->oxen_count) + 1);
        if (OtRandomBelow_RealCpp(4) == 0) {
            g_journeyState->ox_sick = 0;
        }
        if (g_journeyState->oxen_count == adjustments->entries[0]) {
            g_journeyState->ox_sick = 0;
            g_journeyState->route_stop_flags =
                static_cast<unsigned char>(
                    g_journeyState->route_stop_flags | 1);
        }
        break;

    case 1:
        {
            short amount =
                static_cast<short>(OtRandomBelow_RealCpp(
                    g_journeyState->clothing) + 1);
            adjustments->entries[1] = amount;
            item_slot = 1;
        }
        break;

    case 2:
        item_slot = 2;
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1);
        break;

    case 3:
        item_slot = 6;
        adjustments->entries[6] =
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1);
        break;
    }

    OTWIN_THEFT_COMMON_TAIL_20260605();
}

// Probe: force a visible journey-state load in case 0 before the slot zero.
void TrailEventRunner_00417de0_20260605::
    OtRunTheftEventJourneyFirst_20260605_ReccmpWip()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417de0_20260605* event = this;
    int suppress_message = 0;
    short item_slot;
    EventAdjustmentList_00417de0_20260605* adjustments =
        new EventAdjustmentList_00417de0_20260605;

    switch (static_cast<short>(OtRandomBelow_RealCpp(4))) {
    case 0:
        {
            JourneyState_00417de0_20260605* journey = g_journeyState;
            short oxen = journey->oxen_count;
            item_slot = 0;
            adjustments->entries[0] =
                static_cast<short>(OtRandomBelow_RealCpp(oxen) + 1);
            if (OtRandomBelow_RealCpp(4) == 0) {
                journey->ox_sick = 0;
            }
            if (journey->oxen_count == adjustments->entries[0]) {
                journey->ox_sick = 0;
                journey->route_stop_flags =
                    static_cast<unsigned char>(journey->route_stop_flags | 1);
            }
        }
        break;

    case 1:
        {
            short amount =
                static_cast<short>(OtRandomBelow_RealCpp(
                    g_journeyState->clothing) + 1);
            adjustments->entries[1] = amount;
            item_slot = 1;
        }
        break;

    case 2:
        item_slot = 2;
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1);
        break;

    case 3:
        item_slot = 6;
        adjustments->entries[6] =
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1);
        break;
    }

    OTWIN_THEFT_COMMON_TAIL_20260605();
}

// Probe: make the slot-zero store depend on a pointer value, then assign the
// logical slot index after the amount store.
void TrailEventRunner_00417de0_20260605::
    OtRunTheftEventSlotPointer_20260605_ReccmpWip()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417de0_20260605* event = this;
    int suppress_message = 0;
    short item_slot;
    EventAdjustmentList_00417de0_20260605* adjustments =
        new EventAdjustmentList_00417de0_20260605;

    switch (static_cast<short>(OtRandomBelow_RealCpp(4))) {
    case 0:
        {
            short* stolen_oxen = adjustments->entries;
            *stolen_oxen =
                static_cast<short>(OtRandomBelow_RealCpp(
                    g_journeyState->oxen_count) + 1);
            item_slot = 0;
            if (OtRandomBelow_RealCpp(4) == 0) {
                g_journeyState->ox_sick = 0;
            }
            if (g_journeyState->oxen_count == *stolen_oxen) {
                g_journeyState->ox_sick = 0;
                g_journeyState->route_stop_flags =
                    static_cast<unsigned char>(
                        g_journeyState->route_stop_flags | 1);
            }
        }
        break;

    case 1:
        {
            short amount =
                static_cast<short>(OtRandomBelow_RealCpp(
                    g_journeyState->clothing) + 1);
            adjustments->entries[1] = amount;
            item_slot = 1;
        }
        break;

    case 2:
        item_slot = 2;
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1);
        break;

    case 3:
        item_slot = 6;
        adjustments->entries[6] =
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1);
        break;
    }

    OTWIN_THEFT_COMMON_TAIL_20260605();
}

#undef OTWIN_THEFT_COMMON_TAIL_20260605

#pragma optimize("", on)

#endif
