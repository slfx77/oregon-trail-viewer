// Isolated exact-to-semantic candidates for the 40% promotion pass.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_appInstance;
extern "C" void* g_gamePalette;
extern "C" int g_trailProgressStopPending;
extern "C" int g_waveAudioEnabled;
extern "C" void* g_activeRouteDescriptor;
extern "C" void* __cdecl memset(void* destination, int value, unsigned int size);

#pragma intrinsic(memset)

extern "C" int g_stateTransitionConfirmationPending_00403390 = 0;
extern "C" void* g_riverScratchBufferHandle_0040f7d0 = 0;
extern "C" char g_riverScratchBufferMessage_0040f7d0[1] = {0};
extern "C" char g_riverScratchBufferCaption_0040f7d0[1] = {0};
// Canonical storage now belongs to the Product trail-view runtime.  Recovery
// candidates consume the same state instead of defining a competing COMDAT.
extern "C" short g_trailStopOverlayCaptionId_0042acc0;

extern "C" int (__stdcall *PTR_DialogBoxParamA_00403390)(
    void* instance,
    const void* template_name,
    void* parent_window,
    void* dialog_proc,
    long init_param) = 0;
extern "C" void* (__stdcall *PTR_GlobalAlloc_0040f7d0)(
    unsigned int flags,
    unsigned long bytes) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_0040f7d0)(void* handle) = 0;
extern "C" int (__stdcall *PTR_GlobalUnlock_0040f7d0)(void* handle) = 0;
extern "C" int (__stdcall *PTR_MessageBoxA_0040f7d0)(
    void* owner,
    const char* text,
    const char* caption,
    unsigned int type) = 0;
extern "C" void (__stdcall *PTR_PostQuitMessage_0040f7d0)(int exit_code) = 0;
extern "C" void* (__stdcall *PTR_FindResourceA_0042fe90)(
    void* instance,
    const void* resource_name,
    const void* resource_type) = 0;
extern "C" void* (__stdcall *PTR_LoadResource_0042fe90)(
    void* instance,
    void* resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_0042fe90)(void* resource) = 0;
extern "C" int (__stdcall *PTR_FreeResource_0042fe90)(void* resource) = 0;
extern "C" void* (__stdcall *PTR_GetDC_0042a3d0)(void* window) = 0;
extern "C" void* (__stdcall *PTR_SelectPalette_0042a3d0)(
    void* dc,
    void* palette,
    int force_background) = 0;
extern "C" int (__stdcall *PTR_ReleaseDC_0042a3d0)(
    void* window,
    void* dc) = 0;
extern "C" unsigned int (__stdcall *PTR_RealizePalette_0042acc0)(
    void* dc) = 0;
extern "C" int (__stdcall *PTR_IsBadCodePtr_0042a6f0)(void* proc) = 0;
extern "C" void __cdecl OtFreeHeapBlockDependency_0042a6f0(void* block);

typedef void* (__stdcall *FindResourceFn_0042fe90)(
    void*,
    const void*,
    const void*);
typedef void* (__stdcall *LoadResourceFn_0042fe90)(void*, void*);

#pragma pack(push, 1)
struct StateTransitionConfirmation_00403390 {
    char reserved_00[4];
    void* parent_window;
    int mode;

    int OtConfirmStateTransitionMsgBox_RealCpp();
};

struct TrailOverlayCaptionResource_0042fe90 {
    unsigned int dwords[0x4d];
    unsigned short tail;
};

struct TrailOverlayCaptionState_0042fe90 {
    int line_count;
    TrailOverlayCaptionResource_0042fe90 resource_text;

    int OtFormatTrailOverlayCaption_RecoveryOracle();
};

struct JourneyRouteStopFlags_0042a3d0 {
    char reserved_000[0x5a];
    short route_stop_flags;
};

struct RiverCrossingOverlayDependency_0042a3d0 {
    void OtUpdateRiverCrossingOverlayDependency_0042a3d0(
        void* dc,
        void* owner);
};

