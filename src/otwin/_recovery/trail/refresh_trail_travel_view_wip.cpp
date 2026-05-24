// Isolated semantic variants for OtRefreshTrailTravelView @ 0x0042acc0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_gamePalette;
extern "C" int g_trailProgressStopPending;
extern "C" short g_trailStopOverlayCaptionId_0042acc0;

extern "C" void* (__stdcall *PTR_GetDC_0042a3d0)(void* window);
extern "C" void* (__stdcall *PTR_SelectPalette_0042a3d0)(
    void* dc,
    void* palette,
    int force_background);
extern "C" int (__stdcall *PTR_ReleaseDC_0042a3d0)(
    void* window,
    void* dc);
extern "C" unsigned int (__stdcall *PTR_RealizePalette_0042acc0)(void* dc);

#pragma pack(push, 1)
struct TrailTravelOverlayDependency_0042a3d0 {
    void OtRenderTrailTravelSceneDependency_0042acc0(
        void* dc,
        void* owner,
        unsigned int travelled_distance,
        unsigned int total_distance,
        int overlay_phase,
        int caption_id);
};

struct TrailStopOverlayDependency_0042a3d0 {
    void OtHideTrailOverlayWindowDependency_0042acc0();
    void OtShowTrailOverlayWindowDependency_0042a3d0(
        void* owner_window,
        void* dc);
};

struct TrailAnimationFrameState_0042a3d0 {
    char reserved_000[0x0788];
    TrailStopOverlayDependency_0042a3d0* trail_stop_overlay;
    char reserved_78c[0x0284];
    TrailTravelOverlayDependency_0042a3d0* trail_travel_overlay;
    char reserved_a14[0x10];
    int stop_transition_pause_pending;
    char reserved_a28[8];
    void* overlay_owner;
    char reserved_a34[0x14];
    unsigned int travelled_distance;
    unsigned int total_distance;
    char reserved_a50[4];
    int overlay_phase;

