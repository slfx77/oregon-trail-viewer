// WIP semantic recovery probes for OtAdvanceTrailViewportStripScroll @ 0x00407000.
// Default-disabled: enable only while measuring this one function.

#if 0

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_00407000_20260603 {
    char reserved_000[0x88];
    short segment_distance_base;
    short segment_distance_target;
};

struct TrailTravelViewport_00407000_20260603 {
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

    void OtAdvanceTrailViewportStripScrollWip24_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip25_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip26_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip27_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip28_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip29_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip30_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip31_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip32_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip33_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip34_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip35_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip36_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip37_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
};
#pragma pack(pop)

extern "C" JourneyState_00407000_20260603* g_journeyState_00407000_20260603 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip24_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip25_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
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
    clip -= 2;

    register int origin = route_strip_x;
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip26_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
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
    short origin = route_strip_x;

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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip27_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span = progress_span * route_strip_span_units;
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip28_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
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
    register int origin = *((short*)((char*)&route_strip_span_units + 0x24));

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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip29_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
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

    int& clip_field = route_strip_clip_x;
    clip_field = clip;
    if (clip_field >= previous_clip) {
    } else {
        clip_field = previous_clip;
    }

    previous_clip += 4;
    if (clip_field > previous_clip) {
        clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip30_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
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

    char* self = (char*)this;
    *(int*)(self + 0x274) = clip;
    if (*(int*)(self + 0x274) < previous_clip) {
        *(int*)(self + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)(self + 0x274) > previous_clip) {
        *(int*)(self + 0x274) = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip31_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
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
    if (*(volatile int*)&route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip32_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
                       progress) /
        progress_limit;

    register int span_units = foreground_right;
    span_units -= foreground_clip_left;
    register int clip_right = foreground_clip_right;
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip33_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
                       progress) /
        progress_limit;

    register int span_units = foreground_right;
    register int clip_right = foreground_clip_right;
    span_units -= foreground_clip_left;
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip34_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span = (route_strip_span_units, progress_span * span_units);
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip35_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    route_strip_span_units = span_units;
    register int clip = viewport_width;
    clip -= 2;
    register int progress_offset = progress_span * span_units;
    register int origin = route_strip_x;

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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip36_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    route_strip_span_units = span_units;
    register int progress_offset = progress_span * span_units;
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip37_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260603->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260603->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = foreground_right;
    span_units -= foreground_clip_left;
    int clip_right = foreground_clip_right;
    span_units -= foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport_width;
    int* span_field = &route_strip_span_units;
    *span_field = span_units;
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
    if (previous_clip <= route_strip_clip_x) {
    } else {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

#pragma optimize("", on)

#endif
