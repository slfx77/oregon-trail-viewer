// Isolated semantic WIP for OtRunTheftEvent @ 0x00417de0.
//
// Default-disabled so normal match builds keep the manifest-owned broad WIP
// symbol in src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp.
// Focused probes need /GX to reproduce the original compiler-managed new/EH
// frame around the adjustment-list constructor.

#ifndef OTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP
#define OTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP 0
#endif

#if OTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP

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

typedef int (__stdcall *LoadStringAFn_00417de0)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);
extern "C" LoadStringAFn_00417de0 PTR_LoadStringA_004177e0;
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
struct JourneyState_00417de0_20260603 {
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

struct EventAdjustmentList_00417de0_20260603 {
    short entries[13];

    EventAdjustmentList_00417de0_20260603();
    void OtApplyLossEventAdjustmentListDependency_20260603();
    int OtHasEventAdjustmentEntriesDependency_20260603() const;
};

struct EventAdjustmentListLocalNew_00417de0_20260603 {
    short entries[13];

    static void* __cdecl operator new(unsigned int bytes);
    EventAdjustmentListLocalNew_00417de0_20260603();
    void OtApplyLossEventAdjustmentListDependency_20260603();
    int OtHasEventAdjustmentEntriesDependency_20260603() const;
};

struct TrailEventTextState_00417de0_20260603 {
    void* first_argument;

    void OtFormatGameMessageTextDependency_20260603(int string_id);
};

struct TrailEventRunner_00417de0_20260603 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_20260603();
    void OtRunTheftEvent_20260603_Wip();
    void OtRunTheftEventLocalNew_20260603_Wip();
    void OtRunTheftEventLateSlot_20260604_Wip();
};
#pragma pack(pop)

extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int bytes);
extern "C" JourneyState_00417de0_20260603* g_journeyState;
extern "C" TrailEventTextState_00417de0_20260603 g_trailEventRuntimeState;
extern "C" void* g_appInstance;
extern "C" void* g_trailEventTextArgument;
extern "C" char g_trailEventMessageBuffer[];
extern "C" void* g_trailEventDialogWindow;
extern "C" const char g_theftCountFormat_00417de0[] = "";

EventAdjustmentList_00417de0_20260603::
    EventAdjustmentList_00417de0_20260603()
{
    OtClearEventAdjustmentList_RealCpp(entries);
}

void EventAdjustmentList_00417de0_20260603::
    OtApplyLossEventAdjustmentListDependency_20260603()
{
}

int EventAdjustmentList_00417de0_20260603::
    OtHasEventAdjustmentEntriesDependency_20260603() const
{
    return OtHasEventAdjustmentEntries_RealCpp(entries);
}

void* __cdecl EventAdjustmentListLocalNew_00417de0_20260603::operator new(
    unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

EventAdjustmentListLocalNew_00417de0_20260603::
    EventAdjustmentListLocalNew_00417de0_20260603()
{
    OtClearEventAdjustmentList_RealCpp(entries);
}

void EventAdjustmentListLocalNew_00417de0_20260603::
    OtApplyLossEventAdjustmentListDependency_20260603()
{
}

int EventAdjustmentListLocalNew_00417de0_20260603::
    OtHasEventAdjustmentEntriesDependency_20260603() const
{
    return OtHasEventAdjustmentEntries_RealCpp(entries);
}

void TrailEventTextState_00417de0_20260603::
    OtFormatGameMessageTextDependency_20260603(int)
{
}

void TrailEventRunner_00417de0_20260603::
    OtPrimeActiveTrailEventContextDependency_20260603()
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

static void __cdecl OtFillTheftAdjustment_20260603(
    EventAdjustmentList_00417de0_20260603* adjustments,
    short* item_slot)
{
    switch (static_cast<short>(OtRandomBelow_RealCpp(4))) {
    case 0:
        *item_slot = 0;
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
        *item_slot = 1;
        {
            short amount =
                static_cast<short>(OtRandomBelow_RealCpp(
                    g_journeyState->clothing));
            ++amount;
            adjustments->entries[1] = amount;
        }
        break;

    case 2:
        *item_slot = 2;
        adjustments->entries[2] =
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1);
        break;

    case 3:
        *item_slot = 6;
        adjustments->entries[6] =
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1);
        break;
    }
}

