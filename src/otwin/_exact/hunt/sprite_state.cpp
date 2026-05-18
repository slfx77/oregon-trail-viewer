// Hunt sprite-state and grave-site detection helpers.
//
// Split out of semantic_30pct_functions.cpp during the per-subsystem
// repartition pass.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtAreGraveSitesEnabledDependency_RealCpp();

#pragma pack(push, 1)
struct GraveSiteMarker_00412220 {
    char reserved_00[2];
    short route_segment_id;
    short landmark_id;
    short mile_marker;
    char reserved_08[0x3c];
    int already_reported;
};

struct JourneyGraveSiteState_00412220 {
    char reserved_00[0x5e];
    short current_route_segment_index;
    short route_segment_ids[20];
    short previous_mile_marker;
    short current_mile_marker;
    char reserved_8c[2];
    short landmark_id;
};

struct HuntSpriteSlot_00412ea0 {
    char reserved_00[0x1e];
    short active;
};

struct HuntSpriteList_00412ea0 {
    char reserved_000[0x17c];
    HuntSpriteSlot_00412ea0* slots[20];

    void OtRemoveHuntSpriteSlot_RealCpp(int slot_index);
};
#pragma pack(pop)

extern "C" void* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __cdecl OtAreGraveSitesEnabledDependency_RealCpp()
{
    return 0;
}

// Checks whether the current travel step crosses the configured grave marker.
extern "C" int __fastcall OtShouldTriggerGraveSiteEvent_RealCpp(
    GraveSiteMarker_00412220* marker)
{
    if (OtAreGraveSitesEnabledDependency_RealCpp() == 0 ||
        marker->already_reported == 1) {
        return 0;
    }

    register short route_segment_id = 0;
    short route_segment_index;

    if ((route_segment_index =
            reinterpret_cast<JourneyGraveSiteState_00412220*>(
                g_journeyState)->current_route_segment_index) != route_segment_id) {
        route_segment_id =
            reinterpret_cast<JourneyGraveSiteState_00412220*>(
                g_journeyState)->route_segment_ids[route_segment_index - 1];
    }

    if (marker->route_segment_id == route_segment_id &&
        marker->landmark_id == reinterpret_cast<JourneyGraveSiteState_00412220*>(
            g_journeyState)->landmark_id &&
        marker->mile_marker <= reinterpret_cast<JourneyGraveSiteState_00412220*>(
            g_journeyState)->current_mile_marker &&
        reinterpret_cast<JourneyGraveSiteState_00412220*>(
            g_journeyState)->current_mile_marker -
            reinterpret_cast<JourneyGraveSiteState_00412220*>(
                g_journeyState)->previous_mile_marker <
            marker->mile_marker) {
        return 1;
    }

    return 0;
}

// 00412ea0
//
// Removes one active hunt sprite slot by compacting the slot pointer table and
// marking the removed sprite inactive.
void HuntSpriteList_00412ea0::OtRemoveHuntSpriteSlot_RealCpp(int slot_index)
{
    HuntSpriteSlot_00412ea0* removed = slots[slot_index];

    if (slot_index < 19) {
        int remaining = 19 - slot_index;
        slot_index += remaining;
        HuntSpriteSlot_00412ea0** slot = &slots[slot_index - remaining];
        do {
            slot[0] = slot[1];
            ++slot;
            --remaining;
        } while (remaining != 0);
    }

    slots[slot_index] = removed;
    removed->active = 0;
}

#pragma optimize("", on)
