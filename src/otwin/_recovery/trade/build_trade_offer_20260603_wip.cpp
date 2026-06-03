// Isolated recovery probes for OtBuildTradeOffer @ 0x00427950.
//
// Disabled by default. Enable locally with:
// /DOTWIN_ENABLE_BUILD_TRADE_OFFER_20260603_PROBES=1

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_BUILD_TRADE_OFFER_20260603_PROBES
#define OTWIN_ENABLE_BUILD_TRADE_OFFER_20260603_PROBES 0
#endif

#if OTWIN_ENABLE_BUILD_TRADE_OFFER_20260603_PROBES

extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int max_count);
extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char* buffer,
    const char* format,
    ...);

extern "C" short* __fastcall OtClearEventAdjustmentList_RealCpp(
    short* adjustments);
extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);

extern "C" int g_tradeOfferAccepted;
extern "C" void* g_appInstance;
extern "C" unsigned char* DAT_0043a094;

extern "C" int g_tradeOfferPriceTable_00427950[8] = {0};
extern "C" unsigned char* g_journeyStateForTradeOffer_00427950 = 0;
extern "C" short g_tradeOfferedItem_00427950 = 0;
extern "C" short g_tradeOfferedQuantity_00427950 = 0;
extern "C" short g_tradeReceivedItem_00427950 = 0;
extern "C" short g_tradeReceivedQuantity_00427950 = 0;
extern "C" char g_tradeRequestedText_00427950[64] = "";
extern "C" char g_tradeReceivedText_00427950[64] = "";
extern "C" const char* g_tradeOfferPromptText_00427950 = 0;
extern "C" const char* g_tradeOfferRewardText_00427950 = 0;
extern "C" const char g_tradeQuantityFormat_00427950[] = "%d %s";

#pragma pack(push, 1)
struct TradeAdjustmentList_00427950 {
    short adjustments[13];

    TradeAdjustmentList_00427950();
    int OtCheckRequestedTradeOffer_00427950(short item, int quantity);
};

struct TradeMessageFormatter_00427950 {
    void OtFormatGameMessageText_00427950(int string_id);
};
#pragma pack(pop)

extern "C" {
TradeMessageFormatter_00427950 g_tradeMessageFormatter_00427950;
}

static __inline int OtTradeItemUnitValue_00427950(short item)
{
    if (item == 7) {
        return 100;
    }

    return ((int)*(short*)(DAT_0043a094 + 4) *
            g_tradeOfferPriceTable_00427950[(int)item]) /
           100;
}

#pragma optimize("s", off)
#pragma optimize("t", on)

TradeAdjustmentList_00427950::TradeAdjustmentList_00427950()
{
    OtClearEventAdjustmentList_RealCpp(adjustments);
}

int TradeAdjustmentList_00427950::OtCheckRequestedTradeOffer_00427950(
    short,
    int)
{
    return 0;
}

void TradeMessageFormatter_00427950::OtFormatGameMessageText_00427950(int)
{
}

