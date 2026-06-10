// WIP semantic recovery probes for OtAdvanceTrailViewportStripScroll @ 0x00407000.
// Default-disabled: enable with
// /DOTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260603_WIP=1 when measuring.

#ifndef OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260603_WIP
#define OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260603_WIP 0
#endif

#ifndef OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260604_ASM_PROBES
#define OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260604_ASM_PROBES 0
#endif

#ifndef OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_ALIAS_PROBES
#define OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_ALIAS_PROBES 0
#endif

#if OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260603_WIP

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
    void OtAdvanceTrailViewportStripScrollWip38_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip39_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip40_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip41_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip42_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip43_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip44_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip45_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip46_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip47_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip48_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip49_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip50_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip51_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip52_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip53_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip54_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip55_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip56_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip57_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip58_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip59_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip60_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip61_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip62_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip63_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip64_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip65_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip66_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip67_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip68_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip69_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip70_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip71_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip72_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip73_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip74_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip75_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip76_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip77_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip78_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip79_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip80_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip81_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip82_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip83_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip84_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip85_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip86_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip87_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip88_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip89_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip90_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip91_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip92_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip93_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip94_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip95_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip96_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip97_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip98_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip99_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip100_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip101_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip102_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip103_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip104_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip105_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip106_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip107_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip108_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip109_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip110_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip111_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip112_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip113_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip114_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip115_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
#if OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_ALIAS_PROBES
    void OtAdvanceTrailViewportStripScrollWip120_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip121_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip122_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip123_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip124_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip125_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip126_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip127_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip128_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip129_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
#endif
#if OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260604_ASM_PROBES
    void OtAdvanceTrailViewportStripScrollWip116_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip117_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip118_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip119_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
