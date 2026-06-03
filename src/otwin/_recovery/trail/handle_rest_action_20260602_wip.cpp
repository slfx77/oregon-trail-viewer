// Isolated readable WIP for OtHandleRestAction @ 0x0042b7e0.
//
// Default-disabled so normal match-candidate builds keep using the current
// manifest WIP symbol. Enable only for focused comparison builds:
// /DOTWIN_ENABLE_HANDLE_REST_ACTION_20260602_WIP=1

#if defined(OTWIN_ENABLE_HANDLE_REST_ACTION_20260602_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <stdlib.h>
#include <string.h>

#pragma intrinsic(strcpy, strcat)

#pragma pack(push, 1)
struct JourneyState_0042b7e0_20260602 {
    char reserved_000[0x5a];
    unsigned short route_stop_flags;
    char reserved_05c[0x38];
    short delay_days;

    void OtApplyTrailStepProgressDependency_20260602(unsigned int progress_percent);
    short OtCountLivingPartyMembersDependency_20260602();
};

struct TrailDiary_0042b7e0_20260602 {
    void OtAppendTrailDiaryEntryDependency_20260602(char* message);
};

struct TrailPostAction_0042b7e0_20260602 {
    void OtRunPostRestActionDependency_20260602(void* owner_window);
};

struct TrailDialogState_0042b7e0_20260602 {
    char reserved_000[0x788];
    TrailPostAction_0042b7e0_20260602* post_action;
    char reserved_78c[0x280];
    TrailDiary_0042b7e0_20260602* diary;
    char reserved_a10[0x0c];
    void* pending_post_action;
    char reserved_a20[0x28];
    unsigned int progress_numerator;
    unsigned int progress_denominator;

    void OtHandleRestAction_20260602(void* owner_window);
    void OtUpdateTrailModeAfterActionDependency_20260602(void* owner_window);
};
#pragma pack(pop)

extern "C" void* g_resourceModule;
extern "C" JourneyState_0042b7e0_20260602* g_journeyState;
extern "C" int g_delayedUiEnabled_0042b7e0_20260602 = 0;
extern "C" int g_postRestGate_0042b7e0_20260602 = 0;

extern "C" int __cdecl OtShowRestDialogDependency_20260602(
    void* resource_module,
    void* owner_window,
    void* dialog_proc,
    int template_id,
    int* rest_days);
extern "C" void __cdecl OtRestDialogProcDependency_20260602();

static const char kOneDayRestText_0042b7e0[] = "a day.";
static const char kDaysRestSuffix_0042b7e0[] = " days.";
static const char kSoloRestPrefix_0042b7e0[] = "I decided to rest for ";
static const char kPartyRestPrefix_0042b7e0[] = "We decided to rest for ";

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailDialogState_0042b7e0_20260602::OtHandleRestAction_20260602(
    void* owner_window)
{
    register TrailDialogState_0042b7e0_20260602* state = this;
    int rest_days;
    char day_number[4];
    char diary_message[52];

    OtShowRestDialogDependency_20260602(
        g_resourceModule,
        owner_window,
        OtRestDialogProcDependency_20260602,
        0xf2,
        &rest_days);

    if (rest_days > 0) {
        g_journeyState->OtApplyTrailStepProgressDependency_20260602(
            (state->progress_numerator * 100) / state->progress_denominator);

        {
            register char* journey = (char*)g_journeyState;
            int delay_days = rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *(short*)(journey + 0x94) =
                (short)(*(short*)(journey + 0x94) + delay_days);
            *(unsigned char*)(journey + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey + 0x5a) | 0x10);
        }

        state->progress_numerator = 1;
        state->OtUpdateTrailModeAfterActionDependency_20260602(owner_window);

        if (g_journeyState->OtCountLivingPartyMembersDependency_20260602() > 1) {
            strcpy(diary_message, kPartyRestPrefix_0042b7e0);
        } else {
            strcpy(diary_message, kSoloRestPrefix_0042b7e0);
        }

        if (rest_days > 1) {
            _itoa(rest_days, day_number, 10);
            strcat(diary_message, day_number);
            strcat(diary_message, kDaysRestSuffix_0042b7e0);
        } else {
            strcat(diary_message, kOneDayRestText_0042b7e0);
        }

        state->diary->OtAppendTrailDiaryEntryDependency_20260602(diary_message);
    }

    if (g_delayedUiEnabled_0042b7e0_20260602 != 0 &&
        state->pending_post_action != 0 &&
        g_postRestGate_0042b7e0_20260602 != 0 &&
        g_journeyState->route_stop_flags == 0) {
        state->post_action->OtRunPostRestActionDependency_20260602(owner_window);
    }
}

extern "C" int __cdecl OtShowRestDialogDependency_20260602(
    void*,
    void*,
    void*,
    int,
    int*)
{
    return 0;
}

extern "C" void __cdecl OtRestDialogProcDependency_20260602()
{
}

void JourneyState_0042b7e0_20260602::
    OtApplyTrailStepProgressDependency_20260602(unsigned int)
{
}

short JourneyState_0042b7e0_20260602::
    OtCountLivingPartyMembersDependency_20260602()
{
    return 1;
}

void TrailDialogState_0042b7e0_20260602::
    OtUpdateTrailModeAfterActionDependency_20260602(void*)
{
}

void TrailDiary_0042b7e0_20260602::
    OtAppendTrailDiaryEntryDependency_20260602(char*)
{
}

void TrailPostAction_0042b7e0_20260602::
    OtRunPostRestActionDependency_20260602(void*)
{
}

#pragma optimize("", on)

#endif
