// Focused trail-state exact-to-semantic conversion trials.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_00416380_40pct {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
    char reserved_05b[0x39];
    short delay_days;
};
#pragma pack(pop)

struct TrailCalendarState_00416380 {
    void OtAdvanceTrailCalendarDependency_RealCpp(short days);
};

extern "C" JourneyState_00416380_40pct* g_journeyState;
extern "C" TrailCalendarState_00416380 g_trailEventRuntimeState;

#pragma optimize("s", off)
#pragma optimize("t", on)

/**
 * Purpose: add a pending travel delay and mark the route as stopped when the requested
 * delay exceeds the current pending delay.
 *
 * Parameters:
 * - days: delay length to apply and then forward into the shared calendar/event updater.
 */
extern "C" void __stdcall OtAddTrailDelayDaysAlt1_00416380_40pct(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_40pct* journey = g_journeyState;
    short current_delay = journey->delay_days;
    short* delay_days = &journey->delay_days;

    if (requested_delay > current_delay) {
        *delay_days = static_cast<short>(current_delay + requested_delay);
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}

/**
 * Purpose: alternate source shape for applying a trail delay while keeping the journey
 * delay field address live independently from the global journey pointer.
 *
 * Parameters:
 * - days: delay length compared against the current pending delay and forwarded to the calendar updater.
 */
extern "C" void __stdcall OtAddTrailDelayDaysAlt2_00416380_40pct(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_40pct* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short* delay_days = &journey->delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        *delay_days = current_delay;
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}

/**
 * Purpose: delay-application trial that biases VC4 toward preserving the adjusted
 * delay-field pointer in a nonvolatile register.
 *
 * Parameters:
 * - days: requested delay in trail days; it is also the argument for the calendar updater.
 */
extern "C" void __stdcall OtAddTrailDelayDaysAlt3_00416380_40pct(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_40pct* journey = g_journeyState;
    register short* delay_days = &journey->delay_days;
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        *delay_days = static_cast<short>(current_delay + requested_delay);
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}

#pragma optimize("a", on)
extern "C" void __stdcall OtAddTrailDelayDaysAlt4_00416380_40pct(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_40pct* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short* delay_days = &journey->delay_days;

    if (requested_delay <= current_delay) {
    } else {
        *delay_days = static_cast<short>(current_delay + requested_delay);
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}
#pragma optimize("a", off)

#pragma optimize("a", off)
extern "C" void __stdcall OtAddTrailDelayDaysAlt5_00416380_40pct(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_40pct* journey = g_journeyState;
    short current_delay = journey->delay_days;

    journey = reinterpret_cast<JourneyState_00416380_40pct*>(
        reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(journey) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("a", off)

extern "C" void __stdcall OtAddTrailDelayDaysAlt6_00416380_40pct(short days)
{
    register short requested_delay = days;
    register char* delay_field = (char*)g_journeyState;
    short current_delay = *(short*)(delay_field + 0x94);
    delay_field += 0x94;

    if (requested_delay <= current_delay) {
    } else {
        current_delay = (short)(current_delay + requested_delay);
        *(short*)delay_field = current_delay;
        g_journeyState->route_stop_flags =
            (unsigned char)(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}

#pragma optimize("a", on)
extern "C" void __stdcall OtAddTrailDelayDaysAlt7_00416380_40pct(short days)
{
    register short requested_delay = days;
    register char* delay_field = (char*)g_journeyState;
    short current_delay = *(short*)(delay_field + 0x94);
    delay_field += 0x94;

    if (requested_delay <= current_delay) {
    } else {
        current_delay = (short)(current_delay + requested_delay);
        *(short*)delay_field = current_delay;
        g_journeyState->route_stop_flags =
            (unsigned char)(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}
#pragma optimize("a", off)

extern "C" void __stdcall OtAddTrailDelayDaysAlt8_00416380_40pct(short days)
{
    register char* delay_field = (char*)g_journeyState;
    short current_delay = *(short*)(delay_field + 0x94);
    delay_field += 0x94;

    if (days > current_delay) {
        *(short*)delay_field = (short)(current_delay + days);
        g_journeyState->route_stop_flags =
            (unsigned char)(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt9_00416380_40pct(short days)
{
    register JourneyState_00416380_40pct* journey = g_journeyState;
    short current_delay = journey->delay_days;
    short* delay_days = &journey->delay_days;

    if (days > current_delay) {
        *delay_days = (short)(current_delay + days);
        g_journeyState->route_stop_flags =
            (unsigned char)(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

#pragma optimize("a", on)
extern "C" void __stdcall OtAddTrailDelayDaysAlt10_00416380_40pct(short days)
{
    register char* delay_field = (char*)g_journeyState;
    short current_delay = *(short*)(delay_field + 0x94);
    delay_field += 0x94;

    if (days > current_delay) {
        *(short*)delay_field = (short)(current_delay + days);
        g_journeyState->route_stop_flags =
            (unsigned char)(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}
#pragma optimize("a", off)

extern "C" void __stdcall OtAddTrailDelayDaysAlt11_00416380_80pct(short days)
{
    register short requested_delay = days;
    register char* delay_field = (char*)g_journeyState;
    short current_delay = *(short*)(delay_field + 0x94);
    volatile short* delay_days;

    delay_field += 0x94;
    delay_days = (volatile short*)delay_field;

    if (requested_delay > current_delay) {
        *delay_days = (short)(current_delay + requested_delay);
        g_journeyState->route_stop_flags =
            (unsigned char)(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt12_00416380_80pct(short days)
{
    register short requested_delay = days;
    JourneyState_00416380_40pct* journey = g_journeyState;
    volatile short* delay_days = &journey->delay_days;
    short current_delay = *delay_days;

    if (requested_delay <= current_delay) {
    } else {
        *delay_days = (short)(current_delay + requested_delay);
        g_journeyState->route_stop_flags =
            (unsigned char)(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}

#pragma optimize("a", on)
extern "C" void __stdcall OtAddTrailDelayDaysAlt13_00416380_80pct(short days)
{
    register short requested_delay = days;
    register char* delay_field = (char*)g_journeyState;
    short current_delay = *(short*)(delay_field + 0x94);

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = (short)(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *(short*)delay_field = current_delay;
        flags_source->route_stop_flags =
            (unsigned char)(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("a", off)

#pragma optimize("a", on)
extern "C" void __stdcall OtAddTrailDelayDaysAlt14_00416380_80pct(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_40pct* journey = g_journeyState;
    short current_delay = journey->delay_days;
    char* delay_field;

    delay_field = reinterpret_cast<char*>(journey);
    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("a", off)

#pragma optimize("a", on)
extern "C" void __stdcall OtAddTrailDelayDaysAlt15_00416380_80pct(short days)
{
    register short requested_delay = days;
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);
    short current_delay = *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (requested_delay <= current_delay) {
    } else {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("a", off)

#pragma optimize("a", off)
extern "C" void __stdcall OtAddTrailDelayDaysAlt16_00416380_80pct(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_40pct* journey = g_journeyState;
    short current_delay = journey->delay_days;
    char* delay_field = reinterpret_cast<char*>(journey);

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("a", off)

#pragma optimize("a", off)
extern "C" void __stdcall OtAddTrailDelayDaysAlt17_00416380_80pct(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_40pct* journey = g_journeyState;
    short current_delay = journey->delay_days;
    register short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("a", off)

#pragma optimize("a", off)
extern "C" void __stdcall OtAddTrailDelayDaysAlt18_00416380_80pct(short days)
{
    register short requested_delay = days;
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);
    short current_delay = *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}
#pragma optimize("a", off)

extern "C" void __stdcall OtAddTrailDelayDaysAlt19_00416380_80pct(short days)
{
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);
    register short requested_delay = days;
    short current_delay = *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt20_00416380_80pct(short days)
{
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);
    short requested_delay = days;
    short current_delay = *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (current_delay < requested_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt21_00416380_80pct(short days)
{
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);
    register short requested_delay = days;
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt22_00416380_80pct(short days)
{
    register JourneyState_00416380_40pct* journey = g_journeyState;
    register short requested_delay = days;
    short current_delay = journey->delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        journey->delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt23_00416380_80pct(short days)
{
    short requested_delay = days;
    register JourneyState_00416380_40pct* journey = g_journeyState;
    register short* delay_days = &journey->delay_days;
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt24_00416380_80pct(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_40pct* journey = g_journeyState;
    register short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source;
        flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt25_00416380_80pct(short days)
{
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    register short requested_delay = days;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt26_00416380_80pct(short days)
{
    register short current_delay;
    register short requested_delay = days;
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);

    current_delay = *reinterpret_cast<short*>(delay_field + 0x94);
    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt27_00416380_80pct(short days)
{
    short current_delay;
    register short requested_delay = days;
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);

    current_delay = *reinterpret_cast<short*>(delay_field + 0x94);
    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt28_00416380_80pct(short days)
{
    register int requested_delay = days;
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);
    short current_delay = *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (static_cast<short>(requested_delay) > current_delay) {
        current_delay =
            static_cast<short>(current_delay + static_cast<short>(requested_delay));
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        static_cast<short>(requested_delay));
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt29_00416380_80pct(short days)
{
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);
    register int requested_delay = days;
    short current_delay = *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (static_cast<short>(requested_delay) > current_delay) {
        current_delay =
            static_cast<short>(current_delay + static_cast<short>(requested_delay));
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        static_cast<short>(requested_delay));
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt30_00416380_80pct(short days)
{
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);
    register int requested_delay = days;
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (static_cast<short>(requested_delay) > current_delay) {
        current_delay =
            static_cast<short>(current_delay + static_cast<short>(requested_delay));
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        static_cast<short>(requested_delay));
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt31_00416380_80pct(short days)
{
    register char* delay_field = reinterpret_cast<char*>(g_journeyState);
    short current_delay = *reinterpret_cast<short*>(delay_field + 0x94);
    register short requested_delay = days;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_40pct* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("a", off)
#pragma optimize("g", on)
/**
 * Purpose: add a pending travel delay and mark the route stopped when the
 * requested delay exceeds the current pending delay.
 *
 * Parameters:
 * - days: delay length to apply and forward into the shared calendar updater.
 */
extern "C" void __stdcall OtAddTrailDelayDays_00416380_RealCpp(short days)
{
    register JourneyState_00416380_40pct* journey = g_journeyState;
    register short requested_delay = days;
    short current_delay = journey->delay_days;
    register short updated_delay = current_delay;
    JourneyState_00416380_40pct* flags_source;

    journey = reinterpret_cast<JourneyState_00416380_40pct*>(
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

#pragma optimize("", on)
