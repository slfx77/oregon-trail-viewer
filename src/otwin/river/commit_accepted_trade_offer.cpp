// Semantic candidate for OtCommitAcceptedTradeOffer @ 0x00427d70.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int size);
extern "C" short* __fastcall OtClearEventAdjustmentList_RealCpp(short* adjustments);
extern "C" int g_tradeOfferAccepted;

extern "C" short g_tradeOfferedItem_00427d70 = 0;
extern "C" short g_tradeOfferedQuantity_00427d70 = 0;
extern "C" short g_tradeReceivedItem_00427d70 = 0;
extern "C" short g_tradeReceivedQuantity_00427d70 = 0;

#pragma pack(push, 1)
struct TradeAdjustmentList_00427d70 {
    short adjustments[13];

    static void* __cdecl operator new(unsigned int size);

    TradeAdjustmentList_00427d70();
    void OtApplyAcceptedTradeOffer_00427d70();
    void OtApplyReceivedTradeOffer_00427d70();
};

struct TradeMessageFormatter_00427d70 {
    void OtFormatGameMessageText_00427d70(int string_id);
};
#pragma pack(pop)

extern "C" TradeMessageFormatter_00427d70 g_tradeMessageFormatter_00427d70 = {0};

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

void TradeAdjustmentList_00427d70::OtApplyAcceptedTradeOffer_00427d70()
{
}

void TradeAdjustmentList_00427d70::OtApplyReceivedTradeOffer_00427d70()
{
}

void TradeMessageFormatter_00427d70::OtFormatGameMessageText_00427d70(int)
{
}

extern "C" void __cdecl OtCommitAcceptedTradeOffer_00027d70_RealCpp()
{
    register TradeAdjustmentList_00427d70* offered_adjustments =
        new TradeAdjustmentList_00427d70;
    register TradeAdjustmentList_00427d70* received_adjustments =
        new TradeAdjustmentList_00427d70;

    offered_adjustments->adjustments[g_tradeOfferedItem_00427d70] =
        g_tradeOfferedQuantity_00427d70;
    offered_adjustments->OtApplyAcceptedTradeOffer_00427d70();

    received_adjustments->adjustments[g_tradeReceivedItem_00427d70] =
        g_tradeReceivedQuantity_00427d70;
    received_adjustments->OtApplyReceivedTradeOffer_00427d70();

    g_tradeMessageFormatter_00427d70.OtFormatGameMessageText_00427d70(0x450);

    delete offered_adjustments;
    delete received_adjustments;

    g_tradeOfferAccepted = 1;
}

#pragma optimize("", on)
