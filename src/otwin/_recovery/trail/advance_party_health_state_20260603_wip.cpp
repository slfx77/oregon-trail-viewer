// Isolated 2026-06-03 source-shape attempts for OtAdvancePartyHealthState.
//
// Default-disabled while source shaping is in progress.

#ifndef OTWIN_ENABLE_ADVANCE_PARTY_HEALTH_STATE_20260603_WIP
#define OTWIN_ENABLE_ADVANCE_PARTY_HEALTH_STATE_20260603_WIP 0
#endif

#if OTWIN_ENABLE_ADVANCE_PARTY_HEALTH_STATE_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" void __cdecl OtQueuePartyRecoveryEventForMember_RealCpp(
    short member_index);
extern "C" void __cdecl OtTriggerTrailEventById_RealCpp(short event_id);

#pragma pack(push, 1)
struct JourneyHealthState_00419d40_20260603 {
    char reserved_000[0x50];
    short weather_code;
    short weather_severity;
    short storm_distance_penalty;
    short river_route_state;
    char reserved_058[0x02];
    unsigned short route_stop_flags;
    char reserved_05c[0x34];
    short ration_level;
    short pace;
    short delay_days;
    short oxen_count;
    short oxen_sick;
    short shortage_health_penalty;
    short wagon_health_penalty;
    short wheel_count;
    short axle_count;
    short tongue_count;
    short food_whole;
    short food_fraction;
    char reserved_0a8[0x16];
    short party_condition_score;
    char reserved_0c0[0x4c];
    short recovery_days[5];
    short member_state[5];
    short health_pressure;
    short pending_health_penalty;

