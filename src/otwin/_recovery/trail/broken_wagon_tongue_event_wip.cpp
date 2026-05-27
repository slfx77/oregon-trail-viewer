// Isolated semantic recovery candidates for OtRunBrokenWagonTongueEvent @ 0x00417350.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_00417350)(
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
extern "C" LoadStringAFn_00417350 PTR_LoadStringA_004177e0;

extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);

#pragma pack(push, 1)
struct JourneyState_00417350 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x46];
    short wagon_tongues;
};

struct TrailEventRunner_00417350 {
    void OtRunBrokenWagonTongueEvent_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt1_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt2_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt3_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt4_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt5_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt6_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt7_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt8_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt9_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt10_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt11_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt12_00417350_RealCpp();
    void OtRunBrokenWagonTongueEventAlt13_00417350_RealCpp();
};
#pragma pack(pop)

extern "C" JourneyState_00417350* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEvent_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;

    PTR_LoadStringA_004177e0(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);
    register JourneyState_00417350* source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        source->wagon_tongues,
        8);

    register JourneyState_00417350* journey = g_journeyState;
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

#pragma optimize("a", on)
void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt1_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);
    register JourneyState_00417350* source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        source->wagon_tongues,
        8);

    register JourneyState_00417350* journey = g_journeyState;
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

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt2_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues),
        8);

    register JourneyState_00417350* journey = g_journeyState;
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

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt3_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    register short tongues =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues);

    tongues = OtResolveBrokenSupplyEventDependency_RealCpp(event, tongues, 8);

    register JourneyState_00417350* journey = g_journeyState;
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

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt4_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    register short tongues =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues);

    tongues = OtResolveBrokenSupplyEventDependency_RealCpp(event, tongues, 8);

    register JourneyState_00417350* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = static_cast<short>(route_stop_flags & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt5_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues),
        8);

    register JourneyState_00417350* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = static_cast<short>(route_stop_flags & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt6_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues),
        8);

    JourneyState_00417350* journey = g_journeyState;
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

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt7_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues),
        8);

    register JourneyState_00417350* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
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

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt8_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues),
        8);

    JourneyState_00417350* journey = g_journeyState;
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

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt9_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        8);

    JourneyState_00417350* journey = g_journeyState;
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

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt10_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        8);

    register JourneyState_00417350* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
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

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt11_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues),
        8);

    JourneyState_00417350* journey = g_journeyState;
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

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt12_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_tongues),
        8);

    register JourneyState_00417350* journey = g_journeyState;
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

void TrailEventRunner_00417350::OtRunBrokenWagonTongueEventAlt13_00417350_RealCpp()
{
    register TrailEventRunner_00417350* event = this;
    JourneyState_00417350* source;

    LoadStringA(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);

    register unsigned short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         static_cast<unsigned short>(source->wagon_tongues));

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        static_cast<short>(supply_count),
        8);

    JourneyState_00417350* journey = g_journeyState;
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
