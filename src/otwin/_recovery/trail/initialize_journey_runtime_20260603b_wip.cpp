// Isolated WIP source-shape candidates for OtInitializeJourneyRuntime
// @ Oregon32.exe RVA 0x0001a120.
//
// Keep this TU disabled by default. Enable only for focused byte/disasm
// probes with OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260603B_WIP.

#ifndef OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260603B_WIP
#define OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260603B_WIP 0
#endif

#if OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260603B_WIP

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
struct JourneyRuntime_0041a120_20260603b {
    char bytes[0x158];

    JourneyRuntime_0041a120_20260603b();
    void OtJourneyInitStateDefaultsDependency_0041a120_20260603b();
};

struct RouteDescriptorRuntime_0041a120_20260603b {
    char bytes[0x13c];

    void OtLoadRouteDescriptorDependency_0041a120_20260603b(short route_id);
};

struct GraveSiteRuntime_0041a120_20260603b {
    short active_grave_index;
    char reserved_02[0x46];

    GraveSiteRuntime_0041a120_20260603b();
    void OtRefreshGraveEpitaphIniCacheDependency_0041a120_20260603b();
};
#pragma pack(pop)

extern "C" JourneyRuntime_0041a120_20260603b* g_journeyState;
extern "C" RouteDescriptorRuntime_0041a120_20260603b* g_activeRouteDescriptor;
extern "C" GraveSiteRuntime_0041a120_20260603b* g_graveSiteRuntime;
extern "C" void* g_resourceModule;
extern "C" void* g_cachedTrailResourceHandle;
extern "C" void* g_cachedTrailWeatherResourceData_0041a120_20260603b = 0;
extern "C" const char g_weatherResourceName_0041a120_20260603b[] = "WEATHER";

extern "C" void __fastcall OtCopyTrailDateNameTripleDependency_0041a120_20260603b(
    JourneyRuntime_0041a120_20260603b* journey);
extern "C" void __cdecl OtInitTrailEventTableDependency_0041a120_20260603b();

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __fastcall OtCopyTrailDateNameTripleDependency_0041a120_20260603b(
    JourneyRuntime_0041a120_20260603b*)
{
}

extern "C" void __cdecl OtInitTrailEventTableDependency_0041a120_20260603b()
{
}

JourneyRuntime_0041a120_20260603b::JourneyRuntime_0041a120_20260603b()
{
    OtCopyTrailDateNameTripleDependency_0041a120_20260603b(this);
}

void JourneyRuntime_0041a120_20260603b::
    OtJourneyInitStateDefaultsDependency_0041a120_20260603b()
{
}

void RouteDescriptorRuntime_0041a120_20260603b::
    OtLoadRouteDescriptorDependency_0041a120_20260603b(short)
{
}

GraveSiteRuntime_0041a120_20260603b::GraveSiteRuntime_0041a120_20260603b()
{
    active_grave_index = -1;
}

void GraveSiteRuntime_0041a120_20260603b::
    OtRefreshGraveEpitaphIniCacheDependency_0041a120_20260603b()
{
}

#define OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B() \
    if (g_journeyState == 0) { \
        journey = new JourneyRuntime_0041a120_20260603b; \
        g_journeyState = journey; \
    } \
    if (g_activeRouteDescriptor == 0) { \
        route = static_cast<RouteDescriptorRuntime_0041a120_20260603b*>( \
            operator new(sizeof(RouteDescriptorRuntime_0041a120_20260603b))); \
        g_activeRouteDescriptor = route; \
    } \
    if (g_graveSiteRuntime == 0) { \
        graves = new GraveSiteRuntime_0041a120_20260603b; \
        g_graveSiteRuntime = graves; \
    }

