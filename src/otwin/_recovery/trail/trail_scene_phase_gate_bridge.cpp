// Recovery-only adapter retained for historical trail phase-dispatch probes.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtIsTrailOverlayActive_RealCpp();

extern "C" int __cdecl OtTrailScenePhaseGateDependency_00419200()
{
    return OtIsTrailOverlayActive_RealCpp();
}
