// Isolated recovery candidates for OtResolveActiveTrailOverlay.
//
// Keep this TU disabled by default after unsuccessful probing so candidate
// link order remains stable for the accepted manifest row.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260602_WIP
#define OTWIN_ENABLE_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260602_WIP 0
#endif

#if OTWIN_ENABLE_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260602_WIP

#pragma pack(push, 1)
struct RouteDescriptor_0042a8a0_20260602 {
    char reserved_000[0x12];
    short primary_successor;
    char reserved_014[2];
    short alternate_successor;
    char reserved_018[0x10a];
    unsigned short route_strip_state;
};

struct JourneyState_0042a8a0_20260602 {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
};

struct TrailBranchVariant_0042a8a0_20260602 {
    void OtSelectTrailBranchVariantDependency_20260602();
};

struct TrailRouteSceneStrip_0042a8a0_20260602 {
    void OtUpdateTrailRouteSceneStripStateDependency_20260602(
        void* resource_module,
        unsigned int route_strip_state);
};

struct TrailActiveOverlayState_0042a8a0_20260602 {
    char reserved_000[0x078c];
    TrailBranchVariant_0042a8a0_20260602* branch_variant;
    char reserved_790[0x0280];
    TrailRouteSceneStrip_0042a8a0_20260602* route_scene_strip;

    int OtResolveActiveTrailOverlayAlt4_20260602_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt5_20260602_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt6_20260602_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt7_20260602_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt8_20260602_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt9_20260602_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt10_20260602_RealCpp(void* owner_window);
};
#pragma pack(pop)

#ifdef OTWIN_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260602_MINI_SUPPORT
extern "C" RouteDescriptor_0042a8a0_20260602* g_activeRouteDescriptor = 0;
extern "C" JourneyState_0042a8a0_20260602* g_journeyState = 0;
extern "C" int g_trailProgressStopPending = 0;
extern "C" void* g_resourceModule = 0;
#else
extern "C" RouteDescriptor_0042a8a0_20260602* g_activeRouteDescriptor;
extern "C" JourneyState_0042a8a0_20260602* g_journeyState;
extern "C" int g_trailProgressStopPending;
extern "C" void* g_resourceModule;
#endif
extern "C" volatile int g_resolveActiveTrailOverlaySink_20260602 = 0;

