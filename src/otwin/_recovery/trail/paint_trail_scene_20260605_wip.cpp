// Default-disabled semantic recovery candidate for OtPaintTrailScene @ 0x0042aad0.

#if !defined(OTWIN_ENABLE_PAINT_TRAIL_SCENE_20260605_WIP)
#define OTWIN_ENABLE_PAINT_TRAIL_SCENE_20260605_WIP 0
#endif

#if OTWIN_ENABLE_PAINT_TRAIL_SCENE_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    void* window,
    void* rect);
extern "C" __declspec(dllimport) void* __stdcall CreateRectRgn(
    int left,
    int top,
    int right,
    int bottom);
extern "C" __declspec(dllimport) int __stdcall SelectClipRgn(
    void* dc,
    void* region);
extern "C" __declspec(dllimport) int __stdcall ExcludeClipRect(
    void* dc,
    int left,
    int top,
    int right,
    int bottom);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* object);

extern "C" int g_trailOverlayVisible_0042aad0_20260605 = 0;
extern "C" short g_trailSceneCaption_0042aad0_20260605 = 0;

#pragma pack(push, 1)
struct Rect_0042aad0_20260605 {
    int left;
    int top;
    int right;
    int bottom;
};

struct PositionedBitmap_0042aad0_20260605 {
    char opaque[1];

    int OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        void* dc,
        int clip_x,
        int clip_y);
};

struct TrailOverlayWindow_0042aad0_20260605 {
    void OtShowTrailOverlayWindowDependency_20260605(void* owner, void* dc);
    void OtHideTrailOverlayWindowDependency_20260605();
};

struct TrailProgressMeter_0042aad0_20260605 {
    char reserved_000[0x40];
    int left;
    int top;
    int right;
    int bottom;

    void OtResetTrailProgressMeterDependency_20260605(
        void* owner,
        void* dc,
        int progress);
    void OtAdvanceTrailProgressMeterDependency_20260605(
        void* owner,
        int progress);
};

struct TrailDiaryWindow_0042aad0_20260605 {
    char reserved_000[0x10];
    int left;
    int top;
    int right;
    int bottom;

    void OtShowWindowIfHiddenDependency_20260605(void* dc);
    void OtMoveEditCaretToEndDependency_20260605();
};

struct TrailTravelScene_0042aad0_20260605 {
    char reserved_000[0x2a0];
    int clip_left;
    int clip_top;
    int clip_right;
    int clip_bottom;

    void OtRenderTrailTravelSceneDependency_20260605(
        void* dc,
        void* owner,
        unsigned int travelled_distance,
        unsigned int total_distance,
        int overlay_phase,
        int caption_id);
};

struct RiverCrossingView_0042aad0_20260605 {
    void OtShowRiverCrossingViewDependency_20260605(
        void* dc,
        void* render_owner);
};

struct TrailPaintState_0042aad0_20260605 {
    char reserved_000[0x788];
    TrailOverlayWindow_0042aad0_20260605* overlay_window;
    TrailProgressMeter_0042aad0_20260605* progress_meter;
    char reserved_790[0x250];
    PositionedBitmap_0042aad0_20260605 background;
    char reserved_9e1[0xa0c - 0x9e1];
    TrailDiaryWindow_0042aad0_20260605* diary_window;
    TrailTravelScene_0042aad0_20260605* travel_scene;
    RiverCrossingView_0042aad0_20260605* river_view;
    char reserved_a18[8];
    int scene_mode;
    int overlay_phase_active;
    char reserved_a28[8];
    void* render_owner;
    char reserved_a34[0x14];
    unsigned int travelled_distance;
    unsigned int total_distance;
    char reserved_a50[4];
    int overlay_phase;