struct TrailTravelOverlayDependency_0042a3d0 {
    void OtRenderTrailTravelOverlayDependency_0042a3d0(
        void* dc,
        void* owner,
        unsigned int travelled_distance,
        unsigned int total_distance,
        int overlay_phase,
        int show_overlay);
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
    RiverCrossingOverlayDependency_0042a3d0* river_crossing_overlay;
    char reserved_a18[8];
    int travel_submode;
    int stop_transition_pause_pending;
    char reserved_a28[8];
    void* overlay_owner;
    char reserved_a34[0x14];
    unsigned int travelled_distance;
    unsigned int total_distance;
    char reserved_a50[4];
    int overlay_phase;

    void OtRefreshTrailAnimationFrame_RecoveryOracle(void* owner_window);
    void OtRefreshTrailTravelView_RealCpp(void* owner_window);
};

struct TrailStopJourneyDependency_0042a480 {
    void OtApplyStopArrivalStateDependency_0042a480();
};

struct RouteDescriptorDependency_0042a480 {
    unsigned short route_stop_index;

    int OtFormatLocationArrivalMessageDependency_0042a480();
    void* OtSelectRouteLocationBitmapResourceIdDependency_0042a480();
};

struct TrailStopTextDependency_0042a480 {
    void OtSetTrailStopTextDependency_0042a480(int text_id);
};

struct TrailStopDisplayDependency_0042a480 {
    void OtPlayCurrentRouteAudioCueDependency_0042a480(void* owner_window);
    void OtUpdateLabeledBitmapDisplayDependency_0042a480(
        void* bitmap,
        int resource_id,
        int show_label);
};

struct TrailSceneStopState_0042a480 {
    char reserved_000[0x0788];
    TrailStopDisplayDependency_0042a480* trail_stop_display;
    char reserved_78c[0x0280];
    TrailStopTextDependency_0042a480* trail_stop_text;
    char reserved_a10[0x0c];
    int stop_scene_audio_enabled;

    int OtHandleTrailSceneStop_RecoveryOracle(void* owner_window);
    void OtPauseTrailTravelDependency_0042a480(void* owner_window);
    void OtRefreshTrailStatusPanelDependency_0042a480(void* owner_window);
};

struct TrailOwnedRiverView_0042a6f0 {
    void OtDestroyRiverCrossingViewDependency_0042a6f0();
};

struct TrailOwnedStopText_0042a6f0 {
    void OtDestroyTrailStopTextDependency_0042a6f0();
};

struct TrailOwnedStopDisplay_0042a6f0 {
    void OtDestroyTrailStopDisplayDependency_0042a6f0();
};

struct TrailOwnedTravelOverlay_0042a6f0 {
    void OtDestroyTrailTravelOverlayDependency_0042a6f0();
};

struct TrailOwnedProgressView_0042a6f0 {
    void OtDestroyTrailProgressViewDependency_0042a6f0();
};

struct TrailGameDialogOwnedResources_0042a6f0 {
    void* callback_a;
    void* callback_b;
    char reserved_008[0x0780];
    TrailOwnedStopDisplay_0042a6f0* trail_stop_display;
    TrailOwnedProgressView_0042a6f0* progress_view;
    char reserved_790[0x027c];
    TrailOwnedStopText_0042a6f0* trail_stop_text;
    TrailOwnedTravelOverlay_0042a6f0* travel_overlay;
    TrailOwnedRiverView_0042a6f0* river_view;

    void OtDestroyTrailGameDialogOwnedResources_RecoveryOracle();
};
#pragma pack(pop)

extern "C" JourneyRouteStopFlags_0042a3d0* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __stdcall OtStateTransitionConfirmDialogProcDependency_00403390(
    void*,
    unsigned int,
    unsigned int,
    long)
{
    return 0;
}

extern "C" void __cdecl OtStateTransitionAcceptedDependency_00403390(void*)
{
}

