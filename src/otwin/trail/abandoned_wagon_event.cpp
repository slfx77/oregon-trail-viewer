// Product semantic recovery for OtRunAbandonedWagonEvent @ 0x00416e40.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This Product source must be compiled with 32-bit MSVC."
#endif

#include "trail_event_text_runtime.h"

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

void* __cdecl operator new(unsigned int bytes);
void __cdecl operator delete(void* block);

struct TrailEventContextSource_004163c0 {
    void OtPrimeActiveTrailEventContext_004163c0_RealCpp();
};

struct EventAdjustmentListFormatter_0041a320 {
    short OtFormatEventAdjustmentList_0041a320_RealCpp(
        const char* person_event_text);
};

struct TradeAdjustmentList_00427d70 {
    short adjustments[13];

    void OtApplyEventAdjustmentList_Product_0041a430();
};

#pragma pack(push, 1)
struct EventAdjustmentList_00416e40_Product {
    short entries[13];

    EventAdjustmentList_00416e40_Product();
    void OtApplyEventAdjustmentListDependency_00416e40();
    short OtFormatEventAdjustmentListDependency_00416e40(
        const char* person_event_text);
    int OtHasEventAdjustmentEntriesDependency_00416e40() const;
};

struct TrailEventRunner_00416e40_Product {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_00416e40();
    void OtRunAbandonedWagonEvent_00416e40_RealCpp();
};
#pragma pack(pop)

extern "C" void* g_journeyState;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" short g_abandonedWagonFormattedAdjustmentCount_00416e40 = 0;
extern "C" const char g_abandonedWagonFoundItemsText_00416e40[] = "";

#pragma code_seg(".otsem")

EventAdjustmentList_00416e40_Product::
    EventAdjustmentList_00416e40_Product()
{
    OtClearEventAdjustmentList_RealCpp(entries);
}

void EventAdjustmentList_00416e40_Product::
    OtApplyEventAdjustmentListDependency_00416e40()
{
    reinterpret_cast<TradeAdjustmentList_00427d70*>(this)
        ->OtApplyEventAdjustmentList_Product_0041a430();
}

short EventAdjustmentList_00416e40_Product::
    OtFormatEventAdjustmentListDependency_00416e40(
        const char* person_event_text)
{
    return reinterpret_cast<EventAdjustmentListFormatter_0041a320*>(this)
        ->OtFormatEventAdjustmentList_0041a320_RealCpp(person_event_text);
}

int EventAdjustmentList_00416e40_Product::
    OtHasEventAdjustmentEntriesDependency_00416e40() const
{
    return OtHasEventAdjustmentEntries_RealCpp(entries);
}

void TrailEventRunner_00416e40_Product::
    OtPrimeActiveTrailEventContextDependency_00416e40()
{
    reinterpret_cast<TrailEventContextSource_004163c0*>(this)
        ->OtPrimeActiveTrailEventContext_004163c0_RealCpp();
}

#pragma code_seg()

#pragma optimize("s", off)
#pragma optimize("t", on)

// Rolls a salvage bundle, applies the capacity-clamped gains, formats the
// recovered items, and posts the matching event text.
void TrailEventRunner_00416e40_Product::
    OtRunAbandonedWagonEvent_00416e40_RealCpp()
{
    register EventAdjustmentList_00416e40_Product* adjustments = 0;
    adjustments = new EventAdjustmentList_00416e40_Product;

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
        g_trailEventRuntimeState.
            OtFormatGameMessageText_0001ac80_ProductWip(0x2f2);
    } else {
        g_trailEventRuntimeState.
            OtFormatGameMessageText_0001ac80_ProductWip(0x2f3);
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
