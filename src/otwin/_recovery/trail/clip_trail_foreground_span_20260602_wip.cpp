// Temporary WIP probes for OtClipTrailForegroundSpan @ 0x004065d0.
// Keep disabled unless actively source-shaping this one row.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#if defined(OTWIN_ENABLE_CLIP_TRAIL_FOREGROUND_SPAN_20260602_PROBES)

extern "C" int (__stdcall *PTR_FillRect_20260602_065d0)(
    void* dc,
    const void* rect,
    void* brush) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_20260602_065d0)(void* object) = 0;

#pragma pack(push, 1)
struct Rect_20260602_065d0 {
    long left;
    long top;
    long right;
    long bottom;
};

struct PositionedBitmap_20260602_065d0 {
    int OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
        void* dc,
        int source_x,
        int source_y);
};

struct TrailForegroundSpan_20260602_065d0 {
    char reserved_000[0x274];
    int foreground_clip_x;
    PositionedBitmap_20260602_065d0 foreground_strip;
    char reserved_2a4[0x288 - (0x278 + sizeof(PositionedBitmap_20260602_065d0))];
    short clipped_span_start;
    char reserved_28a[0x02];
    short clipped_span_width;
    char reserved_28e[0x02];
    Rect_20260602_065d0 foreground_fill_rect;
    int route_strip_clip_x;

    void OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        unsigned int clip_start,
        unsigned int clip_end);
    void* OtCreateTrailGroundBrushDependency_20260602_065d0(void* dc);

    void OtClipTrailForegroundSpanAlt8_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt9_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt10_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt11_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt12_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt13_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt14_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt15_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt16_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt17_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt18_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt19_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt20_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt21_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt22_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt23_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt24_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt25_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt26_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt27_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt28_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt8_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    register TrailForegroundSpan_20260602_065d0* overlay = this;

    overlay->OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (overlay->route_strip_clip_x < overlay->foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;

        overlay->clipped_span_start =
            static_cast<short>(overlay->foreground_clip_x);
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = overlay->OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = overlay->foreground_fill_rect;
        fill_rect.left = overlay->route_strip_clip_x;
        fill_rect.right = overlay->foreground_clip_x;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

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
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            static_cast<int>(span_width) - static_cast<int>(clipped_width),
            0);
        overlay->clipped_span_width = span_width;
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt9_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    register TrailForegroundSpan_20260602_065d0* overlay = this;

    overlay->OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (overlay->route_strip_clip_x < overlay->foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        overlay->clipped_span_start =
            static_cast<short>(overlay->foreground_clip_x);
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = overlay->OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = overlay->foreground_fill_rect;
        fill_right = overlay->foreground_clip_x;
        fill_rect.left = overlay->route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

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
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            source_x,
            0);
        overlay->clipped_span_width = span_width;
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt10_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    register TrailForegroundSpan_20260602_065d0* overlay = this;

    overlay->OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (overlay->route_strip_clip_x < overlay->foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;

        overlay->clipped_span_start =
            static_cast<short>(overlay->foreground_clip_x);
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = overlay->OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect.top = overlay->foreground_fill_rect.top;
        fill_rect.bottom = overlay->foreground_fill_rect.bottom;
        fill_rect.right = overlay->foreground_clip_x;
        fill_rect.left = overlay->route_strip_clip_x;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short span_width = overlay->clipped_span_width;
    if (overlay->route_strip_clip_x <
        overlay->foreground_clip_x + span_width) {
        short clipped_width =
            static_cast<short>((span_width -
                                static_cast<short>(overlay->route_strip_clip_x)) +
                               static_cast<short>(overlay->foreground_clip_x));
        overlay->clipped_span_start =
            static_cast<short>(overlay->route_strip_clip_x);
        overlay->clipped_span_width = clipped_width;
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            static_cast<int>(span_width) - static_cast<int>(clipped_width),
            0);
        overlay->clipped_span_width = span_width;
    }
}

