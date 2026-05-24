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
#pragma optimize("a", off)

#pragma optimize("", on)
