// Isolated default-disabled WIP for OtApplyTrailStepProgress @ 0x00419bd0.
//
// Enable only for focused comparison builds with:
//   /DOTWIN_ENABLE_APPLY_TRAIL_STEP_PROGRESS_20260603_WIP

#if defined(OTWIN_ENABLE_APPLY_TRAIL_STEP_PROGRESS_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_00019bd0_20260603_Wip {
    char reserved_000[0x56];
    short miles_to_destination;
    char reserved_058[0x02];
    unsigned short route_stop_flags;
    short miles_traveled;
    char reserved_05e[0x2a];
    short daily_miles_available;
    short miles_remaining_in_step;
    char reserved_08c[0x02];
    short terrain_type;
    char reserved_090[0x02];
    short pace;
    char reserved_094[0x02];
    short oxen_count;
    short oxen_sick;
    char reserved_09a[0x7c];
    short party_health[5];

    void OtApplyTrailStepProgress_20260603(int progress_percent);
};
#pragma pack(pop)

extern "C" short __fastcall OtApplyTrailStepProgressHealthScoreProbe_20260603(
    JourneyState_00019bd0_20260603_Wip* journey);

#if !defined(OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT)
#define OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT 29
#endif

#pragma optimize("s", off)
#pragma optimize("t", on)

void JourneyState_00019bd0_20260603_Wip::
    OtApplyTrailStepProgress_20260603(int progress_percent)
{
    register short remaining_step = miles_remaining_in_step;
#if OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 29
    short effective_oxen;
    short weather_factor;
    register short party_factor = 10;
    short member_index;
    short oxen_allowance;
    int travel_capacity;
    int next_allowance;
#else
    short weather_factor;
    short effective_oxen;
    register short party_factor = 10;
    short member_index;
    short oxen_allowance;
    int travel_capacity;
    int next_allowance;
#endif

    if (daily_miles_available > remaining_step) {
        daily_miles_available = remaining_step;
    }

    progress_percent = daily_miles_available * progress_percent;
    miles_traveled = (short)(miles_traveled + (short)(progress_percent / 100));
    miles_remaining_in_step =
        (short)(remaining_step + (short)(progress_percent / -100));

    weather_factor = (short)(4000 - miles_to_destination);
    if (weather_factor < 0) {
        weather_factor = 0;
    }

    member_index = 0;
    do {
        short party_health_state = party_health[member_index];
        if (party_health_state != 0 && party_health_state != 0x0f) {
            --party_factor;
        }
        ++member_index;
    } while (member_index < 5);

    effective_oxen = oxen_count;
    if (oxen_sick != 0) {
        --effective_oxen;
    }
    if (effective_oxen > 4) {
        effective_oxen = 4;
    }
    if (effective_oxen <= 0) {
        route_stop_flags = (unsigned short)(route_stop_flags | 1);
        return;
    }

    if (oxen_count > 8) {
        oxen_allowance = 2400;
    } else {
        oxen_allowance = (short)(oxen_count * 250);
    }

    next_allowance =
        (oxen_allowance * 100) /
        OtApplyTrailStepProgressHealthScoreProbe_20260603(this);
    if (next_allowance > 125) {
        next_allowance = 125;
    }

#if OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 1
    {
        short terrain_factor;

        terrain_factor = 12;
        if (terrain_type <= 5) {
            terrain_factor = 20;
        }

        travel_capacity = terrain_factor;
        travel_capacity *= pace + 2;
        travel_capacity *= weather_factor;
        travel_capacity *= effective_oxen;
        travel_capacity *= party_factor;
    }
#elif OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 2
    if (terrain_type <= 5) {
        travel_capacity = 20;
    } else {
        travel_capacity = 12;
    }
    travel_capacity *= pace + 2;
    travel_capacity *= weather_factor;
    travel_capacity *= effective_oxen;
    travel_capacity *= party_factor;
#elif OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 3
    if (terrain_type > 5) {
        travel_capacity = 12;
    } else {
        travel_capacity = 20;
    }
    travel_capacity *= pace + 2;
    travel_capacity *= weather_factor;
    travel_capacity *= effective_oxen;
    travel_capacity *= party_factor;
#elif OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 4
    progress_percent = 12;
    if (terrain_type <= 5) {
        progress_percent = 20;
    }
    travel_capacity = (short)progress_percent;
    travel_capacity *= pace + 2;
    travel_capacity *= weather_factor;
    travel_capacity *= effective_oxen;
    travel_capacity *= party_factor;
#elif OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 5
    oxen_allowance = (short)((terrain_type <= 5) ? 20 : 12);
    travel_capacity = oxen_allowance;
    travel_capacity *= pace + 2;
    travel_capacity *= weather_factor;
    travel_capacity *= effective_oxen;
    travel_capacity *= party_factor;
#elif OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 6
    oxen_allowance = 12;
    if (terrain_type <= 5) {
        oxen_allowance = 20;
    }

    travel_capacity = oxen_allowance;
    travel_capacity = travel_capacity * (pace + 2);
    travel_capacity = travel_capacity * weather_factor;
    travel_capacity = travel_capacity * effective_oxen;
    travel_capacity = travel_capacity * party_factor;
#elif OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 7
    oxen_allowance = (short)((terrain_type <= 5) ? 20 : 12);
    travel_capacity = oxen_allowance;
    travel_capacity = travel_capacity * (pace + 2);
    travel_capacity = travel_capacity * weather_factor;
    travel_capacity = travel_capacity * effective_oxen;
    travel_capacity = travel_capacity * party_factor;
#elif OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 8
    oxen_allowance = (short)((terrain_type <= 5) ? 20 : 12);
    travel_capacity =
        (travel_capacity = oxen_allowance) * (pace + 2) * weather_factor;
    travel_capacity *= effective_oxen;
    travel_capacity *= party_factor;
#elif OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 9
    oxen_allowance = (short)((terrain_type <= 5) ? 20 : 12);
    travel_capacity =
        ((int)oxen_allowance * (pace + 2) * (int)weather_factor);
    travel_capacity *= effective_oxen;
    travel_capacity *= party_factor;
#elif OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 10
    oxen_allowance = (short)((terrain_type <= 5) ? 20 : 12);
    travel_capacity = (int)oxen_allowance * (pace + 2);
    travel_capacity = travel_capacity * (int)weather_factor;
    travel_capacity = travel_capacity * (int)effective_oxen;
    travel_capacity = travel_capacity * (int)party_factor;
#elif OTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT == 29
    oxen_allowance = (short)((terrain_type <= 5) ? 20 : 12);
    travel_capacity = oxen_allowance;
    travel_capacity *= pace + 2;
    travel_capacity *= weather_factor;
    travel_capacity *= effective_oxen;
    travel_capacity *= party_factor;
#else
    oxen_allowance = 12;
    if (terrain_type <= 5) {
        oxen_allowance = 20;
    }

    travel_capacity = (int)oxen_allowance * (pace + 2);
    travel_capacity *= weather_factor;
    travel_capacity *= effective_oxen;
    travel_capacity *= party_factor;
#endif
    next_allowance = ((travel_capacity / 320000) * next_allowance) / 100;
    if (next_allowance < 1 && weather_factor != 0) {
        next_allowance = 1;
    }
    if (route_stop_flags != 0) {
        next_allowance = 0;
    }

    daily_miles_available = (short)next_allowance;
}

extern "C" short __fastcall OtApplyTrailStepProgressHealthScoreProbe_20260603(
    JourneyState_00019bd0_20260603_Wip*)
{
    return 1;
}

#pragma optimize("", on)

#endif
