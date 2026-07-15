// Product semantic WIPs for river-crossing loss and outcome resolution.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" short* __fastcall OtClearEventAdjustmentList_RealCpp(
    short* adjustments);
extern "C" int __fastcall OtHasEventAdjustmentEntries_RealCpp(
    const short* adjustments);
extern "C" void __cdecl OtQueuePartyDeathEventForMember_RealCpp(
    short member_index);
extern "C" void __cdecl OtApplyLossEventAdjustmentList_0041a660_ProductWip(
    short* adjustments);
extern "C" void __cdecl
OtRollRiverCrossingPartyCasualties_0040f1e0_RealCpp(
    short probability,
    short* loss_adjustments);

extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

#pragma comment(lib, "user32.lib")

extern "C" void* g_appInstance;
extern "C" void* g_journeyState;
extern "C" void* g_activeRouteDescriptor;
extern "C" short g_riverCrossingPromptMode_0040ec30;
extern "C" short g_riverCrossingChoice_0040ec30;
extern "C" short g_riverCrossingDialogResult_0040ec30;
extern "C" const char* g_trailEventPrimaryText;

#pragma pack(push, 1)
struct JourneyRiverOutcomeState_0040f000_ProductWip {
    char reserved_000[0x54];
    short river_condition;
    char reserved_056[0x40];
    short oxen_count;
    short oxen_sick;
    short clothing;
    short ammunition;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short food_from_plants;
    short food_from_hunting;
    char reserved_0a8[0x6e];
    short member_state[5];
};

struct RouteRiverOutcomeState_0040f270_ProductWip {
    short route_id;
    short route_stop_kind;
    short store_price_percent;
    short region_id;
    short river_difficulty;
    short base_width;
    short float_hazard;
};

struct EventAdjustmentListFormatter_0041a320 {
    short entries[13];

    short OtFormatEventAdjustmentList_0041a320_RealCpp(
        const char* person_event_text);
};

struct TrailEventTextRuntime_0041aac0_20260603 {
    void* first_argument;
    char* OtFormatGameMessageText_0001ac80_ProductWip(int string_id);
};
#pragma pack(pop)

extern "C" TrailEventTextRuntime_0041aac0_20260603
    g_trailEventRuntimeState;
#define g_trailEventPromptText \
    (reinterpret_cast<const char*>(&g_trailEventRuntimeState) + 0x6c)
#define g_trailEventFollowupText \
    (reinterpret_cast<const char*>(&g_trailEventRuntimeState) + 0x1fc)

#pragma data_seg(".otdat")
extern "C" __declspec(allocate(".otdat"))
short g_riverCrossingSceneMode_0040f270 = 0;
extern "C" __declspec(allocate(".otdat"))
short g_eventAdjustmentFormattedCount_0040f000_Product = 0;
extern "C" __declspec(allocate(".otdat"))
int g_riverResultPromptStringId = 0;
extern "C" __declspec(allocate(".otdat"))
const char* g_trailEventSecondaryText = 0;
#pragma data_seg()

extern "C" void __cdecl OtRollRiverCrossingOxLosses_0040f180_Product(
    short probability,
    short* loss_adjustment)
{
    JourneyRiverOutcomeState_0040f000_ProductWip* journey =
        static_cast<JourneyRiverOutcomeState_0040f000_ProductWip*>(
            g_journeyState);
    short roll_index = 0;

    if (journey->oxen_count > 0) {
        do {
            if (OtRandomBelow_RealCpp(100) < probability) {
                *loss_adjustment =
                    static_cast<short>(*loss_adjustment + 1);
                journey->oxen_sick = 0;
            }
            ++roll_index;
        } while (roll_index < journey->oxen_count);
    }
}

