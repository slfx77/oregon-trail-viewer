// Semantic candidate for OtCommitAcceptedTradeOffer @ 0x00427d70.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include "../trail/trail_event_text_runtime.h"

extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int size);
extern "C" short* __fastcall OtClearEventAdjustmentList_RealCpp(short* adjustments);
extern "C" int g_tradeOfferAccepted;

extern "C" short g_tradeOfferedItem_00427d70 = 0;
extern "C" short g_tradeOfferedQuantity_00427d70 = 0;
extern "C" short g_tradeReceivedItem_00427d70 = 0;
extern "C" short g_tradeReceivedQuantity_00427d70 = 0;

#pragma pack(push, 1)
struct TradeJourneyState_0041a430_Product {
    char reserved_000[0x5a];
    unsigned short shortage_flags;
    char reserved_05c[0x3a];
    short oxen_count;
    short oxen_sick;
    short clothing;
    short bullets;
    short wheel_count;
    short axle_count;
    short tongue_count;
    short food_whole;
    short food_fraction;
    int cash_cents;
    char reserved_0ac[0x6a];
    short member_state[5];
};

struct TradeAdjustmentList_00427d70 {
    short adjustments[13];

    static void* __cdecl operator new(unsigned int size);

    TradeAdjustmentList_00427d70();
    void OtApplyEventAdjustmentList_Product_0041a430();
    void OtApplyLossEventAdjustmentList_Product_0041a660();
};
#pragma pack(pop)

extern "C" TradeJourneyState_0041a430_Product* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

void* __cdecl TradeAdjustmentList_00427d70::operator new(unsigned int size)
{
    return OtAllocateNewBlock_RealCpp(size);
}

TradeAdjustmentList_00427d70::TradeAdjustmentList_00427d70()
{
    OtClearEventAdjustmentList_RealCpp(adjustments);
}

static short OtClampTradeAdjustment_0041a430(short available, short requested)
{
    return available < requested ? available : requested;
}

static void OtRecoverShortedTradeItem_0041a430(
    TradeJourneyState_0041a430_Product* journey,
    short* count,
    unsigned short flag)
{
    if ((journey->shortage_flags & flag) != 0 && *count > 0) {
        journey->shortage_flags =
            (unsigned short)(journey->shortage_flags ^ flag);
        --*count;
    }
}

void TradeAdjustmentList_00427d70::
    OtApplyEventAdjustmentList_Product_0041a430()
{
    TradeJourneyState_0041a430_Product* journey = g_journeyState;

    adjustments[0] = OtClampTradeAdjustment_0041a430(
        (short)(20 - journey->oxen_count), adjustments[0]);
    adjustments[1] = OtClampTradeAdjustment_0041a430(
        (short)(50 - journey->clothing), adjustments[1]);
    adjustments[2] = OtClampTradeAdjustment_0041a430(
        (short)(2000 - journey->bullets), adjustments[2]);
    adjustments[3] = OtClampTradeAdjustment_0041a430(
        (short)(3 - journey->wheel_count), adjustments[3]);
    adjustments[4] = OtClampTradeAdjustment_0041a430(
        (short)(3 - journey->axle_count), adjustments[4]);
    adjustments[5] = OtClampTradeAdjustment_0041a430(
        (short)(3 - journey->tongue_count), adjustments[5]);
    adjustments[6] = OtClampTradeAdjustment_0041a430(
        (short)((2000 - journey->food_whole) - journey->food_fraction),
        adjustments[6]);

    journey->oxen_count =
        (short)(journey->oxen_count + adjustments[0]);
    if ((journey->shortage_flags & 1) != 0 && journey->oxen_count > 0) {
        journey->shortage_flags =
            (unsigned short)(journey->shortage_flags ^ 1);
        if (journey->oxen_sick != 0) {
            journey->oxen_sick = 0;
            --journey->oxen_count;
        }
    }

    journey->clothing = (short)(journey->clothing + adjustments[1]);
    journey->bullets = (short)(journey->bullets + adjustments[2]);
    journey->wheel_count =
        (short)(journey->wheel_count + adjustments[3]);
    OtRecoverShortedTradeItem_0041a430(
        journey, &journey->wheel_count, 2);
    journey->axle_count =
        (short)(journey->axle_count + adjustments[4]);
    OtRecoverShortedTradeItem_0041a430(
        journey, &journey->axle_count, 4);
    journey->tongue_count =
        (short)(journey->tongue_count + adjustments[5]);
    OtRecoverShortedTradeItem_0041a430(
        journey, &journey->tongue_count, 8);
    journey->food_whole =
        (short)(journey->food_whole + adjustments[6]);
    journey->cash_cents += adjustments[7] * 100;
}

