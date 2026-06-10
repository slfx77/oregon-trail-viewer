// Isolated recovery probes for OtResolveBrokenSupplyEvent.
//
// Disabled by default so ordinary candidate builds do not expose these symbols
// or perturb the accepted manifest target.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260605_WIP
#define OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260605_WIP 0
#endif

#if OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260605_WIP

#pragma pack(push, 1)
struct JourneyState_00417190_20260605 {
    char reserved_000[0x5a];
    unsigned short route_stop_flags;
    char reserved_05c[0x50];
    short river_crossing_type;

    short OtCountLivingPartyMembersDependency_20260605();
};

struct TrailEventDialogState_00417190_20260605 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_20260605();
    void OtAddTrailDelayDaysDependency_20260605(short days);
};

struct TrailEventTextRuntime_00417190_20260605 {
    void OtFormatGameMessageTextDependency_20260605(int string_id);
};
#pragma pack(pop)

extern "C" JourneyState_00417190_20260605* g_journeyState;
extern "C" TrailEventTextRuntime_00417190_20260605 g_trailEventRuntimeState;
extern "C" short g_trailEventChoice_00417190;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260605_A_Wip(
    TrailEventDialogState_00417190_20260605* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;

    ((TrailEventDialogState_00417190_20260605*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260605();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        ((TrailEventDialogState_00417190_20260605*)event_address)->
            OtAddTrailDelayDaysDependency_20260605(1);
        result_text_id = 0;
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    if (OtRandomBelow_RealCpp(100) < repair_probability) {
        supply_count = supply_count;
        result_text_id = 0x303;
    } else if (supply_count != 0) {
        --supply_count;
        result_text_id += 0x304;
    } else {
        result_text_id += 0x305;
        g_journeyState->route_stop_flags =
            (unsigned short)(g_journeyState->route_stop_flags | shortage_flag);
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260605_B_Wip(
    TrailEventDialogState_00417190_20260605* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;
    register short repair_probability;

    ((TrailEventDialogState_00417190_20260605*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260605();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        ((TrailEventDialogState_00417190_20260605*)event_address)->
            OtAddTrailDelayDaysDependency_20260605(1);
        result_text_id = 0;
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    if (OtRandomBelow_RealCpp(100) < repair_probability) {
        supply_count = supply_count;
        result_text_id = 0x303;
    } else if (supply_count != 0) {
        --supply_count;
        result_text_id += 0x304;
    } else {
        result_text_id += 0x305;
        g_journeyState->route_stop_flags =
            (unsigned short)(g_journeyState->route_stop_flags | shortage_flag);
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260605_C_Wip(
    TrailEventDialogState_00417190_20260605* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register short repair_probability;
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;

    ((TrailEventDialogState_00417190_20260605*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260605();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        ((TrailEventDialogState_00417190_20260605*)event_address)->
            OtAddTrailDelayDaysDependency_20260605(1);
        result_text_id = 0;
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    if (OtRandomBelow_RealCpp(100) < repair_probability) {
        supply_count = supply_count;
        result_text_id = 0x303;
    } else if (supply_count != 0) {
        --supply_count;
        result_text_id += 0x304;
    } else {
        result_text_id += 0x305;
        g_journeyState->route_stop_flags =
            (unsigned short)(g_journeyState->route_stop_flags | shortage_flag);
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260605_D_Wip(
    TrailEventDialogState_00417190_20260605* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address;
    register short* message_count;
    register short repair_probability;
    register int result_text_id;

    event_address = (int)dialog;
    result_text_id = 3;

    ((TrailEventDialogState_00417190_20260605*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260605();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        ((TrailEventDialogState_00417190_20260605*)event_address)->
            OtAddTrailDelayDaysDependency_20260605(1);
        result_text_id = 0;
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    if (OtRandomBelow_RealCpp(100) < repair_probability) {
        supply_count = supply_count;
        result_text_id = 0x303;
    } else if (supply_count != 0) {
        --supply_count;
        result_text_id += 0x304;
    } else {
        result_text_id += 0x305;
        g_journeyState->route_stop_flags =
            (unsigned short)(g_journeyState->route_stop_flags | shortage_flag);
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260605_E_Wip(
    TrailEventDialogState_00417190_20260605* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register TrailEventDialogState_00417190_20260605* event = dialog;
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;

    event->OtPrimeActiveTrailEventContextDependency_20260605();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0) {
        goto show_initial_message;
    }
    message_count = &event->message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count = &event->message_count;
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        event->OtAddTrailDelayDaysDependency_20260605(1);
        result_text_id = 0;
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    if (OtRandomBelow_RealCpp(100) < repair_probability) {
        supply_count = supply_count;
        result_text_id = 0x303;
    } else if (supply_count != 0) {
        --supply_count;
        result_text_id += 0x304;
    } else {
        result_text_id += 0x305;
        g_journeyState->route_stop_flags =
            (unsigned short)(g_journeyState->route_stop_flags | shortage_flag);
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260605_F_Wip(
    TrailEventDialogState_00417190_20260605* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    int result_text_id = 3;
    register short repair_probability;

    ((TrailEventDialogState_00417190_20260605*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260605();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        ((TrailEventDialogState_00417190_20260605*)event_address)->
            OtAddTrailDelayDaysDependency_20260605(1);
        result_text_id = 0;
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    if (OtRandomBelow_RealCpp(100) < repair_probability) {
        supply_count = supply_count;
        result_text_id = 0x303;
    } else if (supply_count != 0) {
        --supply_count;
        result_text_id += 0x304;
    } else {
        result_text_id += 0x305;
        g_journeyState->route_stop_flags =
            (unsigned short)(g_journeyState->route_stop_flags | shortage_flag);
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260605_G_Wip(
    TrailEventDialogState_00417190_20260605* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    register short repair_probability;
    register int result_text_id = 3;

    ((TrailEventDialogState_00417190_20260605*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260605();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        ((TrailEventDialogState_00417190_20260605*)event_address)->
            OtAddTrailDelayDaysDependency_20260605(1);
        result_text_id = 0;
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    if (OtRandomBelow_RealCpp(100) < repair_probability) {
        supply_count = supply_count;
        result_text_id = 0x303;
    } else if (supply_count != 0) {
        --supply_count;
        result_text_id += 0x304;
    } else {
        result_text_id += 0x305;
        g_journeyState->route_stop_flags =
            (unsigned short)(g_journeyState->route_stop_flags | shortage_flag);
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

#pragma optimize("", on)
#pragma optimize("s", on)
#pragma optimize("t", on)

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260605_H_Wip(
    TrailEventDialogState_00417190_20260605* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;

    ((TrailEventDialogState_00417190_20260605*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260605();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260605*)event_address)->
            message_count;
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        ((TrailEventDialogState_00417190_20260605*)event_address)->
            OtAddTrailDelayDaysDependency_20260605(1);
        result_text_id = 0;
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    if (OtRandomBelow_RealCpp(100) < repair_probability) {
        supply_count = supply_count;
        result_text_id = 0x303;
    } else if (supply_count != 0) {
        --supply_count;
        result_text_id += 0x304;
    } else {
        result_text_id += 0x305;
        g_journeyState->route_stop_flags =
            (unsigned short)(g_journeyState->route_stop_flags | shortage_flag);
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260605(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260605() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

void TrailEventDialogState_00417190_20260605::
    OtPrimeActiveTrailEventContextDependency_20260605()
{
}

void TrailEventDialogState_00417190_20260605::
    OtAddTrailDelayDaysDependency_20260605(short)
{
}

void TrailEventTextRuntime_00417190_20260605::
    OtFormatGameMessageTextDependency_20260605(int)
{
}

short JourneyState_00417190_20260605::
    OtCountLivingPartyMembersDependency_20260605()
{
    return 1;
}

#pragma optimize("", on)

#endif
