// Default-disabled source-shape probes for OtRunBrokenWagonWheelEvent @ 0x004173d0.
//
// Enable only for focused byte comparisons:
// /DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1

#ifndef OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP
#define OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP 0
#endif

#ifndef OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP
#define OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP 0
#endif

#ifndef OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_WORKER_WIP
#define OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_WORKER_WIP 0
#endif

#if OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_BrokenWagonWheel_20260603)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" void* g_appInstance;
extern "C" char g_trailEventTempText[0x1d];
extern "C" void* g_trailEventTextArgument;
extern "C" LoadStringAFn_BrokenWagonWheel_20260603 PTR_LoadStringA_004177e0;

extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);

#pragma pack(push, 1)
struct JourneyState_BrokenWagonWheel_20260603 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x42];
    short wagon_wheels;
};

struct TrailEventRunner_BrokenWagonWheel_20260603 {
    void OtRunBrokenWagonWheelEventProbeA_20260603();
    void OtRunBrokenWagonWheelEventProbeB_20260603();
    void OtRunBrokenWagonWheelEventProbeC_20260603();
    void OtRunBrokenWagonWheelEventProbeD_20260603();
    void OtRunBrokenWagonWheelEventProbeE_20260603();
    void OtRunBrokenWagonWheelEventProbeF_20260603();
    void OtRunBrokenWagonWheelEventProbeG_20260603();
    void OtRunBrokenWagonWheelEventProbeH_20260603();
    void OtRunBrokenWagonWheelEventProbeI_20260603();
    void OtRunBrokenWagonWheelEventProbeJ_20260603();
    void OtRunBrokenWagonWheelEventProbeK_20260603();
    void OtRunBrokenWagonWheelEventProbeL_20260603();
    void OtRunBrokenWagonWheelEventProbeQ_20260603();
    void OtRunBrokenWagonWheelEventProbeR_20260603();
    void OtRunBrokenWagonWheelEventProbeS_20260603();
    void OtRunBrokenWagonWheelEventProbeT_20260603();
    void OtRunBrokenWagonWheelEventProbeU_20260603();
    void OtRunBrokenWagonWheelEventProbeV_20260603();
    void OtRunBrokenWagonWheelEventProbeW_20260603();
    void OtRunBrokenWagonWheelEventProbeX_20260603();
#if OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP
    void OtRunBrokenWagonWheelEventProbeY_20260603();
    void OtRunBrokenWagonWheelEventProbeZ_20260603();
    void OtRunBrokenWagonWheelEventProbeAA_20260603();
    void OtRunBrokenWagonWheelEventProbeAB_20260603();
    void OtRunBrokenWagonWheelEventProbeAC_20260603();
    void OtRunBrokenWagonWheelEventProbeAD_20260603();
    void OtRunBrokenWagonWheelEventProbeAE_20260603();
    void OtRunBrokenWagonWheelEventProbeAF_20260603();
    void OtRunBrokenWagonWheelEventProbeAG_20260603();
    void OtRunBrokenWagonWheelEventProbeAH_20260603();
    void OtRunBrokenWagonWheelEventProbeAI_20260603();
    void OtRunBrokenWagonWheelEventProbeAJ_20260603();
    void OtRunBrokenWagonWheelEventProbeAK_20260603();
    void OtRunBrokenWagonWheelEventProbeAL_20260603();
    void OtRunBrokenWagonWheelEventProbeAM_20260603();
    void OtRunBrokenWagonWheelEventProbeAN_20260603();
#endif
#if OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_WORKER_WIP
    void OtRunBrokenWagonWheelEventProbeBA_20260604();
    void OtRunBrokenWagonWheelEventProbeBB_20260604();
    void OtRunBrokenWagonWheelEventProbeBC_20260604();
    void OtRunBrokenWagonWheelEventProbeBD_20260604();
    void OtRunBrokenWagonWheelEventProbeBE_20260604();
    void OtRunBrokenWagonWheelEventProbeBF_20260604();
    void OtRunBrokenWagonWheelEventProbeBG_20260604();
    void OtRunBrokenWagonWheelEventProbeBH_20260604();
#endif
};

struct TrailEventRunner_BrokenWagonWheelTail_20260603 {
    void OtRunBrokenWagonWheelEventProbeM_20260603();
    void OtRunBrokenWagonWheelEventProbeN_20260603();
    void OtRunBrokenWagonWheelEventProbeO_20260603();
    void OtRunBrokenWagonWheelEventProbeP_20260603();
};
#pragma pack(pop)

