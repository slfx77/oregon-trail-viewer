// Readable WIP replacements for daily trail-state exact scaffolds.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);

#pragma pack(push, 1)
struct JourneyDailyState_004199a0_Wip {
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
    short clothing;
    short bullets;
    short food_whole;
    short wheel_count;
    short axle_count;
    short tongue_count;
    short food_fraction;
    int cash_cents;
    short river_crossing_type;
    char reserved_0ae[0x10];
    short party_condition_score;
    char reserved_0c0[0x4c];
    short recovery_days[5];
    short member_state[5];
    short health_pressure;
    short pending_health_penalty;
    char reserved_124[0x14];
    short hunt_region;
};
#pragma pack(pop)

extern "C" JourneyDailyState_004199a0_Wip* g_journeyState;
extern "C" short* g_currentTrailStop_004199a0 = 0;
extern "C" short* g_weatherTable_004199a0 = 0;

extern "C" void __cdecl OtQueuePartyRecoveryEventDependency_00419d40(
    unsigned int member_index);
extern "C" void __cdecl OtTriggerTrailEventByIdDependency_00419d40(
    short event_id);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtQueuePartyRecoveryEventDependency_00419d40(
    unsigned int)
{
}

extern "C" void __cdecl OtTriggerTrailEventByIdDependency_00419d40(short)
{
}

static short OtClampPositiveAdjustment_0041a430(short cap, short value)
{
    return cap < value ? cap : value;
}

static void OtApplyPartShortageRecovery_0041a430(
    JourneyDailyState_004199a0_Wip* journey,
    short* count,
    unsigned short shortage_flag)
{
    unsigned short flag = (unsigned short)(journey->route_stop_flags & shortage_flag);

    if (flag != 0 && *count > 0) {
        journey->route_stop_flags =
            (unsigned short)(journey->route_stop_flags ^ shortage_flag);
        --*count;
    }
}