#endif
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip38_00407000_RealCpp(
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip39_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;
    int origin;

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
    origin = route_strip_x;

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
    OtAdvanceTrailViewportStripScrollWip40_00407000_RealCpp(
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
    const int origin = route_strip_x;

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
    OtAdvanceTrailViewportStripScrollWip41_00407000_RealCpp(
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
    register short origin = route_strip_x;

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
    OtAdvanceTrailViewportStripScrollWip42_00407000_RealCpp(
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
    int* clip_field = &route_strip_clip_x;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip43_00407000_RealCpp(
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
    int* clip_field = (int*)((char*)&route_strip_span_units + 0x0c);
    if (*clip_field < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip44_00407000_RealCpp(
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
    int read_clip = route_strip_clip_x;
    if (read_clip < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip45_00407000_RealCpp(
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
    if (previous_clip <= route_strip_clip_x) {
    } else {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip46_00407000_RealCpp(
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
    int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    int* clip_field = &route_strip_clip_x;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip47_00407000_RealCpp(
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
    char* self = (char*)this;
    if (*(int*)(self + 0x274) < previous_clip) {
        *(int*)(self + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)(self + 0x274) > previous_clip) {
        *(int*)(self + 0x274) = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip48_00407000_RealCpp(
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
    volatile int* clip_field = (volatile int*)((char*)this + 0x274);
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip49_00407000_RealCpp(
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip50_00407000_RealCpp(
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
    progress_span = (int)(progress_span * span_units);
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
    OtAdvanceTrailViewportStripScrollWip51_00407000_RealCpp(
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
    progress_span *= route_strip_span_units;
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
    OtAdvanceTrailViewportStripScrollWip52_00407000_RealCpp(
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
    progress_span = route_strip_span_units * progress_span;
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
    OtAdvanceTrailViewportStripScrollWip53_00407000_RealCpp(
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
    int span_copy = route_strip_span_units;
    progress_span *= span_copy;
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
    OtAdvanceTrailViewportStripScrollWip54_00407000_RealCpp(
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
    OtAdvanceTrailViewportStripScrollWip55_00407000_RealCpp(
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
    progress_span *= (route_strip_span_units = span_units);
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
    OtAdvanceTrailViewportStripScrollWip56_00407000_RealCpp(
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip57_00407000_RealCpp(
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
    if (progress_span > 0) {
        clip -= route_strip_x;
        clip -= progress_span;
    } else {
        clip -= route_strip_x;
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
    OtAdvanceTrailViewportStripScrollWip58_00407000_RealCpp(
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
    clip -= route_strip_x;
    if (progress_span > 0) {
        clip -= progress_span;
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
    OtAdvanceTrailViewportStripScrollWip59_00407000_RealCpp(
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
    if (0 < progress_span) {
        clip -= route_strip_x;
        clip -= progress_span;
    } else {
        clip -= route_strip_x;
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
    OtAdvanceTrailViewportStripScrollWip60_00407000_RealCpp(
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
    register int span_product = progress_span;
    span_product *= span_units;
    register int origin = route_strip_x;

    clip -= 2;
    if (span_product > 0) {
        clip -= origin;
        clip -= span_product;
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
    OtAdvanceTrailViewportStripScrollWip61_00407000_RealCpp(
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
    progress_span = progress_span * (int)span_units;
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
    OtAdvanceTrailViewportStripScrollWip62_00407000_RealCpp(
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
    register int origin = *((short*)((char*)this + 0x28c));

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
    OtAdvanceTrailViewportStripScrollWip63_00407000_RealCpp(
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
    int origin = *((short*)((char*)this + 0x28c));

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
    OtAdvanceTrailViewportStripScrollWip64_00407000_RealCpp(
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
    if (((TrailTravelViewport_00407000_20260603*)this)->route_strip_clip_x <
        previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (((TrailTravelViewport_00407000_20260603*)this)->route_strip_clip_x >
        previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip65_00407000_RealCpp(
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

    *((int*)((char*)this + 0x274)) = clip;
    if (*((int*)((char*)this + 0x274)) < previous_clip) {
        *((int*)((char*)this + 0x274)) = previous_clip;
    }

    previous_clip += 4;
    if (*((int*)((char*)this + 0x274)) > previous_clip) {
        *((int*)((char*)this + 0x274)) = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip66_00407000_RealCpp(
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
    if (!(route_strip_clip_x >= previous_clip)) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (!(route_strip_clip_x <= previous_clip)) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip67_00407000_RealCpp(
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
    *(volatile int*)&route_strip_span_units = span_units;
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
    OtAdvanceTrailViewportStripScrollWip68_00407000_RealCpp(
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
    *(volatile int*)&route_strip_span_units = span_units;
    progress_span *= route_strip_span_units;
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
    OtAdvanceTrailViewportStripScrollWip69_00407000_RealCpp(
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
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip70_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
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
    OtAdvanceTrailViewportStripScrollWip71_00407000_RealCpp(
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
    register int origin = route_strip_x;
    progress_span *= span_units;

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
    OtAdvanceTrailViewportStripScrollWip72_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    int progress_span;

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
    OtAdvanceTrailViewportStripScrollWip73_00407000_RealCpp(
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
    progress_span *= span_units;
    register int clip = viewport_width;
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
    OtAdvanceTrailViewportStripScrollWip74_00407000_RealCpp(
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
    register short origin = route_strip_x;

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
    OtAdvanceTrailViewportStripScrollWip75_00407000_RealCpp(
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

    if ((route_strip_clip_x = clip) < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip76_00407000_RealCpp(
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
    if (previous_clip > route_strip_clip_x) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (previous_clip < route_strip_clip_x) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip77_00407000_RealCpp(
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
    int span_copy = *((int*)((char*)this + 0x268));
    progress_span *= span_copy;
    int origin = *((short*)((char*)this + 0x28c));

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
    OtAdvanceTrailViewportStripScrollWip78_00407000_RealCpp(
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
    progress_span *= *span_field;
    int origin = *((short*)((char*)this + 0x28c));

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
    OtAdvanceTrailViewportStripScrollWip79_00407000_RealCpp(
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

    int span_copy = span_units;
    register int clip = viewport_width;
    route_strip_span_units = span_units;
    progress_span *= span_copy;
    int origin = *((short*)((char*)this + 0x28c));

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
    OtAdvanceTrailViewportStripScrollWip80_00407000_RealCpp(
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
    register int span_product = progress_span;
    span_product *= route_strip_span_units;
    int origin = *((short*)((char*)this + 0x28c));

    clip -= 2;
    if (span_product > 0) {
        clip -= origin;
        clip -= span_product;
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
    OtAdvanceTrailViewportStripScrollWip81_00407000_RealCpp(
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
    progress_span = route_strip_span_units * progress_span;
    int origin = *((short*)((char*)this + 0x28c));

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
    OtAdvanceTrailViewportStripScrollWip82_00407000_RealCpp(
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
    progress_span *= (route_strip_span_units = span_units);
    int origin = *((short*)((char*)this + 0x28c));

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
    OtAdvanceTrailViewportStripScrollWip83_00407000_RealCpp(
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
    int origin = *((short*)((char*)this + 0x28c));

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    int* clip_field = &route_strip_clip_x;
    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip84_00407000_RealCpp(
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
    int origin = *((short*)((char*)this + 0x28c));

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    int* clip_field = (int*)((char*)this + 0x274);
    *clip_field = clip;
    if (*clip_field >= previous_clip) {
    } else {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip85_00407000_RealCpp(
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

    int clip_left = foreground_clip_left;
    int span_units = foreground_right;
    span_units -= clip_left;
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
    OtAdvanceTrailViewportStripScrollWip86_00407000_RealCpp(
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

    int clip_right = foreground_clip_right;
    int span_units = foreground_right - foreground_clip_left;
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
    OtAdvanceTrailViewportStripScrollWip87_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left;
    int clip_right = foreground_clip_right;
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
    OtAdvanceTrailViewportStripScrollWip88_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left +
        foreground_clip_right;
    span_units = (span_units - 2) / 0x41;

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
    OtAdvanceTrailViewportStripScrollWip89_00407000_RealCpp(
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
    int origin = *((short*)((char*)this + 0x28c));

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
    OtAdvanceTrailViewportStripScrollWip90_00407000_RealCpp(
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
    int origin = *((short*)((char*)this + 0x28c));

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (*(volatile int*)((char*)this + 0x274) >= previous_clip) {
    } else {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip91_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left;
    int clip_right = foreground_clip_right;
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
    if (route_strip_clip_x >= previous_clip) {
    } else {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip92_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left;
    int clip_right = foreground_clip_right;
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
    if (previous_clip > route_strip_clip_x) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip93_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left;
    int clip_right = foreground_clip_right;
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

    if ((route_strip_clip_x = clip) < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip94_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left;
    int clip_right = foreground_clip_right;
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
    if (*(volatile int*)&route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip95_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left;
    int clip_right = foreground_clip_right;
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
    if (*(volatile int*)((char*)this + 0x274) >= previous_clip) {
    } else {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip96_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left;
    int clip_right = foreground_clip_right;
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

    int* clip_field = &route_strip_clip_x;
    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip97_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left;
    int clip_right = foreground_clip_right;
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

    char* self = (char*)this;
    *(int*)(self + 0x274) = clip;
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip98_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left;
    int clip_right = foreground_clip_right;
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

    char* self = (char*)this;
    route_strip_clip_x = clip;
    if (*(int*)(self + 0x274) < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)(self + 0x274) > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip99_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left;
    int clip_right = foreground_clip_right;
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
    OtAdvanceTrailViewportStripScrollWip100_00407000_RealCpp(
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

    int span_units =
        foreground_right - foreground_clip_left - foreground_left;
    int clip_right = foreground_clip_right;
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

    int* clip_field = (int*)((char*)&foreground_clip_left - 0x2c);
    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip101_00407000_RealCpp(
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
    register int product = progress_span * span_units;
    int origin = *((short*)((char*)this + 0x28c));

    clip -= 2;
    if (product > 0) {
        clip -= origin;
        clip -= product;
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
    OtAdvanceTrailViewportStripScrollWip102_00407000_RealCpp(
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
    progress_span = progress_span * (int)span_units;
    int origin = *((short*)((char*)this + 0x28c));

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
    OtAdvanceTrailViewportStripScrollWip103_00407000_RealCpp(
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
    progress_span = progress_span * *((int*)((char*)this + 0x268));
    int origin = *((short*)((char*)this + 0x28c));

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
    OtAdvanceTrailViewportStripScrollWip104_00407000_RealCpp(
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
    progress_span = (progress_span * span_units) + 0;
    int origin = *((short*)((char*)this + 0x28c));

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
    OtAdvanceTrailViewportStripScrollWip105_00407000_RealCpp(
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
    int* clip_field = &route_strip_clip_x;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    int origin = route_strip_x;

    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
        clip -= 2;
    } else {
        clip -= origin;
        clip -= 2;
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip106_00407000_RealCpp(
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
    int* clip_field = &route_strip_clip_x;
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

    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip107_00407000_RealCpp(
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
    int* clip_field = &route_strip_clip_x;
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

    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip108_00407000_RealCpp(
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
    int* clip_field = &route_strip_clip_x;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    int origin = *((short*)((char*)this + 0x28c));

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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip109_00407000_RealCpp(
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

    register int clip = viewport_width - 2;
    int* clip_field = &route_strip_clip_x;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    int origin = route_strip_x;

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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip110_00407000_RealCpp(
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
    int* clip_field = (int*)((char*)this + 0x274);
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

    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip111_00407000_RealCpp(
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
    int* clip_field = &route_strip_clip_x;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    int origin = route_strip_x;

    if (progress_span > 0) {
        clip -= 2;
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= 2;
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip112_00407000_RealCpp(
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
    int* clip_field = &route_strip_clip_x;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    int origin = route_strip_x;

    clip -= origin;
    if (progress_span > 0) {
        clip -= progress_span;
    }
    clip -= 2;

    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip113_00407000_RealCpp(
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
    int* clip_field = &route_strip_clip_x;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    int origin = route_strip_x;

    if (0 < progress_span) {
        clip -= 2;
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= 2;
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip114_00407000_RealCpp(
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
    int* clip_field = &route_strip_clip_x;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    int origin = route_strip_x;

    if (progress_span < 1) {
        clip -= 2;
        clip -= origin;
    } else {
        clip -= 2;
        clip -= origin;
        clip -= progress_span;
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

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip115_00407000_RealCpp(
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
    int* clip_field = &route_strip_clip_x;
    route_strip_span_units = span_units;
    progress_span *= span_units;
    int origin = route_strip_x;

    clip -= 2;
    clip -= origin;
    if (progress_span > 0) {
        clip -= progress_span;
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

#if OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_ALIAS_PROBES

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip120_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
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
    OtAdvanceTrailViewportStripScrollWip121_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (*(volatile int*)((char*)this + 0x274) < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip122_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    volatile int* clip_field = (volatile int*)((char*)this + 0x274);
    *clip_field = clip;
    if (*clip_field < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip123_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    volatile int* clip_field = &route_strip_clip_x;
    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip124_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    ((volatile TrailTravelViewport_00407000_20260603*)this)->
        route_strip_clip_x = clip;
    if (((volatile TrailTravelViewport_00407000_20260603*)this)->
            route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip125_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    int* clip_field = &route_strip_clip_x;
    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip126_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    int* clip_field = (int*)((char*)this + 0x274);
    *clip_field = clip;
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip127_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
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
    OtAdvanceTrailViewportStripScrollWip128_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    int clip_read = *((int*)((char*)this + 0x274));
    if (clip_read < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip129_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    if (*((int*)((char*)this + 0x274)) < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

#endif

#if OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260604_ASM_PROBES

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip116_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    __asm {}
    if (route_strip_clip_x < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip117_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    route_strip_clip_x = clip;
    __asm {}
    if (previous_clip > route_strip_clip_x) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip118_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;
    int* clip_field = &route_strip_clip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *clip_field = clip;
    __asm {}
    if (*clip_field < previous_clip) {
        *clip_field = previous_clip;
    }

    previous_clip += 4;
    if (*clip_field > previous_clip) {
        *clip_field = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260603::
    OtAdvanceTrailViewportStripScrollWip119_00407000_RealCpp(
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
    progress_span *= *((int*)((char*)this + 0x268));
    register int origin = route_strip_x;
    char* self = (char*)this;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)(self + 0x274) = clip;
    __asm {}
    if (*(int*)(self + 0x274) < previous_clip) {
        *(int*)(self + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)(self + 0x274) > previous_clip) {
        *(int*)(self + 0x274) = previous_clip;
    }
}

#endif

#pragma optimize("", on)

#endif
