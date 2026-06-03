// Source-shape probes for OtRollHuntTargetSpawnChance @ 0x004128c0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct HuntSpawnJourneyState_004128c0_Shape {
    char reserved_000[0x54];
    short money;
    char reserved_056[0x06];
    short current_mileage;
    char reserved_05e[0x2e];
    short previous_mileage;
    char reserved_08e[0xac];
    short hunt_region;
};

struct HuntSpawnTable_004128c0_Shape {
    char reserved_000[0x1a];
    short spawn_probabilities[0x100];
};
#pragma pack(pop)

extern "C" HuntSpawnJourneyState_004128c0_Shape* g_journeyState;
extern "C" HuntSpawnTable_004128c0_Shape* DAT_0043a094 = 0;
extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);

#define OT_HUNT_SPAWN_JOURNEY_VOLATILE \
    (*((HuntSpawnJourneyState_004128c0_Shape* volatile*)&g_journeyState))

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __stdcall OtRollHuntTargetSpawnChanceAlt1_004128c0_RealCpp(
    int target_type)
{
    short probability;
    int roll;
    int distance_delta;
    int distance_scale;
    int table_index_by_target[10];

    table_index_by_target[0] = 2;
    table_index_by_target[1] = 3;
    table_index_by_target[3] = 0;
    table_index_by_target[4] = 1;
    table_index_by_target[5] = 6;
    table_index_by_target[6] = 4;
    table_index_by_target[7] = 5;
    distance_scale = 10;
    table_index_by_target[2] = 10;
    table_index_by_target[9] = 9;
    table_index_by_target[8] = 7;

    probability = DAT_0043a094->spawn_probabilities[
        g_journeyState->hunt_region * 11 + table_index_by_target[target_type]];

    distance_delta =
        static_cast<int>(g_journeyState->current_mileage) -
        static_cast<int>(g_journeyState->previous_mileage);
    if (distance_delta < 20) {
        distance_scale = 1;
    } else if (distance_delta < 40) {
        distance_scale = 5;
    }

    if (probability != 5) {
        roll = OtRandomBelow_RealCpp(100);
        if (roll < static_cast<int>(probability) * distance_scale) {
            return 1;
        }
        return 0;
    }

    if (g_journeyState->money < 400) {
        return 0;
    }

    distance_scale <<= 2;
    roll = OtRandomBelow_RealCpp(100);
    if (roll < distance_scale) {
        return 1;
    }
    return 0;
}

extern "C" int __stdcall OtRollHuntTargetSpawnChanceAlt2_004128c0_RealCpp(
    int target_type)
{
    short probability;
    int distance_delta;
    int distance_scale;
    int table_index_by_target[10];

    table_index_by_target[0] = 2;
    table_index_by_target[1] = 3;
    table_index_by_target[3] = 0;
    table_index_by_target[4] = 1;
    table_index_by_target[5] = 6;
    table_index_by_target[6] = 4;
    table_index_by_target[7] = 5;
    distance_scale = 10;
    table_index_by_target[2] = 10;
    table_index_by_target[9] = 9;
    table_index_by_target[8] = 7;

    probability = DAT_0043a094->spawn_probabilities[
        g_journeyState->hunt_region * 11 + table_index_by_target[target_type]];

    distance_delta =
        static_cast<int>(g_journeyState->current_mileage) -
        static_cast<int>(g_journeyState->previous_mileage);
    if (distance_delta < 20) {
        distance_scale = 1;
    } else if (distance_delta < 40) {
        distance_scale = 5;
    }

    if (probability != 5) {
        return OtRandomBelow_RealCpp(100) <
            static_cast<int>(probability) * distance_scale;
    }
    if (g_journeyState->money < 400) {
        return 0;
    }
    return OtRandomBelow_RealCpp(100) < distance_scale * 4;
}

