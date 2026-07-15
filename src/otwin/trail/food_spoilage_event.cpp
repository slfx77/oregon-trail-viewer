// Semantic recovery candidate for OtRunFoodSpoilageEvent @ 0x00417a10.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include "trail_runtime.h"

extern "C" void* g_appInstance;
extern "C" void* g_trailEventTextArgument;
extern "C" char g_trailEventMessageBuffer[];
extern "C" void* g_trailEventDialogWindow;
extern "C" const char g_foodSpoilageCountFormat_00417a10[] = "%d %s";

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char* buffer,
    const char* format,
    ...);

typedef int (__stdcall *LoadStringAFn_00417a10)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);
extern "C" LoadStringAFn_00417a10 PTR_LoadStringA_004177e0;
extern "C" int (__cdecl *PTR_wsprintfA_00417a10)(
    char* buffer,
    const char* format,
    ...) = wsprintfA;
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);

struct TrailEventContextSource_004163c0 {
    void OtPrimeActiveTrailEventContext_004163c0_RealCpp();
};

struct TrailEventTextRuntime_0041aac0_20260603 {
    char* OtFormatGameMessageText_0001ac80_ProductWip(int string_id);
};

#pragma pack(push, 1)
struct JourneyState_00417a10 {
    char reserved_000[0xa4];
    short food_from_plants;
    short food_from_hunting;
};

struct TrailEventTextState_00417a10 {
    void* first_argument;

    void OtFormatGameMessageTextDependency_00417a10(int string_id);
};

struct TrailEventRunner_00417a10 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_00417a10();
    void OtRunFoodSpoilageEvent_00417a10_RealCpp();
    void OtRunFoodSpoilageEventAlt1_00417a10_RealCpp();
    void OtRunFoodSpoilageEventAlt2_00417a10_RealCpp();
    void OtRunFoodSpoilageEventAlt3_00417a10_RealCpp();
    void OtRunFoodSpoilageEventAlt4_00417a10_RealCpp();
    void OtRunFoodSpoilageEventAlt5_00417a10_RealCpp();
    void OtRunFoodSpoilageEventAlt6_00417a10_RealCpp();
    void OtRunFoodSpoilageEventAlt7_00417a10_RealCpp();
};
#pragma pack(pop)

extern "C" JourneyState_00417a10* g_journeyState;
extern "C" TrailEventTextState_00417a10 g_trailEventRuntimeState;

#pragma code_seg(".otsem")
void TrailEventRunner_00417a10::OtPrimeActiveTrailEventContextDependency_00417a10()
{
    reinterpret_cast<TrailEventContextSource_004163c0*>(this)->
        OtPrimeActiveTrailEventContext_004163c0_RealCpp();
}

void TrailEventTextState_00417a10::OtFormatGameMessageTextDependency_00417a10(
    int string_id)
{
    reinterpret_cast<TrailEventTextRuntime_0041aac0_20260603*>(this)->
        OtFormatGameMessageText_0001ac80_ProductWip(string_id);
}
#pragma code_seg()

#pragma optimize("s", off)
#pragma optimize("t", on)

// Runs the food-spoilage event: remove ten percent of hunting food, clamp the
// total carried food at 2000 pounds, format the lost amount, and post the
// trail-event message when the event has visible text.
void TrailEventRunner_00417a10::OtRunFoodSpoilageEvent_00417a10_RealCpp()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417a10* event = this;
    short lost_food = static_cast<short>((g_journeyState->food_from_hunting * 10) / 100);

    if (lost_food != 0) {
        short remaining_hunting_food =
            static_cast<short>(g_journeyState->food_from_hunting - lost_food);
        if (remaining_hunting_food + g_journeyState->food_from_plants > 2000) {
            g_journeyState->food_from_hunting =
                static_cast<short>(2000 - g_journeyState->food_from_plants);
        } else {
            g_journeyState->food_from_hunting = remaining_hunting_food;
        }

        event->OtPrimeActiveTrailEventContextDependency_00417a10();
        LoadStringA(
            g_appInstance,
            (lost_food > 1) + 0x390,
            unit_text,
            0x27);
        PTR_wsprintfA_00417a10(
            quantity_text,
            g_foodSpoilageCountFormat_00417a10,
            static_cast<int>(lost_food),
            unit_text);
        g_trailEventTextArgument = quantity_text;
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417a10(0x330);

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
    }
}