#define OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B() \
    OtInitTrailEventTableDependency_0041a120_20260603b(); \
    if (g_journeyState != 0) { \
        g_journeyState->OtJourneyInitStateDefaultsDependency_0041a120_20260603b(); \
    } \
    route = g_activeRouteDescriptor; \
    if (route != 0) { \
        route->OtLoadRouteDescriptorDependency_0041a120_20260603b(0); \
    } \
    if (g_graveSiteRuntime != 0) { \
        g_graveSiteRuntime-> \
            OtRefreshGraveEpitaphIniCacheDependency_0041a120_20260603b(); \
    }

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_GlobalFirstArg()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    module = g_resourceModule;
    resource_info = FindResourceA(
        g_resourceModule,
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_DirectGlobals()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        g_resourceModule,
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle = LoadResource(g_resourceModule, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_DirectThenLocal()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        g_resourceModule,
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    module = g_resourceModule;
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_RegisterModule()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    module = g_resourceModule;
    resource_info = FindResourceA(
        g_resourceModule,
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_TypeLocal()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* module;
    void* resource_info;
    const void* resource_type;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_type = reinterpret_cast<const void*>(0x4b0);
    module = g_resourceModule;
    resource_info = FindResourceA(
        g_resourceModule,
        g_weatherResourceName_0041a120_20260603b,
        resource_type);
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_VolatileGlobal()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        *(void* volatile*)&g_resourceModule,
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    module = g_resourceModule;
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_RegisterAssignInCall()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        (module = g_resourceModule),
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_RegisterCommaNameAssign()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        module,
        ((module = *(void* volatile*)&g_resourceModule),
         g_weatherResourceName_0041a120_20260603b),
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_TypeAssignInCall()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* module;
    void* resource_info;
    const void* resource_type;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_type = reinterpret_cast<const void*>(0x4b0);
    resource_info = FindResourceA(
        (module = g_resourceModule),
        g_weatherResourceName_0041a120_20260603b,
        resource_type);
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_TypeCommaNameAssign()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* module;
    void* resource_info;
    const void* resource_type;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_type = reinterpret_cast<const void*>(0x4b0);
    resource_info = FindResourceA(
        module,
        ((module = *(void* volatile*)&g_resourceModule),
         g_weatherResourceName_0041a120_20260603b),
        resource_type);
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_RegisterDirectThenLocal()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        g_resourceModule,
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    module = g_resourceModule;
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_RegisterLoadAssign()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        g_resourceModule,
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle =
        LoadResource((module = g_resourceModule), resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_TypeFirstLocal()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    const void* resource_type;
    void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_type = reinterpret_cast<const void*>(0x4b0);
    module = g_resourceModule;
    resource_info = FindResourceA(
        g_resourceModule,
        g_weatherResourceName_0041a120_20260603b,
        resource_type);
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_DirectFirstSecondAssign()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        g_resourceModule,
        ((module = g_resourceModule), g_weatherResourceName_0041a120_20260603b),
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_RegisterDirectFirstSecondAssign()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        g_resourceModule,
        ((module = g_resourceModule), g_weatherResourceName_0041a120_20260603b),
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_RegisterVolatileFirstArgAssign()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        (module = *(void* volatile*)&g_resourceModule),
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_VolatileFirstArgAssign()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        (module = *(void* volatile*)&g_resourceModule),
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_RegisterVolatileTypeFirstArg()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;
    void* resource_info;
    const void* resource_type;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_type = reinterpret_cast<const void*>(0x4b0);
    resource_info = FindResourceA(
        (module = *(void* volatile*)&g_resourceModule),
        g_weatherResourceName_0041a120_20260603b,
        resource_type);
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_VolatileTypeFirstArg()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* module;
    void* resource_info;
    const void* resource_type;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_type = reinterpret_cast<const void*>(0x4b0);
    resource_info = FindResourceA(
        (module = *(void* volatile*)&g_resourceModule),
        g_weatherResourceName_0041a120_20260603b,
        resource_type);
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260604_NestedGlobals()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    g_cachedTrailResourceHandle = LoadResource(
        g_resourceModule,
        FindResourceA(
            g_resourceModule,
            g_weatherResourceName_0041a120_20260603b,
            reinterpret_cast<const void*>(0x4b0)));
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260604_NestedRegisterOuter()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    g_cachedTrailResourceHandle = LoadResource(
        (module = g_resourceModule),
        FindResourceA(
            g_resourceModule,
            g_weatherResourceName_0041a120_20260603b,
            reinterpret_cast<const void*>(0x4b0)));
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260604_NestedRegisterBoth()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    module = g_resourceModule;
    g_cachedTrailResourceHandle = LoadResource(
        module,
        FindResourceA(
            module,
            g_weatherResourceName_0041a120_20260603b,
            reinterpret_cast<const void*>(0x4b0)));
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260604_PointerAliasNested()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void** module_slot;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    module_slot = &g_resourceModule;
    g_cachedTrailResourceHandle = LoadResource(
        *module_slot,
        FindResourceA(
            *module_slot,
            g_weatherResourceName_0041a120_20260603b,
            reinterpret_cast<const void*>(0x4b0)));
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260604_RegisterPointerAliasNested()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void** module_slot;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    module_slot = &g_resourceModule;
    g_cachedTrailResourceHandle = LoadResource(
        *module_slot,
        FindResourceA(
            *module_slot,
            g_weatherResourceName_0041a120_20260603b,
            reinterpret_cast<const void*>(0x4b0)));
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260604_PointerAliasSplit()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void** module_slot;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    module_slot = &g_resourceModule;
    resource_info = FindResourceA(
        *module_slot,
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    g_cachedTrailResourceHandle = LoadResource(*module_slot, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

#pragma optimize("t", off)
#pragma optimize("s", on)

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_SizeModeTypeLocal()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* module;
    void* resource_info;
    const void* resource_type;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_type = reinterpret_cast<const void*>(0x4b0);
    module = g_resourceModule;
    resource_info = FindResourceA(
        g_resourceModule,
        g_weatherResourceName_0041a120_20260603b,
        resource_type);
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260603b_SizeModeDirectThenLocal()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    void* module;
    void* resource_info;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    resource_info = FindResourceA(
        g_resourceModule,
        g_weatherResourceName_0041a120_20260603b,
        reinterpret_cast<const void*>(0x4b0));
    module = g_resourceModule;
    g_cachedTrailResourceHandle = LoadResource(module, resource_info);
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260604_SizeModeNestedGlobals()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    g_cachedTrailResourceHandle = LoadResource(
        g_resourceModule,
        FindResourceA(
            g_resourceModule,
            g_weatherResourceName_0041a120_20260603b,
            reinterpret_cast<const void*>(0x4b0)));
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260604_SizeModeNestedRegisterOuter()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    g_cachedTrailResourceHandle = LoadResource(
        (module = g_resourceModule),
        FindResourceA(
            g_resourceModule,
            g_weatherResourceName_0041a120_20260603b,
            reinterpret_cast<const void*>(0x4b0)));
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

extern "C" void __cdecl
OtInitializeJourneyRuntime_0001a120_20260604_SizeModeNestedRegisterBoth()
{
    JourneyRuntime_0041a120_20260603b* journey;
    RouteDescriptorRuntime_0041a120_20260603b* route;
    GraveSiteRuntime_0041a120_20260603b* graves;
    register void* module;

    OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B();

    module = g_resourceModule;
    g_cachedTrailResourceHandle = LoadResource(
        module,
        FindResourceA(
            module,
            g_weatherResourceName_0041a120_20260603b,
            reinterpret_cast<const void*>(0x4b0)));
    g_cachedTrailWeatherResourceData_0041a120_20260603b =
        LockResource(g_cachedTrailResourceHandle);

    OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B();
}

#pragma optimize("s", off)
#pragma optimize("t", on)

#undef OTWIN_INITIALIZE_JOURNEY_POSTCALLS_20260603B
#undef OTWIN_INITIALIZE_JOURNEY_ALLOCATIONS_20260603B

#pragma optimize("", on)

#endif
