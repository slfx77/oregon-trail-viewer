// Isolated 55pct semantic recovery candidates for OtAddTrailDelayDays @ 0x00416380.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_00416380_55 {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
    char reserved_05b[0x39];
    short delay_days;
};
#pragma pack(pop)

struct TrailCalendarState_00416380_55 {
    void OtAdvanceTrailCalendarDependency_RealCpp(short days);
};

extern "C" JourneyState_00416380_55* g_journeyState;
extern "C" TrailCalendarState_00416380_55 g_trailEventRuntimeState;

void TrailCalendarState_00416380_55::OtAdvanceTrailCalendarDependency_RealCpp(short)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __stdcall OtAddTrailDelayDaysAlt55a_00416380(short days)
{
    register short* delay_days = &g_journeyState->delay_days;
    short requested_delay = days;
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        *delay_days = static_cast<short>(current_delay + requested_delay);
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt55b_00416380(short days)
{
    register JourneyState_00416380_55* journey = g_journeyState;
    register short* delay_days = &journey->delay_days;
    short current_delay = *delay_days;

    if (days > current_delay) {
        *delay_days = static_cast<short>(current_delay + days);
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt55c_00416380(short days)
{
    register char* delay_field = reinterpret_cast<char*>(g_journeyState) + 0x94;
    short requested_delay = days;
    short current_delay = *reinterpret_cast<short*>(delay_field);

    if (requested_delay > current_delay) {
        *reinterpret_cast<short*>(delay_field) =
            static_cast<short>(current_delay + requested_delay);
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt55d_00416380(short days)
{
    register JourneyState_00416380_55* journey = g_journeyState;
    short requested_delay = days;
    short current_delay = journey->delay_days;

    if (requested_delay > current_delay) {
        journey->delay_days = static_cast<short>(current_delay + requested_delay);
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}

#pragma optimize("", on)
