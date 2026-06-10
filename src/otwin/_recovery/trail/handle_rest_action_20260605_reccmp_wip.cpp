// Reccmp-guided semantic WIP for OtHandleRestAction @ 0x0042b7e0.
//
// Default-disabled so normal match builds keep the manifest-owned broad WIP
// symbol. Enable with:
// /DOTWIN_ENABLE_HANDLE_REST_ACTION_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_HANDLE_REST_ACTION_20260605_RECCMP_WIP
#define OTWIN_ENABLE_HANDLE_REST_ACTION_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_HANDLE_REST_ACTION_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <stdlib.h>
#include <string.h>

#pragma intrinsic(strcpy, strcat)

#pragma pack(push, 1)
struct JourneyState_0042b7e0_20260605_reccmp {
    char reserved_000[0x5a];
    unsigned short route_stop_flags;
    char reserved_05c[0x38];
    short delay_days;

    void OtApplyTrailStepProgressDependency_20260605(
        unsigned int progress_percent);
    short OtCountLivingPartyMembersDependency_20260605();
};

struct TrailDiary_0042b7e0_20260605_reccmp {
    void OtAppendTrailDiaryEntryDependency_20260605(char* message);
};

struct TrailPostAction_0042b7e0_20260605_reccmp {
    void OtRunPostRestActionDependency_20260605(void* owner_window);
};

struct TrailDialogState_0042b7e0_20260605_reccmp {
    char reserved_000[0x788];
    TrailPostAction_0042b7e0_20260605_reccmp* post_action;
    char reserved_78c[0x280];
    TrailDiary_0042b7e0_20260605_reccmp* diary;
    char reserved_a10[0x0c];
    void* pending_post_action;
    char reserved_a20[0x28];
    unsigned int progress_numerator;
    unsigned int progress_denominator;

    void OtHandleRestActionBest_20260605_ReccmpWip(void* owner_window);
    void OtHandleRestActionEaxCx_20260605_ReccmpWip(void* owner_window);
    void OtHandleRestActionDxPointer_20260605_ReccmpWip(void* owner_window);
    void OtHandleRestActionMovsxCx_20260605_ReccmpWip(void* owner_window);
    void OtUpdateTrailModeAfterActionDependency_20260605(void* owner_window);
};
#pragma pack(pop)

extern "C" void* g_resourceModule;
extern "C" JourneyState_0042b7e0_20260605_reccmp* volatile g_journeyState;
extern "C" int g_delayedUiEnabled_0042b7e0_20260605_reccmp = 0;
extern "C" int g_postRestGate_0042b7e0_20260605_reccmp = 0;

extern "C" int __cdecl OtShowRestDialogDependency_20260605_reccmp(
    void* resource_module,
    void* owner_window,
    void* dialog_proc,
    int template_id,
    int* rest_days);
extern "C" void __cdecl OtRestDialogProcDependency_20260605_reccmp();

static const char kOneDayRestText_0042b7e0_20260605_reccmp[] = "a day.";
static const char kDaysRestSuffix_0042b7e0_20260605_reccmp[] = " days.";
static const char kSoloRestPrefix_0042b7e0_20260605_reccmp[] =
    "I decided to rest for ";
static const char kPartyRestPrefix_0042b7e0_20260605_reccmp[] =
    "We decided to rest for ";

#pragma optimize("s", off)
#pragma optimize("t", on)

#define OTWIN_HANDLE_REST_DELAY_BEST_20260605() \
        { \
            register JourneyState_0042b7e0_20260605_reccmp* journey = \
                g_journeyState; \
            delay_days = rest_days; \
            if (state->progress_numerator > 1) { \
                ++delay_days; \
            } \
            journey->delay_days = \
                (short)(journey->delay_days + delay_days); \
            *(unsigned char*)&journey->route_stop_flags = \
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags | \
                                0x10); \
        }

#define OTWIN_HANDLE_REST_DELAY_EAX_CX_20260605() \
        { \
            register JourneyState_0042b7e0_20260605_reccmp* journey; \
            register short delay_short; \
            delay_short = (short)rest_days; \
            journey = g_journeyState; \
            if (state->progress_numerator > 1) { \
                ++delay_short; \
            } \
            journey->delay_days = \
                (short)(journey->delay_days + delay_short); \
            *(unsigned char*)&journey->route_stop_flags = \
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags | \
                                0x10); \
        }

#define OTWIN_HANDLE_REST_DELAY_DX_POINTER_20260605() \
        { \
            register char* journey = (char*)g_journeyState; \
            register short* delay_field = (short*)(journey + 0x94); \
            register short delay_short = (short)rest_days; \
            if (state->progress_numerator > 1) { \
                ++delay_short; \
            } \
            *delay_field = (short)(*delay_field + delay_short); \
            *(unsigned char*)(journey + 0x5a) = \
                (unsigned char)(*(unsigned char*)(journey + 0x5a) | 0x10); \
        }

