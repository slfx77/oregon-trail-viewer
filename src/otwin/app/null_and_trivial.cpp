// Byte-match candidate implementations for the smallest recovered OTWIN32
// functions.
//
// These are compiled by tools/otmatch/build-match-candidates.ps1 with the x86
// MSVC toolchain. They are kept out of the default x64 CMake sanity target
// because MSVC inline assembly and __declspec(naked) are x86-only.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(naked) void OtNullSub_0042aac0()
{
    // 0042aac0: c3
    __asm {
        _emit 0c3h
    }
}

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