void TradeAdjustmentList_00427d70::
    OtApplyLossEventAdjustmentList_Product_0041a660()
{
    TradeJourneyState_0041a430_Product* journey = g_journeyState;
    short food_loss;
    short member_index;

    adjustments[0] = OtClampTradeAdjustment_0041a430(
        journey->oxen_count, adjustments[0]);
    adjustments[1] = OtClampTradeAdjustment_0041a430(
        journey->clothing, adjustments[1]);
    adjustments[2] = OtClampTradeAdjustment_0041a430(
        journey->bullets, adjustments[2]);
    adjustments[3] = OtClampTradeAdjustment_0041a430(
        journey->wheel_count, adjustments[3]);
    adjustments[4] = OtClampTradeAdjustment_0041a430(
        journey->axle_count, adjustments[4]);
    adjustments[5] = OtClampTradeAdjustment_0041a430(
        journey->tongue_count, adjustments[5]);
    adjustments[6] = OtClampTradeAdjustment_0041a430(
        (short)(journey->food_whole + journey->food_fraction),
        adjustments[6]);

    journey->oxen_count =
        (short)(journey->oxen_count - adjustments[0]);
    if ((journey->shortage_flags & 1) != 0 && journey->oxen_count > 0) {
        journey->shortage_flags =
            (unsigned short)(journey->shortage_flags ^ 1);
        if (journey->oxen_sick != 0) {
            journey->oxen_sick = 0;
            --journey->oxen_count;
        }
    }

    journey->clothing = (short)(journey->clothing - adjustments[1]);
    journey->bullets = (short)(journey->bullets - adjustments[2]);
    journey->wheel_count =
        (short)(journey->wheel_count - adjustments[3]);
    OtRecoverShortedTradeItem_0041a430(
        journey, &journey->wheel_count, 2);
    journey->axle_count =
        (short)(journey->axle_count - adjustments[4]);
    OtRecoverShortedTradeItem_0041a430(
        journey, &journey->axle_count, 4);
    journey->tongue_count =
        (short)(journey->tongue_count - adjustments[5]);
    OtRecoverShortedTradeItem_0041a430(
        journey, &journey->tongue_count, 8);

    food_loss = adjustments[6];
    if (journey->food_fraction < food_loss) {
        adjustments[6] = (short)(food_loss - journey->food_fraction);
        journey->food_fraction =
            journey->food_whole < 2001 ?
                0 : (short)(2000 - journey->food_whole);
        journey->food_whole =
            (short)(journey->food_whole - adjustments[6]);
    } else if ((short)(journey->food_fraction - food_loss) +
                   journey->food_whole < 2001) {
        journey->food_fraction =
            (short)(journey->food_fraction - food_loss);
    } else {
        journey->food_fraction = (short)(2000 - journey->food_whole);
    }

    journey->cash_cents -= adjustments[7] * 100;
    for (member_index = 8; member_index < 13; ++member_index) {
        if (adjustments[member_index] != 0 &&
            journey->member_state[member_index - 8] == 0x0f) {
            adjustments[member_index] = 0;
        }
    }
    for (member_index = 8; member_index < 13; ++member_index) {
        if (adjustments[member_index] != 0) {
            journey->member_state[member_index - 8] = 0x0f;
        }
    }
}

extern "C" void __cdecl OtCommitAcceptedTradeOffer_00027d70_RealCpp()
{
    register TradeAdjustmentList_00427d70* offered_adjustments =
        new TradeAdjustmentList_00427d70;
    register TradeAdjustmentList_00427d70* received_adjustments =
        new TradeAdjustmentList_00427d70;

    offered_adjustments->adjustments[g_tradeOfferedItem_00427d70] =
        g_tradeOfferedQuantity_00427d70;
    offered_adjustments->OtApplyEventAdjustmentList_Product_0041a430();

    received_adjustments->adjustments[g_tradeReceivedItem_00427d70] =
        g_tradeReceivedQuantity_00427d70;
    received_adjustments->OtApplyLossEventAdjustmentList_Product_0041a660();

    g_trailEventRuntimeState.
        OtFormatGameMessageText_0001ac80_ProductWip(0x450);

    delete offered_adjustments;
    delete received_adjustments;

    g_tradeOfferAccepted = 1;
}

#pragma optimize("", on)
