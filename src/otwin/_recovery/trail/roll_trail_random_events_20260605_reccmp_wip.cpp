// Reccmp-guided semantic WIP for OtRollTrailRandomEvents @ 0x00418d50.
//
// Default-disabled: the manifest still uses _OtRollTrailRandomEvents_00018d50_Wip
// from the root WIP scaffold until this source is byte-close enough to promote.

#ifndef OTWIN_ENABLE_ROLL_TRAIL_RANDOM_EVENTS_20260605_RECCMP_WIP
#define OTWIN_ENABLE_ROLL_TRAIL_RANDOM_EVENTS_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_ROLL_TRAIL_RANDOM_EVENTS_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" void __cdecl OtTriggerTrailEventById_RealCpp(short event_id);
extern "C" void __cdecl OtTriggerRandomBrokenWagonPartEvent_RealCpp();

#pragma pack(push, 1)
struct JourneyRandomEventState_00018d50_20260605 {
    char reserved_000[0x50];
    short weather_code;
    short weather_severity;
    short storm_distance_penalty;
    short river_route_state;
    char reserved_058[0x02];
    short route_stop_flags;
    char reserved_05c[0x2c];
    short daily_miles_available;
    short miles_remaining_in_step;
    char reserved_08c[0x02];
    short terrain_type;
    char reserved_090[0x02];
    short pace;
    short delay_days;
    short oxen_count;
    short oxen_sick;
    short clothing;
    short bullets;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short food_from_plants;
    short food_from_hunting;
    char reserved_0a8[0x16];
    short party_condition_score;
    char reserved_0c0[0x7a];
    short hunt_region;
};

struct RouteStop_00018d50_20260605 {
    short route_id;
    short route_kind;
};

struct TrailSupplyCounterSlot_00018d50_20260605 {
    char reserved_00[8];
    short count;
};

#pragma pack(pop)

extern "C" JourneyRandomEventState_00018d50_20260605* g_journeyState;
extern "C" RouteStop_00018d50_20260605* DAT_0043a094;
extern "C" int __fastcall OtComputePartyHealthScore_RealCpp(
    JourneyRandomEventState_00018d50_20260605* state);

static TrailSupplyCounterSlot_00018d50_20260605
    s_zeroSupplyCounter_00018d50_20260605 = {{0}, 0};

extern "C" TrailSupplyCounterSlot_00018d50_20260605* DAT_0043b5d4 =
    &s_zeroSupplyCounter_00018d50_20260605;
extern "C" TrailSupplyCounterSlot_00018d50_20260605* DAT_0043b5d8 =
    &s_zeroSupplyCounter_00018d50_20260605;
extern "C" TrailSupplyCounterSlot_00018d50_20260605* DAT_0043b5e8 =
    &s_zeroSupplyCounter_00018d50_20260605;
extern "C" TrailSupplyCounterSlot_00018d50_20260605* DAT_0043b5ec =
    &s_zeroSupplyCounter_00018d50_20260605;

#pragma optimize("s", off)
#pragma optimize("t", on)

