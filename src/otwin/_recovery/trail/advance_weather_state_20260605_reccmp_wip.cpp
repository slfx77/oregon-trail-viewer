// Isolated reccmp-guided semantic probes for OtAdvanceWeatherState
// (Oregon32.exe 0x004199a0). Default-disabled so normal match-candidate
// builds keep using the manifest WIP symbol.

#ifndef OTWIN_ENABLE_ADVANCE_WEATHER_STATE_20260605_RECCMP_WIP
#define OTWIN_ENABLE_ADVANCE_WEATHER_STATE_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_ADVANCE_WEATHER_STATE_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);

extern "C" short* g_currentTrailStop_004199a0;
extern "C" short* g_weatherTable_004199a0;

#pragma pack(push, 1)
struct JourneyWeatherState_000199a0_20260605 {
    char reserved_000[0x50];
    short weather_code;
    short weather_severity;
    short storm_distance_penalty;
    short river_route_state;
    char reserved_058[0x13a - 0x58];
    short hunt_region;

    void OtAdvanceWeatherState_000199a0_20260605_RiverSlotOffsetReg();
    void OtAdvanceWeatherState_000199a0_20260605_StormChanceBeforeStore();
    void OtAdvanceWeatherState_000199a0_20260605_TailLoadBeforeStormStore();
    void OtAdvanceWeatherState_000199a0_20260605_TailSeverityBeforeRiverStore();
    void OtAdvanceWeatherState_000199a0_20260605_BaseSeverityRegister();
    void OtAdvanceWeatherState_000199a0_20260605_StormChanceRegister();
    void OtAdvanceWeatherState_000199a0_20260605_TailLoadCompareBeforeStore();
    void OtAdvanceWeatherState_000199a0_20260605_ReuseWeatherAsSeasonOffset();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)

// Prior best source shape from the 2026-06-04 worker notes. Kept here as the
// 2026-06-05 baseline so reccmp probes do not depend on the older TU.
void JourneyWeatherState_000199a0_20260605::
    OtAdvanceWeatherState_000199a0_20260605_RiverSlotOffsetReg()
{
    register JourneyWeatherState_000199a0_20260605* journey = this;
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

// Moves storm-chance indexing before the severity store to test whether VC4 can
// recover the original hunt-region reload/table-load schedule.
void JourneyWeatherState_000199a0_20260605::
    OtAdvanceWeatherState_000199a0_20260605_StormChanceBeforeStore()
{
    register JourneyWeatherState_000199a0_20260605* journey = this;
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

    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + season_offset];
    journey->weather_severity = (short)(base_severity / 20);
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

// Holds the river-route load before the storm-distance store to probe the
// original tail ordering at 0x13b..0x142.
void JourneyWeatherState_000199a0_20260605::
    OtAdvanceWeatherState_000199a0_20260605_TailLoadBeforeStormStore()
{
    register JourneyWeatherState_000199a0_20260605* journey = this;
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

// Separates the severity/code tests from the river accumulator store to probe
// the original compare-before-store tail order.
void JourneyWeatherState_000199a0_20260605::
    OtAdvanceWeatherState_000199a0_20260605_TailSeverityBeforeRiverStore()
{
    register JourneyWeatherState_000199a0_20260605* journey = this;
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
        short severity = journey->weather_severity;
        short code = journey->weather_code;

        river_accum = (short)(river_accum + river_decay);
        if (severity > 2 || code == 4) {
            short transfer = 500;
            journey->river_route_state = river_accum;
            if (river_accum < 500) {
                transfer = river_accum;
            }
            journey->river_route_state = (short)(river_accum - transfer);
            journey->storm_distance_penalty =
                (short)(storm_distance + transfer / 10);
        } else {
            journey->river_route_state = river_accum;
        }
    }
}

// Gives base severity a register hint and leaves the season-table offset plain,
// probing whether VC4 can swap the best candidate's ebp/bx weather-table roles.
void JourneyWeatherState_000199a0_20260605::
    OtAdvanceWeatherState_000199a0_20260605_BaseSeverityRegister()
{
    register JourneyWeatherState_000199a0_20260605* journey = this;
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

// Adds a register hint to storm_chance while preserving the best candidate's
// expression order, probing the storm-roll compare orientation.
void JourneyWeatherState_000199a0_20260605::
    OtAdvanceWeatherState_000199a0_20260605_StormChanceRegister()
{
    register JourneyWeatherState_000199a0_20260605* journey = this;
    register short storm_distance = 0;
    short river_penalty = 0;
    short* river_slot = &river_penalty;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
    register int season_offset;
    short base_severity;
    int storm_region;
    register int storm_chance;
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

// Combines the two tail-order probes: load river_route_state before storing
// storm_distance_penalty, then keep the severity/code test ahead of the first
// river accumulator store.
void JourneyWeatherState_000199a0_20260605::
    OtAdvanceWeatherState_000199a0_20260605_TailLoadCompareBeforeStore()
{
    register JourneyWeatherState_000199a0_20260605* journey = this;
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

    {
        int river_route_state = journey->river_route_state;
        int river_decay;
        register short river_accum;

        journey->storm_distance_penalty = storm_distance;
        river_decay = (river_route_state * 97) / 100;
        river_accum = *river_slot;
        river_accum = (short)(river_accum + river_decay);

        if (journey->weather_severity > 2 || journey->weather_code == 4) {
            short transfer = 500;
            journey->river_route_state = river_accum;
            if (river_accum < 500) {
                transfer = river_accum;
            }
            journey->river_route_state = (short)(river_accum - transfer);
            journey->storm_distance_penalty =
                (short)(storm_distance + transfer / 10);
        } else {
            journey->river_route_state = river_accum;
        }
    }
}

// Reuses the dead weather-code local for the season-table offset. The original
// keeps that offset in ebx, so this probes whether avoiding a separate offset
// local changes VC4's allocation without changing the readable behavior.
void JourneyWeatherState_000199a0_20260605::
    OtAdvanceWeatherState_000199a0_20260605_ReuseWeatherAsSeasonOffset()
{
    register JourneyWeatherState_000199a0_20260605* journey = this;
    register short storm_distance = 0;
    short river_penalty = 0;
    short* river_slot = &river_penalty;
    short season = g_currentTrailStop_004199a0[3];
    short reroll_weather = (short)OtRandomBelow_RealCpp(2);
    int weather = journey->weather_code;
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

    weather = (int)season * 12;
    base_severity =
        g_weatherTable_004199a0[journey->hunt_region + weather];
    base_severity = (short)(base_severity + OtRandomBelow_RealCpp(40));

    journey->weather_severity = (short)(base_severity / 20);
    storm_region = journey->hunt_region;
    storm_chance =
        g_weatherTable_004199a0[0x48 + storm_region + weather];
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

#pragma optimize("", on)

#endif
