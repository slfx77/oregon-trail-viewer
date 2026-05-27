// Source-shaping candidates for OtAddTrailDelayDays @ 0x00416380.
// The accepted product implementation lives in app/utility_stubs.cpp; these
// variants keep byte-recovery experiments isolated from product source.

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

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)

extern "C" void __stdcall OtAddTrailDelayDaysAlt19_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt20_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short requested_delay = days;
    register short current_delay =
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt21_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short requested_delay = days;
    short current_delay = journey->delay_days;
    char* delay_field = reinterpret_cast<char*>(journey);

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

extern "C" void __stdcall OtAddTrailDelayDaysAlt22_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt23_00416380_Probe(short days)
{
    short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt24_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (days > current_delay) {
        current_delay = static_cast<short>(current_delay + days);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt25_00416380_Probe(short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt26_00416380_Probe(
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt27_00416380_Probe(
    register short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (days > current_delay) {
        current_delay = static_cast<short>(current_delay + days);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt28_00416380_Probe(
    register short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (days > current_delay) {
        current_delay = static_cast<short>(current_delay + days);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

#pragma optimize("a", on)
extern "C" void __stdcall OtAddTrailDelayDaysAlt29_00416380_Probe(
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt30_00416380_Probe(
    register short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (days > current_delay) {
        current_delay = static_cast<short>(current_delay + days);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}
#pragma optimize("a", off)

extern "C" void __stdcall OtAddTrailDelayDaysAlt31_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    short requested_delay = days;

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

extern "C" void __stdcall OtAddTrailDelayDaysAlt32_00416380_Probe(short days)
{
    short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt33_00416380_Probe(short days)
{
    register char* delay_field;
    short requested_delay = days;
    short current_delay;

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

extern "C" void __stdcall OtAddTrailDelayDaysAlt34_00416380_Probe(short days)
{
    short requested_delay;
    register char* delay_field;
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

#pragma optimize("a", on)
extern "C" void __stdcall OtAddTrailDelayDaysAlt35_00416380_Probe(short days)
{
    register char* delay_field;
    short requested_delay = days;
    short current_delay;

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
#pragma optimize("a", off)

extern "C" void __stdcall OtAddTrailDelayDaysAlt36_00416380_Probe(
    register short days)
{
    short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt37_00416380_Probe(
    register short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt38_00416380_Probe(
    register short days)
{
    short requested_delay;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt39_00416380_Probe(
    register short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt40_00416380_Probe(short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt41_00416380_Probe(short days)
{
    register char* delay_field;
    short current_delay;
    register short requested_delay;

    delay_field = reinterpret_cast<char*>(g_journeyState);
    current_delay = *reinterpret_cast<short*>(delay_field + 0x94);
    requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt42_00416380_Probe(
    register short days)
{
    register char* delay_field;
    short current_delay;

    delay_field = reinterpret_cast<char*>(g_journeyState);
    current_delay = *reinterpret_cast<short*>(delay_field + 0x94);
    delay_field += 0x94;

    if (current_delay < days) {
        current_delay = static_cast<short>(current_delay + days);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt43_00416380_Probe(
    register short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt44_00416380_Probe(short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt45_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short requested_delay = days;
    volatile short* delay_days =
        reinterpret_cast<volatile short*>(delay_field + 0x94);
    short current_delay = *delay_days;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<volatile short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt46_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short& delay_days = journey->delay_days;
    short requested_delay = days;
    short current_delay = delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt47_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    volatile short& delay_days = journey->delay_days;
    short requested_delay = days;
    short current_delay = delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt48_00416380_Probe(
    register short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay;
    short requested_delay;

    current_delay = *reinterpret_cast<short*>(delay_field + 0x94);
    requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt49_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    const short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt50_00416380_Probe(short days)
{
    short requested_delay;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    volatile short* delay_days =
        reinterpret_cast<volatile short*>(delay_field + 0x94);
    short current_delay = *delay_days;

    requested_delay = days;
    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<volatile short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt51_00416380_Probe(short days)
{
    register short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt52_00416380_Probe(short days)
{
    register short requested_delay;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;

    requested_delay = days;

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

extern "C" void __stdcall OtAddTrailDelayDaysAlt53_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt54_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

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

extern "C" void __stdcall OtAddTrailDelayDaysAlt55_00416380_Probe(short days)
{
    short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt56_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;

    if (current_delay < requested_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt57_00416380_Probe(
    register short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt58_00416380_Probe(short days)
{
    short requested_delay;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;

    requested_delay = days;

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

extern "C" void __stdcall OtAddTrailDelayDaysAlt59_00416380_Probe(short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt60_00416380_Probe(short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt61_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt62_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
    register short compare_delay = requested_delay;

    if (compare_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + compare_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt63_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt64_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register JourneyState_00416380_Probe* flags_source;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;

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

extern "C" void __stdcall OtAddTrailDelayDaysAlt65_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short* delay_days =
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt66_00416380_Probe(short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt67_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days =
            static_cast<short>(current_delay + requested_delay);
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt68_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt69_00416380_Probe(short days)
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
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt70_00416380_Probe(short days)
{
    short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) =
            static_cast<short>(current_delay + requested_delay);
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt71_00416380_Probe(short days)
{
    register short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt72_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    register short requested_delay = days;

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

extern "C" void __stdcall OtAddTrailDelayDaysAlt73_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short requested_delay = days;
    register short current_delay =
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt74_00416380_Probe(short days)
{
    short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (!(requested_delay <= current_delay)) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt75_00416380_Probe(short days)
{
    short requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt76_00416380_Probe(short days)
{
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short current_delay = journey->delay_days;
    short requested_delay = days;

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

extern "C" void __stdcall OtAddTrailDelayDaysAlt77_00416380_Probe(short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt78_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short current_delay = journey->delay_days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt79_00416380_Probe(short days)
{
    short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        register short updated_delay =
            static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt80_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (days > current_delay) {
        current_delay = static_cast<short>(current_delay + days);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

#pragma optimize("g", on)
extern "C" void __stdcall OtAddTrailDelayDaysAlt81_00416380_Probe(short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt82_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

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

extern "C" void __stdcall OtAddTrailDelayDaysAlt83_00416380_Probe(short days)
{
    short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt84_00416380_Probe(short days)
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
#pragma optimize("g", off)

extern "C" void __stdcall OtAddTrailDelayDaysAlt85_00416380_Probe(short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt86_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;

    if (days > current_delay) {
        updated_delay = static_cast<short>(updated_delay + days);
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = updated_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt87_00416380_Probe(short days)
{
    short requested_delay;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;
    register short updated_delay = current_delay;

    requested_delay = days;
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt88_00416380_Probe(short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt89_00416380_Probe(short days)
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt90_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        register JourneyState_00416380_Probe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt91_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    register short* delay_days =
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

extern "C" void __stdcall OtAddTrailDelayDaysAlt92_00416380_Probe(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_Probe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        JourneyState_00416380_Probe* flags_source = g_journeyState;
        current_delay = static_cast<short>(current_delay + requested_delay);
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("", on)
