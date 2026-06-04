// Temporary WIP probes for OtClipTrailForegroundSpan @ 0x004065d0.
// Keep disabled unless actively source-shaping this one row.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#if defined(OTWIN_ENABLE_CLIP_TRAIL_FOREGROUND_SPAN_20260603_PROBES)

extern "C" int (__stdcall *PTR_FillRect_20260603_065d0)(
    void* dc,
    const void* rect,
    void* brush) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_20260603_065d0)(void* object) = 0;

#pragma pack(push, 1)
struct Rect_20260603_065d0 {
    long left;
    long top;
    long right;
    long bottom;
};

struct PositionedBitmap_20260603_065d0 {
    int OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
        void* dc,
        int source_x,
        int source_y);
};

struct TrailForegroundSpan_20260603_065d0 {
    char reserved_000[0x274];
    int foreground_clip_x;
    PositionedBitmap_20260603_065d0 foreground_strip;
    char reserved_2a4[0x288 - (0x278 + sizeof(PositionedBitmap_20260603_065d0))];
    short clipped_span_start;
    char reserved_28a[0x02];
    short clipped_span_width;
    char reserved_28e[0x02];
    Rect_20260603_065d0 foreground_fill_rect;
    int route_strip_clip_x;

    void OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        unsigned int clip_start,
        unsigned int clip_end);
    void* OtCreateTrailGroundBrushDependency_20260603_065d0(void* dc);

    void OtClipTrailForegroundSpanAlt29_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt30_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt31_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt32_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt33_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt34_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt35_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt36_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt37_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt38_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt39_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt40_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt41_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt42_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt43_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt44_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt45_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt46_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt47_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt48_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt49_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt50_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt51_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt52_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt53_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt54_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt55_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt56_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt57_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt58_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt59_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt60_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt61_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt62_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt63_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt64_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt65_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt66_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt67_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt68_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt69_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt70_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt71_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt72_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt73_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt74_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt75_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt76_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt77_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt78_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt79_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt80_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt81_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt82_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt83_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt84_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt85_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt86_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt87_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt88_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt89_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt90_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt91_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt92_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt93_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt94_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt95_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt96_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt97_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
    void OtClipTrailForegroundSpanAlt98_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt29_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe >= foreground_probe) {
        goto clip_right_edge;
    }

    {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

clip_right_edge:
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt30_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe >= foreground_probe) {
        goto clip_right_edge;
    }

    {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

clip_right_edge:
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt31_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (!(route_probe < foreground_probe)) {
        goto clip_right_edge;
    }

    {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

clip_right_edge:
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt32_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe >= foreground_probe) {
        goto clip_right_edge;
    }

    {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_probe;
        fill_rect.left = route_probe;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

clip_right_edge:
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt33_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe >= foreground_probe) {
        goto clip_right_edge;
    }

    {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

clip_right_edge:
    short clipped_width = clipped_span_width;
    int original_width = clipped_width;
    if (route_probe < foreground_probe + clipped_width) {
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt34_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (foreground_probe <= route_probe) {
        goto clip_right_edge;
    }

    {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

clip_right_edge:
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt35_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt36_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width - static_cast<int>(clipped_width);
        clipped_span_width = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt37_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        clipped_span_width = clipped_width;
        route_probe -= static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt38_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        foreground_probe = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= foreground_probe;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt39_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt40_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < clipped_width + foreground_probe) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt41_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (!(route_probe >= foreground_probe)) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt42_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (!(foreground_probe <= route_probe)) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt43_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (foreground_probe > route_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt44_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe >= foreground_probe) {
    } else {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt45_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe >= foreground_probe) {
    } else {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < clipped_width + foreground_probe) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt46_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (!(route_probe >= foreground_probe)) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        register int source_x;
        register int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt47_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (!(route_probe >= foreground_probe)) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        register int original_width = clipped_width;
        register int source_x;
        register int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt48_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    do {
        if (route_probe >= foreground_probe) {
            break;
        }

        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    } while (0);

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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt49_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    do {
        if (route_probe >= foreground_probe) {
            break;
        }

        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    } while (0);

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        register int source_x;
        register int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt50_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    while (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt51_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    while (foreground_probe > route_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt52_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    while (!(route_probe >= foreground_probe)) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt53_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int foreground_probe = foreground_clip_x;
    int route_probe = route_strip_clip_x;
    while (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt54_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int foreground_probe = foreground_clip_x;
    int route_probe = route_strip_clip_x;
    while (foreground_probe > route_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt55_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe - foreground_probe < 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt56_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (foreground_probe - route_probe > 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt57_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt58_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    register int route_probe = route_strip_clip_x;
    register int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt59_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe;
    int foreground_probe;
    route_probe = route_strip_clip_x;
    foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt60_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe >= foreground_probe) {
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
            route_probe = original_width;
            int clipped_width_int = clipped_width;
            clipped_span_width = clipped_width;
            route_probe -= clipped_width_int;
            foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
                dc,
                route_probe,
                0);
            clipped_span_width = static_cast<short>(original_width);
        }
    } else {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt61_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        source_x =
            (clipped_span_start = static_cast<short>(route_probe),
             original_width);
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt62_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        source_x =
            (clipped_span_start = static_cast<short>(route_probe),
             original_width);
        clipped_span_width = clipped_width;
        source_x -= static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt63_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt64_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < clipped_width + foreground_probe) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt65_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt66_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        source_x =
            (clipped_span_start = static_cast<short>(route_probe),
             original_width);
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt67_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        source_x =
            (clipped_span_start = static_cast<short>(route_probe),
             original_width);
        clipped_span_width = clipped_width;
        source_x -= static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt68_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
        int original_width = clipped_width;
        int clipped_width_int;
        int source_x;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt69_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
        int original_width = clipped_width;
        register int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt70_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
        int original_width = clipped_width;
        int source_x;
        register int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt71_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
        int original_width = clipped_width;
        register int source_x;
        register int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt72_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt73_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt74_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
        int original_width = clipped_width;
        int width_for_call;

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
        width_for_call = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - width_for_call,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt75_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int width_for_call;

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
        width_for_call = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - width_for_call,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt76_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
        int original_width = clipped_width;
        int source_x;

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
        source_x = original_width - static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt77_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
        int original_width = clipped_width;
        int source_x;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width - static_cast<int>(clipped_width);
        clipped_span_width = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt78_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
        int original_width = clipped_width;
        register int source_x;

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
        source_x = original_width - static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt79_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - clipped_width,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt80_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt81_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (!(route_probe >= foreground_probe)) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt82_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (foreground_probe > route_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt83_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe < foreground_probe) != 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt84_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt85_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;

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
        source_x = original_width - static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt86_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe >= foreground_probe) {
    } else {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt87_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (foreground_probe <= route_probe) {
    } else {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt88_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe >= foreground_probe) {
    } else {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (foreground_probe + clipped_width > route_probe) {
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
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            original_width - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt89_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_span_width = clipped_width;
        source_x -= static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt90_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt91_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int source_x;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt92_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        clipped_span_width = clipped_width;
        route_probe -= static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt93_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        route_probe = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt94_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        clipped_width_int = clipped_width;
        route_probe = original_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt95_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        register int source_x;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_span_width = clipped_width;
        source_x -= static_cast<int>(clipped_width);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt96_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        register int source_x;
        int clipped_width_int;

        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        source_x = original_width;
        clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        source_x -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            source_x,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt97_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe - static_cast<int>(clipped_width),
            0);
        clipped_span_width = clipped_width;
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt98_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if ((route_probe >= foreground_probe) == 0) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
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
        route_probe = original_width;
        clipped_span_width = clipped_width;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe - static_cast<int>(clipped_width),
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}

void TrailForegroundSpan_20260603_065d0::
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        unsigned int,
        unsigned int)
{
}

void* TrailForegroundSpan_20260603_065d0::
    OtCreateTrailGroundBrushDependency_20260603_065d0(void*)
{
    return 0;
}

int PositionedBitmap_20260603_065d0::
    OtBlitWrappedPositionedBitmapDependency_20260603_065d0(void*, int, int)
{
    return 0;
}

#pragma optimize("", on)

#endif