// Updates weather, severity, and accumulated storm/distance penalties from
// the current season/region weather tables and the daily random rolls.
extern "C" void __cdecl OtAdvanceWeatherState_000199a0_Wip(
    JourneyDailyState_004199a0_Wip* journey)
{
    short storm_distance = 0;
    short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    short weather = journey->weather_code;
    short region_index;
    short base_severity;
    short storm_chance;

    if (weather > 6 && (weather < 10 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    region_index = (short)(journey->hunt_region + season * 12);
    base_severity =
        (short)(g_weatherTable_004199a0[region_index] +
                OtRandomBelow_RealCpp(40));
    journey->weather_severity = (short)(base_severity / 20);

    storm_chance = g_weatherTable_004199a0[0x48 + region_index];
    if (OtRandomBelow_RealCpp(1000) < storm_chance) {
        if (base_severity < 2) {
            journey->weather_code = 5;
            if (OtRandomBelow_RealCpp(100) < 30) {
                journey->weather_code = 6;
            }
        } else {
            journey->weather_code = 3;
            if (OtRandomBelow_RealCpp(100) < 30) {
                journey->weather_code = 4;
            }
        }

        switch (journey->weather_code) {
        case 3:
            storm_distance = 20;
            break;
        case 4:
            storm_distance = 80;
            break;
        case 5:
            river_penalty = 160;
            break;
        case 6:
            river_penalty = 640;
            break;
        }
    }

    storm_distance =
        (short)(storm_distance + (journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;
    river_penalty =
        (short)(river_penalty + (journey->river_route_state * 97) / 100);
    journey->river_route_state = river_penalty;

    if (journey->weather_severity > 2 || journey->weather_code == 4) {
        short transfer = 500;
        if (river_penalty < 500) {
            transfer = river_penalty;
        }
        journey->river_route_state = (short)(river_penalty - transfer);
        journey->storm_distance_penalty =
            (short)(storm_distance + transfer / 10);
    }
}

// Ticks illness/injury recovery timers and recomputes the party condition
// pressure that can trigger severe-health or starvation events.
extern "C" void __cdecl OtAdvancePartyHealthState_00019d40_Wip(
    JourneyDailyState_004199a0_Wip* journey)
{
    short sick_count = 0;
    short pace_pressure = 0;
    short weather_pressure = 0;
    short food_pressure = 0;
    short ration_pressure;
    short food_total;
    short index;
    short condition;

    for (index = 0; index < 5; ++index) {
        if (journey->member_state[index] != 0 &&
            journey->member_state[index] != 0x0f) {
            ++sick_count;
            --journey->recovery_days[index];
            if (journey->recovery_days[index] < 1) {
                journey->recovery_days[index] = 0;
                OtQueuePartyRecoveryEventDependency_00419d40(index);
                journey->member_state[index] = 0;
            }
        }
    }

    if (journey->delay_days == 0 && journey->route_stop_flags == 0) {
        pace_pressure = (short)(journey->pace * 2 + 2);
        if (journey->weather_code > 2 && journey->weather_code < 10) {
            pace_pressure = (short)(journey->pace * 2 + 3);
            if (journey->weather_code > 4) {
                pace_pressure = (short)(journey->pace * 2 + 4);
            }
        }
    }

    if (journey->weather_severity < 2) {
        weather_pressure = (short)(2 - journey->weather_severity);
    } else if (journey->weather_severity >= 4) {
        weather_pressure = (short)(journey->weather_severity - 3);
    }

    if (OtCountLivingPartyMembers_RealCpp(journey) != 0) {
        short living = OtCountLivingPartyMembers_RealCpp(journey);
        food_pressure =
            (short)((5 - journey->bullets / living) -
                    journey->weather_severity * 2);
    }
    if (food_pressure < 0) {
        food_pressure = 0;
    }

    food_total = (short)(journey->food_whole + journey->food_fraction);
    ration_pressure = food_total == 0 ? 16 : (short)(journey->ration_level * 2);

    journey->health_pressure = (short)((journey->health_pressure - 1) / 2);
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
            OtTriggerTrailEventByIdDependency_00419d40(0x22);
            journey->party_condition_score = 0x8b;
        }
    }

    if (journey->party_condition_score > 0x82 &&
        (short)(journey->food_whole + journey->food_fraction) == 0 &&
        journey->oxen_count != 0) {
        OtTriggerTrailEventByIdDependency_00419d40(4);
    }
    journey->pending_health_penalty = 0;
}

// Clamps and applies positive event adjustments, clearing shortage flags when
// the recovered item count makes that possible.
extern "C" void __cdecl OtApplyEventAdjustmentList_0001a430_Wip(
    short* adjustments)
{
    JourneyDailyState_004199a0_Wip* journey = g_journeyState;

    adjustments[0] = OtClampPositiveAdjustment_0041a430(
        (short)(20 - journey->oxen_count),
        adjustments[0]);
    adjustments[1] = OtClampPositiveAdjustment_0041a430(
        (short)(50 - journey->clothing),
        adjustments[1]);
    adjustments[2] = OtClampPositiveAdjustment_0041a430(
        (short)(2000 - journey->bullets),
        adjustments[2]);
    adjustments[3] = OtClampPositiveAdjustment_0041a430(
        (short)(3 - journey->wheel_count),
        adjustments[3]);
    adjustments[4] = OtClampPositiveAdjustment_0041a430(
        (short)(3 - journey->axle_count),
        adjustments[4]);
    adjustments[5] = OtClampPositiveAdjustment_0041a430(
        (short)(3 - journey->tongue_count),
        adjustments[5]);
    adjustments[6] = OtClampPositiveAdjustment_0041a430(
        (short)((2000 - journey->food_whole) - journey->food_fraction),
        adjustments[6]);

    journey->oxen_count = (short)(journey->oxen_count + adjustments[0]);
    OtApplyPartShortageRecovery_0041a430(journey, &journey->oxen_count, 1);
    if (journey->oxen_sick != 0 && journey->oxen_count > 0) {
        journey->oxen_sick = 0;
        --journey->oxen_count;
    }

    journey->clothing = (short)(journey->clothing + adjustments[1]);
    journey->bullets = (short)(journey->bullets + adjustments[2]);

    journey->wheel_count = (short)(journey->wheel_count + adjustments[3]);
    OtApplyPartShortageRecovery_0041a430(journey, &journey->wheel_count, 2);
    journey->axle_count = (short)(journey->axle_count + adjustments[4]);
    OtApplyPartShortageRecovery_0041a430(journey, &journey->axle_count, 4);
    journey->tongue_count = (short)(journey->tongue_count + adjustments[5]);
    OtApplyPartShortageRecovery_0041a430(journey, &journey->tongue_count, 8);

    journey->food_whole = (short)(journey->food_whole + adjustments[6]);
    journey->cash_cents += adjustments[7] * 100;
}

// Clamps and applies negative event adjustments, including food fractional
// accounting and per-party-member loss markers.
extern "C" void __cdecl OtApplyLossEventAdjustmentList_0001a660_Wip(
    short* adjustments)
{
    JourneyDailyState_004199a0_Wip* journey = g_journeyState;
    short index;
    short food_loss;

    if (journey->oxen_count < adjustments[0]) adjustments[0] = journey->oxen_count;
    if (journey->clothing < adjustments[1]) adjustments[1] = journey->clothing;
    if (journey->bullets < adjustments[2]) adjustments[2] = journey->bullets;
    if (journey->wheel_count < adjustments[3]) adjustments[3] = journey->wheel_count;
    if (journey->axle_count < adjustments[4]) adjustments[4] = journey->axle_count;
    if (journey->tongue_count < adjustments[5]) adjustments[5] = journey->tongue_count;
    food_loss = (short)(journey->food_whole + journey->food_fraction);
    if (food_loss < adjustments[6]) adjustments[6] = food_loss;

    journey->oxen_count = (short)(journey->oxen_count - adjustments[0]);
    OtApplyPartShortageRecovery_0041a430(journey, &journey->oxen_count, 1);
    if (journey->oxen_sick != 0 && journey->oxen_count > 0) {
        journey->oxen_sick = 0;
        --journey->oxen_count;
    }

    journey->clothing = (short)(journey->clothing - adjustments[1]);
    journey->bullets = (short)(journey->bullets - adjustments[2]);

    journey->wheel_count = (short)(journey->wheel_count - adjustments[3]);
    OtApplyPartShortageRecovery_0041a430(journey, &journey->wheel_count, 2);
    journey->axle_count = (short)(journey->axle_count - adjustments[4]);
    OtApplyPartShortageRecovery_0041a430(journey, &journey->axle_count, 4);
    journey->tongue_count = (short)(journey->tongue_count - adjustments[5]);
    OtApplyPartShortageRecovery_0041a430(journey, &journey->tongue_count, 8);

    food_loss = adjustments[6];
    if (journey->food_fraction < food_loss) {
        adjustments[6] = (short)(food_loss - journey->food_fraction);
        journey->food_fraction =
            journey->food_whole < 2001 ? 0 : (short)(2000 - journey->food_whole);
        journey->food_whole = (short)(journey->food_whole - adjustments[6]);
    } else if ((short)(journey->food_fraction - food_loss) +
                   journey->food_whole <
               2001) {
        journey->food_fraction = (short)(journey->food_fraction - food_loss);
    } else {
        journey->food_fraction = (short)(2000 - journey->food_whole);
    }

    journey->cash_cents -= adjustments[7] * 100;
    for (index = 8; index < 13; ++index) {
        short member = (short)(index - 8);
        if (adjustments[index] != 0 && journey->member_state[member] == 0x0f) {
            adjustments[index] = 0;
        }
    }
    for (index = 8; index < 13; ++index) {
        if (adjustments[index] != 0) {
            journey->member_state[index - 8] = 0x0f;
        }
    }
}

#pragma optimize("", on)