void RiverCrossingOverlayDependency_0042a3d0::OtUpdateRiverCrossingOverlayDependency_0042a3d0(
    void*,
    void*)
{
}

void TrailTravelOverlayDependency_0042a3d0::OtRenderTrailTravelOverlayDependency_0042a3d0(
    void*,
    void*,
    unsigned int,
    unsigned int,
    int,
    int)
{
}

void TrailTravelOverlayDependency_0042a3d0::OtRenderTrailTravelSceneDependency_0042acc0(
    void*,
    void*,
    unsigned int,
    unsigned int,
    int,
    int)
{
}

void TrailStopOverlayDependency_0042a3d0::OtHideTrailOverlayWindowDependency_0042acc0()
{
}

void TrailStopOverlayDependency_0042a3d0::OtShowTrailOverlayWindowDependency_0042a3d0(
    void*,
    void*)
{
}

void TrailStopJourneyDependency_0042a480::OtApplyStopArrivalStateDependency_0042a480()
{
}

int RouteDescriptorDependency_0042a480::OtFormatLocationArrivalMessageDependency_0042a480()
{
    return 0;
}

void* RouteDescriptorDependency_0042a480::OtSelectRouteLocationBitmapResourceIdDependency_0042a480()
{
    return 0;
}

void TrailStopTextDependency_0042a480::OtSetTrailStopTextDependency_0042a480(int)
{
}

void TrailStopDisplayDependency_0042a480::OtPlayCurrentRouteAudioCueDependency_0042a480(
    void*)
{
}

void TrailStopDisplayDependency_0042a480::OtUpdateLabeledBitmapDisplayDependency_0042a480(
    void*,
    int,
    int)
{
}

void TrailSceneStopState_0042a480::OtPauseTrailTravelDependency_0042a480(void*)
{
}

void TrailSceneStopState_0042a480::OtRefreshTrailStatusPanelDependency_0042a480(void*)
{
}

extern "C" void __cdecl OtFreeHeapBlockDependency_0042a6f0(void*)
{
}

void TrailOwnedRiverView_0042a6f0::OtDestroyRiverCrossingViewDependency_0042a6f0()
{
}

void TrailOwnedStopText_0042a6f0::OtDestroyTrailStopTextDependency_0042a6f0()
{
}

void TrailOwnedStopDisplay_0042a6f0::OtDestroyTrailStopDisplayDependency_0042a6f0()
{
}

void TrailOwnedTravelOverlay_0042a6f0::OtDestroyTrailTravelOverlayDependency_0042a6f0()
{
}

void TrailOwnedProgressView_0042a6f0::OtDestroyTrailProgressViewDependency_0042a6f0()
{
}

// Shows the state-transition confirmation dialog and clears the pending flag
// after the user either confirms or cancels the transition.
int StateTransitionConfirmation_00403390::OtConfirmStateTransitionMsgBox_RealCpp()
{
    register int accepted = 1;
    register StateTransitionConfirmation_00403390* state = this;

    if (state->mode == 7 && g_stateTransitionConfirmationPending_00403390 != 0) {
        int response = PTR_DialogBoxParamA_00403390(
            g_appInstance,
            (const void*)0x00cc,
            state->parent_window,
            OtStateTransitionConfirmDialogProcDependency_00403390,
            0);

        if (response == 0x0134) {
            OtStateTransitionAcceptedDependency_00403390(state->parent_window);
            g_stateTransitionConfirmationPending_00403390 = 0;
            return accepted;
        }

        if (response == 0x0135) {
            g_stateTransitionConfirmationPending_00403390 = 0;
            return accepted;
        }

        accepted = 0;
    }

    return accepted;
}

