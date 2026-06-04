// Isolated semantic candidates for OtAdvanceWeatherState (0x004199a0).
//
// Default-disabled so normal match-candidate builds keep using the current
// manifest WIP symbol. Enable only for focused comparison builds.

#ifndef OTWIN_ENABLE_ADVANCE_WEATHER_STATE_20260602_WIP
#define OTWIN_ENABLE_ADVANCE_WEATHER_STATE_20260602_WIP 0
#endif

#if OTWIN_ENABLE_ADVANCE_WEATHER_STATE_20260602_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);

extern "C" short* g_currentTrailStop_004199a0;
extern "C" short* g_weatherTable_004199a0;

#pragma pack(push, 1)
struct JourneyWeatherState_000199a0 {
    char reserved_000[0x50];
    short weather_code;
    short weather_severity;
    short storm_distance_penalty;
    short river_route_state;
    char reserved_058[0x13a - 0x58];
    short hunt_region;

    void OtAdvanceWeatherState_000199a0_20260602_Candidate();
    void OtAdvanceWeatherState_000199a0_20260602_NoRegister();
    void OtAdvanceWeatherState_000199a0_20260602_Direct();
    void OtAdvanceWeatherState_000199a0_20260603_Stack4();
    void OtAdvanceWeatherState_000199a0_20260603_BoolTemp();
    void OtAdvanceWeatherState_000199a0_20260603_DivShort();
    void OtAdvanceWeatherState_000199a0_20260603_SourceOrder();
    void OtAdvanceWeatherState_000199a0_20260603_RegOffset();
    void OtAdvanceWeatherState_000199a0_20260603_AddressedRiver();
    void OtAdvanceWeatherState_000199a0_20260603_PlainRiver();
    void OtAdvanceWeatherState_000199a0_20260603_RegionFirstPlain();
    void OtAdvanceWeatherState_000199a0_20260603_RegisterRiver();
    void OtAdvanceWeatherState_000199a0_20260603_RiverAccum();
    void OtAdvanceWeatherState_000199a0_20260603_RegionFirstAccum();
    void OtAdvanceWeatherState_000199a0_20260603_RiverAccumLate();
    void OtAdvanceWeatherState_000199a0_20260603_RiverSlotAccum();
    void OtAdvanceWeatherState_000199a0_20260604_BaseFirstRegs();
    void OtAdvanceWeatherState_000199a0_20260603_RiverSlotReadFirst();
    void OtAdvanceWeatherState_000199a0_20260603_RiverSlotOffsetReg();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)

