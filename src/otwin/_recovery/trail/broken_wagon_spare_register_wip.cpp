// Isolated semantic recovery candidates for broken-wagon spare-register shaping.
// No ASM/_emit: these variants probe VC4 register allocation around the
// OtResolveBrokenSupplyEventDependency argument and spare-flag tail.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_BrokenWagonSpare)(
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
extern "C" LoadStringAFn_BrokenWagonSpare PTR_LoadStringA_004177e0;

extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);

#pragma pack(push, 1)
struct JourneyState_BrokenWagonSpare {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x42];
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
};

struct TrailEventRunner_BrokenWagonSpare {
    void OtRunBrokenWagonAxleEventAxProbe1_004172d0();
    void OtRunBrokenWagonAxleEventAxProbe2_004172d0();
    void OtRunBrokenWagonAxleEventAxProbe3_004172d0();
    void OtRunBrokenWagonAxleEventAxProbe4_004172d0();
    void OtRunBrokenWagonAxleEventAxProbe5_004172d0();
    void OtRunBrokenWagonTongueEventAxProbe1_00417350();
    void OtRunBrokenWagonTongueEventAxProbe2_00417350();
    void OtRunBrokenWagonTongueEventAxProbe3_00417350();
    void OtRunBrokenWagonTongueEventAxProbe4_00417350();
    void OtRunBrokenWagonTongueEventAxProbe5_00417350();
};
#pragma pack(pop)

extern "C" JourneyState_BrokenWagonSpare* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", on)

void TrailEventRunner_BrokenWagonSpare::OtRunBrokenWagonAxleEventAxProbe1_004172d0()
{
    register TrailEventRunner_BrokenWagonSpare* event = this;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);
    register JourneyState_BrokenWagonSpare* source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        static_cast<unsigned short>(source->wagon_axles),
        4);

    register JourneyState_BrokenWagonSpare* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0) {
        if (axles > 0) {
            if (spare_flag != 0) {
                *flags = static_cast<short>(route_stop_flags ^ 4);
            }
            --axles;
        }
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonSpare::OtRunBrokenWagonAxleEventAxProbe2_004172d0()
{
    register TrailEventRunner_BrokenWagonSpare* event = this;
    JourneyState_BrokenWagonSpare* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         static_cast<unsigned short>(source->wagon_axles)),
        4);

    register JourneyState_BrokenWagonSpare* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0) {
        if (axles > 0) {
            if (spare_flag != 0) {
                *flags = static_cast<short>(route_stop_flags ^ 4);
            }
            --axles;
        }
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonSpare::OtRunBrokenWagonAxleEventAxProbe3_004172d0()
{
    register TrailEventRunner_BrokenWagonSpare* event = this;
    JourneyState_BrokenWagonSpare* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         static_cast<unsigned short>(source->wagon_axles)),
        4);

    register JourneyState_BrokenWagonSpare* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0) {
        if (axles > 0) {
            if (spare_flag != 0) {
                *flags = static_cast<short>(route_stop_flags ^ 4);
            }
            --axles;
        }
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonSpare::OtRunBrokenWagonAxleEventAxProbe4_004172d0()
{
    register TrailEventRunner_BrokenWagonSpare* event = this;
    JourneyState_BrokenWagonSpare* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    register unsigned short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         static_cast<unsigned short>(source->wagon_axles));

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        static_cast<short>(supply_count),
        4);

    JourneyState_BrokenWagonSpare* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonSpare::OtRunBrokenWagonAxleEventAxProbe5_004172d0()
{
    register TrailEventRunner_BrokenWagonSpare* event = this;
    JourneyState_BrokenWagonSpare* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    int supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        static_cast<short>(supply_count),
        4);

    JourneyState_BrokenWagonSpare* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_BrokenWagonSpare::OtRunBrokenWagonTongueEventAxProbe1_00417350()
{
    register TrailEventRunner_BrokenWagonSpare* event = this;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);
    register JourneyState_BrokenWagonSpare* source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        static_cast<unsigned short>(source->wagon_tongues),
        8);

    register JourneyState_BrokenWagonSpare* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 8);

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

void TrailEventRunner_BrokenWagonSpare::OtRunBrokenWagonTongueEventAxProbe2_00417350()
{
    register TrailEventRunner_BrokenWagonSpare* event = this;
    JourneyState_BrokenWagonSpare* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         static_cast<unsigned short>(source->wagon_tongues)),
        8);

    register JourneyState_BrokenWagonSpare* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 8);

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

void TrailEventRunner_BrokenWagonSpare::OtRunBrokenWagonTongueEventAxProbe3_00417350()
{
    register TrailEventRunner_BrokenWagonSpare* event = this;
    JourneyState_BrokenWagonSpare* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         static_cast<unsigned short>(source->wagon_tongues)),
        8);

    register JourneyState_BrokenWagonSpare* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 8);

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

void TrailEventRunner_BrokenWagonSpare::OtRunBrokenWagonTongueEventAxProbe4_00417350()
{
    register TrailEventRunner_BrokenWagonSpare* event = this;
    JourneyState_BrokenWagonSpare* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    register unsigned short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         static_cast<unsigned short>(source->wagon_tongues));

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        static_cast<short>(supply_count),
        8);

    JourneyState_BrokenWagonSpare* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_BrokenWagonSpare::OtRunBrokenWagonTongueEventAxProbe5_00417350()
{
    register TrailEventRunner_BrokenWagonSpare* event = this;
    JourneyState_BrokenWagonSpare* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    int supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        static_cast<short>(supply_count),
        8);

    JourneyState_BrokenWagonSpare* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    register short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 8);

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