extern "C" void* (__stdcall *PTR_GetParent_0042a8a0)(void* window);
extern "C" int (__stdcall *PTR_PostMessageA_0042a8a0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

extern "C" int __stdcall OtRunTrailDivideChoiceDialogDependency_0042a8a0(
    void*);

extern "C" void __stdcall OtAdvanceToNextRouteSegmentDependency_0042a8a0(
    int);

#pragma optimize("s", off)
#pragma optimize("t", on)

int TrailActiveOverlayState_0042a8a0_20260602::
    OtResolveActiveTrailOverlayAlt4_20260602_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260602* state = this;
    register void* window;
    int choice;
    unsigned int strip_state;

    if (g_activeRouteDescriptor->alternate_successor > 0) {
        window = owner_window;
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(window);
    } else {
        choice = 0;
        window = owner_window;
    }

    if ((short)choice != 0) {
        if (g_activeRouteDescriptor->alternate_successor != 0x12) {
            goto normal_route;
        }
    } else {
        if (g_activeRouteDescriptor->primary_successor != 0x12) {
            goto normal_route;
        }
    }

    PTR_PostMessageA_0042a8a0(
        PTR_GetParent_0042a8a0(window),
        0x475,
        0,
        0);
    return 100;

normal_route:
    if ((g_journeyState->route_stop_flags & 0x10) == 0) {
        OtAdvanceToNextRouteSegmentDependency_0042a8a0(choice);
        g_trailProgressStopPending = 0;
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260602();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260602(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260602::
    OtResolveActiveTrailOverlayAlt5_20260602_RealCpp(void* owner_window)
{
    int choice;
    unsigned int strip_state;

    if (g_activeRouteDescriptor->alternate_successor > 0) {
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(owner_window);
    } else {
        choice = 0;
    }

    if ((short)choice == 0) {
        if (g_activeRouteDescriptor->primary_successor != 0x12) {
            goto normal_route;
        }
    } else {
        if (g_activeRouteDescriptor->alternate_successor != 0x12) {
            goto normal_route;
        }
    }

    PTR_PostMessageA_0042a8a0(
        PTR_GetParent_0042a8a0(owner_window),
        0x475,
        0,
        0);
    return 100;

normal_route:
    if ((g_journeyState->route_stop_flags & 0x10) == 0) {
        OtAdvanceToNextRouteSegmentDependency_0042a8a0(choice);
        g_trailProgressStopPending = 0;
        branch_variant->OtSelectTrailBranchVariantDependency_20260602();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260602(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260602::
    OtResolveActiveTrailOverlayAlt6_20260602_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260602* state = this;
    register void* window;
    int choice;
    RouteDescriptor_0042a8a0_20260602* route;
    unsigned int strip_state;

    if (g_activeRouteDescriptor->alternate_successor > 0) {
        window = owner_window;
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(window);
    } else {
        choice = 0;
        window = owner_window;
    }

    route = g_activeRouteDescriptor;
    if ((short)choice != 0) {
        if (route->alternate_successor != 0x12) {
            goto normal_route;
        }
    } else {
        if (route->primary_successor != 0x12) {
            goto normal_route;
        }
    }

    PTR_PostMessageA_0042a8a0(
        PTR_GetParent_0042a8a0(window),
        0x475,
        0,
        0);
    return 100;

normal_route:
    if ((g_journeyState->route_stop_flags & 0x10) == 0) {
        OtAdvanceToNextRouteSegmentDependency_0042a8a0(choice);
        g_trailProgressStopPending = 0;
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260602();
        route = g_activeRouteDescriptor;
        strip_state = route->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260602(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260602::
    OtResolveActiveTrailOverlayAlt7_20260602_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260602* state = this;
    register void* window;
    int choice;
    unsigned int strip_state;

    if (g_activeRouteDescriptor->alternate_successor > 0) {
        window = owner_window;
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(window);
    } else {
        choice = 0;
        window = owner_window;
    }

    if ((short)choice != 0) {
        goto check_alternate;
    }

    if (g_activeRouteDescriptor->primary_successor != 0x12) {
        goto normal_route;
    }

    goto post_handoff;

check_alternate:
    if (g_activeRouteDescriptor->alternate_successor != 0x12) {
        goto normal_route;
    }

post_handoff:
    PTR_PostMessageA_0042a8a0(
        PTR_GetParent_0042a8a0(window),
        0x475,
        0,
        0);
    return 100;

normal_route:
    if ((g_journeyState->route_stop_flags & 0x10) == 0) {
        OtAdvanceToNextRouteSegmentDependency_0042a8a0(choice);
        g_trailProgressStopPending = 0;
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260602();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260602(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

#pragma optimize("g", off)
int TrailActiveOverlayState_0042a8a0_20260602::
    OtResolveActiveTrailOverlayAlt8_20260602_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260602* state = this;
    register void* window;
    int choice;
    unsigned int strip_state;

    if (g_activeRouteDescriptor->alternate_successor > 0) {
        window = owner_window;
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(window);
    } else {
        choice = 0;
        window = owner_window;
    }

    if ((short)choice != 0) {
        goto check_alternate;
    }

    if (g_activeRouteDescriptor->primary_successor != 0x12) {
        goto normal_route;
    }

    goto post_handoff;

check_alternate:
    if (g_activeRouteDescriptor->alternate_successor != 0x12) {
        goto normal_route;
    }

post_handoff:
    PTR_PostMessageA_0042a8a0(
        PTR_GetParent_0042a8a0(window),
        0x475,
        0,
        0);
    return 100;

normal_route:
    if ((g_journeyState->route_stop_flags & 0x10) == 0) {
        OtAdvanceToNextRouteSegmentDependency_0042a8a0(choice);
        g_trailProgressStopPending = 0;
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260602();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260602(
            g_resourceModule,
            strip_state);
    }

    return 0;
}
#pragma optimize("g", on)

#pragma optimize("", off)
int TrailActiveOverlayState_0042a8a0_20260602::
    OtResolveActiveTrailOverlayAlt9_20260602_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260602* state = this;
    register void* window;
    int choice;
    unsigned int strip_state;

    if (g_activeRouteDescriptor->alternate_successor > 0) {
        window = owner_window;
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(window);
    } else {
        choice = 0;
        window = owner_window;
    }

    if ((short)choice != 0) {
        goto check_alternate;
    }

    if (g_activeRouteDescriptor->primary_successor != 0x12) {
        goto normal_route;
    }

    goto post_handoff;

check_alternate:
    if (g_activeRouteDescriptor->alternate_successor != 0x12) {
        goto normal_route;
    }

post_handoff:
    PTR_PostMessageA_0042a8a0(
        PTR_GetParent_0042a8a0(window),
        0x475,
        0,
        0);
    return 100;

normal_route:
    if ((g_journeyState->route_stop_flags & 0x10) == 0) {
        OtAdvanceToNextRouteSegmentDependency_0042a8a0(choice);
        g_trailProgressStopPending = 0;
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260602();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260602(
            g_resourceModule,
            strip_state);
    }

    return 0;
}
#pragma optimize("", on)

int TrailActiveOverlayState_0042a8a0_20260602::
    OtResolveActiveTrailOverlayAlt10_20260602_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260602* state = this;
    register void* window;
    int choice;
    short successor;
    unsigned int strip_state;

    if (g_activeRouteDescriptor->alternate_successor > 0) {
        window = owner_window;
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(window);
    } else {
        choice = 0;
        window = owner_window;
    }

    if ((short)choice == 0) {
        successor = g_activeRouteDescriptor->primary_successor;
    } else {
        successor = g_activeRouteDescriptor->alternate_successor;
    }

    if (successor == 0x12) {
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
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260602();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260602(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

void TrailBranchVariant_0042a8a0_20260602::
    OtSelectTrailBranchVariantDependency_20260602()
{
    g_resolveActiveTrailOverlaySink_20260602 = 1;
}

void TrailRouteSceneStrip_0042a8a0_20260602::
    OtUpdateTrailRouteSceneStripStateDependency_20260602(void*, unsigned int)
{
    g_resolveActiveTrailOverlaySink_20260602 = 1;
}

#pragma optimize("", on)

#endif
