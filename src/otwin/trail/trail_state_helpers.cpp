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

extern "C" JourneyState_00416380_40pct* DAT_00439d58;
extern "C" TrailCalendarState_00416380 DAT_0043b6a0;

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
    register JourneyState_00416380_40pct* journey = DAT_00439d58;
    short current_delay = journey->delay_days;
    short* delay_days = &journey->delay_days;

    if (requested_delay > current_delay) {
        *delay_days = static_cast<short>(current_delay + requested_delay);
        DAT_00439d58->route_stop_flags =
            static_cast<unsigned char>(DAT_00439d58->route_stop_flags | 0x20);
    }

    DAT_0043b6a0.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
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
    register JourneyState_00416380_40pct* journey = DAT_00439d58;
    short current_delay = journey->delay_days;
    register short* delay_days = &journey->delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        *delay_days = current_delay;
        DAT_00439d58->route_stop_flags =
            static_cast<unsigned char>(DAT_00439d58->route_stop_flags | 0x20);
    }

    DAT_0043b6a0.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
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
    register JourneyState_00416380_40pct* journey = DAT_00439d58;
    register short* delay_days = &journey->delay_days;
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        *delay_days = static_cast<short>(current_delay + requested_delay);
        DAT_00439d58->route_stop_flags =
            static_cast<unsigned char>(DAT_00439d58->route_stop_flags | 0x20);
    }

    DAT_0043b6a0.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}

#pragma optimize("", on)
