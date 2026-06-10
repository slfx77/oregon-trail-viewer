// Default-disabled source-shape probes for OtRunBrokenWagonTongueEvent @ 0x00417350.
//
// Enable only for focused byte comparisons:
// /DOTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260605_RECCMP_WIP
#define OTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_BrokenWagonTongueReccmp_20260605)(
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
extern "C" LoadStringAFn_BrokenWagonTongueReccmp_20260605 PTR_LoadStringA_004177e0;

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
struct JourneyState_BrokenWagonTongueReccmp_20260605 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x46];
    short wagon_tongues;
};

struct TrailEventRunner_BrokenWagonTongueReccmp_20260605 {
    void OtRunBrokenWagonTongueEventReccmpA_20260605();
    void OtRunBrokenWagonTongueEventReccmpB_20260605();
    void OtRunBrokenWagonTongueEventReccmpC_20260605();
    void OtRunBrokenWagonTongueEventReccmpD_20260605();
    void OtRunBrokenWagonTongueEventReccmpE_20260605();
    void OtRunBrokenWagonTongueEventReccmpF_20260605();
    void OtRunBrokenWagonTongueEventReccmpG_20260605();
    void OtRunBrokenWagonTongueEventReccmpH_20260605();
    void OtRunBrokenWagonTongueEventReccmpI_20260605();
    void OtRunBrokenWagonTongueEventReccmpJ_20260605();
    void OtRunBrokenWagonTongueEventReccmpK_20260605();
    void OtRunBrokenWagonTongueEventReccmpL_20260605();
    void OtRunBrokenWagonTongueEventReccmpM_20260605();
    void OtRunBrokenWagonTongueEventReccmpN_20260605();
    void OtRunBrokenWagonTongueEventReccmpO_20260605();
    void OtRunBrokenWagonTongueEventReccmpP_20260605();
};
#pragma pack(pop)

extern "C" JourneyState_BrokenWagonTongueReccmp_20260605* g_journeyState;

#define OT_RESOLVE_AS_INT_20260605 \
    ((ResolveBrokenSupplyIntFn_20260605)OtResolveBrokenSupplyEventDependency_RealCpp)

#define OT_RESOLVE_AS_USHORT_20260605 \
    ((ResolveBrokenSupplyUShortFn_20260605)OtResolveBrokenSupplyEventDependency_RealCpp)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", on)

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpA_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;
        short supply_count;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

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
    register JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpB_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;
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
    register JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpC_20260605()
{
    register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
    JourneyState_BrokenWagonTongueReccmp_20260605* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues),
        8);

    JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpD_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_tongues),
            8);
    }

    JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpE_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;
        short supply_count;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        supply_count = source->wagon_tongues;

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            8);
    }

    JourneyState_BrokenWagonTongueReccmp_20260605* journey;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpF_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

        tongues = OT_RESOLVE_AS_USHORT_20260605(
            event,
            static_cast<unsigned short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 source->wagon_tongues)),
            8);
    }

    register short spare_flag;
    JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpG_20260605()
{
    union SupplyWord_20260605 {
        int full;
        short low;
    };

    register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
    JourneyState_BrokenWagonTongueReccmp_20260605* source;
    SupplyWord_20260605 supply;

    supply.full = LoadStringA(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;
    supply.low = source->wagon_tongues;

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply.low,
        8);

    JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpH_20260605()
{
    register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
    JourneyState_BrokenWagonTongueReccmp_20260605* source;
    int supply_count;

    supply_count = LoadStringA(
        g_appInstance,
        0x38e,
        g_trailEventTempText,
        0x1d);

    source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;
    supply_count = source->wagon_tongues;

    short tongues = OT_RESOLVE_AS_INT_20260605(
        event,
        supply_count,
        8);

    JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpI_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;
        short supply_count;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_tongues);

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            8);
    }

    JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpJ_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;
        short supply_count;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_tongues);

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            8);
    }

    int journey = reinterpret_cast<int>(g_journeyState);
    register short* flags = reinterpret_cast<short*>(journey + 0x5a);
    short route_stop_flags = *flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    *reinterpret_cast<short*>(journey + 0xa2) = tongues;
}

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpK_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;
        short supply_count;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             *reinterpret_cast<short*>(
                 reinterpret_cast<char*>(source) + 0xa2));

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            8);
    }

    JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

    *reinterpret_cast<short*>(
        reinterpret_cast<char*>(journey) + 0xa2) = tongues;
}

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpL_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;
        short* supply_slot;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             (supply_slot = &source->wagon_tongues),
             *supply_slot),
            8);
    }

    JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpM_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            static_cast<short>(
                ((source = g_journeyState),
                 (g_trailEventTextArgument = g_trailEventTempText),
                 source->wagon_tongues)),
            8);
    }

    JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpN_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;
        register unsigned short supply_count;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             static_cast<unsigned short>(source->wagon_tongues));

        tongues = OT_RESOLVE_AS_USHORT_20260605(
            event,
            supply_count,
            8);
    }

    JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpO_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;
        short supply_count;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

        source = g_journeyState;
        g_trailEventTextArgument = g_trailEventTempText;
        supply_count = source->wagon_tongues;
        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            8);
    }

    JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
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

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonTongueReccmp_20260605::
    OtRunBrokenWagonTongueEventReccmpP_20260605()
{
    short tongues;
    {
        register TrailEventRunner_BrokenWagonTongueReccmp_20260605* event = this;
        JourneyState_BrokenWagonTongueReccmp_20260605* source;
        short supply_count;

        LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

        supply_count =
            ((source = g_journeyState),
             (g_trailEventTextArgument = g_trailEventTempText),
             source->wagon_tongues);

        tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
            event,
            supply_count,
            8);
    }

    register JourneyState_BrokenWagonTongueReccmp_20260605* journey = g_journeyState;
    register char* flags_bytes = reinterpret_cast<char*>(journey) + 0x5a;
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

#pragma optimize("a", off)
#pragma optimize("", on)

#undef OT_RESOLVE_AS_INT_20260605
#undef OT_RESOLVE_AS_USHORT_20260605

#endif
