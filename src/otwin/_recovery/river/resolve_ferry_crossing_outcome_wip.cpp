// Focused semantic candidate for OtResolveFerryCrossingOutcome @ 0x0040f650.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" short* __fastcall OtClearEventAdjustmentList_RealCpp(
    short* adjustments);
extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" void __cdecl OtRollRiverCrossingPartyCasualties_0040f1e0_RealCpp(
    short probability,
    short* loss_adjustments);
extern "C" void __cdecl OtRollRiverCrossingOxLosses_RealCpp(
    short probability,
    short* loss_adjustment);
extern "C" int __cdecl
    OtResolveRiverCrossingLossAdjustmentList_0000f000_Exact_RealCpp(
        short probability,
        short* loss_adjustments);

#pragma pack(push, 1)
struct FerryOutcomeJourneyState_0040f650 {
    char reserved_000[0x54];
    short river_depth;
};

struct FerryRouteState_0040f650 {
    char reserved_00[0x0c];
    short ferry_factor;
};

struct FerryEventAdjustmentList_0040f650 {
    short entries[13];

    FerryEventAdjustmentList_0040f650();
};
#pragma pack(pop)

extern "C" FerryOutcomeJourneyState_0040f650* g_journeyState;
extern "C" FerryRouteState_0040f650* g_riverRouteState_0040f650 = 0;
extern "C" volatile short g_riverCrossingSceneMode_0040f650 = 0;

FerryEventAdjustmentList_0040f650::FerryEventAdjustmentList_0040f650()
{
    OtClearEventAdjustmentList_RealCpp(entries);
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Chooses the ferry outcome text and rolls the loss adjustment list when the
// ferry trouble roll succeeds.
extern "C" short __cdecl OtResolveFerryCrossingOutcome_0000f650_Wip()
{
    int result_text_id = 0x41b;
    short danger_score;
    FerryEventAdjustmentList_0040f650* adjustment_list;

    g_riverCrossingSceneMode_0040f650 = 6;
    danger_score =
        static_cast<short>(g_riverRouteState_0040f650->ferry_factor +
                           g_journeyState->river_depth / 100);
    adjustment_list = new FerryEventAdjustmentList_0040f650;

    if (danger_score < 5) {
        danger_score = 0;
    } else {
        if (danger_score < 10) {
            danger_score = 5;
        } else {
            danger_score = 10;
        }
    }

    if (OtRandomBelow_RealCpp(100) < danger_score) {
        OtRollRiverCrossingPartyCasualties_0040f1e0_RealCpp(
            20,
            adjustment_list->entries);
        OtRollRiverCrossingOxLosses_RealCpp(50, adjustment_list->entries);

        if (OtResolveRiverCrossingLossAdjustmentList_0000f000_Exact_RealCpp(
                80,
                adjustment_list->entries) != 0) {
            g_riverCrossingSceneMode_0040f650 = 7;
            result_text_id = 0x41c;
        } else {
            result_text_id = 0x41d;
        }
    }

    delete adjustment_list;
    return static_cast<short>(result_text_id);
}

#pragma optimize("", on)
