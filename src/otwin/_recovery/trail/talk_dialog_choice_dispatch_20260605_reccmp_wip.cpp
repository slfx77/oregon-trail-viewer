// Isolated reccmp-guided probe for FUN_0041f9c0_0001f9c0.
//
// The accepted manifest row remains `_OtTalkDialogChoiceDispatch_0001f9c0_Wip`
// in the shared drain scaffold. This TU uses an alternate symbol while probing
// so it can be enabled without colliding with that baseline.

#ifndef OTWIN_ENABLE_TALK_DIALOG_CHOICE_DISPATCH_20260605_RECCMP_WIP
#define OTWIN_ENABLE_TALK_DIALOG_CHOICE_DISPATCH_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_TALK_DIALOG_CHOICE_DISPATCH_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0041f9c0_TdcWip;
typedef long LRESULT_0041f9c0_TdcWip;
typedef unsigned int UINT_0041f9c0_TdcWip;
typedef unsigned int WPARAM_0041f9c0_TdcWip;
typedef long LPARAM_0041f9c0_TdcWip;

typedef HWND_0041f9c0_TdcWip (__stdcall *GetDlgItemProc_0041f9c0_TdcWip)(
    HWND_0041f9c0_TdcWip dialog,
    int control_id);
typedef int (__stdcall *GetWindowTextAProc_0041f9c0_TdcWip)(
    HWND_0041f9c0_TdcWip window,
    char* text,
    int text_count);
typedef LRESULT_0041f9c0_TdcWip (__stdcall *SendMessageAProc_0041f9c0_TdcWip)(
    HWND_0041f9c0_TdcWip window,
    UINT_0041f9c0_TdcWip message,
    WPARAM_0041f9c0_TdcWip wparam,
    LPARAM_0041f9c0_TdcWip lparam);

#pragma pack(push, 1)
struct JourneyInventory_0041f9c0_TdcWip {
    char reserved_000[0x5a];
    unsigned short broken_supply_flags;
    char reserved_05c[0x3e];
    short clothing;
    short ammunition;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short food_pounds;
    short pending_food_pounds;
};

struct TalkDialogChoiceResult_0041f9c0_TdcWip {
    short item_id;
    short quantity;
};
#pragma pack(pop)

extern "C" GetDlgItemProc_0041f9c0_TdcWip
    PTR_GetDlgItem_0041f9c0_TdcWip = 0;
extern "C" GetWindowTextAProc_0041f9c0_TdcWip
    PTR_GetWindowTextA_0041f9c0_TdcWip = 0;
extern "C" SendMessageAProc_0041f9c0_TdcWip
    PTR_SendMessageA_0041f9c0_TdcWip = 0;

extern "C" JourneyInventory_0041f9c0_TdcWip* g_journeyState;

extern "C" char g_talkDialogChooseItemText_00439fcc[] = "";
extern "C" char g_talkDialogChoiceCaption_004395ac[] = "";

extern "C" int __cdecl atoi(const char* text);

extern "C" int __cdecl OtRunSharedMessageDialog_00401e70_RealCpp(
    HWND_0041f9c0_TdcWip parent_window,
    void* message_text,
    void* caption_text,
    int use_alternate_template);