#define OTWIN_HANDLE_REST_DELAY_MOVSX_CX_20260605() \
        { \
            register JourneyState_0042b7e0_20260605_reccmp* journey = \
                g_journeyState; \
            register TrailDialogState_0042b7e0_20260605_reccmp* check_state = \
                state; \
            register int delay_count = *(short*)&rest_days; \
            if (check_state->progress_numerator > 1) { \
                ++delay_count; \
            } \
            journey->delay_days = \
                (short)(journey->delay_days + (short)delay_count); \
            *(unsigned char*)&journey->route_stop_flags = \
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags | \
                                0x10); \
        }

#define OTWIN_HANDLE_REST_BODY_20260605(DELAY_BLOCK_) \
{ \
    register TrailDialogState_0042b7e0_20260605_reccmp* state = this; \
    int rest_days; \
    char day_number[4]; \
    char diary_message[52]; \
    int delay_days; \
 \
    OtShowRestDialogDependency_20260605_reccmp( \
        g_resourceModule, \
        owner_window, \
        OtRestDialogProcDependency_20260605_reccmp, \
        0xf2, \
        &rest_days); \
 \
    if (rest_days > 0) { \
        g_journeyState->OtApplyTrailStepProgressDependency_20260605( \
            (state->progress_numerator * 100) / \
            state->progress_denominator); \
 \
        DELAY_BLOCK_(); \
 \
        state->progress_numerator = 1; \
        state->OtUpdateTrailModeAfterActionDependency_20260605(owner_window); \
 \
        if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > \
            1) { \
            strcpy(diary_message, kPartyRestPrefix_0042b7e0_20260605_reccmp); \
        } else { \
            strcpy(diary_message, kSoloRestPrefix_0042b7e0_20260605_reccmp); \
        } \
 \
        if (rest_days > 1) { \
            _itoa(rest_days, day_number, 10); \
            strcat(diary_message, day_number); \
            strcat(diary_message, kDaysRestSuffix_0042b7e0_20260605_reccmp); \
        } else { \
            strcat(diary_message, kOneDayRestText_0042b7e0_20260605_reccmp); \
        } \
 \
        state->diary->OtAppendTrailDiaryEntryDependency_20260605( \
            diary_message); \
    } \
 \
    if (g_delayedUiEnabled_0042b7e0_20260605_reccmp != 0 && \
        state->pending_post_action != 0 && \
        g_postRestGate_0042b7e0_20260605_reccmp != 0 && \
        g_journeyState->route_stop_flags == 0) { \
        state->post_action->OtRunPostRestActionDependency_20260605( \
            owner_window); \
    } \
}

void TrailDialogState_0042b7e0_20260605_reccmp::
    OtHandleRestActionBest_20260605_ReccmpWip(void* owner_window)
OTWIN_HANDLE_REST_BODY_20260605(OTWIN_HANDLE_REST_DELAY_BEST_20260605)

void TrailDialogState_0042b7e0_20260605_reccmp::
    OtHandleRestActionEaxCx_20260605_ReccmpWip(void* owner_window)
OTWIN_HANDLE_REST_BODY_20260605(OTWIN_HANDLE_REST_DELAY_EAX_CX_20260605)

void TrailDialogState_0042b7e0_20260605_reccmp::
    OtHandleRestActionDxPointer_20260605_ReccmpWip(void* owner_window)
OTWIN_HANDLE_REST_BODY_20260605(OTWIN_HANDLE_REST_DELAY_DX_POINTER_20260605)

void TrailDialogState_0042b7e0_20260605_reccmp::
    OtHandleRestActionMovsxCx_20260605_ReccmpWip(void* owner_window)
OTWIN_HANDLE_REST_BODY_20260605(OTWIN_HANDLE_REST_DELAY_MOVSX_CX_20260605)

#undef OTWIN_HANDLE_REST_BODY_20260605
#undef OTWIN_HANDLE_REST_DELAY_MOVSX_CX_20260605
#undef OTWIN_HANDLE_REST_DELAY_DX_POINTER_20260605
#undef OTWIN_HANDLE_REST_DELAY_EAX_CX_20260605
#undef OTWIN_HANDLE_REST_DELAY_BEST_20260605

extern "C" int __cdecl OtShowRestDialogDependency_20260605_reccmp(
    void*,
    void*,
    void*,
    int,
    int*)
{
    return 0;
}

extern "C" void __cdecl OtRestDialogProcDependency_20260605_reccmp()
{
}

void JourneyState_0042b7e0_20260605_reccmp::
    OtApplyTrailStepProgressDependency_20260605(unsigned int)
{
}

short JourneyState_0042b7e0_20260605_reccmp::
    OtCountLivingPartyMembersDependency_20260605()
{
    return 1;
}

void TrailDialogState_0042b7e0_20260605_reccmp::
    OtUpdateTrailModeAfterActionDependency_20260605(void*)
{
}

void TrailDiary_0042b7e0_20260605_reccmp::
    OtAppendTrailDiaryEntryDependency_20260605(char*)
{
}

void TrailPostAction_0042b7e0_20260605_reccmp::
    OtRunPostRestActionDependency_20260605(void*)
{
}

#pragma optimize("", on)

#endif
