// Recovery-only dependency placeholders used by isolated matcher candidates.
// None of these symbols is eligible for the canonical product graph: their
// empty/zero behavior does not represent recovered game or CRT semantics.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void __cdecl OtMarkTrailDialogActiveSideEffect_RealCpp()
{
}

extern "C" void* __cdecl OtAllocateBlockDependency_RealCpp(unsigned int, int)
{
    return 0;
}

extern "C" void __cdecl OtCrtDoExitDependency_RealCpp(int, int, int)
{
}

extern "C" int __cdecl OtCrtCheckCharacterTypeDependency_RealCpp(int, int, int)
{
    return 0;
}

extern "C" void __stdcall OtSyncTrailActionControlsDependency_RealCpp(void*, int)
{
}

extern "C" void __cdecl OtStopWaveAudioDependency_RealCpp()
{
}

extern "C" int __cdecl OtTimeDependency_RealCpp(int*)
{
    return 0;
}

extern "C" void __cdecl OtSeedRandomDependency_RealCpp(unsigned int)
{
}

extern "C" int __cdecl OtRandomDependency_RealCpp()
{
    return 0;
}
