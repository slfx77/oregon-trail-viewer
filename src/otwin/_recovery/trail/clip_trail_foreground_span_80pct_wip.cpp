// WIP semantic recovery for OtClipTrailForegroundSpan @ 0x004065d0.
// Kept isolated from the accepted manifest target while source-shaping.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int (__stdcall *PTR_FillRect_000065d0)(
    void* dc,
    const void* rect,
    void* brush) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_000065d0)(void* object) = 0;

#pragma pack(push, 1)
struct Rect_000065d0 {
    long left;
    long top;
    long right;
    long bottom;
};

struct PositionedBitmap_000065d0 {
    int OtBlitWrappedPositionedBitmapDependency_000065d0(
        void* dc,
        int source_x,
        int source_y);
};

struct TrailForegroundSpan_000065d0 {
    char reserved_000[0x274];
    int foreground_clip_x;
    PositionedBitmap_000065d0 foreground_strip;
    char reserved_2a4[0x288 - (0x278 + sizeof(PositionedBitmap_000065d0))];
    short clipped_span_start;
    char reserved_28a[0x02];
    short clipped_span_width;
    char reserved_28e[0x02];
    Rect_000065d0 foreground_fill_rect;
    int route_strip_clip_x;

    void OtAdvanceTrailViewportStripScrollDependency_000065d0(
        unsigned int clip_start,
        unsigned int clip_end);
    void* OtCreateTrailGroundBrushDependency_000065d0(void* dc);

    void OtClipTrailForegroundSpanAlt1_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt2_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt3_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt4_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt7_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailForegroundSpan_000065d0::
    OtClipTrailForegroundSpanAlt1_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    register TrailForegroundSpan_000065d0* overlay = this;

    overlay->OtAdvanceTrailViewportStripScrollDependency_000065d0(
        clip_start,
        clip_end);

    int route_clip = overlay->route_strip_clip_x;
    int foreground_clip = overlay->foreground_clip_x;
    if (route_clip < foreground_clip) {
        overlay->clipped_span_start = static_cast<short>(foreground_clip);
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_000065d0(
            dc,
            0,
            0);

        void* brush = overlay->OtCreateTrailGroundBrushDependency_000065d0(dc);
        Rect_000065d0 fill_rect = overlay->foreground_fill_rect;
        fill_rect.left = route_clip;
        fill_rect.right = foreground_clip;
        PTR_FillRect_000065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_000065d0(brush);
        return;
    }

    short span_width = overlay->clipped_span_width;
    if (route_clip < foreground_clip + span_width) {
        short clipped_width =
            static_cast<short>((span_width - static_cast<short>(route_clip)) +
                               static_cast<short>(foreground_clip));
        overlay->clipped_span_start = static_cast<short>(route_clip);
        overlay->clipped_span_width = clipped_width;
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_000065d0(
            dc,
            static_cast<int>(span_width) - static_cast<int>(clipped_width),
            0);
        overlay->clipped_span_width = span_width;
    }
}

void TrailForegroundSpan_000065d0::
    OtClipTrailForegroundSpanAlt2_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    register TrailForegroundSpan_000065d0* overlay = this;
    register int route_clip;
    register int foreground_clip;

    overlay->OtAdvanceTrailViewportStripScrollDependency_000065d0(
        clip_start,
        clip_end);

    route_clip = overlay->route_strip_clip_x;
    foreground_clip = overlay->foreground_clip_x;
    if (route_clip < foreground_clip) {
        Rect_000065d0 fill_rect;

        overlay->clipped_span_start = static_cast<short>(foreground_clip);
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_000065d0(
            dc,
            0,
            0);

        void* brush = overlay->OtCreateTrailGroundBrushDependency_000065d0(dc);
        fill_rect = overlay->foreground_fill_rect;
        fill_rect.left = route_clip;
        fill_rect.right = foreground_clip;
        PTR_FillRect_000065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_000065d0(brush);
    } else {
        short span_width = overlay->clipped_span_width;
        if (route_clip < foreground_clip + span_width) {
            short clipped_width =
                static_cast<short>((span_width - static_cast<short>(route_clip)) +
                                   static_cast<short>(foreground_clip));
            overlay->clipped_span_start = static_cast<short>(route_clip);
            overlay->clipped_span_width = clipped_width;
            overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_000065d0(
                dc,
                static_cast<int>(span_width) - static_cast<int>(clipped_width),
                0);
            overlay->clipped_span_width = span_width;
        }
    }
}

