// Semantic recovery candidate for OtPlayEmbeddedRaftCrashSound @ 0x00428e10.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int (__stdcall *PTR_sndPlaySoundA_00428e10)(
    const char* sound,
    unsigned int flags);
extern "C" void* (__stdcall *PTR_FindResourceA_0040b690)(
    void* module,
    const void* resource_name,
    const void* resource_type);
extern "C" void* (__stdcall *PTR_LoadResource_0040b690)(
    void* module,
    void* resource_info);
extern "C" void* (__stdcall *PTR_LockResource_0040b690)(void* resource_data);
extern "C" int (__stdcall *PTR_FreeResource_0040b690)(void* resource_data);

extern "C" void* g_appInstance;
extern "C" int g_waveAudioAvailable;

extern "C" __declspec(dllimport) int __stdcall sndPlaySoundA(
    const char* sound,
    unsigned int flags);
extern "C" __declspec(dllimport) void* __stdcall FindResourceA(
    void* module,
    const void* resource_name,
    const void* resource_type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(
    void* module,
    void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(
    void* resource_data);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    void* resource_data);

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "kernel32.lib")

extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_00428e10()
{
}

#pragma pack(push, 1)
struct RaftingDialogState_00428e10 {
    char reserved_00[0x38];
    void* crash_wave_resource;

    void OtPlayEmbeddedRaftCrashSound_00428e10_RealCpp();
    void OtPlayEmbeddedRaftCrashSoundAlt1_00428e10_RealCpp();
    void OtPlayEmbeddedRaftCrashSoundAlt2_00428e10_RealCpp();
    void OtPlayEmbeddedRaftCrashSoundAlt3_00428e10_RealCpp();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void RaftingDialogState_00428e10::
    OtPlayEmbeddedRaftCrashSound_00428e10_RealCpp()
{
    register RaftingDialogState_00428e10* state = this;
    register int (__stdcall *play_sound)(const char*, unsigned int) =
        PTR_sndPlaySoundA_00428e10;

    play_sound(0, 0);

    void* cached_resource = state->crash_wave_resource;
    if (cached_resource != 0) {
        PTR_FreeResource_0040b690(cached_resource);
        state->crash_wave_resource = 0;
    }

    void* resource_info = PTR_FindResourceA_0040b690(
        g_appInstance,
        (const void*)0x4e3e,
        (const void*)10);
    state->crash_wave_resource =
        PTR_LoadResource_0040b690(g_appInstance, resource_info);

    if (g_waveAudioAvailable != 0) {
        OtCloseWaveAudioDeviceDependency_00428e10();
    }

    cached_resource = state->crash_wave_resource;
    if (cached_resource != 0) {
        const char* sound = (const char*)PTR_LockResource_0040b690(cached_resource);
        play_sound(sound, 5);
    }
}

void RaftingDialogState_00428e10::
    OtPlayEmbeddedRaftCrashSoundAlt1_00428e10_RealCpp()
{
    register RaftingDialogState_00428e10* state = this;

    PTR_sndPlaySoundA_00428e10(0, 0);

    void* cached_resource = state->crash_wave_resource;
    if (cached_resource != 0) {
        PTR_FreeResource_0040b690(cached_resource);
        state->crash_wave_resource = 0;
    }

    void* resource_info = PTR_FindResourceA_0040b690(
        g_appInstance,
        (const void*)0x4e3e,
        (const void*)10);
    register void* module_for_load = g_appInstance;
    state->crash_wave_resource =
        PTR_LoadResource_0040b690(module_for_load, resource_info);

    if (g_waveAudioAvailable != 0) {
        OtCloseWaveAudioDeviceDependency_00428e10();
    }

    cached_resource = state->crash_wave_resource;
    if (cached_resource != 0) {
        const char* sound = (const char*)PTR_LockResource_0040b690(cached_resource);
        PTR_sndPlaySoundA_00428e10(sound, 5);
    }
}

void RaftingDialogState_00428e10::
    OtPlayEmbeddedRaftCrashSoundAlt2_00428e10_RealCpp()
{
    register RaftingDialogState_00428e10* state = this;
    register int (__stdcall *play_sound)(const char*, unsigned int);

    (play_sound = PTR_sndPlaySoundA_00428e10)(0, 0);

    void* cached_resource = state->crash_wave_resource;
    if (cached_resource != 0) {
        PTR_FreeResource_0040b690(cached_resource);
        state->crash_wave_resource = 0;
    }

    void* resource_info = PTR_FindResourceA_0040b690(
        g_appInstance,
        (const void*)0x4e3e,
        (const void*)10);
    register void* module_for_load;
    state->crash_wave_resource =
        PTR_LoadResource_0040b690((module_for_load = g_appInstance), resource_info);

    if (g_waveAudioAvailable != 0) {
        OtCloseWaveAudioDeviceDependency_00428e10();
    }

    cached_resource = state->crash_wave_resource;
    if (cached_resource != 0) {
        const char* sound = (const char*)PTR_LockResource_0040b690(cached_resource);
        play_sound(sound, 5);
    }
}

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
        OtCloseWaveAudioDeviceDependency_00428e10();
    }

    cached_resource = state->crash_wave_resource;
    if (cached_resource != 0) {
        const char* sound = (const char*)LockResource(cached_resource);
        sndPlaySoundA(sound, 5);
    }
}

#pragma optimize("", on)