// Allocates and clears the reusable river-crossing scratch buffer.
#if defined(OTWIN_ENABLE_STAGED_RIVER_SCRATCH_BUFFER)
extern "C" int __cdecl OtRiverEnsureScratchBuffer_RealCpp()
{
    register void* handle = g_riverScratchBufferHandle_0040f7d0;

    if (handle == 0) {
        handle = PTR_GlobalAlloc_0040f7d0(0x42, 0x7d00);
        g_riverScratchBufferHandle_0040f7d0 = handle;
        if (handle == 0) {
            PTR_MessageBoxA_0040f7d0(
                0,
                g_riverScratchBufferMessage_0040f7d0,
                g_riverScratchBufferCaption_0040f7d0,
                0);
            PTR_PostQuitMessage_0040f7d0(0);
            return 0;
        }
    }

    g_riverScratchBufferHandle_0040f7d0 = handle;
    memset(PTR_GlobalLock_0040f7d0(handle), 0, 0x7d00);
    PTR_GlobalUnlock_0040f7d0(g_riverScratchBufferHandle_0040f7d0);
    return 1;
}
#endif

// Refreshes the active trail animation layer without repainting the full
// trail dialog: river overlay, overland travel overlay, or pending stop art.
void TrailAnimationFrameState_0042a3d0::OtRefreshTrailAnimationFrame_RecoveryOracle(
    void* owner_window)
{
    void* window = owner_window;
    void* dc = PTR_GetDC_0042a3d0(window);
    TrailAnimationFrameState_0042a3d0* state = this;

    PTR_SelectPalette_0042a3d0(dc, g_gamePalette, 0);
    if (state->travel_submode == 2) {
        state->river_crossing_overlay->OtUpdateRiverCrossingOverlayDependency_0042a3d0(
            dc,
            state->overlay_owner);
    } else if (g_trailProgressStopPending == 0) {
        if (g_journeyState->route_stop_flags == 0) {
            state->trail_travel_overlay->OtRenderTrailTravelOverlayDependency_0042a3d0(
                dc,
                state->overlay_owner,
                state->travelled_distance,
                state->total_distance,
                state->overlay_phase,
                0);
        }
    } else if (g_journeyState->route_stop_flags == 0) {
        state->trail_stop_overlay->OtShowTrailOverlayWindowDependency_0042a3d0(
            window,
            dc);
    }

    PTR_ReleaseDC_0042a3d0(window, dc);
}

// Redraws the trail travel viewport after a movement/state update, choosing
// the overlay-stop view or the regular travel scene.
#pragma optimize("a", on)
void TrailAnimationFrameState_0042a3d0::OtRefreshTrailTravelView_RealCpp(
    void* owner_window)
{
    register void* window = owner_window;
    register void* dc = PTR_GetDC_0042a3d0(window);

    PTR_SelectPalette_0042a3d0(dc, g_gamePalette, 0);
    PTR_RealizePalette_0042acc0(dc);
    if (g_trailProgressStopPending != 0) {
        trail_stop_overlay->OtShowTrailOverlayWindowDependency_0042a3d0(
            window,
            dc);
    } else {
        trail_stop_overlay->OtHideTrailOverlayWindowDependency_0042acc0();
        if (stop_transition_pause_pending != 0) {
            trail_travel_overlay->OtRenderTrailTravelSceneDependency_0042acc0(
                dc,
                overlay_owner,
                travelled_distance,
                total_distance,
                overlay_phase,
                g_trailStopOverlayCaptionId_0042acc0);
        } else {
            trail_travel_overlay->OtRenderTrailTravelSceneDependency_0042acc0(
                dc,
                overlay_owner,
                travelled_distance,
                total_distance,
                overlay_phase,
                0);
        }
    }

    PTR_ReleaseDC_0042a3d0(window, dc);
}
#pragma optimize("a", off)

