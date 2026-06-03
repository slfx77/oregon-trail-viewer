// Isolated WIP source-shape candidates for OtInitializeJourneyRuntime
// @ Oregon32.exe RVA 0x0001a120.
//
// Keep this TU disabled by default. Enable only for focused byte/disasm
// probes with OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260602_WIP.

#ifndef OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260602_WIP
#define OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260602_WIP 0
#endif

#if OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260602_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) void* __stdcall FindResourceA(
    void* instance,
    const void* resource_name,
    const void* resource_type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(
    void* instance,
    void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(
    void* resource_handle);

extern void* __cdecl operator new(unsigned int bytes);
extern void __cdecl operator delete(void* object);

#pragma pack(push, 1)
struct JourneyRuntime_0041a120_20260602 {
    char bytes[0x158];

    JourneyRuntime_0041a120_20260602();
    void OtJourneyInitStateDefaultsDependency_0041a120_20260602();
};

struct RouteDescriptorRuntime_0041a120_20260602 {
    char bytes[0x13c];

    void OtLoadRouteDescriptorDependency_0041a120_20260602(short route_id);
};

struct GraveSiteRuntime_0041a120_20260602 {
    short active_grave_index;
    char reserved_02[0x46];

    GraveSiteRuntime_0041a120_20260602();
    void OtRefreshGraveEpitaphIniCacheDependency_0041a120_20260602();
};
#pragma pack(pop)

extern "C" JourneyRuntime_0041a120_20260602* g_journeyState;
extern "C" RouteDescriptorRuntime_0041a120_20260602* g_activeRouteDescriptor;
extern "C" GraveSiteRuntime_0041a120_20260602* g_graveSiteRuntime;
extern "C" void* g_resourceModule;
extern "C" void* g_cachedTrailResourceHandle;
extern "C" void* g_cachedTrailWeatherResourceData_0041a120_20260602 = 0;
extern "C" const char g_weatherResourceName_0041a120_20260602[] = "WEATHER";

extern "C" void __fastcall OtCopyTrailDateNameTripleDependency_0041a120_20260602(
    JourneyRuntime_0041a120_20260602* journey);
extern "C" void __cdecl OtInitTrailEventTableDependency_0041a120_20260602();

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __fastcall OtCopyTrailDateNameTripleDependency_0041a120_20260602(
    JourneyRuntime_0041a120_20260602*)
{
}

extern "C" void __cdecl OtInitTrailEventTableDependency_0041a120_20260602()
{
}

JourneyRuntime_0041a120_20260602::JourneyRuntime_0041a120_20260602()
{
    OtCopyTrailDateNameTripleDependency_0041a120_20260602(this);
}

void JourneyRuntime_0041a120_20260602::
    OtJourneyInitStateDefaultsDependency_0041a120_20260602()
{
}

void RouteDescriptorRuntime_0041a120_20260602::
    OtLoadRouteDescriptorDependency_0041a120_20260602(short)
{
}

GraveSiteRuntime_0041a120_20260602::GraveSiteRuntime_0041a120_20260602()
{
    active_grave_index = -1;
}

void GraveSiteRuntime_0041a120_20260602::
    OtRefreshGraveEpitaphIniCacheDependency_0041a120_20260602()
{
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260602_Candidate()
{
    JourneyRuntime_0041a120_20260602* journey;
    RouteDescriptorRuntime_0041a120_20260602* route;
    GraveSiteRuntime_0041a120_20260602* graves;
    void* module;
    void* resource_info;

    if (g_journeyState == 0) {
        journey = new JourneyRuntime_0041a120_20260602;
        g_journeyState = journey;
    }

    if (g_activeRouteDescriptor == 0) {
        route = static_cast<RouteDescriptorRuntime_0041a120_20260602*>(
            operator new(sizeof(RouteDescriptorRuntime_0041a120_20260602)));
        g_activeRouteDescriptor = route;
    }

    if (g_graveSiteRuntime == 0) {
        graves = new GraveSiteRuntime_0041a120_20260602;
        g_graveSiteRuntime = graves;
    }

    resource_info = FindResourceA(
        module,
        ((module = *(void* volatile*)&g_resourceModule),
         g_weatherResourceName_0041a120_20260602),
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260602 =
        LockResource(g_cachedTrailResourceHandle);

    OtInitTrailEventTableDependency_0041a120_20260602();

    if (g_journeyState != 0) {
        g_journeyState->OtJourneyInitStateDefaultsDependency_0041a120_20260602();
    }
    route = g_activeRouteDescriptor;
    if (route != 0) {
        route->OtLoadRouteDescriptorDependency_0041a120_20260602(0);
    }
    if (g_graveSiteRuntime != 0) {
        g_graveSiteRuntime->
            OtRefreshGraveEpitaphIniCacheDependency_0041a120_20260602();
    }
}

#pragma optimize("", on)

#endif
