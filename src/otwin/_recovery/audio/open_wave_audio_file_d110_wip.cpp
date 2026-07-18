// Isolated no-ASM source-shape candidates for OtOpenWaveAudioFile_0000d110.
// Keep these out of the product audio TU while the large MCI helper is WIP.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include "../../audio/audio_runtime.h"
#include <string.h>

#pragma intrinsic(strcpy)
#pragma intrinsic(strcat)
#pragma intrinsic(strlen)

#pragma pack(push, 4)
struct OtWaveOpenParams_0040d110_Recovery {
    void* callback;
    unsigned int device_id;
    unsigned int device_type;
    const char* element_name;
};

struct OtWavePlayParams_0040d110_Recovery {
    void* callback;
    unsigned int from;
    unsigned int to;
};

struct OtWaveStatusParams_0040d110_Recovery {
    void* callback;
    unsigned int result;
    unsigned int item;
};

struct OtWaveGenericParams_0040d110_Recovery {
    void* callback;
};
#pragma pack(pop)

extern "C" unsigned int g_audioBusy_0040cd60;
extern "C" char g_midiAudioRoot_0040cd60[];
extern "C" char g_outOfMemoryMessage_0040cd60[];
extern "C" char g_outOfMemoryTitle_0040cd60[];
extern "C" unsigned int g_waveAudioDisabled_0040d110;
extern "C" OtWavePlayParams_0040d110_Recovery g_wavePlayParams_0040d110;
extern "C" OtWaveOpenParams_0040d110_Recovery g_waveOpenParams_0040d110;
extern "C" void* g_waveAudioOwnerWindow_0040d110 = 0;
extern "C" OtWaveStatusParams_0040d110_Recovery g_waveStatusParams_0040d110;
extern "C" OtWaveGenericParams_0040d110_Recovery g_waveCloseParams_0040d110;
extern "C" unsigned int g_wavePlaybackActive_0040d110;
extern "C" char g_waveStereoSuffix_0040d110[];
extern "C" char g_waveMonoSuffix_0040d110[];

extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(
    void* instance,
    const char* cursor_name);
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* cursor);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void* window,
    const char* text,
    const char* caption,
    unsigned int type);

extern "C" void __cdecl OtCloseWaveAudioDevice_0040d0a0_RealCpp();

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "user32.lib")

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtOpenWaveAudioFileDirectCursor_0000d110_RealCpp(
    void* owner,
    char* logical_name)
{
    register void* owner_window = owner;
    register char* audio_root;
    unsigned int open_error;
    unsigned int clip_length;
    char clip_name[20];
    char path[100];

    if (g_waveAudioDisabled_0040d110 == 1) {
        return;
    }

    g_audioBusy_0040cd60 = 1;
    SetCursor(LoadCursorA(0, (const char*)0x7f02));

    strcpy(clip_name, logical_name);
    clip_length = strlen(logical_name);

    g_wavePlaybackActive_0040d110 = 0;
    g_waveStatusParams_0040d110.callback = owner_window;
    g_waveStatusParams_0040d110.result = 0;
    g_waveStatusParams_0040d110.item = 7;
    if (mciSendCommandA(
            g_waveOpenParams_0040d110.device_id,
            (clip_name[clip_length - 4] = '\0', 0x0814),
            0x0100,
            &g_waveStatusParams_0040d110) == 0 ||
        g_waveStatusParams_0040d110.result == 1) {
        OtCloseWaveAudioDevice_0040d0a0_RealCpp();
    }

    audio_root = g_midiAudioRoot_0040cd60;
    g_waveCloseParams_0040d110.callback = owner_window;
    g_wavePlayParams_0040d110.callback = owner_window;
    g_waveOpenParams_0040d110.callback = owner_window;
    g_waveOpenParams_0040d110.device_type = 0x20a;

    strcpy(path, audio_root);
    strcat(path, clip_name);
    strcat(path, g_waveStereoSuffix_0040d110);

    g_waveOpenParams_0040d110.element_name = path;
    open_error = mciSendCommandA(
        0,
        0x0803,
        0x3202,
        &g_waveOpenParams_0040d110);
    if (open_error == 0) {
        g_wavePlayParams_0040d110.from = 0;
        g_wavePlayParams_0040d110.to = 0;
        open_error = mciSendCommandA(
            g_waveOpenParams_0040d110.device_id,
            0x0806,
            0x0e,
            &g_wavePlayParams_0040d110);
        g_wavePlayParams_0040d110.to = 0xffffffff;
    }

    if (open_error != 0) {
        OtCloseWaveAudioDevice_0040d0a0_RealCpp();
        strcpy(path, g_midiAudioRoot_0040cd60);
        strcat(path, clip_name);
        strcat(path, g_waveMonoSuffix_0040d110);
        g_waveOpenParams_0040d110.element_name = path;
        open_error = mciSendCommandA(
            g_waveOpenParams_0040d110.device_id,
            0x0803,
            0x3202,
            &g_waveOpenParams_0040d110);
        if (open_error == 0) {
            g_waveAudioDisabled_0040d110 = 0;
        } else {
            g_waveAudioDisabled_0040d110 = 1;
        }
    } else {
        g_waveAudioDisabled_0040d110 = 0;
    }

    if (open_error == 0x0108) {
        MessageBoxA(
            owner_window,
            g_outOfMemoryMessage_0040cd60,
            g_outOfMemoryTitle_0040cd60,
            0x30);
    }

    g_audioBusy_0040cd60 = 0;
    SetCursor(LoadCursorA(0, (const char*)0x7f00));
}

#pragma optimize("", on)
