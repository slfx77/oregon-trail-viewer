// WIP semantic recovery probes for OtAdvanceTrailViewportStripScroll @ 0x00407000.
// Default-disabled: enable with
// /DOTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_RECCMP_WIP=1.

#ifndef OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_RECCMP_WIP
#define OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_00407000_20260605 {
    char reserved_000[0x88];
    short segment_distance_base;
    short segment_distance_target;
};

struct TrailTravelViewport_00407000_20260605 {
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

    void OtAdvanceTrailViewportStripScrollWip130_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip131_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip132_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip133_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip134_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip140_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
    void OtAdvanceTrailViewportStripScrollWip141_00407000_RealCpp(
        int progress,
        unsigned int progress_limit);
};
#pragma pack(pop)

extern "C" JourneyState_00407000_20260605* g_journeyState_00407000_20260605 = 0;

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip135_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip136_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip137_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip138_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip139_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip142_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip143_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip144_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip145_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip146_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip147_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip148_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);
extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip149_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit);

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailTravelViewport_00407000_20260605::
    OtAdvanceTrailViewportStripScrollWip130_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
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

void TrailTravelViewport_00407000_20260605::
    OtAdvanceTrailViewportStripScrollWip131_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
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

void TrailTravelViewport_00407000_20260605::
    OtAdvanceTrailViewportStripScrollWip132_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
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

void TrailTravelViewport_00407000_20260605::
    OtAdvanceTrailViewportStripScrollWip133_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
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
    register int* clip_field = &route_strip_clip_x;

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

void TrailTravelViewport_00407000_20260605::
    OtAdvanceTrailViewportStripScrollWip134_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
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
    int clip_read = route_strip_clip_x;
    if (clip_read < previous_clip) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (route_strip_clip_x > previous_clip) {
        route_strip_clip_x = previous_clip;
    }
}

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip135_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    register int previous_clip = viewport->route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = viewport->foreground_right;
    span_units -= viewport->foreground_clip_left;
    int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;
    progress_span *= *((int*)((char*)viewport + 0x268));
    register int origin = viewport->route_strip_x;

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

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip136_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    register int previous_clip = *(int*)((char*)viewport + 0x274);
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = *(int*)((char*)viewport + 0xc4);
    span_units -= *(int*)((char*)viewport + 0x2a0);
    int clip_right = *(int*)((char*)viewport + 0x2a8);
    span_units -= *(int*)((char*)viewport + 0xcc);
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = *(int*)((char*)viewport + 0x9c);
    *(int*)((char*)viewport + 0x268) = span_units;
    progress_span *= *(int*)((char*)viewport + 0x268);
    register int origin = *(short*)((char*)viewport + 0x28c);

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)((char*)viewport + 0x274) = clip;
    if (*(int*)((char*)viewport + 0x274) < previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)((char*)viewport + 0x274) > previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }
}

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip137_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    register int previous_clip = *(int*)((char*)viewport + 0x274);
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = *(int*)((char*)viewport + 0xc4);
    span_units -= *(int*)((char*)viewport + 0x2a0);
    int clip_right = *(int*)((char*)viewport + 0x2a8);
    span_units -= *(int*)((char*)viewport + 0xcc);
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = *(int*)((char*)viewport + 0x9c);
    *(int*)((char*)viewport + 0x268) = span_units;
    progress_span *= *(int*)((char*)viewport + 0x268);
    register int origin = *(short*)((char*)viewport + 0x28c);

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)((char*)viewport + 0x274) = clip;
    if (*(volatile int*)((char*)viewport + 0x274) < previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)((char*)viewport + 0x274) > previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }
}

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip138_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    register int previous_clip = *(int*)((char*)viewport + 0x274);
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = *(int*)((char*)viewport + 0xc4);
    span_units -= *(int*)((char*)viewport + 0x2a0);
    int clip_right = *(int*)((char*)viewport + 0x2a8);
    span_units -= *(int*)((char*)viewport + 0xcc);
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = *(int*)((char*)viewport + 0x9c);
    *(int*)((char*)viewport + 0x268) = span_units;
    progress_span *= *(int*)((char*)viewport + 0x268);
    register int origin = *(short*)((char*)viewport + 0x28c);
    int* clip_field = (int*)((char*)viewport + 0x274);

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

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip139_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    int previous_clip = *(int*)((char*)viewport + 0x274);
    short target = g_journeyState_00407000_20260605->segment_distance_target;
    short base = g_journeyState_00407000_20260605->segment_distance_base;
    int span_units =
        (((*(int*)((char*)viewport + 0xc4) -
           *(int*)((char*)viewport + 0x2a0)) -
          *(int*)((char*)viewport + 0xcc)) -
         2 +
         *(int*)((char*)viewport + 0x2a8)) /
        0x41;
    *(int*)((char*)viewport + 0x268) = span_units;

    register int progress_span =
        ((int)target - (unsigned int)(base * progress) / progress_limit) *
        *(int*)((char*)viewport + 0x268);
    register int clip = *(int*)((char*)viewport + 0x9c);
    register int origin = *(short*)((char*)viewport + 0x28c);

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)((char*)viewport + 0x274) = clip;
    if (*(int*)((char*)viewport + 0x274) < previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)((char*)viewport + 0x274) > previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260605::
    OtAdvanceTrailViewportStripScrollWip140_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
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
    if (previous_clip > route_strip_clip_x) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (previous_clip < route_strip_clip_x) {
        route_strip_clip_x = previous_clip;
    }
}