// Runs the theft event: choose one supply category to lose, clamp/apply that
// loss, fall back to cash theft if no item loss survived, and post the
// formatted "quantity + item" trail-event message when something was stolen.
void TrailEventRunner_00417de0_20260603::
    OtRunTheftEvent_20260603_Wip()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417de0_20260603* event = this;
    int suppress_message = 0;
    short item_slot;
    register EventAdjustmentList_00417de0_20260603* adjustments =
        new EventAdjustmentList_00417de0_20260603;
    LoadStringAFn_00417de0 load_string;

    OtFillTheftAdjustment_20260603(adjustments, &item_slot);

    adjustments->OtApplyLossEventAdjustmentListDependency_20260603();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_20260603() == 0) {
        item_slot = 7;
        adjustments->entries[7] =
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1);
        adjustments->OtApplyLossEventAdjustmentListDependency_20260603();
        if (g_journeyState->cash_cents < 100) {
            --adjustments->entries[7];
            g_journeyState->cash_cents += 100;
            if (adjustments->entries[7] < 1) {
                suppress_message = 1;
            }
        }
    }

    if (suppress_message == 0) {
        event->OtPrimeActiveTrailEventContextDependency_20260603();
        load_string = PTR_LoadStringA_004177e0;
        load_string(
            g_appInstance,
            (adjustments->entries[item_slot] > 1) + 900 + item_slot * 2,
            unit_text,
            0x27);
        PTR_wsprintfA_00417de0(
            quantity_text,
            g_theftCountFormat_00417de0,
            static_cast<int>(adjustments->entries[item_slot]),
            unit_text);
        g_trailEventTextArgument = quantity_text;
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
            0x338);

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

void TrailEventRunner_00417de0_20260603::
    OtRunTheftEventLocalNew_20260603_Wip()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417de0_20260603* event = this;
    int suppress_message = 0;
    short item_slot;
    EventAdjustmentListLocalNew_00417de0_20260603* adjustments =
        new EventAdjustmentListLocalNew_00417de0_20260603;
    LoadStringAFn_00417de0 load_string;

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
        item_slot = 1;
        {
            short amount =
                static_cast<short>(OtRandomBelow_RealCpp(
                    g_journeyState->clothing));
            ++amount;
            adjustments->entries[1] = amount;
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

    adjustments->OtApplyLossEventAdjustmentListDependency_20260603();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_20260603() == 0) {
        item_slot = 7;
        adjustments->entries[7] =
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1);
        adjustments->OtApplyLossEventAdjustmentListDependency_20260603();
        if (g_journeyState->cash_cents < 100) {
            --adjustments->entries[7];
            g_journeyState->cash_cents += 100;
            if (adjustments->entries[7] < 1) {
                suppress_message = 1;
            }
        }
    }

    if (suppress_message == 0) {
        event->OtPrimeActiveTrailEventContextDependency_20260603();
        load_string = PTR_LoadStringA_004177e0;
        load_string(
            g_appInstance,
            (adjustments->entries[item_slot] > 1) + 900 + item_slot * 2,
            unit_text,
            0x27);
        PTR_wsprintfA_00417de0(
            quantity_text,
            g_theftCountFormat_00417de0,
            static_cast<int>(adjustments->entries[item_slot]),
            unit_text);
        g_trailEventTextArgument = quantity_text;
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
            0x338);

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

void TrailEventRunner_00417de0_20260603::
    OtRunTheftEventLateSlot_20260604_Wip()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417de0_20260603* event = this;
    int suppress_message = 0;
    short item_slot;
    EventAdjustmentListLocalNew_00417de0_20260603* adjustments =
        new EventAdjustmentListLocalNew_00417de0_20260603;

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

    adjustments->OtApplyLossEventAdjustmentListDependency_20260603();
    if (adjustments->OtHasEventAdjustmentEntriesDependency_20260603() == 0) {
        item_slot = 7;
        adjustments->entries[7] =
            static_cast<short>(OtRandomBelow_RealCpp(100) + 1);
        adjustments->OtApplyLossEventAdjustmentListDependency_20260603();
        if (g_journeyState->cash_cents < 100) {
            --adjustments->entries[7];
            g_journeyState->cash_cents += 100;
            if (adjustments->entries[7] < 1) {
                suppress_message = 1;
            }
        }
    }

    if (suppress_message == 0) {
        event->OtPrimeActiveTrailEventContextDependency_20260603();
        LoadStringA(
            g_appInstance,
            (adjustments->entries[item_slot] > 1) + 900 + item_slot * 2,
            unit_text,
            0x27);
        PTR_wsprintfA_00417de0(
            quantity_text,
            g_theftCountFormat_00417de0,
            static_cast<int>(adjustments->entries[item_slot]),
            unit_text);
        g_trailEventTextArgument = quantity_text;
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
            0x338);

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
