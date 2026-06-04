// Isolated readable WIP for FUN_0041a960 / OtMessagePronounLookup @ 0x0041a960.
//
// Default-disabled so ordinary match-candidate builds keep using the manifest's
// current root-scaffold symbol. Enable only for focused byte-shaping:
// /DOTWIN_ENABLE_MESSAGE_PRONOUN_LOOKUP_20260604_WIP

#if defined(OTWIN_ENABLE_MESSAGE_PRONOUN_LOOKUP_20260604_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyInventoryLimits_0041a960 {
    char reserved_000[0x96];
    short oxen_count;                   // +0x96, cap 20
    short reserved_098;
    short clothing_count;               // +0x9a, cap 50
    short ammunition_count;             // +0x9c, cap 2000
    short wagon_wheels;                 // +0x9e, cap 3
    short wagon_axles;                  // +0xa0, cap 3
    short wagon_tongues;                // +0xa2, cap 3
    short food_from_hunting;            // +0xa4
    short food_from_plants;             // +0xa6, combined food cap 2000
};
#pragma pack(pop)

#if defined(OTWIN_MESSAGE_PRONOUN_LOOKUP_20260604_DEFINE_GLOBALS)
extern "C" JourneyInventoryLimits_0041a960* g_journeyState = 0;
#else
extern "C" JourneyInventoryLimits_0041a960* g_journeyState;
#endif

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __stdcall OtMessagePronounLookup_0001a960_StdcallWip(
    short inventory_kind,
    short added_count)
{
    switch (inventory_kind) {
    case 0:
        return g_journeyState->oxen_count + added_count > 20;
    case 1:
        return g_journeyState->clothing_count + added_count > 50;
    case 2:
        return g_journeyState->ammunition_count + added_count > 2000;
    case 3:
        return g_journeyState->wagon_wheels + added_count > 3;
    case 4:
        return g_journeyState->wagon_axles + added_count > 3;
    case 5:
        return g_journeyState->wagon_tongues + added_count > 3;
    case 6:
        return static_cast<short>(
                   g_journeyState->food_from_hunting +
                   g_journeyState->food_from_plants) +
               added_count > 2000;
    default:
        return 0;
    }
}

extern "C" int __stdcall OtMessagePronounLookup_0001a960_LocalWip(
    short inventory_kind,
    short added_count)
{
    JourneyInventoryLimits_0041a960* journey = g_journeyState;

    switch (inventory_kind) {
    case 0:
        return journey->oxen_count + added_count > 20;
    case 1:
        return journey->clothing_count + added_count > 50;
    case 2:
        return journey->ammunition_count + added_count > 2000;
    case 3:
        return journey->wagon_wheels + added_count > 3;
    case 4:
        return journey->wagon_axles + added_count > 3;
    case 5:
        return journey->wagon_tongues + added_count > 3;
    case 6:
        return static_cast<short>(
                   journey->food_from_hunting +
                   journey->food_from_plants) +
               added_count > 2000;
    default:
        return 0;
    }
}

extern "C" int __stdcall OtMessagePronounLookup_0001a960_BranchWip(
    short inventory_kind,
    short added_count)
{
    switch (inventory_kind) {
    case 0:
        if (g_journeyState->oxen_count + added_count > 20) {
            return 1;
        }
        break;
    case 1:
        if (g_journeyState->clothing_count + added_count > 50) {
            return 1;
        }
        break;
    case 2:
        if (g_journeyState->ammunition_count + added_count > 2000) {
            return 1;
        }
        break;
    case 3:
        if (g_journeyState->wagon_wheels + added_count > 3) {
            return 1;
        }
        break;
    case 4:
        if (g_journeyState->wagon_axles + added_count > 3) {
            return 1;
        }
        break;
    case 5:
        if (g_journeyState->wagon_tongues + added_count > 3) {
            return 1;
        }
        break;
    case 6:
        if (static_cast<short>(
                g_journeyState->food_from_hunting +
                g_journeyState->food_from_plants) +
            added_count > 2000) {
            return 1;
        }
        break;
    }

    return 0;
}

#pragma optimize("", on)

#endif
