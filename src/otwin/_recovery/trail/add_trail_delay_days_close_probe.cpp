// Focused source-shaping probes for OtAddTrailDelayDays @ 0x00416380.
// These variants try to combine the two near-miss register shapes already
// present in the broader WIP files.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct JourneyState_00416380_CloseProbe {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
    char reserved_05b[0x39];
    short delay_days;
};
#pragma pack(pop)

struct TrailCalendarState_00416380 {
    void OtAdvanceTrailCalendarDependency_RealCpp(short days);
};

extern "C" JourneyState_00416380_CloseProbe* g_journeyState;
extern "C" TrailCalendarState_00416380 g_trailEventRuntimeState;

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)

extern "C" void __stdcall OtAddTrailDelayDaysClose1_00416380_Probe(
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
        JourneyState_00416380_CloseProbe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysClose2_00416380_Probe(short days)
{
    short requested_delay = days;
    register char* delay_field;
    short current_delay;

    delay_field = reinterpret_cast<char*>(g_journeyState);
    current_delay = *reinterpret_cast<short*>(delay_field + 0x94);
    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_CloseProbe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysClose3_00416380_Probe(short days)
{
    register short requested_delay = days;
    short* delay_days;
    short current_delay;

    delay_days =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(g_journeyState) + 0x94);
    current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_CloseProbe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysClose4_00416380_Probe(short days)
{
    short requested_delay = days;
    register short* delay_days;
    short current_delay;

    delay_days =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(g_journeyState) + 0x94);
    current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_CloseProbe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysClose5_00416380_Probe(
    register short days)
{
    short requested_delay = days;
    register short* delay_days;
    short current_delay;

    delay_days =
        reinterpret_cast<short*>(
            reinterpret_cast<char*>(g_journeyState) + 0x94);
    current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_CloseProbe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysClose6_00416380_Probe(short days)
{
    register short requested_delay = days;
    JourneyState_00416380_CloseProbe* journey = g_journeyState;
    register short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_CloseProbe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysClose7_00416380_Probe(short days)
{
    register short requested_delay = days;
    JourneyState_00416380_CloseProbe* journey = g_journeyState;
    short* delay_days =
        reinterpret_cast<short*>(reinterpret_cast<char*>(journey) + 0x94);
    register short current_delay = *delay_days;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_CloseProbe* flags_source = g_journeyState;
        *delay_days = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysClose8_00416380_Probe(short days)
{
    register short requested_delay = days;
    register JourneyState_00416380_CloseProbe* flags_source;
    JourneyState_00416380_CloseProbe* journey = g_journeyState;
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

extern "C" void __stdcall OtAddTrailDelayDaysClose9_00416380_Probe(short days)
{
    register short requested_delay = days;
    register char* delay_field;
    short current_delay;

    delay_field = reinterpret_cast<char*>(g_journeyState);
    current_delay = *reinterpret_cast<short*>(delay_field + 0x94);
    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        register JourneyState_00416380_CloseProbe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysClose10_00416380_Probe(short days)
{
    register short requested_delay = days;
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        JourneyState_00416380_CloseProbe* flags_source;
        current_delay = static_cast<short>(current_delay + requested_delay);
        flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

extern "C" void __stdcall OtAddTrailDelayDaysClose11_00416380_Probe(short days)
{
    register char* delay_field =
        reinterpret_cast<char*>(g_journeyState);
    register short current_delay =
        *reinterpret_cast<short*>(delay_field + 0x94);
    register short requested_delay = days;

    delay_field += 0x94;

    if (requested_delay > current_delay) {
        current_delay = static_cast<short>(current_delay + requested_delay);
        JourneyState_00416380_CloseProbe* flags_source = g_journeyState;
        *reinterpret_cast<short*>(delay_field) = current_delay;
        flags_source->route_stop_flags =
            static_cast<unsigned char>(flags_source->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(
        requested_delay);
}

#pragma optimize("", on)