extern "C" int __stdcall OtRollHuntTargetSpawnChanceAlt3_004128c0_RealCpp(
    int target_type)
{
    short probability;
    int result;
    int roll;
    int distance_delta;
    int distance_scale;
    int table_index_by_target[10];

    table_index_by_target[0] = 2;
    table_index_by_target[1] = 3;
    table_index_by_target[3] = 0;
    table_index_by_target[4] = 1;
    table_index_by_target[5] = 6;
    table_index_by_target[6] = 4;
    table_index_by_target[7] = 5;
    distance_scale = 10;
    table_index_by_target[2] = 10;
    table_index_by_target[9] = 9;
    table_index_by_target[8] = 7;

    probability = DAT_0043a094->spawn_probabilities[
        g_journeyState->hunt_region * 11 + table_index_by_target[target_type]];

    distance_delta =
        static_cast<int>(g_journeyState->current_mileage) -
        static_cast<int>(g_journeyState->previous_mileage);
    if (distance_delta < 20) {
        distance_scale = 1;
    } else if (distance_delta < 40) {
        distance_scale = 5;
    }

    if (probability == 5) {
        if (g_journeyState->money < 400) {
            result = 0;
        } else {
            distance_scale <<= 2;
            roll = OtRandomBelow_RealCpp(100);
            result = 1;
            if (distance_scale <= roll) {
                return 0;
            }
        }
    } else {
        roll = OtRandomBelow_RealCpp(100);
        result = 1;
        if (static_cast<int>(probability) * distance_scale <= roll) {
            return 0;
        }
    }
    return result;
}

extern "C" int __stdcall OtRollHuntTargetSpawnChanceAlt4_004128c0_RealCpp(
    int target_type)
{
    HuntSpawnJourneyState_004128c0_Shape* journey;
    short probability;
    int result;
    int roll;
    int distance_delta;
    int distance_scale;
    int table_index_by_target[10];

    table_index_by_target[0] = 2;
    table_index_by_target[1] = 3;
    table_index_by_target[3] = 0;
    table_index_by_target[4] = 1;
    table_index_by_target[5] = 6;
    table_index_by_target[6] = 4;
    table_index_by_target[7] = 5;
    distance_scale = 10;
    table_index_by_target[2] = 10;
    table_index_by_target[9] = 9;
    table_index_by_target[8] = 7;

    probability = DAT_0043a094->spawn_probabilities[
        g_journeyState->hunt_region * 11 + table_index_by_target[target_type]];

    journey = OT_HUNT_SPAWN_JOURNEY_VOLATILE;
    distance_delta =
        static_cast<int>(journey->current_mileage) -
        static_cast<int>(journey->previous_mileage);
    if (distance_delta < 20) {
        distance_scale = 1;
    } else if (distance_delta < 40) {
        distance_scale = 5;
    }

    if (probability == 5) {
        journey = OT_HUNT_SPAWN_JOURNEY_VOLATILE;
        if (journey->money < 400) {
            result = 0;
        } else {
            distance_scale <<= 2;
            roll = OtRandomBelow_RealCpp(100);
            result = 1;
            if (distance_scale <= roll) {
                return 0;
            }
        }
    } else {
        roll = OtRandomBelow_RealCpp(100);
        result = 1;
        if (static_cast<int>(probability) * distance_scale <= roll) {
            return 0;
        }
    }
    return result;
}

extern "C" int __stdcall OtRollHuntTargetSpawnChanceAlt5_004128c0_RealCpp(
    int target_type)
{
    HuntSpawnJourneyState_004128c0_Shape* journey;
    short probability;
    int result;
    int roll;
    int distance_delta;
    int distance_scale;
    int table_index_by_target[10];

    table_index_by_target[0] = 2;
    table_index_by_target[1] = 3;
    table_index_by_target[3] = 0;
    table_index_by_target[4] = 1;
    table_index_by_target[5] = 6;
    table_index_by_target[6] = 4;
    table_index_by_target[7] = 5;
    distance_scale = 10;
    table_index_by_target[2] = 10;
    table_index_by_target[8] = 7;
    table_index_by_target[9] = 9;

    probability = DAT_0043a094->spawn_probabilities[
        g_journeyState->hunt_region * 11 + table_index_by_target[target_type]];

    journey = OT_HUNT_SPAWN_JOURNEY_VOLATILE;
    distance_delta =
        static_cast<int>(journey->current_mileage) -
        static_cast<int>(journey->previous_mileage);
    if (distance_delta < 20) {
        distance_scale = 1;
    } else if (distance_delta < 40) {
        distance_scale = 5;
    }

    if (probability == 5) {
        journey = OT_HUNT_SPAWN_JOURNEY_VOLATILE;
        if (journey->money < 400) {
            result = 0;
        } else {
            distance_scale <<= 2;
            roll = OtRandomBelow_RealCpp(100);
            result = 1;
            if (distance_scale <= roll) {
                return 0;
            }
        }
    } else {
        roll = OtRandomBelow_RealCpp(100);
        result = 1;
        if (static_cast<int>(probability) * distance_scale <= roll) {
            return 0;
        }
    }
    return result;
}

