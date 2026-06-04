// Isolated recovery candidates for OtResolveActiveTrailOverlay.
//
// Disabled by default so ordinary candidate builds keep the accepted manifest
// row/link order. Enable only while probing this function's source shape.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260603_WIP
#define OTWIN_ENABLE_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260603_WIP 0
#endif

#if OTWIN_ENABLE_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260603_WIP

#pragma pack(push, 1)
struct RouteDescriptor_0042a8a0_20260603 {
    char reserved_000[0x12];
    short primary_successor;
    char reserved_014[2];
    short alternate_successor;
    char reserved_018[0x10a];
    unsigned short route_strip_state;
};

struct JourneyState_0042a8a0_20260603 {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
};

struct TrailBranchVariant_0042a8a0_20260603 {
    void OtSelectTrailBranchVariantDependency_20260603();
};

struct TrailRouteSceneStrip_0042a8a0_20260603 {
    void OtUpdateTrailRouteSceneStripStateDependency_20260603(
        void* resource_module,
        unsigned int route_strip_state);
};

struct TrailActiveOverlayState_0042a8a0_20260603 {
    char reserved_000[0x078c];
    TrailBranchVariant_0042a8a0_20260603* branch_variant;
    char reserved_790[0x0280];
    TrailRouteSceneStrip_0042a8a0_20260603* route_scene_strip;

    int OtResolveActiveTrailOverlayAlt11_20260603_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt12_20260603_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt13_20260603_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt14_20260603_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt15_20260603_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt16_20260603_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt17_20260603_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt18_20260603_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt19_20260603_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt20_20260603_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt21_20260603_RealCpp(void* owner_window);
    int OtResolveActiveTrailOverlayAlt22_20260603_RealCpp(void* owner_window);
};
#pragma pack(pop)

#ifdef OTWIN_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260603_MINI_SUPPORT
extern "C" RouteDescriptor_0042a8a0_20260603* g_activeRouteDescriptor = 0;
extern "C" JourneyState_0042a8a0_20260603* g_journeyState = 0;
extern "C" int g_trailProgressStopPending = 0;
extern "C" void* g_resourceModule = 0;
#else
extern "C" RouteDescriptor_0042a8a0_20260603* g_activeRouteDescriptor;
extern "C" JourneyState_0042a8a0_20260603* g_journeyState;
extern "C" int g_trailProgressStopPending;
extern "C" void* g_resourceModule;
#endif
extern "C" volatile int g_resolveActiveTrailOverlaySink_20260603 = 0;

