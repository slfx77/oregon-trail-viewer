// Semantic recovery candidate for OtPlayEmbeddedRaftCrashSound @ 0x00428e10.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include "river_runtime.h"

extern "C" void* g_appInstance;
extern "C" int g_waveAudioAvailable;
extern "C" void __cdecl OtCloseWaveAudioDevice_0040d0a0_RealCpp();

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "kernel32.lib")

#pragma pack(push, 1)
struct RaftingDialogState_00428e10 {
    char reserved_00[0x38];
    void* crash_wave_resource;

    void OtPlayEmbeddedRaftCrashSoundAlt3_00428e10_RealCpp();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void RaftingDialogState_00428e10::
    OtPlayEmbeddedRaftCrashSoundAlt3_00428e10_RealCpp()
{
    register RaftingDialogState_00428e10* state = this;

    sndPlaySoundA(0, 0);

    void* cached_resource = state->crash_wave_resource;
    if (cached_resource != 0) {
        FreeResource(cached_resource);
        state->crash_wave_resource = 0;
    }

    void* resource_info = FindResourceA(
        g_appInstance,
        (const void*)0x4e3e,
        (const void*)10);
    state->crash_wave_resource =
        LoadResource(g_appInstance, resource_info);

    if (g_waveAudioAvailable != 0) {
        OtCloseWaveAudioDevice_0040d0a0_RealCpp();
    }

    cached_resource = state->crash_wave_resource;
    if (cached_resource != 0) {
        const char* sound = (const char*)LockResource(cached_resource);
        sndPlaySoundA(sound, 5);
    }
}

#pragma optimize("", on)