void TrailTravelViewport_00407000_20260605::
    OtAdvanceTrailViewportStripScrollWip141_00407000_RealCpp(
        int progress,
        unsigned int progress_limit)
{
    register int previous_clip = route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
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
    if (!(route_strip_clip_x >= previous_clip)) {
        route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (!(route_strip_clip_x <= previous_clip)) {
        route_strip_clip_x = previous_clip;
    }
}

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip142_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    register int previous_clip = *(int*)((char*)viewport + 0x274);
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = *(int*)((char*)viewport + 0xc4);
    span_units -= *(int*)((char*)viewport + 0x2a0);
    int clip_right = *(int*)((char*)viewport + 0x2a8);
    span_units -= *(int*)((char*)viewport + 0xcc);
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = *(int*)((char*)viewport + 0x9c);
    *(int*)((char*)viewport + 0x268) = span_units;
    progress_span *= *(int*)((char*)viewport + 0x268);
    register int origin = *(short*)((char*)viewport + 0x28c);

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)((char*)viewport + 0x274) = clip;
    if (previous_clip > *(int*)((char*)viewport + 0x274)) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (previous_clip < *(int*)((char*)viewport + 0x274)) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }
}

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip143_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    register int previous_clip = *(int*)((char*)viewport + 0x274);
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        *(int*)((char*)viewport + 0xc4) - *(int*)((char*)viewport + 0x2a0);
    int clip_right = *(int*)((char*)viewport + 0x2a8);
    span_units -= *(int*)((char*)viewport + 0xcc);
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = *(int*)((char*)viewport + 0x9c);
    *(int*)((char*)viewport + 0x268) = span_units;
    progress_span *= *(int*)((char*)viewport + 0x268);
    register int origin = *(short*)((char*)viewport + 0x28c);

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)((char*)viewport + 0x274) = clip;
    if (*(int*)((char*)viewport + 0x274) < previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)((char*)viewport + 0x274) > previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }
}

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip144_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    register int previous_clip = *(int*)((char*)viewport + 0x274);
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        (*(int*)((char*)viewport + 0xc4) - *(int*)((char*)viewport + 0x2a0)) -
        *(int*)((char*)viewport + 0xcc);
    int clip_right = *(int*)((char*)viewport + 0x2a8);
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = *(int*)((char*)viewport + 0x9c);
    *(int*)((char*)viewport + 0x268) = span_units;
    progress_span *= *(int*)((char*)viewport + 0x268);
    register int origin = *(short*)((char*)viewport + 0x28c);

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)((char*)viewport + 0x274) = clip;
    if (*(int*)((char*)viewport + 0x274) < previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)((char*)viewport + 0x274) > previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }
}

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip145_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    register int previous_clip = viewport->route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        viewport->foreground_right - viewport->foreground_clip_left -
        viewport->foreground_left;
    int clip_right = viewport->foreground_clip_right;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;
    progress_span *= *((int*)((char*)viewport + 0x268));
    register int origin = viewport->route_strip_x;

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

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip146_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    int previous_clip = *(int*)((char*)viewport + 0x274);
    int span_units =
        (((*(int*)((char*)viewport + 0xc4) -
           *(int*)((char*)viewport + 0x2a0)) -
          *(int*)((char*)viewport + 0xcc)) +
         -2 +
         *(int*)((char*)viewport + 0x2a8)) /
        0x41;

    *(int*)((char*)viewport + 0x268) = span_units;

    register int progress_span =
        ((int)g_journeyState_00407000_20260605->segment_distance_target -
         (unsigned int)(g_journeyState_00407000_20260605->
                            segment_distance_base *
                        progress) /
             progress_limit) *
        *(int*)((char*)viewport + 0x268);
    register int clip = *(int*)((char*)viewport + 0x9c);
    register int origin = *(short*)((char*)viewport + 0x28c);

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(int*)((char*)viewport + 0x274) = clip;
    if (*(int*)((char*)viewport + 0x274) < previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)((char*)viewport + 0x274) > previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }
}

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip147_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    register int previous_clip = *(int*)((char*)viewport + 0x274);
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        *(int*)((char*)viewport + 0xc4) - *(int*)((char*)viewport + 0x2a0);
    int clip_right = *(int*)((char*)viewport + 0x2a8);
    span_units -= *(int*)((char*)viewport + 0xcc);
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = *(int*)((char*)viewport + 0x9c);
    *(int*)((char*)viewport + 0x268) = span_units;
    progress_span *= *(int*)((char*)viewport + 0x268);
    register int origin = *(short*)((char*)viewport + 0x28c);

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(volatile int*)((char*)viewport + 0x274) = clip;
    if (*(int*)((char*)viewport + 0x274) < previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)((char*)viewport + 0x274) > previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }
}

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip148_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    register int previous_clip = *(int*)((char*)viewport + 0x274);
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units =
        *(int*)((char*)viewport + 0xc4) - *(int*)((char*)viewport + 0x2a0);
    int clip_right = *(int*)((char*)viewport + 0x2a8);
    span_units -= *(int*)((char*)viewport + 0xcc);
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = *(int*)((char*)viewport + 0x9c);
    *(int*)((char*)viewport + 0x268) = span_units;
    progress_span *= *(int*)((char*)viewport + 0x268);
    register int origin = *(short*)((char*)viewport + 0x28c);

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(volatile int*)((char*)viewport + 0x274) = clip;
    if (*(volatile int*)((char*)viewport + 0x274) < previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }

    previous_clip += 4;
    if (*(int*)((char*)viewport + 0x274) > previous_clip) {
        *(int*)((char*)viewport + 0x274) = previous_clip;
    }
}

