// Semantic candidates for OtResolveActiveTrailOverlay.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct RouteDescriptor_0042a8a0 {
    char reserved_000[0x12];
    short primary_successor;
    char reserved_014[2];
    short alternate_successor;
    char reserved_018[0x10a];
    unsigned short route_strip_state;
};

struct JourneyState_0042a8a0 {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
};

struct TrailBranchVariant_0042a8a0 {
    void OtSelectTrailBranchVariantDependency_0042a8a0();
};

struct TrailRouteSceneStrip_0042a8a0 {
    void OtUpdateTrailRouteSceneStripStateDependency_0042a8a0(
        void* resource_module,
        unsigned short route_strip_state);
};

struct TrailActiveOverlayState_0042a8a0 {
    char reserved_000[0x078c];
    TrailBranchVariant_0042a8a0* branch_variant;
    char reserved_790[0x0280];
    TrailRouteSceneStrip_0042a8a0* route_scene_strip;

    int OtResolveActiveTrailOverlay_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt2_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt3_RealCpp(void* owner_window);
};
#pragma pack(pop)

extern "C" RouteDescriptor_0042a8a0* g_activeRouteDescriptor;
extern "C" JourneyState_0042a8a0* g_journeyState;
extern "C" int g_trailProgressStopPending;
extern "C" void* g_resourceModule;
extern "C" volatile int g_resolveActiveTrailOverlaySink_0042a8a0 = 0;

extern "C" void* (__stdcall *PTR_GetParent_0042a8a0)(void* window) = 0;
extern "C" int (__stdcall *PTR_PostMessageA_0042a8a0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam) = 0;

extern "C" int __stdcall OtRunTrailDivideChoiceDialogDependency_0042a8a0(
    void*);

extern "C" void __stdcall OtAdvanceToNextRouteSegmentDependency_0042a8a0(
    int);

#pragma optimize("s", off)
#pragma optimize("t", on)

#pragma optimize("a", on)
// Resolves a pending trail divide, posts the river handoff sentinel, or
// advances the normal trail route and refreshes route-strip state.
int TrailActiveOverlayState_0042a8a0::OtResolveActiveTrailOverlay_RealCpp(
    void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0* state = this;
    register void* window;
    int choice;

    if (g_activeRouteDescriptor->alternate_successor <= 0) {
        choice = 0;
        window = owner_window;
    } else {
        window = owner_window;
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(window);
    }

    if ((short)choice == 0) {
        if (g_activeRouteDescriptor->primary_successor == 0x12) {
            PTR_PostMessageA_0042a8a0(
                PTR_GetParent_0042a8a0(window),
                0x475,
                0,
                0);
            return 100;
        }
    } else if (g_activeRouteDescriptor->alternate_successor == 0x12) {
        PTR_PostMessageA_0042a8a0(
            PTR_GetParent_0042a8a0(window),
            0x475,
            0,
            0);
        return 100;
    }

    if ((g_journeyState->route_stop_flags & 0x10) == 0) {
        OtAdvanceToNextRouteSegmentDependency_0042a8a0(choice);
        g_trailProgressStopPending = 0;
        state->branch_variant->OtSelectTrailBranchVariantDependency_0042a8a0();
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_0042a8a0(
            g_resourceModule,
            g_activeRouteDescriptor->route_strip_state);
    }

    return 0;
}
#pragma optimize("a", off)

int TrailActiveOverlayState_0042a8a0::OtResolveActiveTrailOverlayAlt2_RealCpp(
    void* owner_window)
{
    int choice;

    if (g_activeRouteDescriptor->alternate_successor < 1) {
        choice = 0;
    } else {
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(owner_window);
    }

    if ((short)choice == 0) {
        if (g_activeRouteDescriptor->primary_successor == 0x12) {
            PTR_PostMessageA_0042a8a0(
                PTR_GetParent_0042a8a0(owner_window),
                0x475,
                0,
                0);
            return 100;
        }
    } else if (g_activeRouteDescriptor->alternate_successor == 0x12) {
        PTR_PostMessageA_0042a8a0(
            PTR_GetParent_0042a8a0(owner_window),
            0x475,
            0,
            0);
        return 100;
    }

    if ((g_journeyState->route_stop_flags & 0x10) == 0) {
        OtAdvanceToNextRouteSegmentDependency_0042a8a0(choice);
        g_trailProgressStopPending = 0;
        branch_variant->OtSelectTrailBranchVariantDependency_0042a8a0();
        route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_0042a8a0(
            g_resourceModule,
            g_activeRouteDescriptor->route_strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0::OtResolveActiveTrailOverlayAlt3_RealCpp(
    void* owner_window)
{
    int choice;
    short successor;

    if (g_activeRouteDescriptor->alternate_successor <= 0) {
        choice = 0;
    } else {
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(owner_window);
    }

    if ((short)choice == 0) {
        successor = g_activeRouteDescriptor->primary_successor;
    } else {
        successor = g_activeRouteDescriptor->alternate_successor;
    }

    if (successor == 0x12) {
        PTR_PostMessageA_0042a8a0(
            PTR_GetParent_0042a8a0(owner_window),
            0x475,
            0,
            0);
        return 100;
    }

    if ((g_journeyState->route_stop_flags & 0x10) == 0) {
        OtAdvanceToNextRouteSegmentDependency_0042a8a0(choice);
        g_trailProgressStopPending = 0;
        branch_variant->OtSelectTrailBranchVariantDependency_0042a8a0();
        route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_0042a8a0(
            g_resourceModule,
            g_activeRouteDescriptor->route_strip_state);
    }

    return 0;
}

extern "C" int __stdcall OtRunTrailDivideChoiceDialogDependency_0042a8a0(
    void*)
{
    g_resolveActiveTrailOverlaySink_0042a8a0 = 1;
    return 0;
}

extern "C" void __stdcall OtAdvanceToNextRouteSegmentDependency_0042a8a0(
    int)
{
    g_resolveActiveTrailOverlaySink_0042a8a0 = 1;
}

void TrailBranchVariant_0042a8a0::OtSelectTrailBranchVariantDependency_0042a8a0()
{
    g_resolveActiveTrailOverlaySink_0042a8a0 = 1;
}

void TrailRouteSceneStrip_0042a8a0::OtUpdateTrailRouteSceneStripStateDependency_0042a8a0(
    void*,
    unsigned short)
{
    g_resolveActiveTrailOverlaySink_0042a8a0 = 1;
}

#pragma optimize("", on)