    void OtPaintTrailScene_20260605_RealCpp(void* owner_window, void* dc);
    void OtRecomputeTrailTravelMetricsDependency_20260605();
    void OtComputeTrailProgressRangeDependency_20260605(
        void* scratch,
        int* progress);
    void OtDrawTrailSceneCaptionDependency_20260605(void* dc);
    void OtDrawTrailConditionGaugeDependency_20260605(void* dc);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailPaintState_0042aad0_20260605::OtPaintTrailScene_20260605_RealCpp(
    void* owner_window,
    void* dc)
{
    register TrailPaintState_0042aad0_20260605* state = this;
    register void* owner = owner_window;
    register void* device_context = dc;
    Rect_0042aad0_20260605 client_rect;
    int progress;
    int scratch;

    GetClientRect(owner, &client_rect);
    register void* clip_region = CreateRectRgn(
        client_rect.left,
        client_rect.top,
        client_rect.right,
        client_rect.bottom);
    SelectClipRgn(device_context, clip_region);

    ExcludeClipRect(
        device_context,
        state->diary_window->left + 3,
        state->diary_window->top + 3,
        state->diary_window->right - 3,
        state->diary_window->bottom - 3);

    ExcludeClipRect(
        device_context,
        state->travel_scene->clip_left,
        state->travel_scene->clip_top,
        state->travel_scene->clip_right,
        state->travel_scene->clip_bottom);

    ExcludeClipRect(
        device_context,
        state->progress_meter->left,
        state->progress_meter->top,
        state->progress_meter->right,
        state->progress_meter->bottom);

    state->background.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        device_context,
        0,
        0);
    SelectClipRgn(device_context, clip_region);
    DeleteObject(clip_region);

    state->OtRecomputeTrailTravelMetricsDependency_20260605();
    state->OtComputeTrailProgressRangeDependency_20260605(&scratch, &progress);
    state->OtDrawTrailSceneCaptionDependency_20260605(device_context);
    state->OtDrawTrailConditionGaugeDependency_20260605(device_context);
    state->diary_window->OtShowWindowIfHiddenDependency_20260605(
        device_context);

    if (state->scene_mode == 2) {
        state->overlay_window->OtHideTrailOverlayWindowDependency_20260605();
        state->river_view->OtShowRiverCrossingViewDependency_20260605(
            device_context,
            state->render_owner);
    } else if (g_trailOverlayVisible_0042aad0_20260605 != 0) {
        state->overlay_window->OtShowTrailOverlayWindowDependency_20260605(
            owner,
            device_context);
    } else {
        state->overlay_window->OtHideTrailOverlayWindowDependency_20260605();
        state->progress_meter->OtResetTrailProgressMeterDependency_20260605(
            owner,
            device_context,
            progress);
        state->progress_meter->OtAdvanceTrailProgressMeterDependency_20260605(
            owner,
            progress);

        if (state->overlay_phase_active != 0) {
            state->travel_scene->OtRenderTrailTravelSceneDependency_20260605(
                device_context,
                state->render_owner,
                state->travelled_distance,
                state->total_distance,
                state->overlay_phase,
                g_trailSceneCaption_0042aad0_20260605);
        } else {
            state->travel_scene->OtRenderTrailTravelSceneDependency_20260605(
                device_context,
                state->render_owner,
                state->travelled_distance,
                state->total_distance,
                state->overlay_phase,
                0);
        }
    }

    state->diary_window->OtMoveEditCaretToEndDependency_20260605();
}

void TrailPaintState_0042aad0_20260605::
    OtRecomputeTrailTravelMetricsDependency_20260605()
{
}

void TrailPaintState_0042aad0_20260605::
    OtComputeTrailProgressRangeDependency_20260605(void*, int*)
{
}

void TrailPaintState_0042aad0_20260605::
    OtDrawTrailSceneCaptionDependency_20260605(void*)
{
}

void TrailPaintState_0042aad0_20260605::
    OtDrawTrailConditionGaugeDependency_20260605(void*)
{
}

int PositionedBitmap_0042aad0_20260605::
    OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(void*, int, int)
{
    return 0;
}

void TrailOverlayWindow_0042aad0_20260605::
    OtShowTrailOverlayWindowDependency_20260605(void*, void*)
{
}

void TrailOverlayWindow_0042aad0_20260605::
    OtHideTrailOverlayWindowDependency_20260605()
{
}

void TrailProgressMeter_0042aad0_20260605::
    OtResetTrailProgressMeterDependency_20260605(void*, void*, int)
{
}

void TrailProgressMeter_0042aad0_20260605::
    OtAdvanceTrailProgressMeterDependency_20260605(void*, int)
{
}

void TrailDiaryWindow_0042aad0_20260605::
    OtShowWindowIfHiddenDependency_20260605(void*)
{
}

void TrailDiaryWindow_0042aad0_20260605::
    OtMoveEditCaretToEndDependency_20260605()
{
}

void TrailTravelScene_0042aad0_20260605::
    OtRenderTrailTravelSceneDependency_20260605(
        void*,
        void*,
        unsigned int,
        unsigned int,
        int,
        int)
{
}

void RiverCrossingView_0042aad0_20260605::
    OtShowRiverCrossingViewDependency_20260605(void*, void*)
{
}

#pragma optimize("", on)

#endif
