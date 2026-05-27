// Extra source-shaping candidates for OtAddTrailDelayDays @ 0x00416380.
// These variants keep the experiment isolated from the accepted product source
// and from the larger historical WIP file.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_00416380_Probe {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
    char reserved_05b[0x39];
    short delay_days;
};
#pragma pack(pop)

struct TrailCalendarState_00416380 {
    void OtAdvanceTrailCalendarDependency_RealCpp(short days);
};

extern "C" JourneyState_00416380_Probe* g_journeyState;
extern "C" TrailCalendarState_00416380 g_trailEventRuntimeState;

static __inline short OtCombineTrailDelay_00416380(
    short current_delay,
    short requested_delay)
{
    return static_cast<short>(current_delay + requested_delay);
}

static __inline short OtCombineTrailDelayRequestFirst_00416380(
    short requested_delay,
    short current_delay)
{
    return static_cast<short>(current_delay + requested_delay);
}

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)

extern "C" void __stdcall OtAddTrailDelayDaysExtra1_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra2_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short requested_delay = days;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra3_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra4_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short requested_delay = days;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra5_00416380_Probe(short days)
{
    short requested_delay;
    register JourneyState_00416380_Probe* journey;
    short* delay_days;
    register short current_delay;
    short updated_delay;

    requested_delay = days;
    journey = g_journeyState;
    delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    current_delay = *delay_days;
    updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra6_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey;
    short requested_delay;
    short* delay_days;
    register short current_delay;
    short updated_delay;

    journey = g_journeyState;
    requested_delay = days;
    delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    current_delay = *delay_days;
    updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra7_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    short requested_delay = days;
    register short updated_delay = current_delay;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra8_00416380_Probe(short days)
{
    short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    register short updated_delay = current_delay;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra9_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short requested_delay = days;
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    register short updated_delay = current_delay;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra10_00416380_Probe(short days)
{
    register char* delay_field;
    short requested_delay;
    register short current_delay;
    short updated_delay;

    requested_delay = days;
    delay_field = reinterpret_cast<char*>(g_journeyState);
    current_delay = *reinterpret_cast<short*>(delay_field + 0x94);
    updated_delay = current_delay;
    delay_field += 0x94;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra11_00416380_Probe(short days)
{
    register char* delay_field;
    register short current_delay;
    short requested_delay;
    short updated_delay;

    delay_field = reinterpret_cast<char*>(g_journeyState);
    current_delay = *reinterpret_cast<short*>(delay_field + 0x94);
    requested_delay = days;
    updated_delay = current_delay;
    delay_field += 0x94;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra12_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short current_delay = journey->delay_days;
    register short updated_delay = current_delay;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra13_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short requested_delay = days;
    register short current_delay = journey->delay_days;
    register short updated_delay = current_delay;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra14_00416380_Probe(short days)
{
    short requested_delay;
    register JourneyState_00416380_Probe* journey;
    register short current_delay;
    short updated_delay;

    requested_delay = days;
    journey = g_journeyState;
    current_delay = journey->delay_days;
    updated_delay = current_delay;
    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("a", on)
extern "C" void __stdcall OtAddTrailDelayDaysExtra15_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra16_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short requested_delay = days;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("a", off)

#pragma optimize("", on)
extern "C" void __stdcall OtAddTrailDelayDaysExtra17_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra18_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra19_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short requested_delay = days;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra20_00416380_Probe(
    const short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)
extern "C" void __stdcall OtAddTrailDelayDaysExtra21_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra22_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (days > current_delay) {
        current_delay = static_cast<short>(current_delay + days);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

#pragma optimize("g", on)
extern "C" void __stdcall OtAddTrailDelayDaysExtra23_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("g", on)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)
extern "C" void __stdcall OtAddTrailDelayDaysExtra24_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        register JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra25_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short requested_delay = days;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        register JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra26_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register JourneyState_00416380_Probe* flags_source;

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

extern "C" void __stdcall OtAddTrailDelayDaysExtra27_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;
    register JourneyState_00416380_Probe* flags_source;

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

extern "C" void __stdcall OtAddTrailDelayDaysExtra28_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        register JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags |= 0x20;
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra29_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        register JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        *reinterpret_cast<unsigned char*>(
            reinterpret_cast<char*>(flags_source) + 0x5a) |= 0x20;
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra30_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        register JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra31_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        *delay_days = updated_delay;
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra32_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        *delay_days = updated_delay;
        g_journeyState->route_stop_flags |= 0x20;
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra33_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        *delay_days = current_delay;
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra34_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        *delay_days = current_delay;
        *reinterpret_cast<unsigned char*>(
            reinterpret_cast<char*>(g_journeyState) + 0x5a) |= 0x20;
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra35_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    short updated_delay = current_delay;

    if (!(requested_delay <= current_delay)) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        *delay_days = updated_delay;
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra36_00416380_Probe(short days)
{
    short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    short updated_delay = current_delay;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra37_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay =
            OtCombineTrailDelay_00416380(current_delay, requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra38_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay =
            OtCombineTrailDelayRequestFirst_00416380(
                requested_delay,
                current_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra39_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay =
            OtCombineTrailDelay_00416380(updated_delay, requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra40_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    short requested_delay = days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra41_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short requested_delay = days;
    short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra42_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    short requested_delay = days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra43_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short current_delay = journey->delay_days;
    short requested_delay = days;
    register short updated_delay = current_delay;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra44_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    short requested_delay = days;
    register short updated_delay = current_delay;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra45_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    register short requested_delay = days;
    short updated_delay = current_delay;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra46_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra47_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra48_00416380_Probe(short days)
{
    register short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra49_00416380_Probe(short days)
{
    register short requested_delay;
    register JourneyState_00416380_Probe* journey;
    short current_delay;

    requested_delay = days;
    journey = g_journeyState;
    current_delay = journey->delay_days;
    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra50_00416380_Probe(
    register short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (days > current_delay) {
        current_delay = static_cast<short>(current_delay + days);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra51_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short requested_delay = days;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        register JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra52_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("g", on)
extern "C" void __stdcall OtAddTrailDelayDaysExtra53_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("g", off)

extern "C" void __stdcall OtAddTrailDelayDaysExtra54_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey =
        *((JourneyState_00416380_Probe* volatile*)&g_journeyState);
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source =
            *((JourneyState_00416380_Probe* volatile*)&g_journeyState);
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra55_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey =
        *((JourneyState_00416380_Probe* volatile*)&g_journeyState);
    register short requested_delay = days;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source =
            *((JourneyState_00416380_Probe* volatile*)&g_journeyState);
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra56_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey =
        *((JourneyState_00416380_Probe* volatile*)&g_journeyState);
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source =
            *((JourneyState_00416380_Probe* volatile*)&g_journeyState);
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra57_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        register JourneyState_00416380_Probe* flags_source =
            *((JourneyState_00416380_Probe* volatile*)&g_journeyState);
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra58_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short requested_delay = days;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        register JourneyState_00416380_Probe* flags_source =
            *((JourneyState_00416380_Probe* volatile*)&g_journeyState);
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra59_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        register JourneyState_00416380_Probe* flags_source =
            *((JourneyState_00416380_Probe* volatile*)&g_journeyState);
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("g", on)
extern "C" void __stdcall OtAddTrailDelayDaysExtra60_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("g", off)

#pragma optimize("a", on)
extern "C" void __stdcall OtAddTrailDelayDaysExtra61_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("a", off)

#pragma optimize("g", on)
#pragma optimize("a", on)
extern "C" void __stdcall OtAddTrailDelayDaysExtra62_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("a", off)
#pragma optimize("g", off)

#pragma optimize("s", on)
#pragma optimize("t", off)
extern "C" void __stdcall OtAddTrailDelayDaysExtra63_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __stdcall OtAddTrailDelayDaysExtra64_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey;
    register short requested_delay;
    short* delay_days;
    register short current_delay;
    register short updated_delay;

    requested_delay = days;
    journey = g_journeyState;
    delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    current_delay = *delay_days;
    updated_delay = current_delay;

    if (requested_delay > current_delay) {
        updated_delay = static_cast<short>(updated_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra65_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey;
    register short requested_delay;
    short* delay_days;
    short current_delay;

    requested_delay = days;
    journey = g_journeyState;
    delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra66_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey;
    register short requested_delay;
    short current_delay;

    requested_delay = days;
    journey = g_journeyState;
    current_delay = journey->delay_days;
    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra67_00416380_Probe(short days)
{
    register char* delay_field;
    register short requested_delay;
    short current_delay;

    requested_delay = days;
    delay_field = reinterpret_cast<char*>(g_journeyState);
    current_delay = *reinterpret_cast<short*>(delay_field + 0x94);
    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra68_00416380_Probe(short days)
{
    register short requested_delay = days;
    register short* delay_days = &g_journeyState->delay_days;
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra69_00416380_Probe(short days)
{
    register short* delay_days = &g_journeyState->delay_days;
    register short requested_delay = days;
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra70_00416380_Probe(short days)
{
    register short* delay_days = &g_journeyState->delay_days;
    short requested_delay = days;
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra71_00416380_Probe(short days)
{
    short requested_delay = days;
    register short* delay_days = &g_journeyState->delay_days;
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra72_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short* delay_days = &journey->delay_days;
    short current_delay = *delay_days;

    if (days > current_delay) {
        current_delay = static_cast<short>(current_delay + days);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)
#pragma optimize("g", on)

extern "C" void __stdcall OtAddTrailDelayDaysExtra75_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short current_delay = journey->delay_days;
    JourneyState_00416380_Probe* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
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

extern "C" void __stdcall OtAddTrailDelayDaysExtra76_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short current_delay;
    JourneyState_00416380_Probe* flags_source;

    current_delay = journey->delay_days;
    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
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

extern "C" void __stdcall OtAddTrailDelayDaysExtra77_00416380_Probe(short days)
{
    register short requested_delay;
    register JourneyState_00416380_Probe* journey;
    short current_delay;
    JourneyState_00416380_Probe* flags_source;

    requested_delay = days;
    journey = g_journeyState;
    current_delay = journey->delay_days;
    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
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

extern "C" void __stdcall OtAddTrailDelayDaysExtra78_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days;
    short current_delay;
    JourneyState_00416380_Probe* flags_source;

    delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    current_delay = *delay_days;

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

extern "C" void __stdcall OtAddTrailDelayDaysExtra79_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short requested_delay = days;
    short current_delay;
    JourneyState_00416380_Probe* flags_source;

    current_delay = journey->delay_days;
    journey = reinterpret_cast<JourneyState_00416380_Probe*>(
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

extern "C" void __stdcall OtAddTrailDelayDaysExtra80_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey;
    register short requested_delay;
    short* delay_days;
    short current_delay;
    JourneyState_00416380_Probe* flags_source;

    journey = g_journeyState;
    requested_delay = days;
    delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    current_delay = *delay_days;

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

extern "C" void __stdcall OtAddTrailDelayDaysExtra81_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    JourneyState_00416380_Probe* flags_source;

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

extern "C" void __stdcall OtAddTrailDelayDaysExtra82_00416380_Probe(short days)
{
    register short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    JourneyState_00416380_Probe* flags_source;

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

struct TrailDelaySlot_00416380 {
    short value;
};

static __inline TrailDelaySlot_00416380* OtGetDelaySlot_00416380(
    JourneyState_00416380_Probe* journey)
{
    return reinterpret_cast<TrailDelaySlot_00416380*>(
        reinterpret_cast<char*>(journey) + 0x94);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra83_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    TrailDelaySlot_00416380* delay_slot = OtGetDelaySlot_00416380(journey);
    short current_delay = delay_slot->value;
    JourneyState_00416380_Probe* flags_source;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        flags_source = g_journeyState;
        delay_slot->value = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysExtra84_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short requested_delay = days;
    TrailDelaySlot_00416380* delay_slot = OtGetDelaySlot_00416380(journey);
    short current_delay = delay_slot->value;
    JourneyState_00416380_Probe* flags_source;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        flags_source = g_journeyState;
        delay_slot->value = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("", on)