extern "C" int __stdcall OtRollHuntTargetSpawnChanceAlt6_004128c0_RealCpp(
    int target_type)
{
    HuntSpawnJourneyState_004128c0_Shape* journey;
    short probability;
    int roll;
    int distance_delta;
    int distance_scale;
    int table_index_by_target[10];

    table_index_by_target[0] = 2;
    table_index_by_target[1] = 3;
    table_index_by_target[3] = 0;
    table_index_by_target[4] = 1;
    table_index_by_target[5] = 6;
    table_index_by_target[6] = 4;
    table_index_by_target[7] = 5;
    distance_scale = 10;
    table_index_by_target[2] = 10;
    table_index_by_target[8] = 7;
    table_index_by_target[9] = 9;

    probability = DAT_0043a094->spawn_probabilities[
        g_journeyState->hunt_region * 11 + table_index_by_target[target_type]];

    journey = OT_HUNT_SPAWN_JOURNEY_VOLATILE;
    distance_delta =
        static_cast<int>(journey->current_mileage) -
        static_cast<int>(journey->previous_mileage);
    if (distance_delta < 20) {
        distance_scale = 1;
    } else if (distance_delta < 40) {
        distance_scale = 5;
    }

    if (probability != 5) {
        roll = OtRandomBelow_RealCpp(100);
        if (roll < static_cast<int>(probability) * distance_scale) {
            return 1;
        }
        return 0;
    }

    journey = OT_HUNT_SPAWN_JOURNEY_VOLATILE;
    if (journey->money >= 400) {
        distance_scale <<= 2;
        roll = OtRandomBelow_RealCpp(100);
        if (roll < distance_scale) {
            return 1;
        }
        return 0;
    }
    return 0;
}

extern "C" int __stdcall OtRollHuntTargetSpawnChanceAlt7_004128c0_RealCpp(
    int target_type)
{
    HuntSpawnJourneyState_004128c0_Shape* journey;
    short probability;
    int distance_delta;
    int distance_scale;
    int table_index_by_target[10];

    table_index_by_target[0] = 2;
    table_index_by_target[1] = 3;
    table_index_by_target[3] = 0;
    table_index_by_target[4] = 1;
    table_index_by_target[5] = 6;
    table_index_by_target[6] = 4;
    table_index_by_target[7] = 5;
    distance_scale = 10;
    table_index_by_target[2] = 10;
    table_index_by_target[8] = 7;
    table_index_by_target[9] = 9;

    probability = DAT_0043a094->spawn_probabilities[
        g_journeyState->hunt_region * 11 + table_index_by_target[target_type]];

    journey = OT_HUNT_SPAWN_JOURNEY_VOLATILE;
    distance_delta =
        static_cast<int>(journey->current_mileage) -
        static_cast<int>(journey->previous_mileage);
    if (distance_delta < 20) {
        distance_scale = 1;
    } else if (distance_delta < 40) {
        distance_scale = 5;
    }

    if (probability != 5) {
        return OtRandomBelow_RealCpp(100) <
            static_cast<int>(probability) * distance_scale;
    }

    journey = OT_HUNT_SPAWN_JOURNEY_VOLATILE;
    if (journey->money >= 400) {
        distance_scale <<= 2;
        return OtRandomBelow_RealCpp(100) < distance_scale;
    }
    return 0;
}

#undef OT_HUNT_SPAWN_JOURNEY_VOLATILE

#pragma optimize("", on)
