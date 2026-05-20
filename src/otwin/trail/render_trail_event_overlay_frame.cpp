// Semantic candidate for OtRenderTrailEventOverlayFrame (0x00406760).

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int (__stdcall *PTR_FillRgn_00406760)(
    void* dc,
    void* region,
    void* brush) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_00406760)(void* object) = 0;

#pragma pack(push, 1)
struct JourneyState_00006760 {
    char reserved_000[0x96];
    short trail_continue_days;
};

struct PositionedBitmap_00006760 {
    char reserved_000[0x28];

    int OtBlitWrappedPositionedBitmapDependency_00006760(
        void* dc,
        int source_x,
        int source_y);
};

struct TrailEventOverlayFrame_00006760 {
    char reserved_000[0x10];
    void* event_fill_region;
    char reserved_014[0x98];
    PositionedBitmap_00006760 travel_frames[5];
    char reserved_174[0x28];
    PositionedBitmap_00006760 scene_11_overlay;
    PositionedBitmap_00006760 scene_13_overlay;
    PositionedBitmap_00006760 scene_12_overlay;
    PositionedBitmap_00006760 stopped_overlay;
    PositionedBitmap_00006760 scene_20_overlay;
    int active_frame_index;

    void* OtCreateTrailGroundBrushDependency_00006760(void* dc);
    void OtRenderTrailEventOverlayFrame_00006760_RealCpp(
        void* dc,
        int event_overlay);
};
#pragma pack(pop)

extern "C" JourneyState_00006760* g_journeyState_00006760 = 0;
extern "C" short g_activeTrailEventScene_00006760 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailEventOverlayFrame_00006760::
    OtRenderTrailEventOverlayFrame_00006760_RealCpp(
        void* dc,
        int)
{
    register TrailEventOverlayFrame_00006760* overlay = this;

    switch (g_activeTrailEventScene_00006760) {
    case 0x11:
        overlay->scene_11_overlay.OtBlitWrappedPositionedBitmapDependency_00006760(
            dc,
            0,
            0);
        return;
    case 0x12:
        overlay->scene_12_overlay.OtBlitWrappedPositionedBitmapDependency_00006760(
            dc,
            0,
            0);
        return;
    case 0x13:
        overlay->scene_13_overlay.OtBlitWrappedPositionedBitmapDependency_00006760(
            dc,
            0,
            0);
        return;
    case 0x17:
        overlay->stopped_overlay.OtBlitWrappedPositionedBitmapDependency_00006760(
            dc,
            0,
            0);
        return;
    case 0x19:
    case 0x1f:
    {
        register void* brush =
            overlay->OtCreateTrailGroundBrushDependency_00006760(dc);
        PTR_FillRgn_00406760(dc, overlay->event_fill_region, brush);
        PTR_DeleteObject_00406760(brush);
        return;
    }
    case 0x20:
        overlay->scene_20_overlay.OtBlitWrappedPositionedBitmapDependency_00006760(
            dc,
            0,
            0);
        return;
    }

    if (g_journeyState_00006760->trail_continue_days <= 0) {
        overlay->stopped_overlay.OtBlitWrappedPositionedBitmapDependency_00006760(
            dc,
            0,
            0);
        return;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00006760(dc, 0, 0);
}

int PositionedBitmap_00006760::
    OtBlitWrappedPositionedBitmapDependency_00006760(void*, int, int)
{
    return 0;
}

void* TrailEventOverlayFrame_00006760::
    OtCreateTrailGroundBrushDependency_00006760(void*)
{
    return 0;
}

#pragma optimize("", on)
