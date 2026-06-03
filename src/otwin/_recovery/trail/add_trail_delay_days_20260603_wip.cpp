// 2026-06-03 source-shaping probes for OtAddTrailDelayDays @ 0x00416380.
// Disabled by default; enable only for isolated candidate builds.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_00416380_20260603 {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
    char reserved_05b[0x39];
    short delay_days;
};
#pragma pack(pop)

struct TrailCalendarState_00416380 {
    void OtAdvanceTrailCalendarDependency_RealCpp(short days);
};

extern "C" JourneyState_00416380_20260603* g_journeyState;
extern "C" TrailCalendarState_00416380 g_trailEventRuntimeState;

#ifndef OTWIN_ENABLE_ADD_TRAIL_DELAY_DAYS_20260603_WIP
#define OTWIN_ENABLE_ADD_TRAIL_DELAY_DAYS_20260603_WIP 0
#endif

#if OTWIN_ENABLE_ADD_TRAIL_DELAY_DAYS_20260603_WIP

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)
#pragma optimize("g", on)

static __inline short OtAddTrailDelayDaysCAdd_00416380(
    short base_delay,
    short requested_delay)
{
    return static_cast<short>(base_delay + requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysC1_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260603* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260603*>(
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

extern "C" void __stdcall OtAddTrailDelayDaysC2_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260603* journey = g_journeyState;
    short current_delay = journey->delay_days;
    JourneyState_00416380_20260603* flags_source;
    register short updated_delay = current_delay;

    journey = reinterpret_cast<JourneyState_00416380_20260603*>(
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

extern "C" void __stdcall OtAddTrailDelayDaysC3_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260603* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;
    register JourneyState_00416380_20260603* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260603*>(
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

extern "C" void __stdcall OtAddTrailDelayDaysC4_00416380_Probe(short days)
{
    register short requested_delay = days;
    JourneyState_00416380_20260603* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260603*>(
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

extern "C" void __stdcall OtAddTrailDelayDaysC5_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260603* journey = g_journeyState;
    register short current_delay = journey->delay_days;
    short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260603*>(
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

extern "C" void __stdcall OtAddTrailDelayDaysC6_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260603* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    register short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysC7_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260603* journey = g_journeyState;
    register short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    register short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysC8_00416380_Probe(short days)
{
    register short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    register short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysC9_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260603* journey = g_journeyState;
    register char* delay_field = reinterpret_cast<char*>(journey);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    register short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysC10_00416380_Probe(short days)
{
    register JourneyState_00416380_20260603* journey = g_journeyState;
    register short requested_delay = days;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260603*>(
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

extern "C" void __stdcall OtAddTrailDelayDaysC11_00416380_Probe(short days)
{
    register short requested_delay;
    register JourneyState_00416380_20260603* journey;
    short current_delay;
    register short updated_delay;
    JourneyState_00416380_20260603* flags_source;

    requested_delay = days;
    journey = g_journeyState;
    current_delay = journey->delay_days;
    updated_delay = current_delay;
    journey = reinterpret_cast<JourneyState_00416380_20260603*>(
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

extern "C" void __stdcall OtAddTrailDelayDaysC12_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260603* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260603*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (!(requested_delay <= current_delay)) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysC13_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260603* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260603*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (current_delay < requested_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysC14_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260603* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260603*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay += requested_delay;
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysC15_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_20260603* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;
    JourneyState_00416380_20260603* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_20260603*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay =
            OtAddTrailDelayDaysCAdd_00416380(updated_delay, requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("", on)
#endif
