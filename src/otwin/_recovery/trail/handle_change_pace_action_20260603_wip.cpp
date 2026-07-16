// Isolated recovery candidate for OtHandleChangePaceAction @ 0x0042b3d0.
//
// Keep this TU disabled by default while the function is not byte-closed so it
// does not perturb the normal match-candidate link order.

#ifndef OTWIN_ENABLE_HANDLE_CHANGE_PACE_ACTION_20260603_WIP
#define OTWIN_ENABLE_HANDLE_CHANGE_PACE_ACTION_20260603_WIP 0
#endif

#if OTWIN_ENABLE_HANDLE_CHANGE_PACE_ACTION_20260603_WIP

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
extern "C" void __cdecl OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp();

#pragma pack(push, 1)
struct JourneyState_0042b3d0_20260603 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x36];
    short pace;

    short OtCountLivingPartyMembersDependency_20260603();
};

struct TrailDiary_0042b3d0_20260603 {
    void OtAppendTrailDiaryEntryDependency_20260603(char* message);
};

struct TrailPostAction_0042b3d0_20260603 {
    void OtRunPostPaceActionDependency_20260603(void* owner_window);
};

struct TrailDialogState_0042b3d0_20260603 {
    char reserved_000[0x788];
    TrailPostAction_0042b3d0_20260603* post_action;
    char reserved_78c[0x280];
    TrailDiary_0042b3d0_20260603* diary;
    char reserved_a10[0x0c];
    void* pending_post_action;

    void OtSwapVisiblePaceButtonDependency_20260603(
        void* dialog,
        int old_pace_index,
        int new_pace_index);
    void OtPlayTrailPaceThemeDependency_20260603(void* owner_window);
    void OtHandleChangePaceAction_20260603(void* owner_window);
};
#pragma pack(pop)

extern "C" void* g_resourceModule;
extern "C" JourneyState_0042b3d0_20260603* g_journeyState;
extern "C" int g_audioEnabled_0042b3d0_20260603 = 0;
extern "C" int g_waveAudioAvailable_0042b3d0_20260603 = 0;
extern "C" int g_postActionGate_0042b3d0_20260603 = 0;

extern "C" void __cdecl OtPaceDialogProcDependency_20260603();

static const char kLessText_0042b3d0[] = "less ";
static const char kMoreText_0042b3d0[] = "more ";
static const char kPaceSuffixText_0042b3d0[] = " pace.";
static const char kSoloPacePrefix_0042b3d0[] =
    "I will now travel at a ";
static const char kPartyPacePrefix_0042b3d0[] =
    "We will now travel at a ";

#pragma optimize("s", off)
#pragma optimize("t", on)

static __inline int OtPaceIncreased_0042b3d0(
    short old_pace,
    short current_pace)
{
    return old_pace < current_pace;
}

void TrailDialogState_0042b3d0_20260603::
    OtHandleChangePaceAction_20260603(void* owner_window)
{
    register TrailDialogState_0042b3d0_20260603* state = this;
    short old_pace = g_journeyState->pace;
    short selected_pace;
    char pace_text[25];
    char diary_message[100];

    OtRunModalDialogAndRefreshParent_RealCpp(
        g_resourceModule,
        owner_window,
        OtPaceDialogProcDependency_20260603,
        reinterpret_cast<const char*>(0xf4),
        reinterpret_cast<long>(&selected_pace));

    if (-1 < selected_pace) {
        state->OtSwapVisiblePaceButtonDependency_20260603(
            owner_window,
            g_journeyState->pace,
            selected_pace);
        g_journeyState->pace = selected_pace;
    }

    if (g_journeyState->pace != old_pace) {
        memset(diary_message, 0, sizeof(diary_message));
        memset(pace_text, 0, sizeof(pace_text));

        if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 1) {
            strcpy(diary_message, kPartyPacePrefix_0042b3d0);
        } else {
            strcpy(diary_message, kSoloPacePrefix_0042b3d0);
        }

        LoadStringA(
            g_resourceModule,
            static_cast<unsigned int>(g_journeyState->pace + 0x60),
            pace_text,
            0x18);
        _strlwr(pace_text);
        strcat(pace_text, kPaceSuffixText_0042b3d0);

        if (g_journeyState->pace != 0) {
            if (OtPaceIncreased_0042b3d0(
                    old_pace,
                    g_journeyState->pace)) {
                strcat(diary_message, kMoreText_0042b3d0);
            } else {
                strcat(diary_message, kLessText_0042b3d0);
            }
        }

        strcat(diary_message, pace_text);
        state->diary->OtAppendTrailDiaryEntryDependency_20260603(
            diary_message);

        if (g_waveAudioAvailable_0042b3d0_20260603 != 0) {
            if (g_audioEnabled_0042b3d0_20260603 == 0) {
                return;
            }

            OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp();
            state->OtPlayTrailPaceThemeDependency_20260603(owner_window);
        }
    }

    if (g_audioEnabled_0042b3d0_20260603 != 0 &&
        state->pending_post_action != 0 &&
        g_postActionGate_0042b3d0_20260603 != 0 &&
        g_journeyState->route_stop_flags == 0) {
        state->post_action->OtRunPostPaceActionDependency_20260603(
            owner_window);
    }
}

extern "C" void __cdecl OtPaceDialogProcDependency_20260603()
{
}

short JourneyState_0042b3d0_20260603::
    OtCountLivingPartyMembersDependency_20260603()
{
    return 1;
}

void TrailDiary_0042b3d0_20260603::
    OtAppendTrailDiaryEntryDependency_20260603(char*)
{
}

void TrailDialogState_0042b3d0_20260603::
    OtSwapVisiblePaceButtonDependency_20260603(void*, int, int)
{
}

void TrailDialogState_0042b3d0_20260603::
    OtPlayTrailPaceThemeDependency_20260603(void*)
{
}

void TrailPostAction_0042b3d0_20260603::
    OtRunPostPaceActionDependency_20260603(void*)
{
}

#pragma optimize("", on)

#endif
