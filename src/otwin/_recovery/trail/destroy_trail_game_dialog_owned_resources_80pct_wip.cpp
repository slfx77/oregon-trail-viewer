// Isolated source-shaping attempts for OtDestroyTrailGameDialogOwnedResources.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int (__stdcall *PTR_IsBadCodePtr_0042a6f0)(void* proc);
extern "C" void __cdecl OtFreeHeapBlockDependency_0042a6f0(void* block);

#pragma pack(push, 1)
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

    void OtDestroyTrailGameDialogOwnedResources_Wip1();
    void OtDestroyTrailGameDialogOwnedResources_Wip2();
    void OtDestroyTrailGameDialogOwnedResources_Wip3();
    void OtDestroyTrailGameDialogOwnedResources_Wip4();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip1()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(state->callback_a);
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

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip2()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(state->callback_a);
    register void* callback_b = state->callback_b;
    is_bad_code(callback_b);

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

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip3()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = state->callback_a;
    register int (__stdcall *is_bad_code)(void*) = PTR_IsBadCodePtr_0042a6f0;

    is_bad_code(callback_a);
    register void* callback_b = state->callback_b;
    is_bad_code(callback_b);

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

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip4()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;

    PTR_IsBadCodePtr_0042a6f0(state->callback_a);
    register int (__stdcall *is_bad_code)(void*) = PTR_IsBadCodePtr_0042a6f0;
    register void* callback_b = state->callback_b;
    is_bad_code(callback_b);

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

#pragma optimize("", on)
