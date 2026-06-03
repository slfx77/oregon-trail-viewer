// Isolated source-shaping attempts for OtDestroyTrailGameDialogOwnedResources.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int (__stdcall *PTR_IsBadCodePtr_0042a6f0)(void* proc);
extern "C" int (__stdcall * volatile
    PTR_IsBadCodePtrVolatile_0042a6f0)(void* proc) = 0;
extern "C" __declspec(dllimport) int __stdcall IsBadCodePtr(void* proc);
extern "C" void __cdecl OtFreeHeapBlockDependency_0042a6f0(void* block);

typedef int (__stdcall *IsBadCodePtrFn_0042a6f0)(void* proc);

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

struct TrailOwnedCallbackPair_0042a6f0 {
    void* callback_a;
    void* callback_b;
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
    void OtDestroyTrailGameDialogOwnedResources_Wip5();
    void OtDestroyTrailGameDialogOwnedResources_Wip6();
    void OtDestroyTrailGameDialogOwnedResources_Wip7();
    void OtDestroyTrailGameDialogOwnedResources_Wip8();
    void OtDestroyTrailGameDialogOwnedResources_Wip9();
    void OtDestroyTrailGameDialogOwnedResources_Wip10();
    void OtDestroyTrailGameDialogOwnedResources_Wip11();
    void OtDestroyTrailGameDialogOwnedResources_Wip12();
    void OtDestroyTrailGameDialogOwnedResources_Wip13();
    void OtDestroyTrailGameDialogOwnedResources_Wip14();
    void OtDestroyTrailGameDialogOwnedResources_Wip15();
    void OtDestroyTrailGameDialogOwnedResources_Wip16();
    void OtDestroyTrailGameDialogOwnedResources_Wip17();
    void OtDestroyTrailGameDialogOwnedResources_Wip18();
    void OtDestroyTrailGameDialogOwnedResources_Wip19();
    void OtDestroyTrailGameDialogOwnedResources_Wip20();
    void OtDestroyTrailGameDialogOwnedResources_Wip21();
    void OtDestroyTrailGameDialogOwnedResources_Wip22();
    void OtDestroyTrailGameDialogOwnedResources_Wip23();
    void OtDestroyTrailGameDialogOwnedResources_Wip24();
    void OtDestroyTrailGameDialogOwnedResources_Wip25();
    void OtDestroyTrailGameDialogOwnedResources_Wip26();
    void OtDestroyTrailGameDialogOwnedResources_Wip27();
    void OtDestroyTrailGameDialogOwnedResources_Wip28();
    void OtDestroyTrailGameDialogOwnedResources_Wip29();
    void OtDestroyTrailGameDialogOwnedResources_Wip30();
    void OtDestroyTrailGameDialogOwnedResources_Wip31();
    void OtDestroyTrailGameDialogOwnedResources_Wip32();
    void OtDestroyTrailGameDialogOwnedResources_Wip33();
    void OtDestroyTrailGameDialogOwnedResources_Wip34();
    void OtDestroyTrailGameDialogOwnedResources_Wip35();
    void OtDestroyTrailGameDialogOwnedResources_Wip36();
    void OtDestroyTrailGameDialogOwnedResources_Wip37();
    void OtDestroyTrailGameDialogOwnedResources_Wip38();
    void OtDestroyTrailGameDialogOwnedResources_Wip39();
    void OtDestroyTrailGameDialogOwnedResources_Wip40();
    void OtDestroyTrailGameDialogOwnedResources_Wip41();
    void OtDestroyTrailGameDialogOwnedResources_Wip42();
    void OtDestroyTrailGameDialogOwnedResources_Wip43();
    void OtDestroyTrailGameDialogOwnedResources_Wip44();
    void OtDestroyTrailGameDialogOwnedResources_Wip45();
    void OtDestroyTrailGameDialogOwnedResources_Wip46();
    void OtDestroyTrailGameDialogOwnedResources_Wip47();
    void OtDestroyTrailGameDialogOwnedResources_Wip48();
    void OtDestroyTrailGameDialogOwnedResources_Wip49();
    void OtDestroyTrailGameDialogOwnedResources_Wip50();
    void OtDestroyTrailGameDialogOwnedResources_Wip51();
    void OtDestroyTrailGameDialogOwnedResources_Wip52();
    void OtDestroyTrailGameDialogOwnedResources_Wip53();
};
#pragma pack(pop)

static __inline void OtProbeBadCodePointer_0042a6f0(
    void* callback,
    IsBadCodePtrFn_0042a6f0 is_bad_code)
{
    is_bad_code(callback);
}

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