// Daily travel random-event coordinator. It evaluates the current route,
// weather, food, wagon, and party-condition state and queues zero or more
// trail-event descriptors by id.
extern "C" void __cdecl
OtRollTrailRandomEvents_00018d50_20260605_ReccmpWip()
{
    register JourneyRandomEventState_00018d50_20260605* journey =
        g_journeyState;
    int roll;
    int selected_event;
    short weather_code;
    short weather_severity;
    int blocked_by_active_stop;
    int has_weather_blocker;
    int wagon_event_already_queued = 0;
    int terrain_before_desert = journey->terrain_type < 12;
    short party_health_score;
    int wagon_chance;

    if (journey->river_route_state > 3000) {
        OtTriggerTrailEventById_RealCpp(0x1d);
    }

    if (journey->weather_severity > 2) {
        if (OtRandomBelow_RealCpp(1000) < 7) {
            OtTriggerTrailEventById_RealCpp(0x1c);
        }
        if (OtRandomBelow_RealCpp(1000) < 100) {
            OtTriggerTrailEventById_RealCpp(0x1e);
        }
    }

    if ((short)(journey->food_from_plants + journey->food_from_hunting) == 0) {
        if (OtRandomBelow_RealCpp(1000) < 50) {
            OtTriggerTrailEventById_RealCpp(0x16);
        }
    }

    if ((journey->miles_remaining_in_step > 0 || DAT_0043a094->route_kind != 2) &&
        journey->hunt_region > 3 && journey->hunt_region < 9) {
        if (OtRandomBelow_RealCpp(1000) < 40) {
            OtTriggerTrailEventById_RealCpp(8);
        }
    }

    blocked_by_active_stop = 0;
    if (journey->delay_days > 0 || journey->route_stop_flags != 0) {
        blocked_by_active_stop = 1;
    }

    weather_code = journey->weather_code;
    weather_severity = journey->weather_severity;
    if ((weather_code >= 4 && weather_code <= 9) ||
        weather_severity == 0 ||
        weather_severity == 1) {
        if (OtRandomBelow_RealCpp(1000) < 150 && !blocked_by_active_stop) {
            if (journey->storm_distance_penalty < 5 &&
                journey->river_route_state == 0 &&
                journey->terrain_type > 3 &&
                journey->terrain_type < 13) {
                OtTriggerTrailEventById_RealCpp(6);
            } else {
                if (weather_severity == 0 || weather_severity == 1) {
                    OtTriggerTrailEventById_RealCpp(5);
                }
                if (weather_severity == 4 || weather_severity == 5) {
                    OtTriggerTrailEventById_RealCpp(0x0b);
                }
            }
        }
    }

    has_weather_blocker = 0;
    if (DAT_0043b5d8->count != 0 ||
        DAT_0043b5d4->count != 0 ||
        DAT_0043b5ec->count != 0) {
        has_weather_blocker = 1;
    }

    if (!has_weather_blocker && !blocked_by_active_stop) {
        if (OtRandomBelow_RealCpp(1000) < 60) {
            if (weather_severity < 5 && terrain_before_desert) {
                OtTriggerTrailEventById_RealCpp(7);
            }
            if (weather_severity == 5 && !terrain_before_desert) {
                OtTriggerTrailEventById_RealCpp(0x14);
            }
        }
    }

    if (OtRandomBelow_RealCpp(1000) < 20) {
        if (OtRandomBelow_RealCpp(1000) < 500) {
            selected_event = 0x19;
        } else {
            selected_event = 0x1f;
        }
        OtTriggerTrailEventById_RealCpp((short)selected_event);
    }

    if (!terrain_before_desert) {
        if (OtRandomBelow_RealCpp(1000) < 50) {
            if (OtRandomBelow_RealCpp(1000) < 500) {
                selected_event = 0x1b;
            } else {
                selected_event = 0x15;
            }
            OtTriggerTrailEventById_RealCpp((short)selected_event);
        }
    }

    roll = OtRandomBelow_RealCpp(1000);
    if (roll < (terrain_before_desert ? 40 : 70)) {
        roll = OtRandomBelow_RealCpp(3);
        if (roll == 0) {
            if (OtRandomBelow_RealCpp(1000) < 500) {
                OtTriggerTrailEventById_RealCpp(0x0f);
            } else {
                OtTriggerTrailEventById_RealCpp(0x10);
            }
        } else if (roll == 1) {
            OtTriggerTrailEventById_RealCpp(0x0a);
        } else if (roll == 2) {
            wagon_event_already_queued = 1;
            OtTriggerRandomBrokenWagonPartEvent_RealCpp();
        }
    }

    party_health_score = (short)OtComputePartyHealthScore_RealCpp(journey);
    if (party_health_score > 2750) {
        wagon_chance = (((int)party_health_score * 4 - 11000) * 125) / 1580;
        if (wagon_chance > 500) {
            wagon_chance = 500;
        }

        if (!wagon_event_already_queued) {
            if (OtRandomBelow_RealCpp(1000) < (short)wagon_chance) {
                OtTriggerRandomBrokenWagonPartEvent_RealCpp();
            }
        }
        if (DAT_0043b5e8->count == 0) {
            if (OtRandomBelow_RealCpp(1000) < (short)wagon_chance) {
                OtTriggerTrailEventById_RealCpp(0x0a);
            }
        }
    }

    if (OtRandomBelow_RealCpp(1000) < 10) {
        roll = OtRandomBelow_RealCpp(3);
        if (roll == 0) {
            OtTriggerTrailEventById_RealCpp(0x18);
        } else if (roll == 1) {
            OtTriggerTrailEventById_RealCpp(0x17);
        } else if (roll == 2) {
            OtTriggerTrailEventById_RealCpp(0x20);
        }
    }

    if (OtRandomBelow_RealCpp(1000) < 10) {
        if (OtRandomBelow_RealCpp(1000) < 500) {
            selected_event = 0x0d;
        } else {
            selected_event = 0x21;
        }
        OtTriggerTrailEventById_RealCpp((short)selected_event);
    }

    if (journey->storm_distance_penalty < 11) {
        if (OtRandomBelow_RealCpp(1000) < 500) {
            if (OtRandomBelow_RealCpp(1000) < 400) {
                selected_event = 0x1a;
            } else if (OtRandomBelow_RealCpp(1000) < 400) {
                selected_event = 9;
            } else {
                selected_event = 0x0e;
            }
            OtTriggerTrailEventById_RealCpp((short)selected_event);
        }
    }

    if (journey->miles_remaining_in_step > 0 || DAT_0043a094->route_kind != 2) {
        short sickness_chance =
            (short)(journey->party_condition_score / 15 + 1);
        if (OtRandomBelow_RealCpp(60) < sickness_chance) {
            OtTriggerTrailEventById_RealCpp(0x22);
        }
    }
}

#pragma optimize("", on)

#endif
