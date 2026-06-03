// Manifest-selected readable recovery source for OtHandleChangeRationsAction
// @ 0x0042b610.

#ifndef OTWIN_ENABLE_HANDLE_CHANGE_RATIONS_ACTION_20260603_WIP
#define OTWIN_ENABLE_HANDLE_CHANGE_RATIONS_ACTION_20260603_WIP 1
#endif

#if OTWIN_ENABLE_HANDLE_CHANGE_RATIONS_ACTION_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(memset, strcpy, strcat)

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

#pragma pack(push, 1)
struct JourneyState_0042b610_20260603 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x34];
    short ration_level;

    short OtCountLivingPartyMembersDependency_20260603();
};

struct TrailDiary_0042b610_20260603 {
    void OtAppendTrailDiaryEntryDependency_20260603(char* message);
};

struct TrailPostAction_0042b610_20260603 {
    void OtRunPostRationActionDependency_20260603(void* owner_window);
};

struct TrailDialogState_0042b610_20260603 {
    char reserved_000[0x788];
    TrailPostAction_0042b610_20260603* post_action;
    char reserved_78c[0x280];
    TrailDiary_0042b610_20260603* diary;
    char reserved_a10[0x0c];
    void* pending_post_action;

    void OtSwapVisibleRationButtonDependency_20260603(
        void* dialog,
        int old_ration_index,
        int new_ration_index);
    void OtHandleChangeRationsAction_20260603(void* owner_window);
};
#pragma pack(pop)

extern "C" void* g_resourceModule;
extern "C" JourneyState_0042b610_20260603* g_journeyState;
extern "C" int g_audioEnabled_0042b610_20260603 = 0;
extern "C" int g_postActionGate_0042b610_20260603 = 0;

extern "C" void __cdecl OtRationsDialogProcDependency_20260603();

static const char kRationsPortionsText_0042b610[] = " portions.";
static const char kSoloRationsPrefix_0042b610[] =
    "I decided to ration the food in ";
static const char kPartyRationsPrefix_0042b610[] =
    "We decided to ration the food in ";

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailDialogState_0042b610_20260603::
    OtHandleChangeRationsAction_20260603(void* owner_window)
{
    register TrailDialogState_0042b610_20260603* state = this;
    int old_rations = g_journeyState->ration_level;
    short selected_rations;
    char ration_text[25];
    char diary_message[100];

    OtRunModalDialogAndRefreshParent_RealCpp(
        g_resourceModule,
        owner_window,
        OtRationsDialogProcDependency_20260603,
        reinterpret_cast<const char*>(0xf3),
        reinterpret_cast<long>(&selected_rations));

    if (-1 < selected_rations) {
        state->OtSwapVisibleRationButtonDependency_20260603(
            owner_window,
            g_journeyState->ration_level,
            selected_rations);
        g_journeyState->ration_level = selected_rations;
    }

    if (g_journeyState->ration_level != old_rations) {
        memset(diary_message, 0, sizeof(diary_message));
        memset(ration_text, 0, sizeof(ration_text));

        if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 1) {
            strcpy(diary_message, kPartyRationsPrefix_0042b610);
        } else {
            strcpy(diary_message, kSoloRationsPrefix_0042b610);
        }

        LoadStringA(
            g_resourceModule,
            static_cast<unsigned int>(g_journeyState->ration_level + 0x50),
            ration_text,
            0x18);
        _strlwr(ration_text);
        strcat(diary_message, ration_text);
        strcat(diary_message, kRationsPortionsText_0042b610);

        state->diary->OtAppendTrailDiaryEntryDependency_20260603(
            diary_message);
    }

    if (g_audioEnabled_0042b610_20260603 != 0 &&
        state->pending_post_action != 0 &&
        g_postActionGate_0042b610_20260603 != 0 &&
        g_journeyState->route_stop_flags == 0) {
        state->post_action->OtRunPostRationActionDependency_20260603(
            owner_window);
    }
}

extern "C" void __cdecl OtRationsDialogProcDependency_20260603()
{
}

short JourneyState_0042b610_20260603::
    OtCountLivingPartyMembersDependency_20260603()
{
    return 1;
}

void TrailDiary_0042b610_20260603::
    OtAppendTrailDiaryEntryDependency_20260603(char*)
{
}

void TrailDialogState_0042b610_20260603::
    OtSwapVisibleRationButtonDependency_20260603(void*, int, int)
{
}

void TrailPostAction_0042b610_20260603::
    OtRunPostRationActionDependency_20260603(void*)
{
}

#pragma optimize("", on)

#endif
