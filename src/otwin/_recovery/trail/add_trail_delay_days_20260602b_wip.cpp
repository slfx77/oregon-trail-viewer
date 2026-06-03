// 2026-06-02b source-shaping probes for OtAddTrailDelayDays @ 0x00416380.
// Kept isolated from the historical add-trail-delay WIP lane.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_00416380_20260602b {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
    char reserved_05b[0x39];
    short delay_days;
};
#pragma pack(pop)

struct TrailCalendarState_00416380 {
    void OtAdvanceTrailCalendarDependency_RealCpp(short days);
};

extern "C" JourneyState_00416380_20260602b* g_journeyState;
extern "C" TrailCalendarState_00416380 g_trailEventRuntimeState;

#ifndef OTWIN_ENABLE_ADD_TRAIL_DELAY_DAYS_20260602B_WIP
#define OTWIN_ENABLE_ADD_TRAIL_DELAY_DAYS_20260602B_WIP 0
#endif

#if OTWIN_ENABLE_ADD_TRAIL_DELAY_DAYS_20260602B_WIP
// Disabled by default: no B-series probe has been promoted.
#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)

extern "C" void __stdcall OtAddTrailDelayDaysB1_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    JourneyState_00416380_20260602b* flags_source;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB2_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short current_delay = journey->delay_days;
    JourneyState_00416380_20260602b* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB3_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    register short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    JourneyState_00416380_20260602b* flags_source;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB4_00416380_Probe(short days)
{
    register short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    JourneyState_00416380_20260602b* flags_source;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB5_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    register short current_delay = journey->delay_days;
    JourneyState_00416380_20260602b* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB6_00416380_Probe(short days)
{
    register short requested_delay;
    register JourneyState_00416380_20260602b* journey;
    short current_delay;
    JourneyState_00416380_20260602b* flags_source;

    requested_delay = days;
    journey = g_journeyState;
    current_delay = journey->delay_days;
    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("g", on)

extern "C" void __stdcall OtAddTrailDelayDaysB7_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    JourneyState_00416380_20260602b* flags_source;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB8_00416380_Probe(short days)
{
    register short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    JourneyState_00416380_20260602b* flags_source;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)

extern "C" void __stdcall OtAddTrailDelayDaysB9_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short& delay_days = journey->delay_days;
    short current_delay = delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_20260602b* flags_source = g_journeyState;
        delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB10_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_20260602b* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB11_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short current_delay = journey->delay_days;
    short updated_delay;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_20260602b* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB12_00416380_Probe(short days)
{
    register short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    short updated_delay;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_20260602b* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB13_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_20260602b* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB14_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (current_delay < requested_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_20260602b* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB15_00416380_Probe(short days)
{
    register short requested_delay = days;
    JourneyState_00416380_20260602b* journey = g_journeyState;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_20260602b* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB16_00416380_Probe(short days)
{
    register short requested_delay = days;
    JourneyState_00416380_20260602b* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_20260602b* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB17_00416380_Probe(short days)
{
    register short requested_delay;
    JourneyState_00416380_20260602b* journey;
    short current_delay;

    requested_delay = days;
    journey = g_journeyState;
    current_delay = journey->delay_days;
    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_20260602b* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB18_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_20260602b* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB19_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;
    JourneyState_00416380_20260602b* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB20_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    register short current_delay = journey->delay_days;
    short updated_delay = current_delay;
    JourneyState_00416380_20260602b* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB21_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short current_delay = journey->delay_days;
    short updated_delay = current_delay;
    JourneyState_00416380_20260602b* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB22_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;
    register JourneyState_00416380_20260602b* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB23_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        *reinterpret_cast<short*>(journey) = updated_delay;
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags |
                                       0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysB24_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260602b* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;

    journey = reinterpret_cast<JourneyState_00416380_20260602b*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        *reinterpret_cast<short*>(journey) = updated_delay;
        reinterpret_cast<JourneyState_00416380_20260602b*>(
            reinterpret_cast<char*>(g_journeyState))->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags |
                                       0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("", on)
#endif
