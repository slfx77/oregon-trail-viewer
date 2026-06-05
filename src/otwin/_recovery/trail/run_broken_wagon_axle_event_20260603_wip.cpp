// Default-disabled source-shape probes for OtRunBrokenWagonAxleEvent @ 0x004172d0.
//
// Enable only for focused byte comparisons:
// /DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1

#ifndef OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP
#define OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP 0
#endif

#ifndef OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_EXTRA_WIP
#define OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_EXTRA_WIP 0
#endif

#ifndef OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_CODEX_WIP
#define OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_CODEX_WIP 0
#endif

#ifndef OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_AGENT_WIP
#define OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_AGENT_WIP 0
#endif

#ifndef OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_WORKER_WIP
#define OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_WORKER_WIP 0
#endif

#if OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_BrokenWagonAxle_20260603)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" void* g_appInstance;
extern "C" char g_trailEventTempText[0x1d];
extern "C" void* g_trailEventTextArgument;
extern "C" LoadStringAFn_BrokenWagonAxle_20260603 PTR_LoadStringA_004177e0;

#if OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_AGENT_WIP
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);
#endif

extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);

#pragma pack(push, 1)
struct JourneyState_BrokenWagonAxle_20260603 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x44];
    short wagon_axles;
};

struct TrailEventRunner_BrokenWagonAxle_20260603 {
    void OtRunBrokenWagonAxleEventProbeA_20260603();
    void OtRunBrokenWagonAxleEventProbeB_20260603();
    void OtRunBrokenWagonAxleEventProbeC_20260603();
    void OtRunBrokenWagonAxleEventProbeD_20260603();
    void OtRunBrokenWagonAxleEventProbeE_20260603();
    void OtRunBrokenWagonAxleEventProbeF_20260603();
    void OtRunBrokenWagonAxleEventProbeG_20260603();
    void OtRunBrokenWagonAxleEventProbeH_20260603();
    void OtRunBrokenWagonAxleEventProbeI_20260603();
    void OtRunBrokenWagonAxleEventProbeJ_20260603();
    void OtRunBrokenWagonAxleEventProbeK_20260603();
    void OtRunBrokenWagonAxleEventProbeL_20260603();
#if OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_EXTRA_WIP
    void OtRunBrokenWagonAxleEventProbeM_20260604();
    void OtRunBrokenWagonAxleEventProbeN_20260604();
    void OtRunBrokenWagonAxleEventProbeO_20260604();
    void OtRunBrokenWagonAxleEventProbeP_20260604();
    void OtRunBrokenWagonAxleEventProbeQ_20260604();
    void OtRunBrokenWagonAxleEventProbeR_20260604();
    void OtRunBrokenWagonAxleEventProbeS_20260604();
    void OtRunBrokenWagonAxleEventProbeT_20260604();
    void OtRunBrokenWagonAxleEventProbeU_20260604();
    void OtRunBrokenWagonAxleEventProbeV_20260604();
    void OtRunBrokenWagonAxleEventProbeW_20260604();
    void OtRunBrokenWagonAxleEventProbeX_20260604();
    void OtRunBrokenWagonAxleEventProbeY_20260604();
    void OtRunBrokenWagonAxleEventProbeZ_20260604();
#endif
#if OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_CODEX_WIP
    void OtRunBrokenWagonAxleEventProbeAA_20260604();
    void OtRunBrokenWagonAxleEventProbeAB_20260604();
    void OtRunBrokenWagonAxleEventProbeAC_20260604();
    void OtRunBrokenWagonAxleEventProbeAD_20260604();
    void OtRunBrokenWagonAxleEventProbeAE_20260604();
    void OtRunBrokenWagonAxleEventProbeAF_20260604();
#endif
#if OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_AGENT_WIP
    void OtRunBrokenWagonAxleEventProbeAG_20260604();
    void OtRunBrokenWagonAxleEventProbeAH_20260604();
    void OtRunBrokenWagonAxleEventProbeAI_20260604();
    void OtRunBrokenWagonAxleEventProbeAJ_20260604();
    void OtRunBrokenWagonAxleEventProbeAK_20260604();
    void OtRunBrokenWagonAxleEventProbeAL_20260604();
    void OtRunBrokenWagonAxleEventProbeAM_20260604();
    void OtRunBrokenWagonAxleEventProbeAN_20260604();
    void OtRunBrokenWagonAxleEventProbeAO_20260604();
    void OtRunBrokenWagonAxleEventProbeAP_20260604();
    void OtRunBrokenWagonAxleEventProbeAQ_20260604();
#endif
#if OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_WORKER_WIP
    void OtRunBrokenWagonAxleEventProbeAR_20260604();
    void OtRunBrokenWagonAxleEventProbeAS_20260604();
    void OtRunBrokenWagonAxleEventProbeAT_20260604();
    void OtRunBrokenWagonAxleEventProbeAU_20260604();
    void OtRunBrokenWagonAxleEventProbeAV_20260604();
    void OtRunBrokenWagonAxleEventProbeAW_20260604();
    void OtRunBrokenWagonAxleEventProbeAX_20260604();
#endif
};
#pragma pack(pop)