// Handles a reached trail-stop scene: commit stop progress, refresh the stop
// caption/artwork, pause travel, refresh the HUD, and start the stop audio cue.
int TrailSceneStopState_0042a480::OtHandleTrailSceneStop_RecoveryOracle(
    void* owner_window)
{
    register TrailSceneStopState_0042a480* state = this;
    ((TrailStopJourneyDependency_0042a480*)g_journeyState)->
        OtApplyStopArrivalStateDependency_0042a480();
    state->trail_stop_text->OtSetTrailStopTextDependency_0042a480(
        ((RouteDescriptorDependency_0042a480*)g_activeRouteDescriptor)->
            OtFormatLocationArrivalMessageDependency_0042a480());

    state->trail_stop_display->OtUpdateLabeledBitmapDisplayDependency_0042a480(
        ((RouteDescriptorDependency_0042a480*)g_activeRouteDescriptor)->
            OtSelectRouteLocationBitmapResourceIdDependency_0042a480(),
        (((RouteDescriptorDependency_0042a480*)g_activeRouteDescriptor)->
            route_stop_index + 0x0d) << 4,
        0);

    register void* window = owner_window;
    state->OtPauseTrailTravelDependency_0042a480(window);
    state->OtRefreshTrailStatusPanelDependency_0042a480(window);
    if (g_waveAudioEnabled != 0 && state->stop_scene_audio_enabled != 0) {
        state->trail_stop_display->OtPlayCurrentRouteAudioCueDependency_0042a480(
            window);
    }

    return 0;
}

// Releases the owned helper objects that hang off the trail gameplay dialog
// state, after probing the two callback slots that the original checks first.
void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_RecoveryOracle()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*) = PTR_IsBadCodePtr_0042a6f0;

    is_bad_code(state->callback_a);
    is_bad_code(state->callback_b);

    register TrailOwnedRiverView_0042a6f0* river_view = state->river_view;
    if (river_view != 0) {
        river_view->OtDestroyRiverCrossingViewDependency_0042a6f0();
        OtFreeHeapBlockDependency_0042a6f0(river_view);
    }

    register TrailOwnedStopText_0042a6f0* stop_text = state->trail_stop_text;
    if (stop_text != 0) {
        stop_text->OtDestroyTrailStopTextDependency_0042a6f0();
        OtFreeHeapBlockDependency_0042a6f0(stop_text);
    }

    register TrailOwnedStopDisplay_0042a6f0* stop_display =
        state->trail_stop_display;
    if (stop_display != 0) {
        stop_display->OtDestroyTrailStopDisplayDependency_0042a6f0();
        OtFreeHeapBlockDependency_0042a6f0(stop_display);
    }

    register TrailOwnedTravelOverlay_0042a6f0* travel_overlay =
        state->travel_overlay;
    if (travel_overlay != 0) {
        travel_overlay->OtDestroyTrailTravelOverlayDependency_0042a6f0();
        OtFreeHeapBlockDependency_0042a6f0(travel_overlay);
    }

    register TrailOwnedProgressView_0042a6f0* progress_view =
        state->progress_view;
    if (progress_view != 0) {
        progress_view->OtDestroyTrailProgressViewDependency_0042a6f0();
        OtFreeHeapBlockDependency_0042a6f0(progress_view);
    }
}

// Loads the fixed trail-overlay caption resource into the inline caption
// buffer and marks the resource as containing ten caption rows.
int TrailOverlayCaptionState_0042fe90::OtFormatTrailOverlayCaption_RecoveryOracle()
{
    register TrailOverlayCaptionState_0042fe90* caption = this;
    register void* find_resource = (void*)PTR_FindResourceA_0042fe90;
    void* resource_info = ((FindResourceFn_0042fe90)find_resource)(
        g_appInstance,
        (const void*)0x0457,
        (const void*)0x07d4);
    register void* load_resource = (void*)PTR_LoadResource_0042fe90;
    void* resource_data =
        ((LoadResourceFn_0042fe90)load_resource)(g_appInstance, resource_info);

    if (resource_info != 0 && resource_data != 0) {
        caption->resource_text =
            *(TrailOverlayCaptionResource_0042fe90*)PTR_LockResource_0042fe90(
                resource_data);
        caption->line_count = 10;
        PTR_FreeResource_0042fe90(resource_data);
        return 1;
    }

    return 0;
}

#pragma optimize("", on)
