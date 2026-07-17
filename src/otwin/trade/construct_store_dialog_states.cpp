// Product-semantic constructors for the General Store, Store Extension, and
// Trade Offer dialog-owned bitmap states.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include "general_store_dialog_state.h"

#pragma pack(push, 1)
struct StoreExtensionDialogState_004096b0_Product {
    PositionedBitmapDescriptorState_0040ba40 bitmap_0;
    PositionedBitmapDescriptorState_0040ba40 bitmap_1;
    PositionedBitmapDescriptorState_0040ba40 bitmap_2;
    PositionedBitmapDescriptorState_0040ba40 bitmap_3;
    PositionedBitmapDescriptorState_0040ba40 bitmap_4;
    PositionedBitmapDescriptorState_0040ba40 bitmap_5;

    StoreExtensionDialogState_004096b0_Product();
};

struct TradeOfferDialogState_0040d580_Product {
    PositionedBitmapDescriptorState_0040ba40 leading_bitmap_0;
    PositionedBitmapDescriptorState_0040ba40 leading_bitmap_1;
    int* accepted_result;
    PositionedBitmapDescriptorState_0040ba40 action_bitmap_0;
    PositionedBitmapDescriptorState_0040ba40 action_bitmap_1;
    PositionedBitmapDescriptorState_0040ba40 action_bitmap_2;
    PositionedBitmapDescriptorState_0040ba40 action_bitmap_3;
    PositionedBitmapDescriptorState_0040ba40 action_bitmap_4;
    PositionedBitmapDescriptorState_0040ba40 action_bitmap_5;

    TradeOfferDialogState_0040d580_Product();
};
#pragma pack(pop)

typedef char OtStoreBitmapSizeMustBe40[
    sizeof(PositionedBitmapDescriptorState_0040ba40) == 0x28 ? 1 : -1];
typedef char OtGeneralStoreLastBitmapOffsetMustBef0[
    (unsigned int)&(((GeneralStoreDialogState_00407340_Product*)0)->
        dialog_backdrop) == 0x0f0
        ? 1
        : -1];
typedef char OtGeneralStoreBackdropOffsetMustBe118[
    (unsigned int)&(((GeneralStoreDialogState_00407340_Product*)0)->
        backdrop_fill_rect) == 0x118
        ? 1
        : -1];
typedef char OtGeneralStoreDialogStateSizeMustBe128[
    sizeof(GeneralStoreDialogState_00407340_Product) == 0x128 ? 1 : -1];
typedef char OtStoreExtensionLastBitmapOffsetMustBec8[
    (unsigned int)&(((StoreExtensionDialogState_004096b0_Product*)0)->
        bitmap_5) == 0x0c8
        ? 1
        : -1];
typedef char OtStoreExtensionDialogStateSizeMustBef0[
    sizeof(StoreExtensionDialogState_004096b0_Product) == 0x0f0 ? 1 : -1];
typedef char OtTradeOfferResultOffsetMustBe50[
    (unsigned int)&(((TradeOfferDialogState_0040d580_Product*)0)->
        accepted_result) == 0x050
        ? 1
        : -1];
typedef char OtTradeOfferFirstActionBitmapOffsetMustBe54[
    (unsigned int)&(((TradeOfferDialogState_0040d580_Product*)0)->
        action_bitmap_0) == 0x054
        ? 1
        : -1];
typedef char OtTradeOfferLastBitmapOffsetMustBe11c[
    (unsigned int)&(((TradeOfferDialogState_0040d580_Product*)0)->
        action_bitmap_5) == 0x11c
        ? 1
        : -1];
typedef char OtTradeOfferDialogStateSizeMustBe144[
    sizeof(TradeOfferDialogState_0040d580_Product) == 0x144 ? 1 : -1];

#pragma optimize("s", off)
#pragma optimize("t", on)

GeneralStoreDialogState_00407340_Product::
    GeneralStoreDialogState_00407340_Product()
{
}

StoreExtensionDialogState_004096b0_Product::
    StoreExtensionDialogState_004096b0_Product()
{
}

TradeOfferDialogState_0040d580_Product::
    TradeOfferDialogState_0040d580_Product()
{
}

#pragma optimize("", on)