extern "C" JourneyState_BrokenWagonAxle_20260603* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", on)

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeA_20260603()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles),
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeB_20260603()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             *reinterpret_cast<short*>(
                 reinterpret_cast<char*>(source) + 0xa0)),
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeC_20260603()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles),
            4);
    }

    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeD_20260603()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            source->wagon_axles,
            4);
    }

    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeE_20260603()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeF_20260603()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short* axle_slot;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        axle_slot = &source->wagon_axles;
        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            *axle_slot,
            4);
    }

    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

#pragma optimize("a", off)

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeG_20260603()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles),
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeH_20260603()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            source->wagon_axles,
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

#pragma optimize("a", on)

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeI_20260603()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        int supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(supply_count),
            4);
    }

    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeJ_20260603()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        unsigned int supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             static_cast<unsigned short>(source->wagon_axles));

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(supply_count),
            4);
    }

    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeK_20260603()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        axles = source->wagon_axles;
        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            axles,
            4);
    }

    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeL_20260603()
{
    register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
    JourneyState_BrokenWagonAxle_20260603* source;
    short axles;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;
    axles = source->wagon_axles;
    axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        axles,
        4);

    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

#if OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_CODEX_WIP

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAA_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (axles = source->wagon_axles)),
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    register short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAB_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 (axles = source->wagon_axles))),
            4);
    }

    register short spare_flag;
    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAC_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (axles = *reinterpret_cast<short*>(
                 reinterpret_cast<char*>(source) + 0xa0))),
            4);
    }

    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAD_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 source->wagon_axles)),
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAE_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        g_trailEventTextArgument = g_trailEventTempText;
        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            g_journeyState->wagon_axles,
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    unsigned short route_stop_flags =
        static_cast<unsigned short>(journey->route_stop_flags);
    unsigned short spare_flag =
        static_cast<unsigned short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            journey->route_stop_flags =
                static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAF_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        unsigned short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             static_cast<unsigned short>(source->wagon_axles));

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(supply_count),
            4);
    }

    int journey = reinterpret_cast<int>(g_journeyState);
    register char* flags_bytes = reinterpret_cast<char*>(journey + 0x5a);
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    *reinterpret_cast<short*>(journey + 0xa0) = axles;
}

extern "C" void __fastcall OtRunBrokenWagonAxleEventFastProbeA_20260604(
    void* event)
{
    JourneyState_BrokenWagonAxle_20260603* source;
    short axles;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles),
        4);

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

