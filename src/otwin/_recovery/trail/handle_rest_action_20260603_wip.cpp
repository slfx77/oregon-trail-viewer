// Isolated readable WIP for OtHandleRestAction @ 0x0042b7e0.
//
// Default-disabled so normal match-candidate builds keep using the current
// manifest WIP symbol. Enable only for focused comparison builds:
// /DOTWIN_ENABLE_HANDLE_REST_ACTION_20260603_WIP=1

#ifndef OTWIN_ENABLE_HANDLE_REST_ACTION_20260603_WIP
#define OTWIN_ENABLE_HANDLE_REST_ACTION_20260603_WIP 0
#endif

#ifndef OTWIN_HANDLE_REST_DELAY_SHAPE_20260603
#define OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 25
#endif

#ifndef OTWIN_HANDLE_REST_VOLATILE_JOURNEY_GLOBAL_20260603
#define OTWIN_HANDLE_REST_VOLATILE_JOURNEY_GLOBAL_20260603 1
#endif

#ifndef OTWIN_HANDLE_REST_DELAY_PRAGMAS_20260603
#define OTWIN_HANDLE_REST_DELAY_PRAGMAS_20260603 0
#endif

#ifndef OTWIN_HANDLE_REST_VOLATILE_DELAY_FIELD_20260603
#define OTWIN_HANDLE_REST_VOLATILE_DELAY_FIELD_20260603 0
#endif

#if OTWIN_ENABLE_HANDLE_REST_ACTION_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <stdlib.h>
#include <string.h>

#pragma intrinsic(strcpy, strcat)

#pragma pack(push, 1)
struct JourneyState_0042b7e0_20260603 {
    char reserved_000[0x5a];
    unsigned short route_stop_flags;
    char reserved_05c[0x38];
#if OTWIN_HANDLE_REST_VOLATILE_DELAY_FIELD_20260603
    volatile short delay_days;
#else
    short delay_days;
#endif

    void OtApplyTrailStepProgressDependency_20260603(
        unsigned int progress_percent);
    short OtCountLivingPartyMembersDependency_20260603();
};

struct TrailDiary_0042b7e0_20260603 {
    void OtAppendTrailDiaryEntryDependency_20260603(char* message);
};

struct TrailPostAction_0042b7e0_20260603 {
    void OtRunPostRestActionDependency_20260603(void* owner_window);
};

struct TrailDialogState_0042b7e0_20260603 {
    char reserved_000[0x788];
    TrailPostAction_0042b7e0_20260603* post_action;
    char reserved_78c[0x280];
    TrailDiary_0042b7e0_20260603* diary;
    char reserved_a10[0x0c];
    void* pending_post_action;
    char reserved_a20[0x28];
    unsigned int progress_numerator;
    unsigned int progress_denominator;

    void OtHandleRestAction_20260603(void* owner_window);
    void OtUpdateTrailModeAfterActionDependency_20260603(void* owner_window);
};
#pragma pack(pop)

extern "C" void* g_resourceModule;
#if OTWIN_HANDLE_REST_VOLATILE_JOURNEY_GLOBAL_20260603
extern "C" JourneyState_0042b7e0_20260603* volatile g_journeyState;
#else
extern "C" JourneyState_0042b7e0_20260603* g_journeyState;
#endif
extern "C" int g_delayedUiEnabled_0042b7e0_20260603 = 0;
extern "C" int g_postRestGate_0042b7e0_20260603 = 0;

extern "C" int __cdecl OtShowRestDialogDependency_20260603(
    void* resource_module,
    void* owner_window,
    void* dialog_proc,
    int template_id,
    int* rest_days);
extern "C" void __cdecl OtRestDialogProcDependency_20260603();

static const char kOneDayRestText_0042b7e0_20260603[] = "a day.";
static const char kDaysRestSuffix_0042b7e0_20260603[] = " days.";
static const char kSoloRestPrefix_0042b7e0_20260603[] =
    "I decided to rest for ";
static const char kPartyRestPrefix_0042b7e0_20260603[] =
    "We decided to rest for ";

#pragma optimize("s", off)
#pragma optimize("t", on)
#if OTWIN_HANDLE_REST_DELAY_PRAGMAS_20260603
#pragma optimize("a", off)
#pragma optimize("g", on)
#endif

