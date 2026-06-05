// Isolated recovery probes for OtResolveBrokenSupplyEvent.
//
// Disabled by default so ordinary candidate builds do not expose these symbols
// or perturb the accepted manifest target.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP
#define OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP 0
#endif

#if OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP

#pragma pack(push, 1)
struct JourneyState_00417190_20260603 {
    char reserved_000[0x5a];
    unsigned short route_stop_flags;
    char reserved_05c[0x50];
    short river_crossing_type;

    short OtCountLivingPartyMembersDependency_20260603();
};

struct TrailEventDialogState_00417190_20260603 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_20260603();
    void OtAddTrailDelayDaysDependency_20260603(short days);
};

struct TrailEventTextRuntime_00417190_20260603 {
    void OtFormatGameMessageTextDependency_20260603(int string_id);
};
#pragma pack(pop)

extern "C" JourneyState_00417190_20260603* g_journeyState;
extern "C" TrailEventTextRuntime_00417190_20260603 g_trailEventRuntimeState;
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

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_A_Wip(
    TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register short repair_probability;
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;

    ((TrailEventDialogState_00417190_20260603*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260603*)event_address)->
            OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_B_Wip(
    TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register TrailEventDialogState_00417190_20260603* event = dialog;
    register short repair_probability;
    register short* message_count;
    register int result_text_id = 3;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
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
        result_text_id = 0;
        event->OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_C_Wip(
    TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register short repair_probability;
    register short* message_count;
    register int result_text_id = 3;

    dialog->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
        goto show_initial_message;
    }
    message_count = &dialog->message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count = &dialog->message_count;
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        result_text_id = 0;
        dialog->OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_D_Wip(
    TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int result_text_id = 3;
    register int event_address = (int)dialog;
    register short* message_count;
    short repair_probability;

    ((TrailEventDialogState_00417190_20260603*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260603*)event_address)->
            OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_E_Wip(
    TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address;
    register int result_text_id;
    register short* message_count;
    short repair_probability;

    event_address = (int)dialog;
    result_text_id = 3;

    ((TrailEventDialogState_00417190_20260603*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260603*)event_address)->
            OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_F_Wip(
    TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register TrailEventDialogState_00417190_20260603* event;
    register int result_text_id;
    register short* message_count;
    short repair_probability;

    event = dialog;
    result_text_id = 3;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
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
        result_text_id = 0;
        event->OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_G_Wip(
    TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register int result_text_id = 3;
    short* message_count;
    register short repair_probability;

    ((TrailEventDialogState_00417190_20260603*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260603*)event_address)->
            OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_H_Wip(
    TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;
    short crossing_type;

    ((TrailEventDialogState_00417190_20260603*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260603*)event_address)->
            OtAddTrailDelayDaysDependency_20260603(1);
        crossing_type = g_journeyState->river_crossing_type;
        if (crossing_type == 1 ||
            (repair_probability = 50, crossing_type == 2)) {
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_I_Wip(
    TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;
    int repair_probability;

    ((TrailEventDialogState_00417190_20260603*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260603*)event_address)->
            OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_J_Wip(
    int dialog_address,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = dialog_address;
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;

    ((TrailEventDialogState_00417190_20260603*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260603*)event_address)->
            OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_K_Wip(
    int dialog_address,
    short supply_count,
    unsigned short shortage_flag)
{
    short repair_probability;
    int random_value;
    int result_text_id;
    short* message_count;

    result_text_id = 3;
    ((TrailEventDialogState_00417190_20260603*)dialog_address)->
        OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *(short*)(dialog_address + 6) == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            *(unsigned short*)(dialog_address + 6),
            (long)g_trailEventMessageBuffer);
    }

    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260603*)dialog_address)->
            OtAddTrailDelayDaysDependency_20260603(1);
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    random_value = OtRandomBelow_RealCpp(100);
    if (random_value < repair_probability) {
        result_text_id = 0x303;
    } else if (supply_count == 0) {
        result_text_id = result_text_id + 0x305;
        g_journeyState->route_stop_flags =
            (unsigned short)(g_journeyState->route_stop_flags | shortage_flag);
    } else {
        supply_count = (short)(supply_count - 1);
        result_text_id = result_text_id + 0x304;
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    message_count = (short*)(dialog_address + 6);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *(unsigned short*)message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            *(unsigned short*)message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_L_Wip(
    register TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;

    dialog->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
        goto show_initial_message;
    }
    message_count = &dialog->message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count = &dialog->message_count;
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        result_text_id = 0;
        dialog->OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_M_Wip(
    register int dialog_address,
    short supply_count,
    unsigned short shortage_flag)
{
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;

    ((TrailEventDialogState_00417190_20260603*)dialog_address)->
        OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260603*)dialog_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260603*)dialog_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260603*)dialog_address)->
            OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_N_Wip(
    TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register short* message_count;
    register int result_text_id;
    register int event_address;
    short repair_probability;

    event_address = (int)dialog;
    result_text_id = 3;

    ((TrailEventDialogState_00417190_20260603*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260603*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260603*)event_address)->
            OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260603_O_Wip(
    TrailEventDialogState_00417190_20260603* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register short* message_count;
    register int result_text_id;
    register TrailEventDialogState_00417190_20260603* event;
    short repair_probability;

    event = dialog;
    result_text_id = 3;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0) {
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
        result_text_id = 0;
        event->OtAddTrailDelayDaysDependency_20260603(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260603(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260603() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

void TrailEventDialogState_00417190_20260603::
    OtPrimeActiveTrailEventContextDependency_20260603()
{
}

void TrailEventDialogState_00417190_20260603::
    OtAddTrailDelayDaysDependency_20260603(short)
{
}

void TrailEventTextRuntime_00417190_20260603::
    OtFormatGameMessageTextDependency_20260603(int)
{
}

short JourneyState_00417190_20260603::
    OtCountLivingPartyMembersDependency_20260603()
{
    return 1;
}

#pragma optimize("", on)

#endif

#ifndef OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260604_WIP
#define OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260604_WIP 0
#endif

#if OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260604_WIP

#pragma pack(push, 1)
struct JourneyState_00417190_20260604 {
    char reserved_000[0x5a];
    unsigned short route_stop_flags;
    char reserved_05c[0x50];
    short river_crossing_type;

    short OtCountLivingPartyMembersDependency_20260604();
};

struct TrailEventDialogState_00417190_20260604 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_20260604();
    void OtAddTrailDelayDaysDependency_20260604(short days);
};

struct TrailEventTextRuntime_00417190_20260604 {
    void OtFormatGameMessageTextDependency_20260604(int string_id);
};
#pragma pack(pop)

extern "C" JourneyState_00417190_20260604* g_journeyState;
extern "C" TrailEventTextRuntime_00417190_20260604 g_trailEventRuntimeState;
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

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260604_P_Wip(
    TrailEventDialogState_00417190_20260604* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register unsigned short repair_probability;
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;

    ((TrailEventDialogState_00417190_20260604*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260604();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260604*)event_address)->
            OtAddTrailDelayDaysDependency_20260604(1);
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    if (OtRandomBelow_RealCpp(100) < (short)repair_probability) {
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260604_Q_Wip(
    register TrailEventDialogState_00417190_20260604* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;

    ((TrailEventDialogState_00417190_20260604*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260604();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260604*)event_address)->
            OtAddTrailDelayDaysDependency_20260604(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260604_R_Wip(
    TrailEventDialogState_00417190_20260604* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;
    register short repair_probability;

    ((TrailEventDialogState_00417190_20260604*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260604();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260604*)event_address)->
            OtAddTrailDelayDaysDependency_20260604(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260604_S_Wip(
    TrailEventDialogState_00417190_20260604* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;
    register short supply_work = supply_count;
    short repair_probability;

    ((TrailEventDialogState_00417190_20260604*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260604();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260604*)event_address)->
            OtAddTrailDelayDaysDependency_20260604(1);
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    if (OtRandomBelow_RealCpp(100) < repair_probability) {
        result_text_id = 0x303;
    } else if (supply_work != 0) {
        --supply_work;
        result_text_id += 0x304;
    } else {
        result_text_id += 0x305;
        g_journeyState->route_stop_flags =
            (unsigned short)(g_journeyState->route_stop_flags | shortage_flag);
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_work;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260604_T_Wip(
    TrailEventDialogState_00417190_20260604* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;

    ((TrailEventDialogState_00417190_20260604*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260604();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
            message_count;
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    if (g_trailEventChoice_00417190 != 6 &&
        g_trailEventChoice_00417190 != 1) {
        repair_probability = 0;
    } else {
        repair_probability = 0;
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260604*)event_address)->
            OtAddTrailDelayDaysDependency_20260604(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260604_U_Wip(
    TrailEventDialogState_00417190_20260604* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int result_text_id = 3;
    register int event_address = (int)dialog;
    register short* message_count;
    register unsigned short repair_probability;

    ((TrailEventDialogState_00417190_20260604*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260604();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260604*)event_address)->
            OtAddTrailDelayDaysDependency_20260604(1);
        if (g_journeyState->river_crossing_type == 1 ||
            (repair_probability = 50,
             g_journeyState->river_crossing_type == 2)) {
            repair_probability = 75;
        }
    }

    if (OtRandomBelow_RealCpp(100) < (short)repair_probability) {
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260604_V_Wip(
    int dialog_address,
    short supply_count,
    unsigned short shortage_flag)
{
    register short* message_count;
    register int result_text_id = 3;
    register short repair_probability;

    ((TrailEventDialogState_00417190_20260604*)dialog_address)->
        OtPrimeActiveTrailEventContextDependency_20260604();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260604*)dialog_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260604*)dialog_address)->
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
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260604*)dialog_address)->
            OtAddTrailDelayDaysDependency_20260604(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260604_W_Wip(
    TrailEventDialogState_00417190_20260604* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register char* event_bytes = (char*)dialog;
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;

    ((TrailEventDialogState_00417190_20260604*)event_bytes)->
        OtPrimeActiveTrailEventContextDependency_20260604();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0) {
        goto show_initial_message;
    }
    message_count = (short*)(event_bytes + 6);
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count = (short*)(event_bytes + 6);
    PTR_SendMessageA_0040feb0(
        g_trailEventDialogWindow,
        0x477,
        (unsigned short)*message_count,
        (long)g_trailEventMessageBuffer);

after_initial_message:
    repair_probability = 0;
    if (g_trailEventChoice_00417190 == 6 ||
        g_trailEventChoice_00417190 == 1) {
        result_text_id = 0;
        ((TrailEventDialogState_00417190_20260604*)event_bytes)->
            OtAddTrailDelayDaysDependency_20260604(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260604_X_Wip(
    TrailEventDialogState_00417190_20260604* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;

    ((TrailEventDialogState_00417190_20260604*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260604();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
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
        ((TrailEventDialogState_00417190_20260604*)event_address)->
            OtAddTrailDelayDaysDependency_20260604(
                (short)(result_text_id = 0, 1));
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

extern "C" short __cdecl OtResolveBrokenSupplyEvent_00017190_20260604_AF_Wip(
    TrailEventDialogState_00417190_20260604* dialog,
    short supply_count,
    unsigned short shortage_flag)
{
    register int event_address = (int)dialog;
    register short* message_count;
    register int result_text_id = 3;
    short repair_probability;

    ((TrailEventDialogState_00417190_20260604*)event_address)->
        OtPrimeActiveTrailEventContextDependency_20260604();
    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(0x306);
    g_trailEventChoice_00417190 = -1;

    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0) {
        goto show_initial_message;
    }
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
            message_count;
    if (*message_count != 1) {
        goto after_initial_message;
    }

show_initial_message:
    message_count =
        &((TrailEventDialogState_00417190_20260604*)event_address)->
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
        ((TrailEventDialogState_00417190_20260604*)event_address)->
            OtAddTrailDelayDaysDependency_20260604(1);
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

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_20260604(
        result_text_id);
    if (g_journeyState->OtCountLivingPartyMembersDependency_20260604() > 0 ||
        *message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            (unsigned short)*message_count,
            (long)g_trailEventMessageBuffer);
    }

    return supply_count;
}

void TrailEventDialogState_00417190_20260604::
    OtPrimeActiveTrailEventContextDependency_20260604()
{
}

void TrailEventDialogState_00417190_20260604::
    OtAddTrailDelayDaysDependency_20260604(short)
{
}

void TrailEventTextRuntime_00417190_20260604::
    OtFormatGameMessageTextDependency_20260604(int)
{
}

short JourneyState_00417190_20260604::
    OtCountLivingPartyMembersDependency_20260604()
{
    return 1;
}

#pragma optimize("", on)

#endif