extern "C" void __fastcall OtRunBrokenWagonAxleEventFastProbeB_20260604(
    void* event)
{
    short axles;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    g_trailEventTextArgument = g_trailEventTempText;
    axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        g_journeyState->wagon_axles,
        4);

    int journey = reinterpret_cast<int>(g_journeyState);
    unsigned short route_stop_flags =
        *reinterpret_cast<unsigned short*>(journey + 0x5a);
    unsigned short spare_flag =
        static_cast<unsigned short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<unsigned short*>(journey + 0x5a) =
                static_cast<unsigned short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    *reinterpret_cast<short*>(journey + 0xa0) = axles;
}

#endif

#if OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_AGENT_WIP

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAG_20260604()
{
    register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
    JourneyState_BrokenWagonAxle_20260603* source;

    LoadStringA(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        4);

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAH_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        LoadStringA(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAI_20260604()
{
    register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
    JourneyState_BrokenWagonAxle_20260603* source;

    LoadStringA(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles),
        4);

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAJ_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        LoadStringA(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (axles = source->wagon_axles)),
            4);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAK_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        LoadStringA(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        axles = source->wagon_axles;
        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            axles,
            4);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAL_20260604()
{
    register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
    JourneyState_BrokenWagonAxle_20260603* source;

    LoadStringA(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    short axles =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles);

    axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        axles,
        4);

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAM_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        LoadStringA(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAN_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        LoadStringA(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAO_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        LoadStringA(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAP_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        LoadStringA(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    int journey = reinterpret_cast<int>(g_journeyState);
    register short* flags = reinterpret_cast<short*>(journey + 0x5a);
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    *reinterpret_cast<short*>(journey + 0xa0) = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAQ_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        LoadStringA(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    register short* flags = &g_journeyState->route_stop_flags;
    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

#endif

#if OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_WORKER_WIP

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAR_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags;
    flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAS_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags;
    flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAT_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAU_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    register short* flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(g_journeyState) + 0x5a);
    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAV_20260604()
{
    register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
    JourneyState_BrokenWagonAxle_20260603* source;
    short axles;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;
    axles = source->wagon_axles;
    axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        axles,
        4);

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAW_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        register short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        supply_count = source->wagon_axles;

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeAX_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        unsigned short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             static_cast<unsigned short>(source->wagon_axles));

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(supply_count),
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

#endif

#if OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_EXTRA_WIP

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeM_20260604()
{
    register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
    JourneyState_BrokenWagonAxle_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        4);

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeN_20260604()
{
    register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
    JourneyState_BrokenWagonAxle_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         *reinterpret_cast<short*>(
             reinterpret_cast<char*>(source) + 0xa0));

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        4);

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeO_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        register short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeP_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        axles = source->wagon_axles;
        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            axles,
            4);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeQ_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            axles,
            4);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeR_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 static_cast<unsigned short>(source->wagon_axles))),
            4);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeS_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 *reinterpret_cast<unsigned short*>(
                     reinterpret_cast<char*>(source) + 0xa0))),
            4);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeT_20260604()
{
    register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
    JourneyState_BrokenWagonAxle_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        4);

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeU_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    register short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeV_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeW_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    register short* flags = &g_journeyState->route_stop_flags;
    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeX_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    register short* flags = &g_journeyState->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    g_journeyState->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeY_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    JourneyState_BrokenWagonAxle_20260603* journey = g_journeyState;
    short& route_stop_flags_ref = journey->route_stop_flags;
    short route_stop_flags = route_stop_flags_ref;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            route_stop_flags_ref = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonAxle_20260603::OtRunBrokenWagonAxleEventProbeZ_20260604()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxle_20260603* event = this;
        JourneyState_BrokenWagonAxle_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_axles);

        axles = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            4);
    }

    int journey = reinterpret_cast<int>(g_journeyState);
    register short* flags = reinterpret_cast<short*>(journey + 0x5a);
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    *reinterpret_cast<short*>(journey + 0xa0) = axles;
}

#endif

#pragma optimize("", on)

#endif