#pragma optimize("t", off)
#pragma optimize("s", on)
void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip5()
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
#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip6()
{
    register TrailGameDialogOwnedResources_0042a6f0* state;
    register int (__stdcall *is_bad_code)(void*);

    (state = this, is_bad_code = PTR_IsBadCodePtr_0042a6f0);
    is_bad_code(state->callback_a);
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
    OtDestroyTrailGameDialogOwnedResources_Wip7()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register IsBadCodePtrFn_0042a6f0 is_bad_code;

    (is_bad_code =
        *(volatile IsBadCodePtrFn_0042a6f0*)&PTR_IsBadCodePtr_0042a6f0)(
            state->callback_a);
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
    OtDestroyTrailGameDialogOwnedResources_Wip8()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = state->callback_a;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
    register char* callback_b = (char*)state->callback_b;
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
    OtDestroyTrailGameDialogOwnedResources_Wip9()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a;
    register int (__stdcall *is_bad_code)(void*);

    callback_a = state->callback_a;
    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
    register void* callback_b;
    callback_b = state->callback_b;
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
    OtDestroyTrailGameDialogOwnedResources_Wip10()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register IsBadCodePtrFn_0042a6f0 is_bad_code;

    (is_bad_code = IsBadCodePtr)(state->callback_a);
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

#pragma optimize("t", off)
#pragma optimize("s", off)
void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip11()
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

#pragma optimize("s", on)
#pragma optimize("t", on)
void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip12()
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
#pragma optimize("s", off)
#pragma optimize("t", on)

#pragma optimize("t", off)
#pragma optimize("s", on)
void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip13()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = state->callback_a;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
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
#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip14()
{
    register int (__stdcall *is_bad_code)(void*);
    register TrailGameDialogOwnedResources_0042a6f0* state = this;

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

#pragma optimize("g", off)
void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip15()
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
#pragma optimize("g", on)

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip16()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;

    PTR_IsBadCodePtr_0042a6f0(state->callback_a);
    PTR_IsBadCodePtr_0042a6f0(state->callback_b);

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
    OtDestroyTrailGameDialogOwnedResources_Wip17()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;

    ((IsBadCodePtrFn_0042a6f0)PTR_IsBadCodePtr_0042a6f0)(state->callback_a);
    ((IsBadCodePtrFn_0042a6f0)PTR_IsBadCodePtr_0042a6f0)(state->callback_b);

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
    OtDestroyTrailGameDialogOwnedResources_Wip18()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;

    (*(IsBadCodePtrFn_0042a6f0*)&PTR_IsBadCodePtr_0042a6f0)(
        state->callback_a);
    (*(IsBadCodePtrFn_0042a6f0*)&PTR_IsBadCodePtr_0042a6f0)(
        state->callback_b);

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
    OtDestroyTrailGameDialogOwnedResources_Wip19()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = state->callback_a;
    register int (__stdcall *is_bad_code)(void*);

    is_bad_code = PTR_IsBadCodePtr_0042a6f0;
    is_bad_code(callback_a);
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
    OtDestroyTrailGameDialogOwnedResources_Wip20()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = state->callback_a;
    register void* callback_b = state->callback_b;
    register int (__stdcall *is_bad_code)(void*) = PTR_IsBadCodePtr_0042a6f0;

    is_bad_code(callback_a);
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
    OtDestroyTrailGameDialogOwnedResources_Wip21()
{
    register TrailOwnedCallbackPair_0042a6f0* callbacks =
        (TrailOwnedCallbackPair_0042a6f0*)this;
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callbacks->callback_a);
    is_bad_code(callbacks->callback_b);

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
    OtDestroyTrailGameDialogOwnedResources_Wip22()
{
    register TrailOwnedCallbackPair_0042a6f0* callbacks =
        (TrailOwnedCallbackPair_0042a6f0*)this;
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = callbacks->callback_a;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
    is_bad_code(callbacks->callback_b);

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
    OtDestroyTrailGameDialogOwnedResources_Wip23()
{
    register void** callbacks = (void**)this;
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = callbacks[0];
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
    is_bad_code(callbacks[1]);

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
    OtDestroyTrailGameDialogOwnedResources_Wip24()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void** callbacks = (void**)state;
    register int (__stdcall *is_bad_code)(void*) = PTR_IsBadCodePtr_0042a6f0;

    is_bad_code(*callbacks);
    is_bad_code(*(callbacks + 1));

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
    OtDestroyTrailGameDialogOwnedResources_Wip25()
{
    register TrailGameDialogOwnedResources_0042a6f0* state;
    register void* callback_a;
    register int (__stdcall *is_bad_code)(void*);

    state = this;
    callback_a = state->callback_a;
    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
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
    OtDestroyTrailGameDialogOwnedResources_Wip26()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(*(void**)state);
    is_bad_code(*((void**)state + 1));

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
    OtDestroyTrailGameDialogOwnedResources_Wip27()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    int (__stdcall *is_bad_code)(void*) = PTR_IsBadCodePtr_0042a6f0;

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

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip28()
{
    TrailGameDialogOwnedResources_0042a6f0* state = this;
    int (__stdcall *is_bad_code)(void*) = PTR_IsBadCodePtr_0042a6f0;

    is_bad_code(state->callback_a);
    is_bad_code(state->callback_b);

    TrailOwnedRiverView_0042a6f0* river_view = state->river_view;
    if (river_view != 0) {
        river_view->OtDestroyRiverCrossingViewDependency_0042a6f0();
        OtFreeHeapBlockDependency_0042a6f0(river_view);
    }

    TrailOwnedStopText_0042a6f0* stop_text = state->trail_stop_text;
    if (stop_text != 0) {
        stop_text->OtDestroyTrailStopTextDependency_0042a6f0();
        OtFreeHeapBlockDependency_0042a6f0(stop_text);
    }

    TrailOwnedStopDisplay_0042a6f0* stop_display = state->trail_stop_display;
    if (stop_display != 0) {
        stop_display->OtDestroyTrailStopDisplayDependency_0042a6f0();
        OtFreeHeapBlockDependency_0042a6f0(stop_display);
    }

    TrailOwnedTravelOverlay_0042a6f0* travel_overlay = state->travel_overlay;
    if (travel_overlay != 0) {
        travel_overlay->OtDestroyTrailTravelOverlayDependency_0042a6f0();
        OtFreeHeapBlockDependency_0042a6f0(travel_overlay);
    }

    TrailOwnedProgressView_0042a6f0* progress_view = state->progress_view;
    if (progress_view != 0) {
        progress_view->OtDestroyTrailProgressViewDependency_0042a6f0();
        OtFreeHeapBlockDependency_0042a6f0(progress_view);
    }
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip29()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    IsBadCodePtrFn_0042a6f0& is_bad_code = PTR_IsBadCodePtr_0042a6f0;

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

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip30()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    const IsBadCodePtrFn_0042a6f0 is_bad_code = PTR_IsBadCodePtr_0042a6f0;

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

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip31()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register const IsBadCodePtrFn_0042a6f0 is_bad_code =
        PTR_IsBadCodePtr_0042a6f0;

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

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip32()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);
    register void* callback_a = (void*&)state->callback_a;

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
    is_bad_code((void*&)state->callback_b);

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

#pragma optimize("t", off)
#pragma optimize("s", on)
void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip33()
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
#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip34()
{
    register void** callbacks = (void**)this;
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = callbacks[0];
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
    register void* callback_b = callbacks[1];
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
    OtDestroyTrailGameDialogOwnedResources_Wip35()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(
        *(void**)((char*)state + 0));
    register void* callback_b = *(void**)((char*)state + 4);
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
    OtDestroyTrailGameDialogOwnedResources_Wip36()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = *(void**)&state->callback_a;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
    register void* callback_b = *(void**)&state->callback_b;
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
    OtDestroyTrailGameDialogOwnedResources_Wip37()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);
    void*& callback_a = state->callback_a;
    void*& callback_b = state->callback_b;

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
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
    OtDestroyTrailGameDialogOwnedResources_Wip38()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);
    register void* callback_a;

    callback_a = *(void* volatile*)&state->callback_a;
    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
    register void* callback_b = *(void* volatile*)&state->callback_b;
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
    OtDestroyTrailGameDialogOwnedResources_Wip39()
{
    register TrailOwnedCallbackPair_0042a6f0* callbacks =
        (TrailOwnedCallbackPair_0042a6f0*)this;
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_b;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callbacks->callback_a);
    callback_b = callbacks->callback_b;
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
    OtDestroyTrailGameDialogOwnedResources_Wip40()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);
    register void* callback_b;

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(state->callback_a);
    callback_b = *(void**)((char*)this + 4);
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

#define OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state_) \
    register TrailOwnedRiverView_0042a6f0* river_view = (state_)->river_view; \
    if (river_view != 0) { \
        river_view->OtDestroyRiverCrossingViewDependency_0042a6f0(); \
        OtFreeHeapBlockDependency_0042a6f0(river_view); \
    } \
    register TrailOwnedStopText_0042a6f0* stop_text = (state_)->trail_stop_text; \
    if (stop_text != 0) { \
        stop_text->OtDestroyTrailStopTextDependency_0042a6f0(); \
        OtFreeHeapBlockDependency_0042a6f0(stop_text); \
    } \
    register TrailOwnedStopDisplay_0042a6f0* stop_display = \
        (state_)->trail_stop_display; \
    if (stop_display != 0) { \
        stop_display->OtDestroyTrailStopDisplayDependency_0042a6f0(); \
        OtFreeHeapBlockDependency_0042a6f0(stop_display); \
    } \
    register TrailOwnedTravelOverlay_0042a6f0* travel_overlay = \
        (state_)->travel_overlay; \
    if (travel_overlay != 0) { \
        travel_overlay->OtDestroyTrailTravelOverlayDependency_0042a6f0(); \
        OtFreeHeapBlockDependency_0042a6f0(travel_overlay); \
    } \
    register TrailOwnedProgressView_0042a6f0* progress_view = \
        (state_)->progress_view; \
    if (progress_view != 0) { \
        progress_view->OtDestroyTrailProgressViewDependency_0042a6f0(); \
        OtFreeHeapBlockDependency_0042a6f0(progress_view); \
    }

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip41()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(
        *(void* volatile*)&state->callback_a);
    is_bad_code(*(void* volatile*)&state->callback_b);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip42()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a;
    register int (__stdcall *is_bad_code)(void*);

    callback_a = *(void* volatile*)state;
    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)(callback_a);
    is_bad_code(*(void* volatile*)((char*)state + 4));

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip43()
{
    register volatile TrailOwnedCallbackPair_0042a6f0* callbacks =
        (volatile TrailOwnedCallbackPair_0042a6f0*)this;
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)((void*)callbacks->callback_a);
    is_bad_code((void*)callbacks->callback_b);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip44()
{
    register volatile TrailGameDialogOwnedResources_0042a6f0* callbacks = this;
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register int (__stdcall *is_bad_code)(void*);

    (is_bad_code = PTR_IsBadCodePtr_0042a6f0)((void*)callbacks->callback_a);
    is_bad_code((void*)callbacks->callback_b);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip45()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register IsBadCodePtrFn_0042a6f0 is_bad_code;
    register void* callback_b;

    (is_bad_code = IsBadCodePtr)(state->callback_a);
    callback_b = state->callback_b;
    is_bad_code(callback_b);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip46()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a;
    register void* callback_b;
    register IsBadCodePtrFn_0042a6f0 is_bad_code;

    callback_a = state->callback_a;
    (is_bad_code = IsBadCodePtr)(callback_a);
    callback_b = state->callback_b;
    is_bad_code(callback_b);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip47()
{
    register void** callbacks = (void**)this;
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = callbacks[0];
    register void* callback_b;
    register IsBadCodePtrFn_0042a6f0 is_bad_code;

    (is_bad_code = IsBadCodePtr)(callback_a);
    callback_b = callbacks[1];
    is_bad_code(callback_b);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip48()
{
    register TrailOwnedCallbackPair_0042a6f0* callbacks =
        (TrailOwnedCallbackPair_0042a6f0*)this;
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = callbacks->callback_a;
    register void* callback_b;
    register IsBadCodePtrFn_0042a6f0 is_bad_code;

    (is_bad_code = IsBadCodePtr)(callback_a);
    callback_b = callbacks->callback_b;
    is_bad_code(callback_b);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip49()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void* callback_a = state->callback_a;
    register IsBadCodePtrFn_0042a6f0 is_bad_code =
        PTR_IsBadCodePtrVolatile_0042a6f0;

    is_bad_code(callback_a);
    is_bad_code(state->callback_b);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip50()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register IsBadCodePtrFn_0042a6f0 is_bad_code;

    OtProbeBadCodePointer_0042a6f0(
        state->callback_a,
        (is_bad_code = PTR_IsBadCodePtr_0042a6f0));
    OtProbeBadCodePointer_0042a6f0(state->callback_b, is_bad_code);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip51()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register IsBadCodePtrFn_0042a6f0 is_bad_code;

    OtProbeBadCodePointer_0042a6f0(
        state->callback_a,
        (is_bad_code = PTR_IsBadCodePtrVolatile_0042a6f0));
    OtProbeBadCodePointer_0042a6f0(state->callback_b, is_bad_code);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip52()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;
    register void** callbacks = (void**)state;
    register IsBadCodePtrFn_0042a6f0 is_bad_code;

    OtProbeBadCodePointer_0042a6f0(
        callbacks[0],
        (is_bad_code = PTR_IsBadCodePtrVolatile_0042a6f0));
    OtProbeBadCodePointer_0042a6f0(callbacks[1], is_bad_code);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

void TrailGameDialogOwnedResources_0042a6f0::
    OtDestroyTrailGameDialogOwnedResources_Wip53()
{
    register TrailGameDialogOwnedResources_0042a6f0* state = this;

    IsBadCodePtr(state->callback_a);
    IsBadCodePtr(state->callback_b);

    OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP(state)
}

#undef OT_DESTROY_TRAIL_GAME_DIALOG_OWNED_RESOURCES_CLEANUP

#pragma optimize("", on)