// Updates the current weather code, severity bucket, and accumulated weather
// penalties from the active route stop's seasonal weather table.
void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260602_Candidate()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    volatile short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    storm_region = journey->hunt_region;
    journey->weather_severity = (short)(base_severity / 20);
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    storm_today = (storm_chance > storm_roll);
    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)journey->river_route_state * 97) / 100);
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

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260602_NoRegister()
{
    short storm_distance = 0;
    short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = weather_code;
    int region_index;
    short table_severity;
    short base_severity;
    short storm_chance;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    region_index = hunt_region + (int)season * 12;
    table_severity = g_weatherTable_004199a0[region_index];
    base_severity = (short)(table_severity + OtRandomBelow_RealCpp(40));
    weather_severity = (short)(base_severity / 20);

    storm_chance = g_weatherTable_004199a0[0x48 + region_index];
    storm_today = (storm_chance > OtRandomBelow_RealCpp(1000));
    if (storm_today != 0) {
        if (base_severity <= 1) {
            weather_code = 5;
            if (OtRandomBelow_RealCpp(100) < 30) {
                weather_code = 6;
            }
        } else {
            weather_code = 3;
            if (OtRandomBelow_RealCpp(100) < 30) {
                weather_code = 4;
            }
        }

        switch (weather_code) {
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
        (short)(storm_distance + ((int)storm_distance_penalty * 9) / 10);
    storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)river_route_state * 97) / 100);
    river_route_state = river_penalty;

    if (weather_severity > 2 || weather_code == 4) {
        short transfer = 500;
        if (river_penalty < 500) {
            transfer = river_penalty;
        }
        river_route_state = (short)(river_penalty - transfer);
        storm_distance_penalty = (short)(storm_distance + transfer / 10);
    }
}

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260602_Direct()
{
    register JourneyWeatherState_000199a0* journey = this;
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

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_Stack4()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    storm_region = journey->hunt_region;
    journey->weather_severity = (short)(base_severity / 20);
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    storm_today = (storm_chance > storm_roll);
    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)journey->river_route_state * 97) / 100);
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

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_BoolTemp()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    volatile short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    storm_region = journey->hunt_region;
    journey->weather_severity = (short)(base_severity / 20);
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    storm_today = storm_chance > storm_roll ? 1 : 0;
    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)journey->river_route_state * 97) / 100);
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

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_DivShort()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    volatile short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    storm_region = journey->hunt_region;
    journey->weather_severity = (short)(base_severity / (short)20);
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    storm_today = (storm_chance > storm_roll);
    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)journey->river_route_state * 97) / 100);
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

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_SourceOrder()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    volatile short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    journey->weather_severity = (short)(base_severity / 20);
    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)journey->river_route_state * 97) / 100);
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

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_RegOffset()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    volatile short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    register int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    journey->weather_severity = (short)(base_severity / 20);
    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)journey->river_route_state * 97) / 100);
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

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_AddressedRiver()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    short river_penalty = 0;
    short* river_slot = &river_penalty;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    journey->weather_severity = (short)(base_severity / 20);
    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
            *river_slot = 160;
            break;
        case 6:
            *river_slot = 640;
            break;
        }
    }

    storm_distance =
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)journey->river_route_state * 97) / 100);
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

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_PlainRiver()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    journey->weather_severity = (short)(base_severity / 20);
    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)journey->river_route_state * 97) / 100);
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

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_RegionFirstPlain()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    storm_region = journey->hunt_region;
    journey->weather_severity = (short)(base_severity / 20);
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)journey->river_route_state * 97) / 100);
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

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_RegisterRiver()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    register short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    storm_region = journey->hunt_region;
    journey->weather_severity = (short)(base_severity / 20);
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)journey->river_route_state * 97) / 100);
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

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_RiverAccum()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    volatile short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    journey->weather_severity = (short)(base_severity / 20);
    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    {
        register short river_accum = river_penalty;
        river_accum =
            (short)(river_accum + ((int)journey->river_route_state * 97) / 100);
        journey->river_route_state = river_accum;

        if (journey->weather_severity > 2 || journey->weather_code == 4) {
            short transfer = 500;
            if (river_accum < 500) {
                transfer = river_accum;
            }
            journey->river_route_state = (short)(river_accum - transfer);
            journey->storm_distance_penalty =
                (short)(storm_distance + transfer / 10);
        }
    }
}

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_RegionFirstAccum()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    volatile short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    storm_region = journey->hunt_region;
    journey->weather_severity = (short)(base_severity / 20);
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    {
        register short river_accum = river_penalty;
        river_accum =
            (short)(river_accum + ((int)journey->river_route_state * 97) / 100);
        journey->river_route_state = river_accum;

        if (journey->weather_severity > 2 || journey->weather_code == 4) {
            short transfer = 500;
            if (river_accum < 500) {
                transfer = river_accum;
            }
            journey->river_route_state = (short)(river_accum - transfer);
            journey->storm_distance_penalty =
                (short)(storm_distance + transfer / 10);
        }
    }
}

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_RiverAccumLate()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    volatile short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    journey->weather_severity = (short)(base_severity / 20);
    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    {
        int river_decay = ((int)journey->river_route_state * 97) / 100;
        register short river_accum = river_penalty;
        river_accum = (short)(river_accum + river_decay);
        journey->river_route_state = river_accum;

        if (journey->weather_severity > 2 || journey->weather_code == 4) {
            short transfer = 500;
            if (river_accum < 500) {
                transfer = river_accum;
            }
            journey->river_route_state = (short)(river_accum - transfer);
            journey->storm_distance_penalty =
                (short)(storm_distance + transfer / 10);
        }
    }
}

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_RiverSlotAccum()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    short river_penalty = 0;
    short* river_slot = &river_penalty;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    journey->weather_severity = (short)(base_severity / 20);
    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
            *river_slot = 160;
            break;
        case 6:
            *river_slot = 640;
            break;
        }
    }

    storm_distance =
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    {
        int river_decay = ((int)journey->river_route_state * 97) / 100;
        register short river_accum = *river_slot;
        river_accum = (short)(river_accum + river_decay);
        journey->river_route_state = river_accum;

        if (journey->weather_severity > 2 || journey->weather_code == 4) {
            short transfer = 500;
            if (river_accum < 500) {
                transfer = river_accum;
            }
            journey->river_route_state = (short)(river_accum - transfer);
            journey->storm_distance_penalty =
                (short)(storm_distance + transfer / 10);
        }
    }
}

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260604_BaseFirstRegs()
{
    // Ties RiverSlotAccum at 83/412; declaration order alone does not recover
    // the original ebx/bp weather-table register schedule.
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    short river_penalty = 0;
    short* river_slot = &river_penalty;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    register short base_severity;
    register int season_offset;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    journey->weather_severity = (short)(base_severity / 20);
    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
            *river_slot = 160;
            break;
        case 6:
            *river_slot = 640;
            break;
        }
    }

    storm_distance =
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    {
        int river_decay = ((int)journey->river_route_state * 97) / 100;
        register short river_accum = *river_slot;
        river_accum = (short)(river_accum + river_decay);
        journey->river_route_state = river_accum;

        if (journey->weather_severity > 2 || journey->weather_code == 4) {
            short transfer = 500;
            if (river_accum < 500) {
                transfer = river_accum;
            }
            journey->river_route_state = (short)(river_accum - transfer);
            journey->storm_distance_penalty =
                (short)(storm_distance + transfer / 10);
        }
    }
}

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_RiverSlotReadFirst()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    short river_penalty = 0;
    short* river_slot = &river_penalty;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int season_offset;
    register short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    journey->weather_severity = (short)(base_severity / 20);
    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
            *river_slot = 160;
            break;
        case 6:
            *river_slot = 640;
            break;
        }
    }

    storm_distance =
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);

    {
        int river_route_state = journey->river_route_state;
        int river_decay;
        register short river_accum;

        journey->storm_distance_penalty = storm_distance;
        river_decay = (river_route_state * 97) / 100;
        river_accum = *river_slot;
        river_accum = (short)(river_accum + river_decay);
        journey->river_route_state = river_accum;

        if (journey->weather_severity > 2 || journey->weather_code == 4) {
            short transfer = 500;
            if (river_accum < 500) {
                transfer = river_accum;
            }
            journey->river_route_state = (short)(river_accum - transfer);
            journey->storm_distance_penalty =
                (short)(storm_distance + transfer / 10);
        }
    }
}