extern "C" int __cdecl
OtResolveRiverCrossingLossAdjustmentList_0040f000_ProductWip(
    short probability,
    short* loss_adjustments)
{
    JourneyRiverOutcomeState_0040f000_ProductWip* journey =
        static_cast<JourneyRiverOutcomeState_0040f000_ProductWip*>(
            g_journeyState);
    register int roll_probability = probability;
    char drowned_text[12];

    LoadStringA(g_appInstance, 0x3af, drowned_text, 10);

    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[1] = static_cast<short>(
            OtRandomBelow_RealCpp(journey->clothing + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[2] = static_cast<short>(
            OtRandomBelow_RealCpp(journey->ammunition + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[3] = static_cast<short>(
            OtRandomBelow_RealCpp(journey->wagon_wheels + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[4] = static_cast<short>(
            OtRandomBelow_RealCpp(journey->wagon_axles + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[5] = static_cast<short>(
            OtRandomBelow_RealCpp(journey->wagon_tongues + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[6] = static_cast<short>(OtRandomBelow_RealCpp(
            static_cast<short>(
                journey->food_from_plants + journey->food_from_hunting) +
            1));
    }

    OtApplyLossEventAdjustmentList_0041a660_ProductWip(loss_adjustments);
    g_eventAdjustmentFormattedCount_0040f000_Product =
        reinterpret_cast<EventAdjustmentListFormatter_0041a320*>(
            loss_adjustments)->OtFormatEventAdjustmentList_0041a320_RealCpp(
            drowned_text);

    for (short member_index = 8; member_index < 13; ++member_index) {
        if (loss_adjustments[member_index] != 0) {
            OtQueuePartyDeathEventForMember_RealCpp(
                static_cast<short>(member_index - 8));
        }
    }

    return OtHasEventAdjustmentEntries_RealCpp(loss_adjustments);
}

static short OtRiverRiskDepthTenths_0040f270()
{
    JourneyRiverOutcomeState_0040f000_ProductWip* journey =
        static_cast<JourneyRiverOutcomeState_0040f000_ProductWip*>(
            g_journeyState);
    RouteRiverOutcomeState_0040f270_ProductWip* route =
        static_cast<RouteRiverOutcomeState_0040f270_ProductWip*>(
            g_activeRouteDescriptor);
    return static_cast<short>(
        static_cast<short>((journey->river_condition * 2) / 10) +
        route->river_difficulty * 10);
}

#pragma code_seg(".otsem")
#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" short __cdecl OtResolveFordCrossingOutcome_0040f270_ProductWip()
{
    RouteRiverOutcomeState_0040f270_ProductWip* route =
        static_cast<RouteRiverOutcomeState_0040f270_ProductWip*>(
            g_activeRouteDescriptor);
    short adjustments[13];
    short message_id = 0x3f8;
    short river_risk;
    int divisor = g_riverCrossingPromptMode_0040ec30;

    OtClearEventAdjustmentList_RealCpp(adjustments);
    g_riverCrossingSceneMode_0040f270 = 0;
    if (divisor == 0) {
        divisor = 1;
    }

    river_risk = OtRiverRiskDepthTenths_0040f270();
    if (river_risk < 25) {
        if (route->route_id == 2) {
            if (OtRandomBelow_RealCpp(100) < 40 / divisor) {
                message_id = 0x3f9;
                g_riverCrossingDialogResult_0040ec30 = 1;
                g_riverCrossingSceneMode_0040f270 = 1;
            } else {
                message_id = 0x3fa;
            }
        } else if (route->route_id == 9 || route->route_id == 12) {
            message_id = 0x3fb;
            if (OtRandomBelow_RealCpp(100) < 16 / divisor) {
                message_id = 0x3fc;
                g_riverCrossingSceneMode_0040f270 = 3;
                if (OtResolveRiverCrossingLossAdjustmentList_0040f000_ProductWip(
                        static_cast<short>(OtRandomBelow_RealCpp(30) + 10),
                        adjustments) != 0) {
                    message_id = 0x3fd;
                }
            }
        }
    } else if (river_risk < 30) {
        g_riverCrossingDialogResult_0040ec30 = 1;
        message_id = 0x3fe;
    } else {
        OtRollRiverCrossingOxLosses_0040f180_Product(
            static_cast<short>((river_risk - 10) / divisor),
            &adjustments[0]);
        OtRollRiverCrossingPartyCasualties_0040f1e0_RealCpp(
            static_cast<short>((river_risk - 25) / divisor),
            adjustments);
        if (OtResolveRiverCrossingLossAdjustmentList_0040f000_ProductWip(
                static_cast<short>(river_risk / divisor),
                adjustments) != 0) {
            g_riverCrossingSceneMode_0040f270 = 2;
            message_id = 0x3ff;
        }
    }

    return message_id;
}

extern "C" short __cdecl OtResolveFloatCrossingOutcome_0040f4b0_ProductWip()
{
    JourneyRiverOutcomeState_0040f000_ProductWip* journey =
        static_cast<JourneyRiverOutcomeState_0040f000_ProductWip*>(
            g_journeyState);
    RouteRiverOutcomeState_0040f270_ProductWip* route =
        static_cast<RouteRiverOutcomeState_0040f270_ProductWip*>(
            g_activeRouteDescriptor);
    short adjustments[13];
    short message_id = 0x408;
    int divisor = g_riverCrossingPromptMode_0040ec30;

    if (divisor == 0) {
        divisor = 1;
    }
    g_riverCrossingSceneMode_0040f270 = 4;
    OtClearEventAdjustmentList_RealCpp(adjustments);

    if (OtRiverRiskDepthTenths_0040f270() > 24 &&
        OtRandomBelow_RealCpp(100) <
            static_cast<short>(
                ((journey->river_condition / 100 + route->float_hazard) * 5) /
                divisor)) {
        OtRollRiverCrossingPartyCasualties_0040f1e0_RealCpp(
            static_cast<short>(
                (OtRiverRiskDepthTenths_0040f270() * 2 - 60) /
                (divisor * 3)),
            adjustments);
        if (OtResolveRiverCrossingLossAdjustmentList_0040f000_ProductWip(
                static_cast<short>(
                    ((journey->river_condition / 100 + route->float_hazard) *
                         5 +
                     2) /
                    divisor),
                adjustments) != 0) {
            g_riverCrossingSceneMode_0040f270 = 5;
            message_id = 0x409;
        }
    }

    return message_id;
}

extern "C" short __cdecl OtResolveFerryCrossingOutcome_0040f650_ProductWip()
{
    JourneyRiverOutcomeState_0040f000_ProductWip* journey =
        static_cast<JourneyRiverOutcomeState_0040f000_ProductWip*>(
            g_journeyState);
    RouteRiverOutcomeState_0040f270_ProductWip* route =
        static_cast<RouteRiverOutcomeState_0040f270_ProductWip*>(
            g_activeRouteDescriptor);
    short adjustments[13];
    short message_id = 0x41b;
    short chance;
    short hazard = static_cast<short>(
        route->float_hazard + journey->river_condition / 100);

    g_riverCrossingSceneMode_0040f270 = 6;
    OtClearEventAdjustmentList_RealCpp(adjustments);
    if (hazard < 5) {
        chance = 0;
    } else if (hazard < 10) {
        chance = 5;
    } else {
        chance = 10;
    }

    if (OtRandomBelow_RealCpp(100) < chance) {
        OtRollRiverCrossingPartyCasualties_0040f1e0_RealCpp(
            20,
            adjustments);
        OtRollRiverCrossingOxLosses_0040f180_Product(
            50,
            &adjustments[0]);
        if (OtResolveRiverCrossingLossAdjustmentList_0040f000_ProductWip(
                80,
                adjustments) == 0) {
            message_id = 0x41d;
        } else {
            g_riverCrossingSceneMode_0040f270 = 7;
            message_id = 0x41c;
        }
    }

    return message_id;
}

extern "C" short __stdcall
OtFinalizeRiverCrossingChoice_0040f760_ProductWip(void*)
{
    int crossing_choice = g_riverCrossingChoice_0040ec30;
    int result_text_id = 0;

    g_riverCrossingDialogResult_0040ec30 = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    switch (crossing_choice) {
    case 100:
        result_text_id = OtResolveFordCrossingOutcome_0040f270_ProductWip();
        break;
    case 101:
        result_text_id = OtResolveFloatCrossingOutcome_0040f4b0_ProductWip();
        break;
    case 102:
        result_text_id = OtResolveFerryCrossingOutcome_0040f650_ProductWip();
        break;
    }

    if (result_text_id != 0) {
        g_trailEventRuntimeState.
            OtFormatGameMessageText_0001ac80_ProductWip(result_text_id);
    }

    g_trailEventPrimaryText = g_trailEventPromptText;
    g_trailEventSecondaryText = g_trailEventFollowupText;
    return g_riverCrossingDialogResult_0040ec30;
}

#pragma optimize("", on)
#pragma code_seg()