extern "C" int __stdcall
OtBuildTradeOffer_00027950_20260603_GhidraWip(
    short offered_item,
    int wanted_quantity)
{
    TradeAdjustmentList_00427950 requested_adjustments;
    int requested_quantity;
    int offered_value;
    int tried_items[8];
    char item_text[40];
    register int accepted;
    register short attempts;
    int wanted_value;
    int wanted_item;
    int message_id;
    register short offered;
    unsigned char* journey;

    accepted = 0;
    attempts = 1;
    offered = offered_item;
    g_tradeOfferAccepted = 0;

    tried_items[0] = 1;
    tried_items[1] = 1;
    tried_items[2] = 1;
    tried_items[3] = 1;
    tried_items[4] = 1;
    tried_items[5] = 1;
    tried_items[6] = 1;
    tried_items[7] = 1;

    offered_value = OtRandomBelow_RealCpp(0x78) + 100;
    requested_quantity = (int)(short)wanted_quantity;
    g_tradeOfferedItem_00427950 = offered;
    g_tradeReceivedItem_00427950 = offered;
    g_tradeOfferedQuantity_00427950 = (short)wanted_quantity;

    LoadStringA(
        g_appInstance,
        (offered * 2) + 900 + (wanted_quantity > 1),
        item_text,
        0x27);
    wsprintfA(
        g_tradeRequestedText_00427950,
        g_tradeQuantityFormat_00427950,
        requested_quantity,
        item_text);
    g_tradeOfferPromptText_00427950 = g_tradeRequestedText_00427950;

    if (OtRandomBelow_RealCpp(2) != 0) {
        g_tradeMessageFormatter_00427950.OtFormatGameMessageText_00427950(
            0x44d);
        return 0;
    }

    if (requested_adjustments.OtCheckRequestedTradeOffer_00427950(
            offered,
            wanted_quantity) != 0) {
        g_tradeMessageFormatter_00427950.OtFormatGameMessageText_00427950(
            (offered == 0) + 0x44e);
        return 0;
    }

    tried_items[(int)offered] = 0;

    if (offered == 7) {
        wanted_value = offered_value * requested_quantity * 100;
    } else {
        wanted_value =
            OtTradeItemUnitValue_00427950(offered) *
            offered_value *
            requested_quantity;
    }

    do {
        if (attempts >= 8) {
            break;
        }

        g_tradeReceivedItem_00427950 = (short)OtRandomBelow_RealCpp(8);
        wanted_item = (int)g_tradeReceivedItem_00427950;

        if (tried_items[wanted_item] != 0) {
            ++attempts;
            tried_items[wanted_item] = 0;

            offered_value = OtTradeItemUnitValue_00427950(
                g_tradeReceivedItem_00427950);
            g_tradeReceivedQuantity_00427950 =
                (short)((wanted_value / 100) / offered_value);

            if (g_tradeReceivedQuantity_00427950 >= 1) {
                journey = g_journeyStateForTradeOffer_00427950;
                switch (wanted_item) {
                case 0:
                    if (*(short*)(journey + 0x96) >
                        g_tradeReceivedQuantity_00427950) {
                        accepted = 1;
                    }
                    break;
                case 1:
                    if (*(short*)(journey + 0x9a) >=
                        g_tradeReceivedQuantity_00427950) {
                        accepted = 1;
                    }
                    break;
                case 2:
                    if (*(short*)(journey + 0x9c) >=
                        g_tradeReceivedQuantity_00427950) {
                        accepted = 1;
                    }
                    break;
                case 3:
                    if (*(short*)(journey + 0x9e) >=
                        g_tradeReceivedQuantity_00427950) {
                        accepted = 1;
                    }
                    break;
                case 4:
                    if (*(short*)(journey + 0xa0) >=
                        g_tradeReceivedQuantity_00427950) {
                        accepted = 1;
                    }
                    break;
                case 5:
                    if (*(short*)(journey + 0xa2) >=
                        g_tradeReceivedQuantity_00427950) {
                        accepted = 1;
                    }
                    break;
                case 6:
                    if ((short)(*(short*)(journey + 0xa4) +
                                *(short*)(journey + 0xa6)) >=
                        g_tradeReceivedQuantity_00427950) {
                        accepted = 1;
                    }
                    break;
                case 7:
                    if ((int)g_tradeReceivedQuantity_00427950 * 100 <=
                        *(int*)(journey + 0xa8)) {
                        accepted = 1;
                    }
                    break;
                }
            }
        }
    } while (accepted == 0);

    if (accepted == 0) {
        message_id = 0x44d;
    } else {
        LoadStringA(
            g_appInstance,
            (g_tradeReceivedItem_00427950 * 2) + 900 +
                (g_tradeReceivedQuantity_00427950 > 1),
            item_text,
            0x27);
        wsprintfA(
            g_tradeReceivedText_00427950,
            g_tradeQuantityFormat_00427950,
            (int)g_tradeReceivedQuantity_00427950,
            item_text);
        g_tradeOfferRewardText_00427950 = g_tradeReceivedText_00427950;
        message_id = 0x44c;
    }

    g_tradeMessageFormatter_00427950.OtFormatGameMessageText_00427950(
        message_id);
    return accepted;
}

#pragma optimize("", on)

#endif
