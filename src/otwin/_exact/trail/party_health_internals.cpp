// Party-health internals split out of semantic_10pct_functions.cpp during the
// per-subsystem repartition pass.
//
// Functions here compute the aggregate party-health pressure score, classify
// it into the HUD condition string ID, choose a random living party member,
// and consume daily food rations.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" short __cdecl OtComputePartyHealthScoreDependency_RealCpp();
extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotDependency_RealCpp(const void* party);
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);

#pragma pack(push, 1)
struct JourneyState_00424e30 {
    char reserved_000[0x50];
    short weather_variant;
    char reserved_052[2];
    short storm_distance_penalty;
    short river_route_state;
    char reserved_058[2];
    short route_stop_flags;
    char reserved_05c[0x34];
    short ration_level;
    short trail_pace;
    char reserved_094[2];
    short oxen_count;
    short ox_sick;
    short health_penalty_a;
    short health_penalty_b;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short food_from_plants;
    short food_from_hunting;
    char reserved_0a8[4];
    short trail_condition;
    char reserved_0ae[0x12];
    char party_member_names[5][15];
    char reserved_10b[1];
    short recovery_days[5];
    short member_state[5];
    char reserved_120[2];
    short delay_days;
    char reserved_124[0x16];
    short late_season_marker;
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" short __cdecl OtComputePartyHealthScoreDependency_RealCpp()
{
    return 0;
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotDependency_RealCpp(const void*)
{
    return 0;
}

extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void*,
    short,
    unsigned short)
{
    return 0;
}

// 004195c0
//
// Maps the computed party health score into the trail-HUD condition string ID.
extern "C" int __cdecl OtGetPartyHealthClassStringId_RealCpp()
{
    short score = OtComputePartyHealthScoreDependency_RealCpp();
    register int string_id = 0x90;

    if (score > 1000) {
        string_id = 0x91;
    }

    if (score > 2000) {
        ++string_id;
    }

    if (score > 3000) {
        ++string_id;
    }

    return string_id;
}

// 004195f0
//
// Builds a compact list of living party-member slots, excluding slot zero, and
// returns one random entry from that list.
extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlot_RealCpp(
    JourneyState_00424e30* journey)
{
    short living_slots[5];
    short count = 0;
    short slot = 1;

    living_slots[0] = 0;
    living_slots[1] = 0;
    living_slots[2] = 0;
    living_slots[3] = 0;
    living_slots[4] = 0;

    while (slot < 5) {
        if (journey->member_state[slot] != 0x0f) {
            living_slots[count] = slot;
            ++count;
        }
        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

// 00419b50
//
// Consumes daily food according to ration level and living party size, carrying
// fractional shortages back into the whole-food counter.
extern "C" void __fastcall OtConsumeDailyFood_RealCpp(JourneyState_00424e30* journey)
{
    short food_used = static_cast<short>(
        OtCountLivingPartyMembers_RealCpp(journey) * (3 - journey->ration_level));

    if (food_used >= 10 && journey->food_from_plants > 0) {
        journey->food_from_plants =
            static_cast<short>(journey->food_from_plants - 1);
        journey->food_from_hunting =
            static_cast<short>(journey->food_from_hunting + (1 - food_used));
    } else {
        journey->food_from_hunting =
            static_cast<short>(journey->food_from_hunting - food_used);
    }

    if (journey->food_from_hunting < 0) {
        journey->food_from_plants = static_cast<short>(
            journey->food_from_plants + journey->food_from_hunting);
        journey->food_from_hunting = 0;

        if (journey->food_from_plants < 0) {
            journey->food_from_plants = 0;
        }
    }
}

// 00419560
//
// Computes the aggregate party-health pressure score used by event selection
// and the HUD health-string classifier.
#if defined(OTWIN_ENABLE_STAGED_PARTY_HEALTH_FREE_FASTCALL)
#define OT_PARTY_HEALTH_SCORE_ENTRY OtComputePartyHealthScore_RealCpp
#else
#define OT_PARTY_HEALTH_SCORE_ENTRY OtComputePartyHealthScore_CandidateLayout
#endif

extern "C" int __fastcall OT_PARTY_HEALTH_SCORE_ENTRY(
    JourneyState_00424e30* journey)
{
    short scale = 20;
    short score = static_cast<short>(journey->health_penalty_b / scale);
    score = static_cast<short>(score + journey->wagon_wheels * scale);
    score = static_cast<short>(
        score + (journey->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + journey->wagon_axles * 35);
    score = static_cast<short>(journey->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + journey->food_from_plants);
    score = static_cast<short>(score + journey->food_from_hunting);
    return score;
}

#undef OT_PARTY_HEALTH_SCORE_ENTRY

#pragma optimize("", on)
