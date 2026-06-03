// WIP semantic recovery probes for OtAdvanceTrailViewportStripScroll @ 0x00407000.
// Default-disabled: retained for source-shape reference only.

#if 0

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_00407000_Wip {
    char reserved_000[0x88];
    short segment_distance_base;
    short segment_distance_target;
};

struct TrailTravelViewport_00407000_Wip {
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
    char reserved_278[0x14];
    short route_strip_x;
    char reserved_28e[0x12];
    int foreground_clip_left;
    char reserved_2a4[0x04];
    int foreground_clip_right;

    void OtAdvanceTrailViewportStripScrollWip1_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip2_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip3_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip4_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip5_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip6_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip8_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip9_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip10_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip11_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip12_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip13_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip14_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip15_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip16_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip17_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip18_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip19_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip20_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip21_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip22_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip23_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
};

struct TrailTravelViewport_00407000_WipVolatileClip {
    char reserved_000[0x9c];
    int viewport_width;
    char reserved_0a0[0x24];
    int foreground_right;
    char reserved_0c8[0x04];
    int foreground_left;
    char reserved_0d0[0x198];
    int route_strip_span_units;
    char reserved_26c[0x08];
    volatile int route_strip_clip_x;
    char reserved_278[0x14];
    short route_strip_x;
    char reserved_28e[0x12];
    int foreground_clip_left;
    char reserved_2a4[0x04];
    int foreground_clip_right;

    void OtAdvanceTrailViewportStripScrollWip7_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
};
#pragma pack(pop)

extern "C" JourneyState_00407000_Wip* g_journeyState_00407000_wip = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip1_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register TrailTravelViewport_00407000_Wip* viewport = this;
    register int previous_clip = viewport->route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;

    register int clip = viewport->viewport_width;
    int* clip_field = &viewport->route_strip_clip_x;

    viewport->route_strip_span_units = span_units;
    progress_span *= span_units;

    register int origin = *(volatile short*)&viewport->route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip2_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register TrailTravelViewport_00407000_Wip* viewport = this;
    register int previous_clip = viewport->route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;

    register int clip = viewport->viewport_width;
    int* clip_field = &viewport->route_strip_clip_x;

    viewport->route_strip_span_units = span_units;
    progress_span *= span_units;

    register int origin = *(volatile short*)&viewport->route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *clip_field = clip;
    if (*(volatile int*)clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip3_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register TrailTravelViewport_00407000_Wip* viewport = this;
    register int previous_clip = viewport->route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;

    register int clip = viewport->viewport_width;
    int* clip_field = &viewport->route_strip_clip_x;

    viewport->route_strip_span_units = span_units;
    progress_span *= span_units;

    register int origin = *(volatile short*)&viewport->route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *clip_field = clip;
    if (*(volatile int*)clip_field >= previous_clip) {
    } else {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip4_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        (((foreground_right - foreground_clip_left) -
          foreground_left) -
         2 +
         foreground_clip_right) /
        0x41;

    register int clip = viewport_width;
    int* clip_field = &route_strip_clip_x;

    route_strip_span_units = span_units;
    progress_span *= span_units;

    register int origin = *(volatile short*)&route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *clip_field = clip;
    if (*(volatile int*)clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip5_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register TrailTravelViewport_00407000_Wip* viewport = this;
    register int previous_clip = viewport->route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;

    register int clip = viewport->viewport_width;

    viewport->route_strip_span_units = span_units;
    progress_span *= span_units;

    register int origin = *(volatile short*)&viewport->route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    viewport->route_strip_clip_x = clip;
    if (*(volatile int*)&viewport->route_strip_clip_x < previous_clip) {
        viewport->route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (viewport->route_strip_clip_x > previous_clip) {
        viewport->route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip6_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register TrailTravelViewport_00407000_Wip* viewport = this;
    register int previous_clip = viewport->route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;

    register int clip = viewport->viewport_width;
    int* clip_field = &viewport->route_strip_clip_x;

    viewport->route_strip_span_units = span_units;
    progress_span *= span_units;

    register int origin = *(volatile short*)&viewport->route_strip_x;

    if (progress_span > 0) {
        clip -= 2;
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= 2;
        clip -= origin;
    }

    *clip_field = clip;
    if (*(volatile int*)clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_WipVolatileClip::
    OtAdvanceTrailViewportStripScrollWip7_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register TrailTravelViewport_00407000_WipVolatileClip* viewport = this;
    register int previous_clip = viewport->route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;

    register int clip = viewport->viewport_width;

    viewport->route_strip_span_units = span_units;
    progress_span *= span_units;

    register int origin = *(volatile short*)&viewport->route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    viewport->route_strip_clip_x = clip;
    if (viewport->route_strip_clip_x < previous_clip) {
        viewport->route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (viewport->route_strip_clip_x > previous_clip) {
        viewport->route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip8_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip9_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    register int origin = *(volatile short*)&route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip10_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)((char*)this + 0x274) = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip11_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    register int origin = *(volatile short*)&route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)((char*)this + 0x274) = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip12_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register TrailTravelViewport_00407000_Wip* viewport = this;
    register int previous_clip = viewport->route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;

    register int clip = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;
    progress_span *= span_units;
    register int origin = viewport->route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)((char*)viewport + 0x274) = clip;
    if (viewport->route_strip_clip_x < previous_clip) {
        viewport->route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (viewport->route_strip_clip_x > previous_clip) {
        viewport->route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip13_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip14_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    clip = previous_clip;
    if (route_strip_clip_x < clip) {
        route_strip_clip_x = clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip15_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    register int progress_offset = progress_span;
    progress_offset *= span_units;
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_offset > 0) {
        clip -= origin;
        clip -= progress_offset;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip16_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span = progress_span * span_units;
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip17_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span = span_units * progress_span;
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

#pragma optimize("g", off)
void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip18_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}
#pragma optimize("g", on)

#pragma optimize("a", on)
void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip19_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}
#pragma optimize("a", off)

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip20_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)((char*)&route_strip_span_units + 0x0c) = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip21_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (*(int*)((char*)&route_strip_span_units + 0x0c) < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip22_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (*(volatile int*)((char*)&route_strip_span_units + 0x0c) <
        previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_Wip::
    OtAdvanceTrailViewportStripScrollWip23_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register TrailTravelViewport_00407000_Wip* viewport = this;
    register int previous_clip = viewport->route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_wip->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_wip->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        (((viewport->foreground_right - viewport->foreground_clip_left) -
          viewport->foreground_left) -
         2 +
         viewport->foreground_clip_right) /
        0x41;

    register int clip = viewport->viewport_width;
    int* clip_field = &viewport->route_strip_clip_x;

    viewport->route_strip_span_units = span_units;
    progress_span *= span_units;

    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

#pragma optimize("", on)

#endif
