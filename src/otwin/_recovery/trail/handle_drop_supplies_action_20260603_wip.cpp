// Isolated readable WIP for OtHandleDropSuppliesAction @ 0x0042b0b0.
//
// Default-disabled so normal match-candidate builds keep using the current
// manifest WIP symbol. Enable only for focused comparison builds:
// /DOTWIN_ENABLE_HANDLE_DROP_SUPPLIES_ACTION_20260603_WIP=1

#ifndef OTWIN_ENABLE_HANDLE_DROP_SUPPLIES_ACTION_20260603_WIP
#define OTWIN_ENABLE_HANDLE_DROP_SUPPLIES_ACTION_20260603_WIP 0
#endif

#if OTWIN_ENABLE_HANDLE_DROP_SUPPLIES_ACTION_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <stdlib.h>
#include <string.h>

#pragma intrinsic(memset, strcpy, strcat, strlen)

#pragma pack(push, 1)
struct JourneyState_0042b0b0_20260603 {
    char reserved_000[0x5a];
    short route_stop_flags;

    short OtCountLivingPartyMembersDependency_20260603();
};

struct TrailDiary_0042b0b0_20260603 {
    void OtAppendTrailDiaryEntryDependency_20260603(char* message);
};

struct TrailPostAction_0042b0b0_20260603 {
    void OtRunPostDropSuppliesActionDependency_20260603(void* owner_window);
};

struct DropSuppliesDialogResult_0042b0b0_20260603 {
    short selected_item;
    short drop_amount;
};

struct TrailDialogState_0042b0b0_20260603 {
    char reserved_000[0x788];
    TrailPostAction_0042b0b0_20260603* post_action;
    char reserved_78c[0x280];
    TrailDiary_0042b0b0_20260603* diary;
    char reserved_a10[0x0c];
    void* pending_post_action;

    void OtHandleDropSuppliesAction_20260603(void* owner_window);
    void OtRefreshTrailStatusPanelDependency_20260603(void* owner_window);
};
#pragma pack(pop)

extern "C" void* g_resourceModule;
extern "C" JourneyState_0042b0b0_20260603* g_journeyState;
extern "C" int g_audioEnabled_0042b0b0_20260603 = 0;
extern "C" int g_postActionGate_0042b0b0_20260603 = 0;

extern "C" int __cdecl OtRunModalDialogAndRefreshParent_RealCpp(
    void* instance,
    void* parent_window,
    void* dialog_proc,
    const char* template_name,
    long init_param);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);
extern "C" char* __cdecl _strlwr(char* text);
extern "C" void __cdecl OtDropSuppliesDialogProcDependency_20260603();

static const char kSpace_0042b0b0[] = " ";
static const char kPeriod_0042b0b0[] = ".";
static const char kPoundOfFoodText_0042b0b0[] = "pound of food";
static const char kSetOfClothesText_0042b0b0[] = "set of clothes";
static const char kBoxOfBulletsText_0042b0b0[] = "box of bullets (20/box)";
static const char kSoloDropPrefix_0042b0b0[] = "I decided to drop ";
static const char kPartyDropPrefix_0042b0b0[] = "We decided to drop ";

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailDialogState_0042b0b0_20260603::OtHandleDropSuppliesAction_20260603(
    void* owner_window)
{
    register void* owner = owner_window;
    DropSuppliesDialogResult_0042b0b0_20260603 dialog_result;
    char amount_text[10];
    char item_text[40];
    char diary_message[100];

    dialog_result.selected_item = -1;
    dialog_result.drop_amount = 0;
    OtRunModalDialogAndRefreshParent_RealCpp(
        g_resourceModule,
        owner,
        OtDropSuppliesDialogProcDependency_20260603,
        (const char*)0xf0,
        (long)&dialog_result);

    if (dialog_result.selected_item != -1) {
        memset(diary_message, 0, sizeof(diary_message));
        memset(amount_text, 0, sizeof(amount_text));

        if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 1) {
            strcpy(diary_message, kPartyDropPrefix_0042b0b0);
        } else {
            strcpy(diary_message, kSoloDropPrefix_0042b0b0);
        }

        _itoa((int)dialog_result.drop_amount, amount_text, 10);
        strcat(diary_message, amount_text);
        strcat(diary_message, kSpace_0042b0b0);

        LoadStringA(
            g_resourceModule,
            (unsigned int)((int)dialog_result.selected_item + 500),
            item_text,
            0x27);
        _strlwr(item_text);

        if (dialog_result.drop_amount == 1) {
            if (dialog_result.selected_item == 2) {
                strcpy(item_text, kBoxOfBulletsText_0042b0b0);
            } else if (dialog_result.selected_item == 1) {
                strcpy(item_text, kSetOfClothesText_0042b0b0);
            } else if (dialog_result.selected_item == 6) {
                strcpy(item_text, kPoundOfFoodText_0042b0b0);
            } else {
                item_text[strlen(item_text) - 1] = '\0';
            }
        }

        strncat(diary_message, item_text, 0x62 - strlen(diary_message));
        strcat(diary_message, kPeriod_0042b0b0);

        diary->OtAppendTrailDiaryEntryDependency_20260603(
            diary_message);
        OtRefreshTrailStatusPanelDependency_20260603(owner);
    }

    if (g_audioEnabled_0042b0b0_20260603 != 0 &&
        pending_post_action != 0 &&
        g_postActionGate_0042b0b0_20260603 != 0 &&
        g_journeyState->route_stop_flags == 0) {
        post_action->OtRunPostDropSuppliesActionDependency_20260603(owner);
    }
}

extern "C" void __cdecl OtDropSuppliesDialogProcDependency_20260603()
{
}

short JourneyState_0042b0b0_20260603::
    OtCountLivingPartyMembersDependency_20260603()
{
    return 1;
}

void TrailDiary_0042b0b0_20260603::
    OtAppendTrailDiaryEntryDependency_20260603(char*)
{
}

void TrailDialogState_0042b0b0_20260603::
    OtRefreshTrailStatusPanelDependency_20260603(void*)
{
}

void TrailPostAction_0042b0b0_20260603::
    OtRunPostDropSuppliesActionDependency_20260603(void*)
{
}

#pragma optimize("", on)

#endif