void TrailEventRunner_00417a10::OtRunFoodSpoilageEventAlt1_00417a10_RealCpp()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417a10* event = this;
    register LoadStringAFn_00417a10 load_string;
    short lost_food = static_cast<short>(
        (g_journeyState->food_from_hunting * 10) / 100);

    if (lost_food != 0) {
        short remaining_hunting_food =
            static_cast<short>(g_journeyState->food_from_hunting - lost_food);
        short plant_food = g_journeyState->food_from_plants;
        int carried_food = remaining_hunting_food;

        carried_food += plant_food;
        if (carried_food > 2000) {
            g_journeyState->food_from_hunting =
                static_cast<short>(2000 - plant_food);
        } else {
            g_journeyState->food_from_hunting = remaining_hunting_food;
        }

        event->OtPrimeActiveTrailEventContextDependency_00417a10();
        (load_string = PTR_LoadStringA_004177e0)(
            g_appInstance,
            (lost_food > 1) + 0x390,
            unit_text,
            0x27);
        PTR_wsprintfA_00417a10(
            quantity_text,
            g_foodSpoilageCountFormat_00417a10,
            static_cast<int>(lost_food),
            unit_text);
        g_trailEventTextArgument = quantity_text;
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417a10(0x330);

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
    }
}

void TrailEventRunner_00417a10::OtRunFoodSpoilageEventAlt2_00417a10_RealCpp()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417a10* event = this;
    short lost_food = static_cast<short>(
        (g_journeyState->food_from_hunting * 10) / 100);

    if (lost_food != 0) {
        short remaining_hunting_food =
            static_cast<short>(g_journeyState->food_from_hunting - lost_food);
        short plant_food = g_journeyState->food_from_plants;
        int carried_food = remaining_hunting_food;

        carried_food += plant_food;
        if (carried_food > 2000) {
            g_journeyState->food_from_hunting =
                static_cast<short>(2000 - plant_food);
        } else {
            g_journeyState->food_from_hunting = remaining_hunting_food;
        }

        event->OtPrimeActiveTrailEventContextDependency_00417a10();
        register LoadStringAFn_00417a10 load_string = PTR_LoadStringA_004177e0;
        load_string(
            g_appInstance,
            (lost_food > 1) + 0x390,
            unit_text,
            0x27);
        PTR_wsprintfA_00417a10(
            quantity_text,
            g_foodSpoilageCountFormat_00417a10,
            static_cast<int>(lost_food),
            unit_text);
        g_trailEventTextArgument = quantity_text;
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417a10(0x330);

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
    }
}

void TrailEventRunner_00417a10::OtRunFoodSpoilageEventAlt3_00417a10_RealCpp()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417a10* event = this;
    register LoadStringAFn_00417a10 load_string;
    short lost_food = static_cast<short>(
        (g_journeyState->food_from_hunting * 10) / 100);

    if (lost_food != 0) {
        short remaining_hunting_food =
            static_cast<short>(g_journeyState->food_from_hunting - lost_food);
        if (remaining_hunting_food + g_journeyState->food_from_plants > 2000) {
            g_journeyState->food_from_hunting =
                static_cast<short>(2000 - g_journeyState->food_from_plants);
        } else {
            g_journeyState->food_from_hunting = remaining_hunting_food;
        }

        event->OtPrimeActiveTrailEventContextDependency_00417a10();
        load_string(
            g_appInstance,
            (lost_food > 1) + 0x390,
            (load_string = PTR_LoadStringA_004177e0, unit_text),
            0x27);
        PTR_wsprintfA_00417a10(
            quantity_text,
            g_foodSpoilageCountFormat_00417a10,
            static_cast<int>(lost_food),
            unit_text);
        g_trailEventTextArgument = quantity_text;
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417a10(0x330);

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
    }
}

void TrailEventRunner_00417a10::OtRunFoodSpoilageEventAlt4_00417a10_RealCpp()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417a10* event = this;
    short lost_food = static_cast<short>(
        (g_journeyState->food_from_hunting * 10) / 100);

    if (lost_food != 0) {
        short remaining_hunting_food =
            static_cast<short>(g_journeyState->food_from_hunting - lost_food);
        if (remaining_hunting_food + g_journeyState->food_from_plants > 2000) {
            g_journeyState->food_from_hunting =
                static_cast<short>(2000 - g_journeyState->food_from_plants);
        } else {
            g_journeyState->food_from_hunting = remaining_hunting_food;
        }

        event->OtPrimeActiveTrailEventContextDependency_00417a10();
        PTR_LoadStringA_004177e0(
            g_appInstance,
            (lost_food > 1) + 0x390,
            unit_text,
            0x27);
        PTR_wsprintfA_00417a10(
            quantity_text,
            g_foodSpoilageCountFormat_00417a10,
            static_cast<int>(lost_food),
            unit_text);
        g_trailEventTextArgument = quantity_text;
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417a10(0x330);

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
    }
}