extern "C" int __cdecl OtTalkDialogResponsePaint_0041f8f0_RealCpp(
    int response_id,
    HWND_0041f9c0_TdcWip parent_window);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __cdecl OtTalkDialogChoiceDispatch_0001f9c0_TrailWip(
    HWND_0041f9c0_TdcWip dialog,
    TalkDialogChoiceResult_0041f9c0_TdcWip* result)
{
    char quantity_text[8];
    int accepted;
    int scratch;
    short* count;
    register GetDlgItemProc_0041f9c0_TdcWip get_dialog_item;
    register HWND_0041f9c0_TdcWip dialog_window;
    register int quantity;
    register int selected_item;
    short request;
    unsigned short flag;
    short remaining;
    JourneyInventory_0041f9c0_TdcWip* journey;

    accepted = 1;
    get_dialog_item = PTR_GetDlgItem_0041f9c0_TdcWip;
    dialog_window = dialog;

    PTR_GetWindowTextA_0041f9c0_TdcWip(
        get_dialog_item(dialog_window, 0x11f9),
        quantity_text,
        5);

    selected_item = 0;
    quantity = atoi(quantity_text);

    do {
        if (PTR_SendMessageA_0041f9c0_TdcWip(
                get_dialog_item(
                    dialog_window,
                    selected_item + 0x11fd),
                0xf0,
                0,
                0) != 0) {
            break;
        }
        ++selected_item;
    } while (selected_item < 6);

    request = (short)quantity;

    switch (selected_item) {
    case 0:
        journey = g_journeyState;
        count = &journey->clothing;
        if (*count < quantity) {
            OtTalkDialogResponsePaint_0041f8f0_RealCpp(1, dialog_window);
            accepted = 0;
            break;
        }
        *count = (short)(*count - request);
        break;

    case 1:
        scratch = 20;
        journey = g_journeyState;
        count = &journey->ammunition;
        scratch = (*count + 19) / scratch;
        if (scratch < quantity) {
            OtTalkDialogResponsePaint_0041f8f0_RealCpp(2, dialog_window);
            accepted = 0;
        } else if (quantity == scratch) {
            *count = 0;
        } else {
            *count = (short)(*count - request * 20);
        }
        break;

    case 2:
        journey = g_journeyState;
        count = &journey->wagon_wheels;
        if (*count < quantity) {
            OtTalkDialogResponsePaint_0041f8f0_RealCpp(3, dialog_window);
            accepted = 0;
        } else {
            remaining = (short)(*count - request);
            flag = (unsigned short)(g_journeyState->broken_supply_flags & 2);
            if (flag != 0 && remaining > 0) {
                if (flag != 0) {
                    g_journeyState->broken_supply_flags =
                        (unsigned short)(g_journeyState->broken_supply_flags ^ 2);
                }
                --remaining;
            }
            *count = remaining;
        }
        break;

    case 3:
        journey = g_journeyState;
        count = &journey->wagon_axles;
        if (*count < quantity) {
            OtTalkDialogResponsePaint_0041f8f0_RealCpp(4, dialog_window);
            accepted = 0;
        } else {
            remaining = (short)(*count - request);
            flag = (unsigned short)(g_journeyState->broken_supply_flags & 4);
            if (flag != 0 && remaining > 0) {
                if (flag != 0) {
                    g_journeyState->broken_supply_flags =
                        (unsigned short)(g_journeyState->broken_supply_flags ^ 4);
                }
                --remaining;
            }
            *count = remaining;
        }
        break;

    case 4:
        journey = g_journeyState;
        count = &journey->wagon_tongues;
        if (*count < quantity) {
            OtTalkDialogResponsePaint_0041f8f0_RealCpp(5, dialog_window);
            accepted = 0;
        } else {
            remaining = (short)(*count - request);
            flag = (unsigned short)(g_journeyState->broken_supply_flags & 8);
            if (flag != 0 && remaining > 0) {
                if (flag != 0) {
                    g_journeyState->broken_supply_flags =
                        (unsigned short)(g_journeyState->broken_supply_flags ^ 8);
                }
                --remaining;
            }
            *count = remaining;
        }
        break;

    case 5:
        journey = g_journeyState;
        count = &journey->food_pounds;
        remaining = journey->pending_food_pounds;
        scratch = (short)(*count + remaining);
        if (scratch < quantity) {
            OtTalkDialogResponsePaint_0041f8f0_RealCpp(6, dialog_window);
            accepted = 0;
        } else if (remaining > 0) {
            if (quantity < remaining) {
                remaining = (short)(remaining - request);
                if ((int)*count + remaining > 2000) {
                    journey->pending_food_pounds = (short)(2000 - *count);
                } else {
                    journey->pending_food_pounds = remaining;
                }
            } else {
                quantity -= remaining;
                if (*count > 2000) {
                    journey->pending_food_pounds = (short)(2000 - *count);
                } else {
                    journey->pending_food_pounds = 0;
                }
                g_journeyState->food_pounds =
                    (short)(g_journeyState->food_pounds - (short)quantity);
            }
        } else {
            *count = (short)(*count - request);
        }
        break;

    default:
        if (quantity > 0) {
            OtRunSharedMessageDialog_00401e70_RealCpp(
                dialog_window,
                g_talkDialogChooseItemText_00439fcc,
                g_talkDialogChoiceCaption_004395ac,
                0);
            accepted = 0;
        }
        break;
    }

    if (selected_item >= 0 && selected_item < 6 && quantity > 0) {
        result->item_id = (short)(selected_item + 1);
    } else {
        result->item_id = -1;
    }
    result->quantity = (short)quantity;

    return accepted;
}

#pragma optimize("", on)

#endif
