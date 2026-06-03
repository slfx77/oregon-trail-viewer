// Isolated semantic candidate for
// OtValidateTradeSelectionAndOpenOfferDialog @ 0x0040eb20.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

// This is the manifest-selected byte-closed candidate. Define the macro to 0
// only for local link-order experiments.
#ifndef OTWIN_ENABLE_VALIDATE_TRADE_SELECTION_OPEN_OFFER_WIP
#define OTWIN_ENABLE_VALIDATE_TRADE_SELECTION_OPEN_OFFER_WIP 1
#endif

#if OTWIN_ENABLE_VALIDATE_TRADE_SELECTION_OPEN_OFFER_WIP

extern "C" void* g_appInstance;
extern "C" int g_lastSelectedTradeItem_0040eb20 = 0;
extern "C" char g_tradeSelectionMissingOfferText_0040eb20[] = "";
extern "C" char g_tradeSelectionMissingOfferCaption_0040eb20[] = "";

extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(
    void* window,
    int index);
extern "C" __declspec(dllimport) void* __stdcall GetDlgItem(
    void* dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    void* window,
    char* text,
    int max_count);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall DialogBoxParamA(
    void* instance,
    const char* template_name,
    void* parent,
    void* dialog_proc,
    long init_param);

extern "C" int __cdecl OtAtoi_RealCpp(const char* text);
extern "C" int __cdecl OtBuildTradeOffer_00027950_Exact_RealCpp(
    short offered_item,
    short wanted_quantity);
extern "C" int __cdecl OtRunSharedMessageDialog_00401e70_RealCpp(
    void* parent_window,
    void* message_text,
    void* caption_text,
    int use_alternate_template);
extern "C" int __cdecl OtTradeOfferDialogProc_0000d580_Wip(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma pack(push, 1)
struct TradeSelectionDialogState_0040eb20 {
    char reserved_000[0xa0];
    int* pending_offer_result;
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __stdcall OtBuildTradeOffer_00027950_StdcallDependency(
    short offered_item,
    short wanted_quantity)
{
    return OtBuildTradeOffer_00027950_Exact_RealCpp(
        offered_item,
        wanted_quantity);
}

extern "C" int __cdecl
OtValidateTradeSelectionAndOpenOfferDialog_0000eb20_RiverWip(
    void* dialog,
    short* selected_item,
    short* wanted_quantity)
{
    char quantity_text[8];
    register void* owner = dialog;
    register TradeSelectionDialogState_0040eb20* state =
        (TradeSelectionDialogState_0040eb20*)GetWindowLongA(owner, 8);
    int item_index;

    GetWindowTextA(GetDlgItem(owner, 0x64dd), quantity_text, 5);
    *wanted_quantity = (short)OtAtoi_RealCpp(quantity_text);

    item_index = 0;
    while (SendMessageA(GetDlgItem(owner, 0x64e1 + item_index), 0xf0, 0, 0) == 0) {
        ++item_index;
        if (item_index >= 8) {
            break;
        }
    }

    if (item_index < 8) {
        *selected_item = (short)item_index;
        g_lastSelectedTradeItem_0040eb20 = item_index;
    } else {
        *selected_item = -1;
    }

    if (*wanted_quantity > 0) {
        if (*selected_item != -1) {
            *state->pending_offer_result =
                OtBuildTradeOffer_00027950_StdcallDependency(
                    *selected_item,
                    *wanted_quantity);

            DialogBoxParamA(
                g_appInstance,
                (const char*)0xfd,
                owner,
                (void*)OtTradeOfferDialogProc_0000d580_Wip,
                (long)state->pending_offer_result);

            return 1;
        }

        OtRunSharedMessageDialog_00401e70_RealCpp(
            owner,
            g_tradeSelectionMissingOfferText_0040eb20,
            g_tradeSelectionMissingOfferCaption_0040eb20,
            0);
        return 0;
    }

    return 1;
}

#pragma optimize("", on)

#endif
