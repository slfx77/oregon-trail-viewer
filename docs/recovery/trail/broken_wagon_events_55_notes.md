// Isolated 55pct semantic recovery candidates for the broken-wagon part events.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_004173d0_55)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" void* g_appInstance;
extern "C" char g_trailEventTempText[0x1d];
extern "C" void* g_trailEventTextArgument;
extern "C" LoadStringAFn_004173d0_55 PTR_LoadStringA_004177e0;

extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);

#pragma pack(push, 1)
struct JourneyState_BrokenWagon55 {
    char reserved_000[0x5a];
    short route_stop_flags;
    char reserved_05c[0x42];
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
};

struct TrailEventRunner_BrokenWagon55 {
    void OtRunBrokenWagonWheelEventAlt55a_004173d0();
    void OtRunBrokenWagonWheelEventAlt55b_004173d0();
    void OtRunBrokenWagonAxleEventAlt55a_004172d0();
    void OtRunBrokenWagonTongueEventAlt55a_00417350();
};
#pragma pack(pop)

extern "C" JourneyState_BrokenWagon55* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

#pragma optimize("a", on)
void TrailEventRunner_BrokenWagon55::OtRunBrokenWagonWheelEventAlt55a_004173d0()
{
    register TrailEventRunner_BrokenWagon55* event = this;

    PTR_LoadStringA_004177e0(g_appInstance, 0x38a, g_trailEventTempText, 0x1d);
    JourneyState_BrokenWagon55* source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;

    short wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        source->wagon_wheels,
        2);

    register JourneyState_BrokenWagon55* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}
#pragma optimize("a", off)

#pragma optimize("a", on)
void TrailEventRunner_BrokenWagon55::OtRunBrokenWagonAxleEventAlt55a_004172d0()
{
    register TrailEventRunner_BrokenWagon55* event = this;

    PTR_LoadStringA_004177e0(g_appInstance, 0x38c, g_trailEventTempText, 0x1d);
    JourneyState_BrokenWagon55* source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;

    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        source->wagon_axles,
        4);

    register JourneyState_BrokenWagon55* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}
#pragma optimize("a", off)

#pragma optimize("a", on)
void TrailEventRunner_BrokenWagon55::OtRunBrokenWagonTongueEventAlt55a_00417350()
{
    register TrailEventRunner_BrokenWagon55* event = this;

    PTR_LoadStringA_004177e0(g_appInstance, 0x38e, g_trailEventTempText, 0x1d);
    JourneyState_BrokenWagon55* source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;

    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        source->wagon_tongues,
        8);

    register JourneyState_BrokenWagon55* journey = g_journeyState;
    register short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}
#pragma optimize("a", off)

#pragma optimize("a", on)
void TrailEventRunner_BrokenWagon55::OtRunBrokenWagonWheelEventAlt55b_004173d0()
{
    PTR_LoadStringA_004177e0(g_appInstance, 0x38a, g_trailEventTempText, 0x1d);
    JourneyState_BrokenWagon55* source = g_journeyState;
    g_trailEventTextArgument = g_trailEventTempText;

    short wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
        this,
        source->wagon_wheels,
        2);

    register JourneyState_BrokenWagon55* journey = g_journeyState;
    short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 2);

    if (spare_flag != 0 && wheels > 0) {
        *flags = static_cast<short>(route_stop_flags ^ 2);
        --wheels;
    }

    journey->wagon_wheels = wheels;
}
#pragma optimize("a", off)

#pragma optimize("", on)

// 2026-06-02 agent-broken-wheel residual:
// - Built with:
//   tools/otmatch/build-match-candidates.ps1 -Toolchain LegacyMsvc
//   -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\agent-broken-wheel
//   -DefaultOptimization /Od -SemanticOptimization /O1
// - Current manifest WIP symbol Alt12 remains far from the target:
//   ?OtRunBrokenWagonWheelEventAlt12_004173d0_RealCpp@
//   TrailEventRunner_004173d0@@QAEXXZ was 103/112 raw bytes in this pass.
// - Best existing semantic candidate stayed Alt23:
//   ?OtRunBrokenWagonWheelEventAlt23_004173d0_RealCpp@
//   TrailEventRunner_004173d0@@QAEXXZ, at 39/112 raw bytes after final
//   rebuild/layout.
// - Maskable bytes are only the expected data/IAT/call relocation fields:
//   0x02-0x05, 0x0c-0x0f, 0x18-0x1b, 0x20-0x23,
//   0x26-0x2d, 0x38-0x3a, 0x41-0x44.
// - Non-maskable residual is register allocation, not semantics:
//   target loads/pushes wheel count with AX/EAX
//     66 8b 81 ... ; 50
//   while Alt23 uses DX/EDX
//     66 8b 91 ... ; 52
//   and target tail uses EDI=journey, ESI=&route_stop_flags, CX=spare mask,
//   while Alt23 uses EDI=journey, ECX=&route_stop_flags, SI=spare mask.
// - Spare-register TU probes could tie but not beat Alt23. The closest probe
//   swapped the tail allocation differently (ESI/EDI journey/flag pointer)
//   and still kept the supply argument in DX/EDX, so no mask-only candidate.
