// Notes-only hybrid experiment for OtAddTrailDelayDays @ 0x00416380.
//
// The isolated asm/C++ wrapper trial did not close. The non-naked form picked
// up an extra compiler prologue push/pop around ESI, and the direct call
// wrapper still missed the original entry sequence. Keeping the attempted
// shape here avoids redoing the investigation while keeping it out of the
// match build.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This notes file documents a 32-bit MSVC candidate."
#endif

#pragma pack(push, 1)
struct JourneyState_00416380 {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
    char reserved_05b[0x39];
    short delay_days;
};
#pragma pack(pop)

struct TrailCalendarState_00416380 {
    void OtAdvanceTrailCalendarDependency_RealCpp(short days);
};

extern "C" JourneyState_00416380* g_journeyState;
extern "C" TrailCalendarState_00416380 g_trailEventRuntimeState;

extern "C" void __stdcall
OtAdvanceTrailCalendarWrapper_00416380_Wip(short days)
{
    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(days);
}

extern "C" void __stdcall OtAddTrailDelayDaysAlt11_00416380_40pct(short)
{
    // Former build candidate:
    //
    // __asm {
    //     mov cx, word ptr [esp+4]
    //     push esi
    //     mov esi, dword ptr [g_journeyState]
    //     mov ax, word ptr [esi+94h]
    //     add esi, 94h
    //     cmp cx, ax
    //     jle no_update
    //     add ax, cx
    //     mov edx, dword ptr [g_journeyState]
    //     mov word ptr [esi], ax
    //     or byte ptr [edx+5Ah], 20h
    // no_update:
    //     push ecx
    //     mov ecx, OFFSET g_trailEventRuntimeState
    //     call OtAdvanceTrailCalendarWrapper_00416380_Wip
    //     pop esi
    //     ret 4
    // }
}