#ifdef OTWIN_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260603_MINI_SUPPORT
extern "C" void* (__stdcall *PTR_GetParent_0042a8a0)(void* window) = 0;
extern "C" int (__stdcall *PTR_PostMessageA_0042a8a0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam) = 0;
#else
extern "C" void* (__stdcall *PTR_GetParent_0042a8a0)(void* window);
extern "C" int (__stdcall *PTR_PostMessageA_0042a8a0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
#endif

#ifdef OTWIN_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260603_MINI_SUPPORT
extern "C" int __stdcall OtRunTrailDivideChoiceDialogDependency_0042a8a0(
    void*);

extern "C" void __stdcall OtAdvanceToNextRouteSegmentDependency_0042a8a0(
    int);
#else
extern "C" int __stdcall OtRunTrailDivideChoiceDialogDependency_0042a8a0(
    void*);

extern "C" void __stdcall OtAdvanceToNextRouteSegmentDependency_0042a8a0(
    int);
#endif

#pragma optimize("s", off)
#pragma optimize("t", on)

int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt11_20260603_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260603* state = this;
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

    if ((short)choice == 0) {
        if (g_activeRouteDescriptor->primary_successor != 0x12) {
            goto normal_route;
        }
        goto post_handoff;
    }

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
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt12_20260603_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260603* state = this;
    register void* window;
    int choice;
    RouteDescriptor_0042a8a0_20260603* route;
    unsigned int strip_state;

    if (g_activeRouteDescriptor->alternate_successor > 0) {
        window = owner_window;
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(window);
    } else {
        choice = 0;
        window = owner_window;
    }

    route = g_activeRouteDescriptor;
    if ((short)choice == 0) {
        if (route->primary_successor != 0x12) {
            goto normal_route;
        }
        goto post_handoff;
    }

    if (route->alternate_successor != 0x12) {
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
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        route = g_activeRouteDescriptor;
        strip_state = route->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt13_20260603_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260603* state = this;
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
        goto post_handoff;
    }

    if (g_activeRouteDescriptor->primary_successor != 0x12) {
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
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt14_20260603_RealCpp(void* owner_window)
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
        goto post_handoff;
    }

    if (g_activeRouteDescriptor->alternate_successor != 0x12) {
        goto normal_route;
    }

post_handoff:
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
        branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt15_20260603_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260603* state = this;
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

    do {
        if ((short)choice == 0) {
            if (g_activeRouteDescriptor->primary_successor != 0x12) {
                break;
            }
        } else {
            if (g_activeRouteDescriptor->alternate_successor != 0x12) {
                break;
            }
        }

        PTR_PostMessageA_0042a8a0(
            PTR_GetParent_0042a8a0(window),
            0x475,
            0,
            0);
        return 100;
    } while (0);

    if ((g_journeyState->route_stop_flags & 0x10) == 0) {
        OtAdvanceToNextRouteSegmentDependency_0042a8a0(choice);
        g_trailProgressStopPending = 0;
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt16_20260603_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260603* state = this;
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

    switch ((short)choice) {
    case 0:
        if (g_activeRouteDescriptor->primary_successor != 0x12) {
            goto normal_route;
        }
        goto post_handoff;
    default:
        if (g_activeRouteDescriptor->alternate_successor != 0x12) {
            goto normal_route;
        }
        break;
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
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt17_20260603_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260603* state = this;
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

    if (g_activeRouteDescriptor->primary_successor == 0x12) {
        goto post_handoff;
    }
    goto normal_route;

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
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

#pragma optimize("g", off)
int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt18_20260603_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260603* state = this;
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

    if ((short)choice == 0) {
        if (g_activeRouteDescriptor->primary_successor != 0x12) {
            goto normal_route;
        }
        goto post_handoff;
    }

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
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}
#pragma optimize("g", on)

int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt19_20260603_RealCpp(void* owner_window)
{
    int choice;
    short successor;
    unsigned int strip_state;

    if (g_activeRouteDescriptor->alternate_successor > 0) {
        choice = OtRunTrailDivideChoiceDialogDependency_0042a8a0(owner_window);
    } else {
        choice = 0;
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
        branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt20_20260603_RealCpp(void* owner_window)
{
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
        branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt21_20260603_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260603* state = this;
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

    if ((short)choice == 0) {
        if (g_activeRouteDescriptor->primary_successor == 0x12) {
            goto post_handoff;
        }
    } else {
        if (g_activeRouteDescriptor->alternate_successor == 0x12) {
            goto post_handoff;
        }
    }

    goto normal_route;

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
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

int TrailActiveOverlayState_0042a8a0_20260603::
    OtResolveActiveTrailOverlayAlt22_20260603_RealCpp(void* owner_window)
{
    register TrailActiveOverlayState_0042a8a0_20260603* state = this;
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

    if (g_activeRouteDescriptor->primary_successor == 0x12) {
        goto post_handoff;
    }
    goto normal_route;

check_alternate:
    if (g_activeRouteDescriptor->alternate_successor == 0x12) {
        goto post_handoff;
    }
    goto normal_route;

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
        state->branch_variant->OtSelectTrailBranchVariantDependency_20260603();
        strip_state = g_activeRouteDescriptor->route_strip_state;
        state->route_scene_strip->OtUpdateTrailRouteSceneStripStateDependency_20260603(
            g_resourceModule,
            strip_state);
    }

    return 0;
}

void TrailBranchVariant_0042a8a0_20260603::
    OtSelectTrailBranchVariantDependency_20260603()
{
    g_resolveActiveTrailOverlaySink_20260603 = 1;
}

void TrailRouteSceneStrip_0042a8a0_20260603::
    OtUpdateTrailRouteSceneStripStateDependency_20260603(void*, unsigned int)
{
    g_resolveActiveTrailOverlaySink_20260603 = 1;
}

#ifdef OTWIN_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260603_MINI_SUPPORT
extern "C" int __stdcall OtRunTrailDivideChoiceDialogDependency_0042a8a0(
    void*)
{
    g_resolveActiveTrailOverlaySink_20260603 = 1;
    return 0;
}

extern "C" void __stdcall OtAdvanceToNextRouteSegmentDependency_0042a8a0(
    int)
{
    g_resolveActiveTrailOverlaySink_20260603 = 1;
}
#endif

#pragma optimize("", on)

#endif