    void OtRefreshTrailTravelViewAlt1_0042acc0_RealCpp(void* owner_window);
    void OtRefreshTrailTravelViewAlt2_0042acc0_RealCpp(void* owner_window);
    void OtRefreshTrailTravelViewAlt3_0042acc0_RealCpp(void* owner_window);
    void OtRefreshTrailTravelViewAlt4_0042acc0_RealCpp(void* owner_window);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

#pragma optimize("a", on)
void TrailAnimationFrameState_0042a3d0::
OtRefreshTrailTravelViewAlt1_0042acc0_RealCpp(void* owner_window)
{
    register void* window = owner_window;
    register TrailAnimationFrameState_0042a3d0* state = this;
    register void* dc = PTR_GetDC_0042a3d0(window);

    PTR_SelectPalette_0042a3d0(dc, g_gamePalette, 0);
    PTR_RealizePalette_0042acc0(dc);
    if (g_trailProgressStopPending != 0) {
        state->trail_stop_overlay->OtShowTrailOverlayWindowDependency_0042a3d0(
            window,
            dc);
    } else {
        state->trail_stop_overlay->OtHideTrailOverlayWindowDependency_0042acc0();
        if (state->stop_transition_pause_pending != 0) {
            state->trail_travel_overlay
                ->OtRenderTrailTravelSceneDependency_0042acc0(
                    dc,
                    state->overlay_owner,
                    state->travelled_distance,
                    state->total_distance,
                    state->overlay_phase,
                    g_trailStopOverlayCaptionId_0042acc0);
        } else {
            state->trail_travel_overlay
                ->OtRenderTrailTravelSceneDependency_0042acc0(
                    dc,
                    state->overlay_owner,
                    state->travelled_distance,
                    state->total_distance,
                    state->overlay_phase,
                    0);
        }
    }

    PTR_ReleaseDC_0042a3d0(window, dc);
}

void TrailAnimationFrameState_0042a3d0::
OtRefreshTrailTravelViewAlt2_0042acc0_RealCpp(void* owner_window)
{
    register void* window = owner_window;
    register TrailAnimationFrameState_0042a3d0* state = this;
    void* dc = PTR_GetDC_0042a3d0(window);

    PTR_SelectPalette_0042a3d0(dc, g_gamePalette, 0);
    PTR_RealizePalette_0042acc0(dc);
    if (g_trailProgressStopPending != 0) {
        state->trail_stop_overlay->OtShowTrailOverlayWindowDependency_0042a3d0(
            window,
            dc);
    } else {
        state->trail_stop_overlay->OtHideTrailOverlayWindowDependency_0042acc0();
        if (state->stop_transition_pause_pending != 0) {
            state->trail_travel_overlay
                ->OtRenderTrailTravelSceneDependency_0042acc0(
                    dc,
                    state->overlay_owner,
                    state->travelled_distance,
                    state->total_distance,
                    state->overlay_phase,
                    g_trailStopOverlayCaptionId_0042acc0);
        } else {
            state->trail_travel_overlay
                ->OtRenderTrailTravelSceneDependency_0042acc0(
                    dc,
                    state->overlay_owner,
                    state->travelled_distance,
                    state->total_distance,
                    state->overlay_phase,
                    0);
        }
    }

    PTR_ReleaseDC_0042a3d0(window, dc);
}

void TrailAnimationFrameState_0042a3d0::
OtRefreshTrailTravelViewAlt3_0042acc0_RealCpp(void* owner_window)
{
    register void* window = owner_window;
    register TrailAnimationFrameState_0042a3d0* state = this;
    register void* dc = PTR_GetDC_0042a3d0(window);
    TrailStopOverlayDependency_0042a3d0* stop_overlay = state->trail_stop_overlay;
    TrailTravelOverlayDependency_0042a3d0* travel_overlay =
        state->trail_travel_overlay;

    PTR_SelectPalette_0042a3d0(dc, g_gamePalette, 0);
    PTR_RealizePalette_0042acc0(dc);
    if (g_trailProgressStopPending != 0) {
        stop_overlay->OtShowTrailOverlayWindowDependency_0042a3d0(window, dc);
    } else {
        stop_overlay->OtHideTrailOverlayWindowDependency_0042acc0();
        if (state->stop_transition_pause_pending != 0) {
            travel_overlay->OtRenderTrailTravelSceneDependency_0042acc0(
                dc,
                state->overlay_owner,
                state->travelled_distance,
                state->total_distance,
                state->overlay_phase,
                g_trailStopOverlayCaptionId_0042acc0);
        } else {
            travel_overlay->OtRenderTrailTravelSceneDependency_0042acc0(
                dc,
                state->overlay_owner,
                state->travelled_distance,
                state->total_distance,
                state->overlay_phase,
                0);
        }
    }

    PTR_ReleaseDC_0042a3d0(window, dc);
}

void TrailAnimationFrameState_0042a3d0::
OtRefreshTrailTravelViewAlt4_0042acc0_RealCpp(void* owner_window)
{
    register void* window = owner_window;
    register TrailAnimationFrameState_0042a3d0* state = this;
    void* dc = PTR_GetDC_0042a3d0(window);
    int stop_transition_pause_pending = state->stop_transition_pause_pending;

    PTR_SelectPalette_0042a3d0(dc, g_gamePalette, 0);
    PTR_RealizePalette_0042acc0(dc);
    if (g_trailProgressStopPending != 0) {
        state->trail_stop_overlay->OtShowTrailOverlayWindowDependency_0042a3d0(
            window,
            dc);
    } else {
        state->trail_stop_overlay->OtHideTrailOverlayWindowDependency_0042acc0();
        if (stop_transition_pause_pending != 0) {
            state->trail_travel_overlay
                ->OtRenderTrailTravelSceneDependency_0042acc0(
                    dc,
                    state->overlay_owner,
                    state->travelled_distance,
                    state->total_distance,
                    state->overlay_phase,
                    g_trailStopOverlayCaptionId_0042acc0);
        } else {
            state->trail_travel_overlay
                ->OtRenderTrailTravelSceneDependency_0042acc0(
                    dc,
                    state->overlay_owner,
                    state->travelled_distance,
                    state->total_distance,
                    state->overlay_phase,
                    0);
        }
    }

    PTR_ReleaseDC_0042a3d0(window, dc);
}
#pragma optimize("a", off)

#pragma optimize("", on)
