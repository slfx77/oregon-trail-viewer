// WIP semantic candidate for OtPlayCurrentRouteAudioCue @ 0x00405e00.
//
// Disabled by default because the readable source does not yet reproduce the
// original VC4 resource-id setup and call scheduling.

#if defined(OTWIN_ENABLE_PLAY_CURRENT_ROUTE_AUDIO_CUE_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strlen)
#pragma intrinsic(strcat)

extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int id,
    char* buffer,
    int buffer_max);

#pragma comment(lib, "user32.lib")

extern "C" int g_soundEnabled_00405e00 = 0;
extern "C" int g_waveAudioSupported_00405e00 = 0;
extern "C" void* g_resourceModule_00405e00 = 0;
extern "C" short* g_currentRouteDescriptor_00405e00 = 0;
extern "C" char g_midiAudioSuffix_00405e00[] = ".mid";

extern "C" void __cdecl OtStopMidiAudio_00405e00();
extern "C" void __cdecl OtOpenWaveAudioFile_00405e00(void* owner, const char* clip_name);
extern "C" void __cdecl OtPlayWaveAudio_00405e00();
extern "C" void __cdecl OtCloseMidiAudioDevice_00405e00();
extern "C" void __cdecl OtOpenMidiAudioFile_00405e00(void* owner, const char* clip_name);
extern "C" void __cdecl OtPlayMidiAudio_00405e00(int restart);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtStopMidiAudio_00405e00()
{
}

extern "C" void __cdecl OtOpenWaveAudioFile_00405e00(void*, const char*)
{
}

extern "C" void __cdecl OtPlayWaveAudio_00405e00()
{
}

extern "C" void __cdecl OtCloseMidiAudioDevice_00405e00()
{
}

extern "C" void __cdecl OtOpenMidiAudioFile_00405e00(void*, const char*)
{
}

extern "C" void __cdecl OtPlayMidiAudio_00405e00(int)
{
}

extern "C" void __stdcall OtPlayCurrentRouteAudioCue_00005e00_RealCpp(void* owner)
{
    char clip_name[20];

    if (g_soundEnabled_00405e00 != 0) {
        if (g_waveAudioSupported_00405e00 != 0) {
            OtStopMidiAudio_00405e00();
            LoadStringA(
                g_resourceModule_00405e00,
                (unsigned int)g_currentRouteDescriptor_00405e00[0] * 0x10 + 0xd1,
                clip_name,
                0x13);
            OtOpenWaveAudioFile_00405e00(owner, clip_name);
            OtPlayWaveAudio_00405e00();
            return;
        }

        OtCloseMidiAudioDevice_00405e00();
        LoadStringA(
            g_resourceModule_00405e00,
            (unsigned int)g_currentRouteDescriptor_00405e00[0] * 0x10 + 0xd1,
            clip_name,
            0x13);
        clip_name[strlen(clip_name) - 4] = '\0';
        strcat(clip_name, g_midiAudioSuffix_00405e00);
        OtOpenMidiAudioFile_00405e00(owner, clip_name);
        OtPlayMidiAudio_00405e00(0);
    }
}

#pragma optimize("", on)

#endif