void TrailDialogState_0042b7e0_20260603::OtHandleRestAction_20260603(
    void* owner_window)
{
    register TrailDialogState_0042b7e0_20260603* state = this;
    int rest_days;
    char day_number[4];
    char diary_message[52];
#if OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 24
    short delay_days;
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 25 || \
    OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 39 || \
    OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 43 || \
    OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 44 || \
    OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 48 || \
    OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 49 || \
    OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 50
    int delay_days;
#endif

    OtShowRestDialogDependency_20260603(
        g_resourceModule,
        owner_window,
        OtRestDialogProcDependency_20260603,
        0xf2,
        &rest_days);

    if (rest_days > 0) {
        g_journeyState->OtApplyTrailStepProgressDependency_20260603(
            (state->progress_numerator * 100) /
            state->progress_denominator);

        {
#if OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 1
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 2
            register char* journey = (char*)g_journeyState;
            int delay_days = rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *(short*)(journey + 0x94) =
                (short)(*(short*)(journey + 0x94) + delay_days);
            *(unsigned char*)(journey + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey + 0x5a) | 0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 3
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 4
            short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            g_journeyState->delay_days =
                (short)(g_journeyState->delay_days + delay_days);
            *(unsigned char*)&g_journeyState->route_stop_flags =
                (unsigned char)(
                    *(unsigned char*)&g_journeyState->route_stop_flags |
                    0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 5
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short* delay_field = &journey->delay_days;
            register short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *delay_field = (short)(*delay_field + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 6
            JourneyState_0042b7e0_20260603* journey = g_journeyState;
            int delay_days = rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 7
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register int delay_days = rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 8
            register int delay_days = rest_days;
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 9
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_days = (short)rest_days;
            register short* delay_field = &journey->delay_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *delay_field = (short)(*delay_field + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 10
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register int delay_days = rest_days;
            register short* delay_field = &journey->delay_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *delay_field = (short)(*delay_field + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 11
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *(short*)((char*)journey + 0x94) =
                (short)(*(short*)((char*)journey + 0x94) + delay_days);
            *(unsigned char*)((char*)journey + 0x5a) =
                (unsigned char)(*(unsigned char*)((char*)journey + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 12
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register int delay_days = rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *(short*)((char*)journey + 0x94) =
                (short)(*(short*)((char*)journey + 0x94) + delay_days);
            *(unsigned char*)((char*)journey + 0x5a) =
                (unsigned char)(*(unsigned char*)((char*)journey + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 13
            register JourneyState_0042b7e0_20260603* journey;
            register short delay_days;
            journey = g_journeyState;
            delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 14
            register JourneyState_0042b7e0_20260603* journey;
            register short* delay_field;
            register short delay_days;
            journey = g_journeyState;
            delay_field = &journey->delay_days;
            delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *delay_field = (short)(*delay_field + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 15
            register char* journey = (char*)g_journeyState;
            register short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *(short*)(journey + 0x94) =
                (short)(*(short*)(journey + 0x94) + delay_days);
            *(unsigned char*)(journey + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey + 0x5a) | 0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 16
            register char* journey = (char*)g_journeyState;
            register short* delay_field = (short*)(journey + 0x94);
            register short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *delay_field = (short)(*delay_field + delay_days);
            *(unsigned char*)(journey + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey + 0x5a) | 0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 17
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short* delay_field = &journey->delay_days;
            register short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 18
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short* delay_field = &journey->delay_days;
            register short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(*delay_field + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 19
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short* delay_field = &journey->delay_days;
            register short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *delay_field = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 20
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register TrailDialogState_0042b7e0_20260603* check_state = state;
            register int delay_days = rest_days;
            if (check_state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 21
            register TrailDialogState_0042b7e0_20260603* check_state = state;
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register int delay_days = rest_days;
            if (check_state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 22
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register int delay_days = rest_days;
            if (state->progress_numerator > 1) {
                delay_days = (short)(delay_days + 1);
            }
            journey->delay_days =
                (short)(journey->delay_days + (short)delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 23
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short* delay_field = &journey->delay_days;
            register int delay_days = rest_days;
            if (state->progress_numerator > 1) {
                delay_days = (short)(delay_days + 1);
            }
            *delay_field = (short)(*delay_field + (short)delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 24
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 25
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            delay_days = rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 26
            register short delay_days = (short)rest_days;
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 27
            register short delay_days;
            register JourneyState_0042b7e0_20260603* journey;
            delay_days = (short)rest_days;
            journey = g_journeyState;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 28
            register short delay_days = (short)rest_days;
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            if (state->progress_numerator > 1) {
                delay_days = (short)(delay_days + 1);
            }
            *(short*)((char*)journey + 0x94) =
                (short)(*(short*)((char*)journey + 0x94) + delay_days);
            *(unsigned char*)((char*)journey + 0x5a) =
                (unsigned char)(*(unsigned char*)((char*)journey + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 29
            register short delay_days;
            register JourneyState_0042b7e0_20260603* journey;
            delay_days = (short)rest_days;
            journey = g_journeyState;
            if (state->progress_numerator > 1) {
                delay_days = (short)(delay_days + 1);
            }
            *(short*)((char*)journey + 0x94) =
                (short)(*(short*)((char*)journey + 0x94) + delay_days);
            *(unsigned char*)((char*)journey + 0x5a) =
                (unsigned char)(*(unsigned char*)((char*)journey + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 30
            register JourneyState_0042b7e0_20260603* journey;
            register int delay_days;
            journey = g_journeyState;
            delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                delay_days = (short)(delay_days + 1);
            }
            journey->delay_days =
                (short)(journey->delay_days + (short)delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 31
            register int delay_days;
            register JourneyState_0042b7e0_20260603* journey;
            delay_days = (short)rest_days;
            journey = g_journeyState;
            if (state->progress_numerator > 1) {
                delay_days = (short)(delay_days + 1);
            }
            journey->delay_days =
                (short)(journey->delay_days + (short)delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 32
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days += delay_days;
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 33
            register short delay_days = (short)rest_days;
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days += delay_days;
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 34
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            *(short*)((char*)journey + 0x94) += delay_days;
            *(unsigned char*)((char*)journey + 0x5a) =
                (unsigned char)(*(unsigned char*)((char*)journey + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 35
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register char* journey_bytes = (char*)journey;
            register short delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)(journey_bytes + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey_bytes + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 36
            register short delay_days = (short)rest_days;
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register char* journey_bytes = (char*)journey;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)(journey_bytes + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey_bytes + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 37
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_days = (short)rest_days;
            register unsigned char* stop_flags =
                (unsigned char*)&journey->route_stop_flags;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *stop_flags = (unsigned char)(*stop_flags | 0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 38
            register short delay_days = (short)rest_days;
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register unsigned char* stop_flags =
                (unsigned char*)&journey->route_stop_flags;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *stop_flags = (unsigned char)(*stop_flags | 0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 39
            register JourneyState_0042b7e0_20260603* journey;
            journey = g_journeyState;
            delay_days = (short)rest_days;
            if (state->progress_numerator > 1) {
                delay_days = (short)(delay_days + 1);
            }
            journey->delay_days =
                (short)(journey->delay_days + (short)delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 40
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_short = *(short*)&rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days = (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 41
            register short delay_short = *(short*)&rest_days;
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days = (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 42
            register JourneyState_0042b7e0_20260603* journey;
            register short delay_short;
            journey = g_journeyState;
            delay_short = *(short*)&rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            *(short*)((char*)journey + 0x94) =
                (short)(*(short*)((char*)journey + 0x94) + delay_short);
            *(unsigned char*)((char*)journey + 0x5a) =
                (unsigned char)(*(unsigned char*)((char*)journey + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 43
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            delay_days = *(short*)&rest_days;
            if (state->progress_numerator > 1) {
                delay_days = (short)(delay_days + 1);
            }
            journey->delay_days =
                (short)(journey->delay_days + (short)delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 44
            register JourneyState_0042b7e0_20260603* journey;
            delay_days = rest_days;
            journey = g_journeyState;
            if (state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 45
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register unsigned int delay_count = rest_days;
            if (state->progress_numerator > 1) {
                ++delay_count;
            }
            journey->delay_days =
                (short)(journey->delay_days + (short)delay_count);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 46
            register unsigned int delay_count = rest_days;
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            if (state->progress_numerator > 1) {
                ++delay_count;
            }
            journey->delay_days =
                (short)(journey->delay_days + (short)delay_count);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 47
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register int delay_count = rest_days;
            if (*(unsigned int*)((char*)state + 0xa48) > 1) {
                ++delay_count;
            }
            *(short*)((char*)journey + 0x94) =
                (short)(*(short*)((char*)journey + 0x94) + delay_count);
            *(unsigned char*)((char*)journey + 0x5a) =
                (unsigned char)(*(unsigned char*)((char*)journey + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 48
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register TrailDialogState_0042b7e0_20260603* check_state = state;
            register char* journey_bytes = (char*)journey;
            delay_days = rest_days;
            if (check_state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *(unsigned char*)(journey_bytes + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey_bytes + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 49
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register TrailDialogState_0042b7e0_20260603* check_state = state;
            register unsigned char* stop_flags =
                (unsigned char*)&journey->route_stop_flags;
            delay_days = rest_days;
            if (check_state->progress_numerator > 1) {
                ++delay_days;
            }
            journey->delay_days = (short)(journey->delay_days + delay_days);
            *stop_flags = (unsigned char)(*stop_flags | 0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 50
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register TrailDialogState_0042b7e0_20260603* check_state = state;
            delay_days = rest_days;
            if (check_state->progress_numerator > 1) {
                delay_days = (short)(delay_days + 1);
            }
            journey->delay_days =
                (short)(journey->delay_days + (short)delay_days);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 51
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register TrailDialogState_0042b7e0_20260603* check_state = state;
            register int delay_count = *(short*)&rest_days;
            if (check_state->progress_numerator > 1) {
                ++delay_count;
            }
            journey->delay_days =
                (short)(journey->delay_days + (short)delay_count);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 52
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register TrailDialogState_0042b7e0_20260603* check_state = state;
            register short delay_short = (short)rest_days;
            if (check_state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days = (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 53
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register TrailDialogState_0042b7e0_20260603* check_state = state;
            register unsigned short delay_count = (unsigned short)rest_days;
            if (check_state->progress_numerator > 1) {
                ++delay_count;
            }
            journey->delay_days =
                (short)(journey->delay_days + (short)delay_count);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 54
            int journey_value = (int)g_journeyState;
            short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            *(short*)(journey_value + 0x94) =
                (short)(*(short*)(journey_value + 0x94) + delay_short);
            *(unsigned char*)(journey_value + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey_value + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 55
            register int journey_value = (int)g_journeyState;
            register short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            *(short*)(journey_value + 0x94) =
                (short)(*(short*)(journey_value + 0x94) + delay_short);
            *(unsigned char*)(journey_value + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey_value + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 56
            register int journey_value = (int)g_journeyState;
            short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            *(short*)(journey_value + 0x94) =
                (short)(*(short*)(journey_value + 0x94) + delay_short);
            *(unsigned char*)(journey_value + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey_value + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 57
            int journey_value = (int)g_journeyState;
            register short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            *(short*)(journey_value + 0x94) =
                (short)(*(short*)(journey_value + 0x94) + delay_short);
            *(unsigned char*)(journey_value + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey_value + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 58
            JourneyState_0042b7e0_20260603* journey = g_journeyState;
            short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days =
                (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 59
            JourneyState_0042b7e0_20260603* journey = g_journeyState;
            register short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days =
                (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 60
            register JourneyState_0042b7e0_20260603* journey;
            short delay_short;
            journey = g_journeyState;
            delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days =
                (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 61
            register JourneyState_0042b7e0_20260603* journey;
            register short delay_short;
            delay_short = (short)rest_days;
            journey = g_journeyState;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days =
                (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 62
            register char* journey = (char*)g_journeyState;
            short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            *(short*)(journey + 0x94) =
                (short)(*(short*)(journey + 0x94) + delay_short);
            *(unsigned char*)(journey + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey + 0x5a) | 0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 63
            char* journey = (char*)g_journeyState;
            register short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            *(short*)(journey + 0x94) =
                (short)(*(short*)(journey + 0x94) + delay_short);
            *(unsigned char*)(journey + 0x5a) =
                (unsigned char)(*(unsigned char*)(journey + 0x5a) | 0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 64
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_short = *(short*)&rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days =
                (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 65
            register short delay_short = *(short*)&rest_days;
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days =
                (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 66
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_short;
            delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days =
                (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 67
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_short;
            delay_short = *(short*)&rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days =
                (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 68
            register JourneyState_0042b7e0_20260603* journey;
            register short delay_short;
            journey = g_journeyState;
            delay_short = *(short*)&rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days =
                (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 69
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days += delay_short;
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 70
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_short = *(short*)&rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days += delay_short;
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 71
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            *((short*)&journey->delay_days) += delay_short;
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 72
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            *(short*)((char*)journey + 0x94) += delay_short;
            *(unsigned char*)((char*)journey + 0x5a) =
                (unsigned char)(*(unsigned char*)((char*)journey + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 73
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register short delay_short = (short)rest_days;
            if (state->progress_numerator > 1) {
                ++delay_short;
            }
            ((short*)((char*)journey))[0x4a] += delay_short;
            *(unsigned char*)((char*)journey + 0x5a) =
                (unsigned char)(*(unsigned char*)((char*)journey + 0x5a) |
                                0x10);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 74
            register JourneyState_0042b7e0_20260603* journey =
                g_journeyState;
            register TrailDialogState_0042b7e0_20260603* update_state =
                state;
            register short delay_short = (short)rest_days;
            if (update_state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days =
                (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
            update_state->progress_numerator = 1;
            update_state->OtUpdateTrailModeAfterActionDependency_20260603(
                owner_window);
#elif OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 75
            register JourneyState_0042b7e0_20260603* journey;
            register TrailDialogState_0042b7e0_20260603* update_state;
            register short delay_short;
            journey = g_journeyState;
            update_state = state;
            delay_short = (short)rest_days;
            if (update_state->progress_numerator > 1) {
                ++delay_short;
            }
            journey->delay_days =
                (short)(journey->delay_days + delay_short);
            *(unsigned char*)&journey->route_stop_flags =
                (unsigned char)(*(unsigned char*)&journey->route_stop_flags |
                                0x10);
            update_state->progress_numerator = 1;
            update_state->OtUpdateTrailModeAfterActionDependency_20260603(
                owner_window);
#endif
        }

#if OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 != 74 && \
    OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 != 75
        state->progress_numerator = 1;
        state->OtUpdateTrailModeAfterActionDependency_20260603(owner_window);
#endif

        if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() >
            1) {
            strcpy(diary_message, kPartyRestPrefix_0042b7e0_20260603);
        } else {
            strcpy(diary_message, kSoloRestPrefix_0042b7e0_20260603);
        }

        if (rest_days > 1) {
            _itoa(rest_days, day_number, 10);
            strcat(diary_message, day_number);
            strcat(diary_message, kDaysRestSuffix_0042b7e0_20260603);
        } else {
            strcat(diary_message, kOneDayRestText_0042b7e0_20260603);
        }

        state->diary->OtAppendTrailDiaryEntryDependency_20260603(
            diary_message);
    }

    if (g_delayedUiEnabled_0042b7e0_20260603 != 0 &&
        state->pending_post_action != 0 &&
        g_postRestGate_0042b7e0_20260603 != 0 &&
        g_journeyState->route_stop_flags == 0) {
        state->post_action->OtRunPostRestActionDependency_20260603(
            owner_window);
    }
}

extern "C" int __cdecl OtShowRestDialogDependency_20260603(
    void*,
    void*,
    void*,
    int,
    int*)
{
    return 0;
}

extern "C" void __cdecl OtRestDialogProcDependency_20260603()
{
}

void JourneyState_0042b7e0_20260603::
    OtApplyTrailStepProgressDependency_20260603(unsigned int)
{
}

short JourneyState_0042b7e0_20260603::
    OtCountLivingPartyMembersDependency_20260603()
{
    return 1;
}

void TrailDialogState_0042b7e0_20260603::
    OtUpdateTrailModeAfterActionDependency_20260603(void*)
{
}

void TrailDiary_0042b7e0_20260603::
    OtAppendTrailDiaryEntryDependency_20260603(char*)
{
}

void TrailPostAction_0042b7e0_20260603::
    OtRunPostRestActionDependency_20260603(void*)
{
}

#pragma optimize("", on)

#endif
