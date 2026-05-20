// Semantic recovery candidate for OtUpdateTrailViewportRouteStripState @ 0x00406f70.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct PositionedBitmap_00406f70 {
    char reserved_00[0x14];
    short x;
    char reserved_16[0x12];

    int OtLoadPositionedBitmapDescriptorDependency_00406f70(
        void* module,
        int descriptor_id);
};

struct JourneyState_00406f70 {
    char reserved_000[0x8a];
    short current_segment_distance;
};

struct TrailTravelViewport_00406f70 {
    char reserved_000[0x9c];
    int viewport_width;
    char reserved_0a0[0x24];
    int foreground_right;
    char reserved_0c8[0x04];
    int foreground_left;
    char reserved_0d0[0x198];
    int route_strip_span_units;
    char reserved_26c[0x08];
    int route_strip_clip_x;
    PositionedBitmap_00406f70 route_strip;
    int foreground_clip_left;
    char reserved_2a4[0x04];
    int foreground_clip_right;

    void OtUpdateTrailViewportRouteStripState_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt1_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt2_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt3_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt4_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt5_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt6_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt7_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt8_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt9_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt10_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt11_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt12_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt13_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt14_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt15_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt16_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt17_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt18_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt19_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt20_00406f70_RealCpp(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt21_00406f70_80pct(
        void* module,
        int descriptor_id);
    void OtUpdateTrailViewportRouteStripStateAlt22_00406f70_80pct(
        void* module,
        int descriptor_id);
};
#pragma pack(pop)

extern "C" JourneyState_00406f70* g_journeyState_00406f70 = 0;

int PositionedBitmap_00406f70::
    OtLoadPositionedBitmapDescriptorDependency_00406f70(void*, int)
{
    return 0;
}

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripState_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;
    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt1_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;
    int clip_base = viewport->viewport_width;
    int* span_field = &viewport->route_strip_span_units;
    *span_field = span_units;

    JourneyState_00406f70* journey = g_journeyState_00406f70;
    clip_base -= 2;
    int progress_offset = journey->current_segment_distance;
    progress_offset *= span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt2_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;
    viewport->route_strip_span_units = span_units;

    int clip_base = viewport->viewport_width - 2;
    int progress_offset =
        g_journeyState_00406f70->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt3_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;
    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    int progress_offset = g_journeyState_00406f70->current_segment_distance;
    clip_base -= 2;
    progress_offset *= span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt4_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units = viewport->foreground_right;
    int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    clip_base -= 2;
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt5_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    register int span_units = viewport->foreground_right;
    register int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    clip_base -= 2;
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt6_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    register int span_units = viewport->foreground_right;
    register int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt7_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    register int span_units = viewport->foreground_right;
    register int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey = g_journeyState_00406f70;
    int progress_offset = journey->current_segment_distance;
    clip_base -= 2;
    progress_offset *= span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt8_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    register int span_units = viewport->foreground_right;
    register int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    int clip_base = viewport->viewport_width;
    volatile int* span_field = &viewport->route_strip_span_units;
    *span_field = span_units;

    JourneyState_00406f70* journey = g_journeyState_00406f70;
    int progress_offset = journey->current_segment_distance;
    clip_base -= 2;
    progress_offset *= span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt9_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units = viewport->foreground_right - viewport->foreground_clip_left;
    int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt10_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units = viewport->foreground_right;
    int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    int span_numerator = span_units + clip_right - 2;
    span_units = span_numerator / 0x41;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt21_00406f70_80pct(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    register int clip_right = viewport->foreground_clip_right;
    register int span_units = viewport->foreground_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt22_00406f70_80pct(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    register int span_units = viewport->foreground_right;
    register int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt11_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units = viewport->foreground_right - viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    int span_numerator = span_units + viewport->foreground_clip_right - 2;
    span_units = span_numerator / 0x41;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt12_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units;
    __asm {
        mov ecx, [esi+0C4h]
        mov eax, [esi+2A8h]
        sub ecx, [esi+2A0h]
        mov edi, 41h
        sub ecx, [esi+0CCh]
        lea eax, [ecx+eax-2]
        cwd
        idiv edi
        mov span_units, eax
    }

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt13_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units = viewport->foreground_right;
    span_units -= viewport->foreground_clip_left;
    int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt14_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units = viewport->foreground_right;
    int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    span_units += clip_right;
    span_units -= 2;
    span_units /= 0x41;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt15_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    __asm {
        mov ecx, [esi+0C4h]
        mov eax, [esi+2A8h]
        sub ecx, [esi+2A0h]
        mov edi, 41h
        sub ecx, [esi+0CCh]
        lea eax, [ecx+eax-2]
        cwd
        idiv edi
        mov edx, [esi+09Ch]
        mov [esi+268h], eax
        mov ecx, dword ptr [g_journeyState_00406f70]
        sub edx, 2
        movsx ecx, word ptr [ecx+8Ah]
        imul ecx, eax
        movsx eax, word ptr [esi+28Ch]
        test ecx, ecx
        jle route_strip_done
        sub edx, eax
        sub edx, ecx
        mov [esi+274h], edx
        jmp route_strip_store_done
route_strip_done:
        sub edx, eax
        mov [esi+274h], edx
route_strip_store_done:
    }
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt16_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int clip_right = viewport->foreground_clip_right;
    int span_units = viewport->foreground_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    clip_right = (span_units + clip_right - 2) / 0x41;
    span_units = clip_right;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt17_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units = viewport->foreground_right;
    int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    int span_value = (span_units + clip_right - 2) / 0x41;
    span_units = span_value;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt18_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units = viewport->foreground_right;
    int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    clip_right += span_units;
    clip_right -= 2;
    clip_right /= 0x41;
    span_units = clip_right;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt19_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int span_units = viewport->foreground_right;
    int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    span_units += clip_right;
    span_units -= 2;
    clip_right = span_units / 0x41;
    span_units = clip_right;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

void TrailTravelViewport_00406f70::
    OtUpdateTrailViewportRouteStripStateAlt20_00406f70_RealCpp(
        void* module,
        int descriptor_id)
{
    register TrailTravelViewport_00406f70* viewport = this;

    if (descriptor_id != 0) {
        viewport->route_strip.OtLoadPositionedBitmapDescriptorDependency_00406f70(
            module,
            descriptor_id);
    }

    int foreground_right = viewport->foreground_right;
    int clip_right = viewport->foreground_clip_right;
    int span_units = foreground_right - viewport->foreground_clip_left;
    span_units -= viewport->foreground_left;
    clip_right = (span_units + clip_right - 2) / 0x41;
    span_units = clip_right;

    int clip_base = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;

    JourneyState_00406f70* journey =
        *((JourneyState_00406f70* volatile*)&g_journeyState_00406f70);
    __asm {}
    clip_base -= 2;
    __asm {}
    int progress_offset = journey->current_segment_distance * span_units;
    int strip_origin = viewport->route_strip.x;

    if (progress_offset > 0) {
        viewport->route_strip_clip_x =
            (clip_base - strip_origin) - progress_offset;
        return;
    }

    viewport->route_strip_clip_x = clip_base - strip_origin;
}

#pragma optimize("", on)