#pragma optimize("a", on)
void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt11_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    register TrailForegroundSpan_20260602_065d0* overlay = this;

    overlay->OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (overlay->route_strip_clip_x < overlay->foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        overlay->clipped_span_start =
            static_cast<short>(overlay->foreground_clip_x);
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = overlay->OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = overlay->foreground_fill_rect;
        fill_right = overlay->foreground_clip_x;
        fill_rect.left = overlay->route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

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
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            source_x,
            0);
        overlay->clipped_span_width = span_width;
    }
}
#pragma optimize("a", off)

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt12_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    register TrailForegroundSpan_20260602_065d0* overlay = this;

    overlay->OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (*(int*)((char*)overlay + 0x2a0) <
        *(int*)((char*)overlay + 0x274)) {
        void* brush;
        Rect_20260602_065d0 fill_rect;

        *(short*)((char*)overlay + 0x288) =
            static_cast<short>(*(int*)((char*)overlay + 0x274));
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = overlay->OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = *(Rect_20260602_065d0*)((char*)overlay + 0x290);
        fill_rect.left = *(int*)((char*)overlay + 0x2a0);
        fill_rect.right = *(int*)((char*)overlay + 0x274);
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short span_width = *(short*)((char*)overlay + 0x28c);
    if (*(int*)((char*)overlay + 0x2a0) <
        *(int*)((char*)overlay + 0x274) + span_width) {
        short clipped_width =
            static_cast<short>(
                span_width -
                static_cast<short>(*(int*)((char*)overlay + 0x2a0)) +
                static_cast<short>(*(int*)((char*)overlay + 0x274)));
        *(short*)((char*)overlay + 0x288) =
            static_cast<short>(*(int*)((char*)overlay + 0x2a0));
        *(short*)((char*)overlay + 0x28c) = clipped_width;
        overlay->foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            static_cast<int>(span_width) - static_cast<int>(clipped_width),
            0);
        *(short*)((char*)overlay + 0x28c) = span_width;
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt13_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (route_strip_clip_x < foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_clip_x);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short span_width = clipped_span_width;
    if (route_strip_clip_x < foreground_clip_x + span_width) {
        short clipped_width = span_width;
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_strip_clip_x));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_clip_x));
        clipped_span_start = static_cast<short>(route_strip_clip_x);
        clipped_span_width = clipped_width;
        int source_x =
            static_cast<int>(span_width) - static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = span_width;
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt14_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    short span_width;
    int route_clip;
    int foreground_clip;
    void* brush;
    short clipped_width;
    Rect_20260602_065d0 fill_rect;

    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    route_clip = route_strip_clip_x;
    foreground_clip = foreground_clip_x;
    if (route_clip < foreground_clip) {
        clipped_span_start = static_cast<short>(foreground_clip);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_rect.left = route_clip;
        fill_rect.right = foreground_clip;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    span_width = clipped_span_width;
    if (route_clip < foreground_clip + span_width) {
        clipped_width =
            static_cast<short>((span_width - static_cast<short>(route_clip)) +
                               static_cast<short>(foreground_clip));
        clipped_span_start = static_cast<short>(route_clip);
        clipped_span_width = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            static_cast<int>(span_width) - static_cast<int>(clipped_width),
            0);
        clipped_span_width = span_width;
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt15_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (route_strip_clip_x < foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_clip_x);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short span_width = clipped_span_width;
    if (route_strip_clip_x < foreground_clip_x + span_width) {
        short clipped_width =
            static_cast<short>((span_width -
                                static_cast<short>(route_strip_clip_x)) +
                               static_cast<short>(foreground_clip_x));
        clipped_span_start = static_cast<short>(route_strip_clip_x);
        clipped_span_width = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            static_cast<int>(span_width) - static_cast<int>(clipped_width),
            0);
        clipped_span_width = span_width;
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt16_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (route_strip_clip_x < foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_clip_x);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    int route_clip = route_strip_clip_x;
    int foreground_clip = foreground_clip_x;
    short span_width = clipped_span_width;
    if (route_clip < foreground_clip + span_width) {
        short clipped_width =
            static_cast<short>((span_width - static_cast<short>(route_clip)) +
                               static_cast<short>(foreground_clip));
        clipped_span_start = static_cast<short>(route_clip);
        clipped_span_width = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            static_cast<int>(span_width) - static_cast<int>(clipped_width),
            0);
        clipped_span_width = span_width;
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt17_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (route_strip_clip_x < foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_clip_x);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short span_width = clipped_span_width;
    int original_width = span_width;
    if (route_strip_clip_x < foreground_clip_x + original_width) {
        short clipped_width = span_width;
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_strip_clip_x));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_clip_x));
        clipped_span_start = static_cast<short>(route_strip_clip_x);
        clipped_span_width = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = span_width;
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt18_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (route_strip_clip_x < foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_clip_x);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    int original_width = clipped_span_width;
    short clipped_width = clipped_span_width;
    if (route_strip_clip_x < foreground_clip_x + original_width) {
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_strip_clip_x));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_clip_x));
        clipped_span_start = static_cast<short>(route_strip_clip_x);
        clipped_span_width = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt19_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if ((route_strip_clip_x + 0) < foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_clip_x);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    int original_width = clipped_span_width;
    short clipped_width = clipped_span_width;
    if (route_strip_clip_x < foreground_clip_x + original_width) {
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_strip_clip_x));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_clip_x));
        clipped_span_start = static_cast<short>(route_strip_clip_x);
        clipped_span_width = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt20_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (route_strip_clip_x < (foreground_clip_x + 0)) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_clip_x);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    int original_width = clipped_span_width;
    short clipped_width = clipped_span_width;
    if (route_strip_clip_x < foreground_clip_x + original_width) {
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_strip_clip_x));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_clip_x));
        clipped_span_start = static_cast<short>(route_strip_clip_x);
        clipped_span_width = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt21_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_clip_x);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    int original_width = clipped_span_width;
    short clipped_width = clipped_span_width;
    if (route_strip_clip_x < foreground_clip_x + original_width) {
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_strip_clip_x));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_clip_x));
        clipped_span_start = static_cast<short>(route_strip_clip_x);
        clipped_span_width = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt22_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (route_strip_clip_x < foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_clip_x);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_strip_clip_x < foreground_clip_x + clipped_width) {
        int original_width = clipped_width;
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_strip_clip_x));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_clip_x));
        clipped_span_start = static_cast<short>(route_strip_clip_x);
        clipped_span_width = clipped_width;
        int source_x = original_width - static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt23_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    if (route_strip_clip_x < foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_clip_x);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    int original_width = clipped_width;
    if (route_strip_clip_x < foreground_clip_x + clipped_width) {
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_strip_clip_x));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_clip_x));
        clipped_span_start = static_cast<short>(route_strip_clip_x);
        clipped_span_width = clipped_width;
        int source_x = original_width - static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt24_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    int foreground_probe = foreground_clip_x;
    if (route_strip_clip_x < foreground_probe) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_strip_clip_x < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_strip_clip_x));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_strip_clip_x);
        clipped_span_width = clipped_width;
        int source_x = original_width - static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt25_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        clipped_span_width = clipped_width;
        int source_x = original_width - static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt26_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    if (route_probe < foreground_clip_x) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_clip_x);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_clip_x + clipped_width) {
        int original_width = clipped_width;
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_clip_x));
        clipped_span_start = static_cast<short>(route_probe);
        clipped_span_width = clipped_width;
        int source_x = original_width - static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt27_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe - foreground_probe) < 0) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        int source_x = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtClipTrailForegroundSpanAlt28_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260602_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260602_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260602_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260602_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        int source_x = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260602_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260602_065d0::
    OtAdvanceTrailViewportStripScrollDependency_20260602_065d0(
        unsigned int,
        unsigned int)
{
}

void* TrailForegroundSpan_20260602_065d0::
    OtCreateTrailGroundBrushDependency_20260602_065d0(void*)
{
    return 0;
}

int PositionedBitmap_20260602_065d0::
    OtBlitWrappedPositionedBitmapDependency_20260602_065d0(void*, int, int)
{
    return 0;
}

#pragma optimize("", on)

#endif
