// Default-disabled source-shape probes for OtRunBrokenWagonWheelEvent @ 0x004173d0.
//
// Enable only for focused byte comparisons:
// /DOTWIN_ENABLE_BROKEN_WAGON_WHEEL_EVENT_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_BROKEN_WAGON_WHEEL_EVENT_20260605_RECCMP_WIP
#define OTWIN_ENABLE_BROKEN_WAGON_WHEEL_EVENT_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_BROKEN_WAGON_WHEEL_EVENT_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_BrokenWagonWheelReccmp_20260605)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" void* g_appInstance;
extern "C" char g_trailEventTempText[0x1d];
extern "C" void* g_trailEventTextArgument;
extern "C" LoadStringAFn_BrokenWagonWheelReccmp_20260605 PTR_LoadStringA_004177e0;

extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);

typedef short (__cdecl *ResolveBrokenSupplyIntFn_Wheel_20260605)(
    void* event,
    int supply_count,
    unsigned short shortage_flag);

typedef short (__cdecl *ResolveBrokenSupplyUShortFn_Wheel_20260605)(
    void* event,
    unsigned short supply_count,
    unsigned short shortage_flag);

#pragma pack(push, 1)
struct JourneyState_BrokenWagonWheelReccmp_20260605 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x42];
    short wagon_wheels;
};

struct TrailEventRunner_BrokenWagonWheelReccmp_20260605 {
    void OtRunBrokenWagonWheelEventReccmpA_20260605();
    void OtRunBrokenWagonWheelEventReccmpB_20260605();
    void OtRunBrokenWagonWheelEventReccmpC_20260605();
    void OtRunBrokenWagonWheelEventReccmpD_20260605();
    void OtRunBrokenWagonWheelEventReccmpE_20260605();
    void OtRunBrokenWagonWheelEventReccmpF_20260605();
    void OtRunBrokenWagonWheelEventReccmpG_20260605();
    void OtRunBrokenWagonWheelEventReccmpH_20260605();
    void OtRunBrokenWagonWheelEventReccmpI_20260605();
    void OtRunBrokenWagonWheelEventReccmpJ_20260605();
    void OtRunBrokenWagonWheelEventReccmpK_20260605();
    void OtRunBrokenWagonWheelEventReccmpL_20260605();
    void OtRunBrokenWagonWheelEventReccmpM_20260605();
    void OtRunBrokenWagonWheelEventReccmpN_20260605();
    void OtRunBrokenWagonWheelEventReccmpO_20260605();
    void OtRunBrokenWagonWheelEventReccmpP_20260605();
    void OtRunBrokenWagonWheelEventReccmpQ_20260605();
    void OtRunBrokenWagonWheelEventReccmpR_20260605();
    void OtRunBrokenWagonWheelEventReccmpS_20260605();
    void OtRunBrokenWagonWheelEventReccmpT_20260605();
};
#pragma pack(pop)

extern "C" JourneyState_BrokenWagonWheelReccmp_20260605* g_journeyState;

#define OT_RESOLVE_WHEEL_AS_INT_20260605 \
    ((ResolveBrokenSupplyIntFn_Wheel_20260605)OtResolveBrokenSupplyEventDependency_RealCpp)

#define OT_RESOLVE_WHEEL_AS_USHORT_20260605 \
    ((ResolveBrokenSupplyUShortFn_Wheel_20260605)OtResolveBrokenSupplyEventDependency_RealCpp)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", on)

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpA_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;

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

    JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpB_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;
        register short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (supply_count = source->wagon_wheels),
             supply_count),
            2);
    }

    JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpC_20260605()
{
    register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
    JourneyState_BrokenWagonWheelReccmp_20260605* source;
    register short supply_count;

    PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38a,
        g_trailEventTempText,
        0x1d);

    short wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         (supply_count = source->wagon_wheels),
         supply_count),
        2);

    JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpD_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;
        register short supply_count;

        LoadStringA(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (supply_count = source->wagon_wheels),
             supply_count),
            2);
    }

    JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpE_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;
        short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (supply_count = source->wagon_wheels),
             supply_count),
            2);
    }

    register JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpF_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;
        register short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            (supply_count =
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 source->wagon_wheels)),
            2);
    }

    register JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
    register char* flags_bytes = reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags = *reinterpret_cast<short*>(flags_bytes);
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpG_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OT_RESOLVE_WHEEL_AS_USHORT_20260605(
            event,
            static_cast<unsigned short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 source->wagon_wheels)),
            2);
    }

    JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpH_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;
        register unsigned short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OT_RESOLVE_WHEEL_AS_USHORT_20260605(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (supply_count = static_cast<unsigned short>(source->wagon_wheels)),
             supply_count),
            2);
    }

    JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpI_20260605()
{
    register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
    JourneyState_BrokenWagonWheelReccmp_20260605* source;
    int supply_count;

    supply_count = PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38a,
        g_trailEventTempText,
        0x1d);

    source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;
    supply_count = source->wagon_wheels;

    short wheels = OT_RESOLVE_WHEEL_AS_INT_20260605(
        event,
        supply_count,
        2);

    register JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpJ_20260605()
{
    union SupplyWord_Wheel_20260605 {
        int full;
        short low;
    };

    register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
    JourneyState_BrokenWagonWheelReccmp_20260605* source;
    SupplyWord_Wheel_20260605 supply;

    supply.full = PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38a,
        g_trailEventTempText,
        0x1d);

    source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;
    supply.low = source->wagon_wheels;

    short wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply.low,
        2);

    register JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpK_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;
        register short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (supply_count = source->wagon_wheels),
             supply_count),
            2);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpL_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;
        register short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38a,
            g_trailEventTempText,
            0x1d);

        wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (supply_count = source->wagon_wheels),
             supply_count),
            2);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpM_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;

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

    JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
    register char* flags_bytes = reinterpret_cast<char*>(journey) + 0x5a;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpN_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;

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

    JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
    register char* flags_bytes = reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags = *reinterpret_cast<short*>(flags_bytes);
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpO_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;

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

    JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
    char* flags_bytes = reinterpret_cast<char*>(journey) + 0x5a;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpP_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;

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

    register JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
    char* flags_bytes = reinterpret_cast<char*>(journey) + 0x5a;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpQ_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;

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

    JourneyState_BrokenWagonWheelReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpR_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;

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

    JourneyState_BrokenWagonWheelReccmp_20260605* journey;
    register short* flags;
    register short route_stop_flags;
    short spare_flag;

    journey = g_journeyState;
    flags = reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x5a);
    route_stop_flags = *flags;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpS_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;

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

    JourneyState_BrokenWagonWheelReccmp_20260605* journey;
    register short* flags;
    short route_stop_flags;
    register short spare_flag;

    journey = g_journeyState;
    flags = reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x5a);
    route_stop_flags = *flags;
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

void TrailEventRunner_BrokenWagonWheelReccmp_20260605::OtRunBrokenWagonWheelEventReccmpT_20260605()
{
    short wheels;
    {
        register TrailEventRunner_BrokenWagonWheelReccmp_20260605* event = this;
        JourneyState_BrokenWagonWheelReccmp_20260605* source;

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

    register JourneyState_BrokenWagonWheelReccmp_20260605* journey;
    register short* flags;
    short route_stop_flags;
    short spare_flag;

    journey = g_journeyState;
    flags = reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x5a);
    route_stop_flags = *flags;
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

#pragma optimize("a", off)
#pragma optimize("", on)

#undef OT_RESOLVE_WHEEL_AS_INT_20260605
#undef OT_RESOLVE_WHEEL_AS_USHORT_20260605

#endif