void TrailForegroundSpan_000065d0::
    OtClipTrailForegroundSpanAlt3_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    register TrailForegroundSpan_000065d0* overlay = this;
    register int route_clip;

    overlay->OtAdvanceTrailViewportStripScrollDependency_000065d0(
        clip_start,
        clip_end);

    route_clip = overlay->route_strip_clip_x;
    if (route_clip < overlay->foreground_clip_x) {
        void* brush;
        Rect_000065d0 fill_rect;

        overlay->clipped_span_start =
            static_cast<short>(overlay->foreground_clip_x);
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_000065d0(
            dc,
            0,
            0);
        brush = overlay->OtCreateTrailGroundBrushDependency_000065d0(dc);
        fill_rect = overlay->foreground_fill_rect;
        fill_rect.left = route_clip;
        fill_rect.right = overlay->foreground_clip_x;
        PTR_FillRect_000065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_000065d0(brush);
        return;
    }

    short span_width = overlay->clipped_span_width;
    if (route_clip < overlay->foreground_clip_x + span_width) {
        short clipped_width =
            static_cast<short>(span_width -
                               static_cast<short>(route_clip) +
                               static_cast<short>(overlay->foreground_clip_x));
        overlay->clipped_span_start = static_cast<short>(route_clip);
        overlay->clipped_span_width = clipped_width;
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_000065d0(
            dc,
            span_width - clipped_width,
            0);
        overlay->clipped_span_width = span_width;
    }
}

void TrailForegroundSpan_000065d0::
    OtClipTrailForegroundSpanAlt4_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    register TrailForegroundSpan_000065d0* overlay = this;

    overlay->OtAdvanceTrailViewportStripScrollDependency_000065d0(
        clip_start,
        clip_end);

    if (overlay->route_strip_clip_x < overlay->foreground_clip_x) {
        void* brush;
        Rect_000065d0 fill_rect;

        overlay->clipped_span_start =
            static_cast<short>(overlay->foreground_clip_x);
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_000065d0(
            dc,
            0,
            0);
        brush = overlay->OtCreateTrailGroundBrushDependency_000065d0(dc);
        fill_rect = overlay->foreground_fill_rect;
        fill_rect.left = overlay->route_strip_clip_x;
        fill_rect.right = overlay->foreground_clip_x;
        PTR_FillRect_000065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_000065d0(brush);
    } else {
        short span_width = overlay->clipped_span_width;
        if (overlay->route_strip_clip_x <
            overlay->foreground_clip_x + span_width) {
            short clipped_width =
                static_cast<short>(
                    overlay->foreground_clip_x +
                    span_width -
                    overlay->route_strip_clip_x);
            overlay->clipped_span_start =
                static_cast<short>(overlay->route_strip_clip_x);
            overlay->clipped_span_width = clipped_width;
            overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_000065d0(
                dc,
                static_cast<int>(span_width) - static_cast<int>(clipped_width),
                0);
            overlay->clipped_span_width = span_width;
        }
    }
}

void TrailForegroundSpan_000065d0::
    OtClipTrailForegroundSpanAlt7_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    register TrailForegroundSpan_000065d0* overlay = this;

    overlay->OtAdvanceTrailViewportStripScrollDependency_000065d0(
        clip_start,
        clip_end);

    if (overlay->route_strip_clip_x < overlay->foreground_clip_x) {
        void* brush;
        Rect_000065d0 fill_rect;
        int fill_right;

        overlay->clipped_span_start =
            static_cast<short>(overlay->foreground_clip_x);
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_000065d0(
            dc,
            0,
            0);
        brush = overlay->OtCreateTrailGroundBrushDependency_000065d0(dc);
        fill_rect = overlay->foreground_fill_rect;
        fill_right = overlay->foreground_clip_x;
        fill_rect.left = overlay->route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_000065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_000065d0(brush);
    } else {
        short span_width = overlay->clipped_span_width;
        if (overlay->route_strip_clip_x <
            overlay->foreground_clip_x + span_width) {
            short clipped_width = span_width;
            clipped_width =
                static_cast<short>(
                    clipped_width -
                    static_cast<short>(overlay->route_strip_clip_x));
            clipped_width =
                static_cast<short>(
                    clipped_width +
                    static_cast<short>(overlay->foreground_clip_x));
            overlay->clipped_span_start =
                static_cast<short>(overlay->route_strip_clip_x);
            overlay->clipped_span_width = clipped_width;
            int source_x =
                static_cast<int>(span_width) - static_cast<int>(clipped_width);
            overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_000065d0(
                dc,
                source_x,
                0);
            overlay->clipped_span_width = span_width;
        }
    }
}

void TrailForegroundSpan_000065d0::
    OtAdvanceTrailViewportStripScrollDependency_000065d0(
        unsigned int,
        unsigned int)
{
}

void* TrailForegroundSpan_000065d0::
    OtCreateTrailGroundBrushDependency_000065d0(void*)
{
    return 0;
}

int PositionedBitmap_000065d0::
    OtBlitWrappedPositionedBitmapDependency_000065d0(void*, int, int)
{
    return 0;
}

#pragma optimize("", on)
