// Semantic candidate for OtRenderTrailTravelOverlay (0x004066c0).

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_000066c0 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x3a];
    short trail_continue_days;
};

struct PositionedBitmap_000066c0 {
    char reserved_000[0x28];

    int OtBlitWrappedPositionedBitmapDependency_000066c0(
        void* dc,
        int source_x,
        int source_y);
};

struct TrailTravelOverlay_000066c0 {
    char reserved_000[0x174];
    PositionedBitmap_000066c0 default_overlay;

    void OtAnimateTrailTravelFramesDependency_000066c0(void* dc, int frame);
    void OtClipTrailForegroundSpanDependency_000066c0(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtRenderTrailEventOverlayFrameDependency_000066c0(void* dc, int frame);
    void OtRenderTrailConditionOverlayFrameDependency_000066c0(void* dc);
    void OtAnimateTrailViewportFillPaletteDependency_000066c0(void* palette);
    void OtRenderTrailTravelOverlay_000066c0_RealCpp(
        void* dc,
        int frame,
        unsigned int clip_start,
        unsigned int clip_end,
        void* palette,
        int event_overlay);
};
#pragma pack(pop)

extern "C" JourneyState_000066c0* g_journeyState;
extern "C" int g_trailPaletteAnimationEnabled_000066c0 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailTravelOverlay_000066c0::
    OtRenderTrailTravelOverlay_000066c0_RealCpp(
        void* dc,
        int frame,
        unsigned int clip_start,
        unsigned int clip_end,
        void* palette,
        int event_overlay)
{
    register TrailTravelOverlay_000066c0* overlay = this;
    register unsigned int first_clip;
    register unsigned int last_clip;

    if (event_overlay > 0) {
        overlay->OtRenderTrailEventOverlayFrameDependency_000066c0(
            dc,
            event_overlay);
        goto clip_from_start;
    } else {
        JourneyState_000066c0* journey = g_journeyState;
        if (journey->route_stop_flags == 0 && journey->trail_continue_days > 0) {
            last_clip = clip_end;
            first_clip = clip_start;
            if (last_clip > first_clip) {
                overlay->OtAnimateTrailTravelFramesDependency_000066c0(
                    dc,
                    frame);
                overlay->OtClipTrailForegroundSpanDependency_000066c0(
                    dc,
                    first_clip,
                    last_clip);
                goto maybe_animate_palette;
            }

            overlay->default_overlay.OtBlitWrappedPositionedBitmapDependency_000066c0(
                dc,
                0,
                0);
            goto clip_with_last;
        } else {
            overlay->OtRenderTrailConditionOverlayFrameDependency_000066c0(
                dc);
        }
    }

clip_from_start:
    last_clip = clip_end;
clip_with_last:
    overlay->OtClipTrailForegroundSpanDependency_000066c0(
        dc,
        0,
        last_clip);

maybe_animate_palette:
    if (g_trailPaletteAnimationEnabled_000066c0 != 0) {
        overlay->OtAnimateTrailViewportFillPaletteDependency_000066c0(palette);
    }
}

void TrailTravelOverlay_000066c0::
    OtAnimateTrailTravelFramesDependency_000066c0(void*, int)
{
}

void TrailTravelOverlay_000066c0::
    OtClipTrailForegroundSpanDependency_000066c0(void*, unsigned int, unsigned int)
{
}

void TrailTravelOverlay_000066c0::
    OtRenderTrailEventOverlayFrameDependency_000066c0(void*, int)
{
}

void TrailTravelOverlay_000066c0::
    OtRenderTrailConditionOverlayFrameDependency_000066c0(void*)
{
}

void TrailTravelOverlay_000066c0::
    OtAnimateTrailViewportFillPaletteDependency_000066c0(void*)
{
}

int PositionedBitmap_000066c0::
    OtBlitWrappedPositionedBitmapDependency_000066c0(void*, int, int)
{
    return 0;
}

#pragma optimize("", on)