    void OtAdvancePartyHealthState_20260603_Wip();
    void OtAdvancePartyHealthStateIndexed_20260603_Wip();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

// Offset-oriented member-function shape. The original uses ECX for this, ESI
// for the journey pointer, BX as the member index, DI as the sick-member count,
// and EBP as the loop-time member base pointer.
void JourneyHealthState_00419d40_20260603::
OtAdvancePartyHealthState_20260603_Wip()
{
    register JourneyHealthState_00419d40_20260603* journey = this;
    short pace_pressure;
    short weather_pressure;
    short food_pressure;
    register short member_index;
    register char* member_base;
    register short sick_count;
    short food_total;
    short ration_pressure;
    short weather;
    short condition;

    member_index = 0;
    sick_count = 0;
    pace_pressure = sick_count;
    weather_pressure = sick_count;
    food_pressure = sick_count;

    do {
        member_base = (char*)journey + member_index * sizeof(short);

        if (*(short*)(member_base + 0x116) != 0 &&
            *(short*)(member_base + 0x116) != 0x0f) {
            short recovery_days;

            ++sick_count;
            recovery_days =
                (short)(*(short*)(member_base + 0x10c) - 1);
            *(short*)(member_base + 0x10c) = recovery_days;
            if (recovery_days <= 0) {
                *(short*)(member_base + 0x10c) = 0;
                OtQueuePartyRecoveryEventForMember_RealCpp(member_index);
                *(short*)(member_base + 0x116) = 0;
            }
        }

        ++member_index;
    } while (member_index < 5);

    if (journey->delay_days == 0 && journey->route_stop_flags == 0) {
        pace_pressure = (short)(journey->pace * 2 + 2);
        weather = journey->weather_code;
        if (weather >= 3 && weather <= 9) {
            ++pace_pressure;
            if (weather >= 5) {
                ++pace_pressure;
            }
        }
    }

    weather = journey->weather_severity;
    if (weather > 3) {
        weather_pressure = (short)(weather - 3);
    } else if (weather < 2) {
        weather_pressure = (short)(2 - weather);
    }

    if (OtCountLivingPartyMembers_RealCpp(journey) != 0) {
        short living_members;
        register short pressure = 5;
        register short shortage_pressure;

        shortage_pressure = journey->shortage_health_penalty;
        living_members = OtCountLivingPartyMembers_RealCpp(journey);
        pressure = (short)(pressure - shortage_pressure / living_members);
        pressure =
            (short)(pressure - journey->weather_severity * 2);
        food_pressure = pressure;
    }
    if (food_pressure < 0) {
        food_pressure = 0;
    }

    food_total = (short)(journey->food_whole + journey->food_fraction);
    ration_pressure = 0x10;
    if (food_total != 0) {
        ration_pressure = (short)(journey->ration_level * 2);
    }

    journey->health_pressure =
        (short)((journey->health_pressure - 1) / 2);
    if (food_pressure != 0 || food_total == 0) {
        ++journey->health_pressure;
    }

    condition =
        (short)(journey->health_pressure +
                (journey->party_condition_score * 9) / 10 +
                journey->pending_health_penalty +
                ration_pressure +
                food_pressure +
                weather_pressure +
                pace_pressure +
                sick_count);
    journey->party_condition_score = condition;

    if (condition > 0x8b) {
        if (OtCountLivingPartyMembers_RealCpp(journey) > 0) {
            OtTriggerTrailEventById_RealCpp(0x22);
            journey->party_condition_score = 0x8b;
        }
    }

    if (journey->party_condition_score > 0x82 &&
        (short)(journey->food_whole + journey->food_fraction) == 0 &&
        journey->oxen_count != 0) {
        OtTriggerTrailEventById_RealCpp(4);
    }

    journey->pending_health_penalty = 0;
}

// Cleaner indexed version retained as a semantic reference point. It is not
// expected to match the loop-addressing schedule as closely as the offset form.
void JourneyHealthState_00419d40_20260603::
OtAdvancePartyHealthStateIndexed_20260603_Wip()
{
    register JourneyHealthState_00419d40_20260603* journey = this;
    register short member_index;
    register short sick_count;
    short weather_pressure;
    short pace_pressure;
    short food_pressure;
    short food_total;
    short ration_pressure;
    short weather;
    short condition;

    member_index = 0;
    sick_count = 0;
    pace_pressure = sick_count;
    weather_pressure = sick_count;
    food_pressure = sick_count;

    do {
        if (journey->member_state[member_index] != 0 &&
            journey->member_state[member_index] != 0x0f) {
            ++sick_count;
            --journey->recovery_days[member_index];
            if (journey->recovery_days[member_index] <= 0) {
                journey->recovery_days[member_index] = 0;
                OtQueuePartyRecoveryEventForMember_RealCpp(member_index);
                journey->member_state[member_index] = 0;
            }
        }
        ++member_index;
    } while (member_index < 5);

    if (journey->delay_days == 0 && journey->route_stop_flags == 0) {
        pace_pressure = (short)(journey->pace * 2 + 2);
        weather = journey->weather_code;
        if (weather >= 3 && weather <= 9) {
            ++pace_pressure;
            if (weather >= 5) {
                ++pace_pressure;
            }
        }
    }

    weather = journey->weather_severity;
    if (weather > 3) {
        weather_pressure = (short)(weather - 3);
    } else if (weather < 2) {
        weather_pressure = (short)(2 - weather);
    }

    if (OtCountLivingPartyMembers_RealCpp(journey) != 0) {
        register short pressure = 5;
        register short shortage_pressure = journey->shortage_health_penalty;
        short living_members = OtCountLivingPartyMembers_RealCpp(journey);
        pressure = (short)(pressure - shortage_pressure / living_members);
        pressure = (short)(pressure - journey->weather_severity * 2);
        food_pressure = pressure;
    }
    if (food_pressure < 0) {
        food_pressure = 0;
    }

    food_total = (short)(journey->food_whole + journey->food_fraction);
    ration_pressure = 0x10;
    if (food_total != 0) {
        ration_pressure = (short)(journey->ration_level * 2);
    }

    journey->health_pressure =
        (short)((journey->health_pressure - 1) / 2);
    if (food_pressure != 0 || food_total == 0) {
        ++journey->health_pressure;
    }

    condition =
        (short)(journey->health_pressure +
                (journey->party_condition_score * 9) / 10 +
                journey->pending_health_penalty +
                ration_pressure +
                food_pressure +
                weather_pressure +
                pace_pressure +
                sick_count);
    journey->party_condition_score = condition;

    if (condition > 0x8b) {
        if (OtCountLivingPartyMembers_RealCpp(journey) > 0) {
            OtTriggerTrailEventById_RealCpp(0x22);
            journey->party_condition_score = 0x8b;
        }
    }

    if (journey->party_condition_score > 0x82 &&
        (short)(journey->food_whole + journey->food_fraction) == 0 &&
        journey->oxen_count != 0) {
        OtTriggerTrailEventById_RealCpp(4);
    }

    journey->pending_health_penalty = 0;
}

#pragma optimize("", on)

#endif