#pragma optimize("a", on)
void TrailEventRunner_00417a10::OtRunFoodSpoilageEventAlt5_00417a10_RealCpp()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417a10* event = this;
    register LoadStringAFn_00417a10 load_string;
    short lost_food = static_cast<short>(
        (g_journeyState->food_from_hunting * 10) / 100);

    if (lost_food != 0) {
        short remaining_hunting_food =
            static_cast<short>(g_journeyState->food_from_hunting - lost_food);
        if (remaining_hunting_food + g_journeyState->food_from_plants > 2000) {
            g_journeyState->food_from_hunting =
                static_cast<short>(2000 - g_journeyState->food_from_plants);
        } else {
            g_journeyState->food_from_hunting = remaining_hunting_food;
        }

        event->OtPrimeActiveTrailEventContextDependency_00417a10();
        (load_string = PTR_LoadStringA_004177e0)(
            g_appInstance,
            (lost_food > 1) + 0x390,
            unit_text,
            0x27);
        PTR_wsprintfA_00417a10(
            quantity_text,
            g_foodSpoilageCountFormat_00417a10,
            static_cast<int>(lost_food),
            unit_text);
        g_trailEventTextArgument = quantity_text;
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417a10(0x330);

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
    }
}
#pragma optimize("a", off)

void TrailEventRunner_00417a10::OtRunFoodSpoilageEventAlt6_00417a10_RealCpp()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417a10* event = this;
    short lost_food = static_cast<short>(
        (g_journeyState->food_from_hunting * 10) / 100);

    if (lost_food != 0) {
        short remaining_hunting_food =
            static_cast<short>(g_journeyState->food_from_hunting - lost_food);
        if (remaining_hunting_food + g_journeyState->food_from_plants > 2000) {
            g_journeyState->food_from_hunting =
                static_cast<short>(2000 - g_journeyState->food_from_plants);
        } else {
            g_journeyState->food_from_hunting = remaining_hunting_food;
        }

        event->OtPrimeActiveTrailEventContextDependency_00417a10();
        LoadStringAFn_00417a10 load_string = PTR_LoadStringA_004177e0;
        load_string(
            g_appInstance,
            (lost_food > 1) + 0x390,
            unit_text,
            0x27);
        PTR_wsprintfA_00417a10(
            quantity_text,
            g_foodSpoilageCountFormat_00417a10,
            static_cast<int>(lost_food),
            unit_text);
        g_trailEventTextArgument = quantity_text;
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417a10(0x330);

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
    }
}

void TrailEventRunner_00417a10::OtRunFoodSpoilageEventAlt7_00417a10_RealCpp()
{
    char unit_text[40];
    char quantity_text[40];
    TrailEventRunner_00417a10* event = this;
    short lost_food = static_cast<short>(
        (g_journeyState->food_from_hunting * 10) / 100);

    if (lost_food != 0) {
        short remaining_hunting_food =
            static_cast<short>(g_journeyState->food_from_hunting - lost_food);
        if (remaining_hunting_food + g_journeyState->food_from_plants > 2000) {
            g_journeyState->food_from_hunting =
                static_cast<short>(2000 - g_journeyState->food_from_plants);
        } else {
            g_journeyState->food_from_hunting = remaining_hunting_food;
        }

        event->OtPrimeActiveTrailEventContextDependency_00417a10();
        (*((LoadStringAFn_00417a10 volatile*)&PTR_LoadStringA_004177e0))(
            g_appInstance,
            (lost_food > 1) + 0x390,
            unit_text,
            0x27);
        PTR_wsprintfA_00417a10(
            quantity_text,
            g_foodSpoilageCountFormat_00417a10,
            static_cast<int>(lost_food),
            unit_text);
        g_trailEventTextArgument = quantity_text;
        g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417a10(0x330);

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
    }
}

#pragma optimize("", on)
