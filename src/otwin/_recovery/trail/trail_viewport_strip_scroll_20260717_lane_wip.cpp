// Isolated semantic recovery probe for OtAdvanceTrailViewportStripScroll.
//
// VC4 /O1 measurement (2026-07-17): direct-member versus typed-field-pointer
// access and the two natural clamp comparison orientations all canonicalize to
// the same 153-byte / 42-instruction body.  Two isolated compiles produced
// .text SHA-256 AF31193EEEC202B7BCB1EA9E12BEF08C957089C107D5B49191759C4941E7792D.
// A 157-byte object-level comparison (CC-padding the four-byte short tail)
// measures 64 raw differences; after excluding the single DIR32 operand at
// +0x02..+0x05, 61 structural differences remain across 153 compared bytes.
// The historical 41/157 multi-probe Wip132 result therefore does not reproduce
// in a one-function translation unit and is translation-unit-context evidence,
// not a stable promotion candidate.

#ifndef OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260717_LANE_WIP
#define OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260717_LANE_WIP 0
#endif

#if OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260717_LANE_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This recovery source must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_00407000_20260717_Lane {
    char reserved_000[0x88];
    short segment_distance_base;
    short segment_distance_target;
};

struct TrailTravelViewport_00407000_20260717_Lane {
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

    void OtAdvanceTrailViewportStripScrollLane_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
};
#pragma pack(pop)

extern "C" JourneyState_00407000_20260717_Lane*
    g_journeyState_00407000;

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailTravelViewport_00407000_20260717_Lane::
    OtAdvanceTrailViewportStripScrollLane_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000->segment_distance_base *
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

#pragma optimize("", on)

#endif
