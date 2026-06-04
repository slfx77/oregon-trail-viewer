// Default-disabled source-shape probes for OtRunBrokenWagonTongueEvent @ 0x00417350.
//
// Enable only for focused byte comparisons:
// /DOTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP

#ifndef OTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP
#define OTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP 0
#endif

#if OTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_RunBrokenWagonTongue_20260603)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" void* g_appInstance;
extern "C" char g_trailEventTempText[0x1d];
extern "C" void* g_trailEventTextArgument;
extern "C" LoadStringAFn_RunBrokenWagonTongue_20260603 PTR_LoadStringA_004177e0;

extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);

#pragma pack(push, 1)
struct JourneyState_RunBrokenWagonTongue_20260603 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x46];
    short wagon_tongues;
};

struct TrailEventRunner_RunBrokenWagonTongue_20260603 {
    void OtRunBrokenWagonTongueEventProbeA_20260603();
    void OtRunBrokenWagonTongueEventProbeB_20260603();
    void OtRunBrokenWagonTongueEventProbeC_20260603();
    void OtRunBrokenWagonTongueEventProbeD_20260603();
    void OtRunBrokenWagonTongueEventProbeE_20260603();
    void OtRunBrokenWagonTongueEventProbeF_20260603();
    void OtRunBrokenWagonTongueEventProbeG_20260603();
    void OtRunBrokenWagonTongueEventProbeH_20260603();
    void OtRunBrokenWagonTongueEventProbeI_20260603();
    void OtRunBrokenWagonTongueEventProbeJ_20260603();
    void OtRunBrokenWagonTongueEventProbeK_20260603();
    void OtRunBrokenWagonTongueEventProbeL_20260603();
};
#pragma pack(pop)

extern "C" JourneyState_RunBrokenWagonTongue_20260603* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", on)

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeA_20260603()
{
    short tongues;
    {
        register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
        JourneyState_RunBrokenWagonTongue_20260603* source;
        register short supply_count;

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
            supply_count,
            8);
    }

    JourneyState_RunBrokenWagonTongue_20260603* journey = g_journeyState;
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

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeB_20260603()
{
    short tongues;
    {
        register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
        JourneyState_RunBrokenWagonTongue_20260603* source;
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

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            8);
    }

    register short spare_flag;
    register JourneyState_RunBrokenWagonTongue_20260603* journey =
        g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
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

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeC_20260603()
{
    register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
    JourneyState_RunBrokenWagonTongue_20260603* source;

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

    JourneyState_RunBrokenWagonTongue_20260603* journey = g_journeyState;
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

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeD_20260603()
{
    register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
    JourneyState_RunBrokenWagonTongue_20260603* source;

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

    register JourneyState_RunBrokenWagonTongue_20260603* journey =
        g_journeyState;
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

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeE_20260603()
{
    short tongues;
    {
        register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
        JourneyState_RunBrokenWagonTongue_20260603* source;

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

    register JourneyState_RunBrokenWagonTongue_20260603* journey =
        g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0) {
        if (tongues > 0) {
            if (spare_flag != 0) {
                *flags = static_cast<short>(route_stop_flags ^ 8);
            }
            --tongues;
        }
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeF_20260603()
{
    short tongues;
    {
        register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
        JourneyState_RunBrokenWagonTongue_20260603* source;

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

    JourneyState_RunBrokenWagonTongue_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    register short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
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

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeG_20260603()
{
    short tongues;
    {
        register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
        JourneyState_RunBrokenWagonTongue_20260603* source;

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

    JourneyState_RunBrokenWagonTongue_20260603* journey = g_journeyState;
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

#pragma optimize("a", off)

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeH_20260603()
{
    short tongues;
    {
        register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
        JourneyState_RunBrokenWagonTongue_20260603* source;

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

    JourneyState_RunBrokenWagonTongue_20260603* journey = g_journeyState;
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

#pragma optimize("a", on)

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeI_20260603()
{
    short tongues;
    {
        register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
        JourneyState_RunBrokenWagonTongue_20260603* source;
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

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            8);
    }

    register short spare_flag;
    JourneyState_RunBrokenWagonTongue_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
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

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeJ_20260603()
{
    short tongues;
    {
        register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
        JourneyState_RunBrokenWagonTongue_20260603* source;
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

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            8);
    }

    register short spare_flag;
    JourneyState_RunBrokenWagonTongue_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    spare_flag = route_stop_flags;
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

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeK_20260603()
{
    short tongues;
    {
        register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
        JourneyState_RunBrokenWagonTongue_20260603* source;
        short supply_count;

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

    JourneyState_RunBrokenWagonTongue_20260603* journey;
    register short* flags;
    short route_stop_flags;
    register short spare_flag;

    journey = g_journeyState;
    flags = &journey->route_stop_flags;
    route_stop_flags = *flags;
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

void TrailEventRunner_RunBrokenWagonTongue_20260603::
    OtRunBrokenWagonTongueEventProbeL_20260603()
{
    short tongues;
    {
        register TrailEventRunner_RunBrokenWagonTongue_20260603* event = this;
        JourneyState_RunBrokenWagonTongue_20260603* source;
        short supply_count;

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

    JourneyState_RunBrokenWagonTongue_20260603* journey;
    register char* flags_bytes;
    short route_stop_flags;
    register short spare_flag;

    journey = g_journeyState;
    flags_bytes = reinterpret_cast<char*>(journey) + 0x5a;
    route_stop_flags = *reinterpret_cast<short*>(flags_bytes);
    spare_flag = route_stop_flags;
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

#pragma optimize("", on)

#endif
