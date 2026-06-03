// Default-disabled source-shape probes for OtRunBrokenWagonTongueEvent @ 0x00417350.
//
// Enable only for focused byte comparisons:
// /DOTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP=1

#ifndef OTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP
#define OTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP 0
#endif

#if OTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_BrokenWagonTongue_20260603)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" void* g_appInstance;
extern "C" char g_trailEventTempText[0x1d];
extern "C" void* g_trailEventTextArgument;
extern "C" LoadStringAFn_BrokenWagonTongue_20260603 PTR_LoadStringA_004177e0;

extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);

#pragma pack(push, 1)
struct JourneyState_BrokenWagonTongue_20260603 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x46];
    short wagon_tongues;
};

struct TrailEventRunner_BrokenWagonTongue_20260603 {
    void ProbeA_20260603();
    void ProbeB_20260603();
    void ProbeC_20260603();
    void ProbeD_20260603();
    void ProbeE_20260603();
    void ProbeF_20260603();
    void ProbeG_20260603();
    void ProbeH_20260603();
    void ProbeI_20260603();
    void ProbeJ_20260603();
    void ProbeK_20260603();
    void ProbeL_20260603();
    void ProbeM_20260603();
    void ProbeN_20260603();
    void ProbeO_20260603();
    void ProbeP_20260603();
    void ProbeQ_20260603();
    void ProbeR_20260603();
    void ProbeS_20260603();
    void ProbeT_20260603();
    void ProbeU_20260603();
};
#pragma pack(pop)

extern "C" JourneyState_BrokenWagonTongue_20260603* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", on)

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeA_20260603()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
        JourneyState_BrokenWagonTongue_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38e,
            g_trailEventTempText,
            0x1d);

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_tongues),
            8);
    }

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register char* flags_bytes = reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags = *reinterpret_cast<short*>(flags_bytes);
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeB_20260603()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
        JourneyState_BrokenWagonTongue_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38e,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            source->wagon_tongues,
            8);
    }

    register JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeC_20260603()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
        JourneyState_BrokenWagonTongue_20260603* source;
        short* tongue_slot;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38e,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        tongue_slot = &source->wagon_tongues;
        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            *tongue_slot,
            8);
    }

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeD_20260603()
{
    register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
    JourneyState_BrokenWagonTongue_20260603* source;
    short supply_count;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        8);

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeE_20260603()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
        JourneyState_BrokenWagonTongue_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38e,
            g_trailEventTempText,
            0x1d);

        register unsigned short supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             static_cast<unsigned short>(source->wagon_tongues));

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(supply_count),
            8);
    }

    register JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register char* flags_bytes = reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags = *reinterpret_cast<short*>(flags_bytes);
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeF_20260603()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
        JourneyState_BrokenWagonTongue_20260603* source;
        int supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38e,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_tongues);

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(supply_count),
            8);
    }

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeG_20260603()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
        JourneyState_BrokenWagonTongue_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38e,
            g_trailEventTempText,
            0x1d);

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             *reinterpret_cast<short*>(
                 reinterpret_cast<char*>(source) + 0xa2)),
            8);
    }

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = reinterpret_cast<short*>(
        reinterpret_cast<char*>(journey) + 0x5a);
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    *reinterpret_cast<short*>(
        reinterpret_cast<char*>(journey) + 0xa2) = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeH_20260603()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
        JourneyState_BrokenWagonTongue_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38e,
            g_trailEventTempText,
            0x1d);

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_tongues),
            8);
    }

    register short spare_flag;
    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

#pragma optimize("a", off)

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeI_20260603()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
        JourneyState_BrokenWagonTongue_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38e,
            g_trailEventTempText,
            0x1d);

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_tongues),
            8);
    }

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeJ_20260603()
{
    register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
    JourneyState_BrokenWagonTongue_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues),
        8);

    register JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    short& route_stop_flags_ref = journey->route_stop_flags;
    short route_stop_flags = route_stop_flags_ref;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            route_stop_flags_ref =
                static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeK_20260603()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
        JourneyState_BrokenWagonTongue_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38e,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            source->wagon_tongues,
            8);
    }

    register JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    short route_stop_flags = journey->route_stop_flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            journey->route_stop_flags =
                static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

#pragma optimize("a", on)

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeL_20260603()
{
    register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
    JourneyState_BrokenWagonTongue_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        8);

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeM_20260603()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
        JourneyState_BrokenWagonTongue_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38e,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        tongues = source->wagon_tongues;
        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            tongues,
            8);
    }

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeN_20260603()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
        JourneyState_BrokenWagonTongue_20260603* source;
        register short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38e,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        supply_count = source->wagon_tongues;
        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            8);
    }

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeO_20260603()
{
    register TrailEventRunner_BrokenWagonTongue_20260603* event = this;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    g_trailEventTextArgument = g_trailEventTempText;
    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        g_journeyState->wagon_tongues,
        8);

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    short route_stop_flags = journey->route_stop_flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            journey->route_stop_flags =
                static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeP_20260603()
{
    register TrailEventRunner_BrokenWagonTongue_20260603* event = this;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    g_trailEventTextArgument = g_trailEventTempText;
    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        g_journeyState->wagon_tongues,
        8);

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeQ_20260603()
{
    register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
    JourneyState_BrokenWagonTongue_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;
    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        source->wagon_tongues,
        8);

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    short route_stop_flags = journey->route_stop_flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            journey->route_stop_flags =
                static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeR_20260603()
{
    register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
    JourneyState_BrokenWagonTongue_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues),
        8);

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    short route_stop_flags = journey->route_stop_flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            journey->route_stop_flags =
                static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeS_20260603()
{
    register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
    JourneyState_BrokenWagonTongue_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        8);

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeT_20260603()
{
    register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
    JourneyState_BrokenWagonTongue_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        8);

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongue_20260603::ProbeU_20260603()
{
    register TrailEventRunner_BrokenWagonTongue_20260603* event = this;
    JourneyState_BrokenWagonTongue_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        8);

    JourneyState_BrokenWagonTongue_20260603* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

#pragma optimize("a", off)
#pragma optimize("", on)

#endif
