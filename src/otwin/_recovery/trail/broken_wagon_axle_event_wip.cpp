// Isolated semantic recovery candidates for OtRunBrokenWagonAxleEvent @ 0x004172d0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_004172d0)(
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
extern "C" LoadStringAFn_004172d0 PTR_LoadStringA_004177e0;

extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);

#pragma pack(push, 1)
struct JourneyState_004172d0 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x44];
    short wagon_axles;
};

struct TrailEventRunner_004172d0 {
    void OtRunBrokenWagonAxleEvent_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt2_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt3_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt4_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt5_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt6_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt7_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt8_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt9_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt10_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt11_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt12_004172d0_RealCpp();
    void OtRunBrokenWagonAxleEventAlt13_004172d0_RealCpp();
};
#pragma pack(pop)

extern "C" JourneyState_004172d0* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEvent_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;

    PTR_LoadStringA_004177e0(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);
    register JourneyState_004172d0* source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        source->wagon_axles,
        4);

    register JourneyState_004172d0* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

#pragma optimize("a", on)
void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);
    register JourneyState_004172d0* source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        source->wagon_axles,
        4);

    register JourneyState_004172d0* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt2_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles),
        4);

    register JourneyState_004172d0* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt3_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    register short axles =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles);

    axles = OtResolveBrokenSupplyEventDependency_RealCpp(event, axles, 4);

    register JourneyState_004172d0* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt4_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    register short axles =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles);

    axles = OtResolveBrokenSupplyEventDependency_RealCpp(event, axles, 4);

    register JourneyState_004172d0* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt5_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles),
        4);

    register JourneyState_004172d0* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    register short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt6_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles),
        4);

    JourneyState_004172d0* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt7_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles),
        4);

    register JourneyState_004172d0* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt8_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles),
        4);

    JourneyState_004172d0* journey = g_journeyState;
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

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt9_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    register short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        4);

    JourneyState_004172d0* journey = g_journeyState;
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

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt10_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        supply_count,
        4);

    register JourneyState_004172d0* journey = g_journeyState;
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

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt11_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles),
        4);

    JourneyState_004172d0* journey = g_journeyState;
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

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt12_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         source->wagon_axles),
        4);

    register JourneyState_004172d0* journey = g_journeyState;
    short route_stop_flags = journey->route_stop_flags;
    register short spare_flag = route_stop_flags;
    spare_flag = static_cast<short>(spare_flag & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            journey->route_stop_flags =
                static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

void TrailEventRunner_004172d0::OtRunBrokenWagonAxleEventAlt13_004172d0_RealCpp()
{
    register TrailEventRunner_004172d0* event = this;
    JourneyState_004172d0* source;

    LoadStringA(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);

    register unsigned short supply_count =
        ((source = g_journeyState),
         (g_trailEventTextArgument = g_trailEventTempText),
         static_cast<unsigned short>(source->wagon_axles));

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        static_cast<short>(supply_count),
        4);

    JourneyState_004172d0* journey = g_journeyState;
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
#pragma optimize("a", off)

#pragma optimize("", on)
