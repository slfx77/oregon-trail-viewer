// Default-disabled source-shape probes for OtRunBrokenWagonAxleEvent @ 0x004172d0.
//
// Enable only for focused byte comparisons:
// /DOTWIN_ENABLE_BROKEN_WAGON_AXLE_EVENT_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_BROKEN_WAGON_AXLE_EVENT_20260605_RECCMP_WIP
#define OTWIN_ENABLE_BROKEN_WAGON_AXLE_EVENT_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_BROKEN_WAGON_AXLE_EVENT_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_BrokenWagonAxleReccmp_20260605)(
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
extern "C" LoadStringAFn_BrokenWagonAxleReccmp_20260605 PTR_LoadStringA_004177e0;

extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);

typedef short (__cdecl *ResolveBrokenSupplyIntFn_20260605)(
    void* event,
    int supply_count,
    unsigned short shortage_flag);

typedef short (__cdecl *ResolveBrokenSupplyUShortFn_20260605)(
    void* event,
    unsigned short supply_count,
    unsigned short shortage_flag);

#pragma pack(push, 1)
struct JourneyState_BrokenWagonAxleReccmp_20260605 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x44];
    short wagon_axles;
};

struct TrailEventRunner_BrokenWagonAxleReccmp_20260605 {
    void OtRunBrokenWagonAxleEventReccmpA_20260605();
    void OtRunBrokenWagonAxleEventReccmpB_20260605();
    void OtRunBrokenWagonAxleEventReccmpC_20260605();
    void OtRunBrokenWagonAxleEventReccmpD_20260605();
    void OtRunBrokenWagonAxleEventReccmpE_20260605();
    void OtRunBrokenWagonAxleEventReccmpF_20260605();
    void OtRunBrokenWagonAxleEventReccmpG_20260605();
    void OtRunBrokenWagonAxleEventReccmpH_20260605();
    void OtRunBrokenWagonAxleEventReccmpI_20260605();
    void OtRunBrokenWagonAxleEventReccmpJ_20260605();
    void OtRunBrokenWagonAxleEventReccmpK_20260605();
    void OtRunBrokenWagonAxleEventReccmpL_20260605();
};
#pragma pack(pop)

extern "C" JourneyState_BrokenWagonAxleReccmp_20260605* g_journeyState;

#define OT_RESOLVE_AS_INT_20260605 \
    ((ResolveBrokenSupplyIntFn_20260605)OtResolveBrokenSupplyEventDependency_RealCpp)

#define OT_RESOLVE_AS_USHORT_20260605 \
    ((ResolveBrokenSupplyUShortFn_20260605)OtResolveBrokenSupplyEventDependency_RealCpp)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", on)

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpA_20260605()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
        JourneyState_BrokenWagonAxleReccmp_20260605* source;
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
    register JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpB_20260605()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
        JourneyState_BrokenWagonAxleReccmp_20260605* source;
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
    register JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpC_20260605()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
        JourneyState_BrokenWagonAxleReccmp_20260605* source;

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
    register JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpD_20260605()
{
    register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
    JourneyState_BrokenWagonAxleReccmp_20260605* source;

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
    register JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpE_20260605()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
        JourneyState_BrokenWagonAxleReccmp_20260605* source;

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

    register JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
    register char* flags_bytes = reinterpret_cast<char*>(journey) + 0x5a;
    short route_stop_flags = *reinterpret_cast<short*>(flags_bytes);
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

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpF_20260605()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
        JourneyState_BrokenWagonAxleReccmp_20260605* source;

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

    JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpG_20260605()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
        JourneyState_BrokenWagonAxleReccmp_20260605* source;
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

    JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpH_20260605()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
        JourneyState_BrokenWagonAxleReccmp_20260605* source;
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
    JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpI_20260605()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
        JourneyState_BrokenWagonAxleReccmp_20260605* source;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        axles = OT_RESOLVE_AS_USHORT_20260605(
            event,
            static_cast<unsigned short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 source->wagon_axles)),
            4);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpJ_20260605()
{
    short axles;
    {
        register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
        JourneyState_BrokenWagonAxleReccmp_20260605* source;
        register unsigned short supply_count;

        PTR_LoadStringA_004177e0(
            g_appInstance,
            0x38c,
            g_trailEventTempText,
            0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             static_cast<unsigned short>(source->wagon_axles));

        axles = OT_RESOLVE_AS_USHORT_20260605(
            event,
            supply_count,
            4);
    }

    register short spare_flag;
    register JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpK_20260605()
{
    register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
    JourneyState_BrokenWagonAxleReccmp_20260605* source;
    int supply_count;

    supply_count = PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;
    supply_count = source->wagon_axles;

    short axles = OT_RESOLVE_AS_INT_20260605(
        event,
        supply_count,
        4);

    register short spare_flag;
    register JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonAxleReccmp_20260605::OtRunBrokenWagonAxleEventReccmpL_20260605()
{
    union SupplyWord_20260605 {
        int full;
        short low;
    };

    register TrailEventRunner_BrokenWagonAxleReccmp_20260605* event = this;
    JourneyState_BrokenWagonAxleReccmp_20260605* source;
    SupplyWord_20260605 supply;

    supply.full = PTR_LoadStringA_004177e0(
        g_appInstance,
        0x38c,
        g_trailEventTempText,
        0x1d);

    source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;
    supply.low = source->wagon_axles;

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply.low,
        4);

    register short spare_flag;
    register JourneyState_BrokenWagonAxleReccmp_20260605* journey = g_journeyState;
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

#pragma optimize("a", off)
#pragma optimize("", on)

#undef OT_RESOLVE_AS_INT_20260605
#undef OT_RESOLVE_AS_USHORT_20260605

#endif