extern "C" JourneyState_BrokenWagonWheel_20260603* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", on)

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeA_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            source->wagon_wheels,
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeB_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             *reinterpret_cast<short*>(
                 reinterpret_cast<char*>(source) + 0x9e)),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeC_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;
        short* wheel_slot;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        wheel_slot = &source->wagon_wheels;
        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            *wheel_slot,
            2);
    }

    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeD_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            2);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeE_20260603()
{
    register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
    JourneyState_BrokenWagonWheel_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38a,
        g_trailEventTempText,
        0x1d);

    short wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_wheels),
        2);

    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    short& route_stop_flags_ref = journey->route_stop_flags;
    short route_stop_flags = route_stop_flags_ref;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            route_stop_flags_ref = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeF_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    int spare_flag = route_stop_flags & 2;

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeG_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeH_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    int spare_flag = route_stop_flags & 2;

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeI_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

#pragma optimize("a", off)

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeJ_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeK_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            source->wagon_wheels,
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeL_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            2);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeQ_20260603()
{
    register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
    JourneyState_BrokenWagonWheel_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38a,
        g_trailEventTempText,
        0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_wheels);

    short wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        2);

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeR_20260603()
{
    register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
    JourneyState_BrokenWagonWheel_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38a,
        g_trailEventTempText,
        0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_wheels);

    short wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        2);

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeS_20260603()
{
    register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
    JourneyState_BrokenWagonWheel_20260603* source;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38a,
        g_trailEventTempText,
        0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_wheels);

    short wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        2);

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeT_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;
        register short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeU_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        wheels = source->wagon_wheels;
        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            wheels,
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeV_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            wheels,
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeW_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 static_cast<unsigned short>(source->wagon_wheels))),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeX_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 *reinterpret_cast<unsigned short*>(
                     reinterpret_cast<char*>(source) + 0x9e))),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

#if OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP
#pragma optimize("a", on)

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeY_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 static_cast<int>(source->wagon_wheels))),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeZ_20260603()
{
    short wheels;
    {
        TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAA_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        register JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAB_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             static_cast<short>(source->wagon_wheels + 0)),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAC_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAD_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    short spare_flag;
    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAE_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    register short spare_flag;
    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAF_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    register short spare_flag;
    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAG_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (wheels = source->wagon_wheels)),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAH_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 (wheels = source->wagon_wheels))),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAI_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (wheels = *reinterpret_cast<short*>(
                 reinterpret_cast<char*>(source) + 0x9e))),
            2);
    }

    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAJ_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             static_cast<short>(wheels = source->wagon_wheels)),
            2);
    }

    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAK_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAL_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAM_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeAN_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

#endif

#pragma optimize("a", on)

#if OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_WORKER_WIP

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeBA_20260604()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    register short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeBB_20260604()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    register short spare_flag;
    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeBC_20260604()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeBD_20260604()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    int journey = reinterpret_cast<int>(g_journeyState);
    register short* flags = reinterpret_cast<short*>(journey + 0x5a);
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    *reinterpret_cast<short*>(journey + 0x9e) = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeBE_20260604()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x5a);
    register short route_stop_flags = *flags;
    short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeBF_20260604()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             static_cast<unsigned short>(source->wagon_wheels)),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeBG_20260604()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;
        short* supply_slot;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (supply_slot = &source->wagon_wheels),
             *supply_slot),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheel_20260603::OtRunBrokenWagonWheelEventProbeBH_20260604()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheel_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             *reinterpret_cast<unsigned short*>(
                 reinterpret_cast<char*>(source) + 0x9e)),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

#endif

#pragma optimize("a", on)

void TrailEventRunner_BrokenWagonWheelTail_20260603::OtRunBrokenWagonWheelEventProbeM_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelTail_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheelTail_20260603::OtRunBrokenWagonWheelEventProbeN_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelTail_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 source->wagon_wheels)),
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheelTail_20260603::OtRunBrokenWagonWheelEventProbeO_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelTail_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_wheels);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

void TrailEventRunner_BrokenWagonWheelTail_20260603::OtRunBrokenWagonWheelEventProbeP_20260603()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelTail_20260603* event = this;
        JourneyState_BrokenWagonWheel_20260603* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            source->wagon_wheels,
            2);
    }

    JourneyState_BrokenWagonWheel_20260603* journey = g_journeyState;
    register char* flags_bytes =
        reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags =
        *reinterpret_cast<short*>(flags_bytes);
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *reinterpret_cast<short*>(flags_bytes) =
                static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

#pragma optimize("", on)

#endif