extern "C" void __fastcall OtAdvanceTrailViewportStripScrollWip149_00407000_RealCpp(
    TrailTravelViewport_00407000_20260605* viewport,
    int edx_scratch,
    int progress,
    unsigned int progress_limit)
{
    register int previous_clip = viewport->route_strip_clip_x;
    register int progress_span;

    progress_span = g_journeyState_00407000_20260605->segment_distance_target;
    progress_span -=
        (unsigned int)(g_journeyState_00407000_20260605->segment_distance_base *
                       progress) /
        progress_limit;

    int span_units = viewport->foreground_right;
    span_units -= viewport->foreground_clip_left;
    int clip_right = viewport->foreground_clip_right;
    span_units -= viewport->foreground_left;
    span_units = (span_units + clip_right - 2) / 0x41;

    register int clip = viewport->viewport_width;
    viewport->route_strip_span_units = span_units;
    progress_span *= *((int*)((char*)viewport + 0x268));
    register int origin = viewport->route_strip_x;

    clip -= 2;
    if (progress_span > 0) {
        clip -= origin;
        clip -= progress_span;
    } else {
        clip -= origin;
    }

    *(volatile int*)((char*)viewport + 0x274) = clip;
    if (*(int*)((char*)viewport + 0x274) < previous_clip) {
        viewport->route_strip_clip_x = previous_clip;
    }

    previous_clip += 4;
    if (viewport->route_strip_clip_x > previous_clip) {
        viewport->route_strip_clip_x = previous_clip;
    }
}

#pragma optimize("", on)

#endif