void JourneyWeatherState_000199a0::
    OtAdvanceWeatherState_000199a0_20260603_RiverSlotOffsetReg()
{
    register JourneyWeatherState_000199a0* journey = this;
    register short storm_distance = 0;
    short river_penalty = 0;
    short* river_slot = &river_penalty;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    register int season_offset;
    short base_severity;
    int storm_region;
    int storm_chance;
    int storm_roll;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    season_offset = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + season_offset];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    journey->weather_severity = (short)(base_severity / 20);
    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    storm_roll = OtRandomBelow_RealCpp(1000);
    if (storm_chance > storm_roll) {
        storm_today = 1;
    } else {
        storm_today = 0;
    }

    if (storm_today != 0) {
        if (base_severity <= 1) {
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
            *river_slot = 160;
            break;
        case 6:
            *river_slot = 640;
            break;
        }
    }

    storm_distance =
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    {
        int river_decay = ((int)journey->river_route_state * 97) / 100;
        register short river_accum = *river_slot;
        river_accum = (short)(river_accum + river_decay);
        journey->river_route_state = river_accum;

        if (journey->weather_severity > 2 || journey->weather_code == 4) {
            short transfer = 500;
            if (river_accum < 500) {
                transfer = river_accum;
            }
            journey->river_route_state = (short)(river_accum - transfer);
            journey->storm_distance_penalty =
                (short)(storm_distance + transfer / 10);
        }
    }
}

extern "C" void __fastcall
OtAdvanceWeatherState_000199a0_20260602_Fastcall(
    JourneyWeatherState_000199a0* state)
{
    register JourneyWeatherState_000199a0* journey = state;
    short storm_distance = 0;
    short river_penalty = 0;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    int region_index;
    short table_severity;
    short base_severity;
    short storm_chance;
    int storm_today;

    if (weather >= 7 && (weather <= 9 || weather == 11)) {
        reroll_weather = 1;
    }
    if (reroll_weather != 0) {
        journey->weather_code = (short)OtRandomBelow_RealCpp(3);
    }

    region_index = journey->hunt_region + (int)season * 12;
    table_severity = g_weatherTable_004199a0[region_index];
    base_severity = (short)(table_severity + OtRandomBelow_RealCpp(40));
    journey->weather_severity = (short)(base_severity / 20);

    storm_chance = g_weatherTable_004199a0[0x48 + region_index];
    storm_today = (storm_chance > OtRandomBelow_RealCpp(1000));
    if (storm_today != 0) {
        if (base_severity <= 1) {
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
        (short)(storm_distance + ((int)journey->storm_distance_penalty * 9) / 10);
    journey->storm_distance_penalty = storm_distance;

    river_penalty =
        (short)(river_penalty + ((int)journey->river_route_state * 97) / 100);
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

#pragma optimize("", on)

#endif
