// Readable C++ probes for switchD_0042e0aa::caseD_3b9 at RVA 0x2e9a8.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int g_trailGameMidiDevice_0042e9a8;
extern "C" volatile int g_trailGameWaveAudioEnabled_0042e9a8;
extern "C" volatile int g_trailGameMidiPlaying_0042e9a8;
extern "C" volatile int g_trailGameAudioEnabled_0042e9a8;

extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_0042e9a8();
extern "C" void __cdecl OtPlayMidiAudioDependency_0042e9a8(int);

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)

extern "C" int __cdecl OtSwitchCaseFragment_0042e9a8_ExtraWip(
    int hwnd,
    unsigned int message,
    unsigned int notify_code,
    int notify_device)
{
    if (message == 0x3b9) {
        if (notify_code == 1 &&
            g_trailGameMidiDevice_0042e9a8 == notify_device &&
            g_trailGameWaveAudioEnabled_0042e9a8 != 0 &&
            g_trailGameMidiPlaying_0042e9a8 != 0 &&
            g_trailGameAudioEnabled_0042e9a8 != 0) {
            OtCloseWaveAudioDeviceDependency_0042e9a8();
            OtPlayMidiAudioDependency_0042e9a8(0);
        }
        return 1;
    }

    return hwnd != 0 ? 1 : 0;
}

extern "C" int __cdecl OtSwitchCaseFragment_0042e9a8_ArgOnlyWip(
    int unused_a,
    int unused_b,
    unsigned int notify_code,
    int notify_device)
{
    if (notify_code == 1 &&
        g_trailGameMidiDevice_0042e9a8 == notify_device &&
        g_trailGameWaveAudioEnabled_0042e9a8 != 0 &&
        g_trailGameMidiPlaying_0042e9a8 != 0 &&
        g_trailGameAudioEnabled_0042e9a8 != 0) {
        OtCloseWaveAudioDeviceDependency_0042e9a8();
        OtPlayMidiAudioDependency_0042e9a8(0);
    }

    return 1 + ((unused_a + unused_b) & 0);
}

extern "C" int __cdecl OtSwitchCaseFragment_0042e9a8_NestedWip(
    int unused_a,
    int unused_b,
    unsigned int notify_code,
    int notify_device)
{
    if (notify_code == 1) {
        if (g_trailGameMidiDevice_0042e9a8 == notify_device) {
            if (g_trailGameWaveAudioEnabled_0042e9a8 != 0) {
                if (g_trailGameMidiPlaying_0042e9a8 != 0) {
                    if (g_trailGameAudioEnabled_0042e9a8 != 0) {
                        OtCloseWaveAudioDeviceDependency_0042e9a8();
                        OtPlayMidiAudioDependency_0042e9a8(0);
                    }
                }
            }
        }
    }

    return 1 + ((unused_a + unused_b) & 0);
}

extern "C" int __cdecl OtSwitchCaseFragment_0042e9a8_RegisterWip(
    int unused_a,
    int unused_b,
    unsigned int notify_code,
    int notify_device)
{
    register int device = notify_device;

    if (notify_code == 1 &&
        g_trailGameMidiDevice_0042e9a8 == device &&
        g_trailGameWaveAudioEnabled_0042e9a8 != 0 &&
        g_trailGameMidiPlaying_0042e9a8 != 0 &&
        g_trailGameAudioEnabled_0042e9a8 != 0) {
        OtCloseWaveAudioDeviceDependency_0042e9a8();
        OtPlayMidiAudioDependency_0042e9a8(0);
    }

    return 1 + ((unused_a + unused_b + device) & 0);
}

#pragma optimize("", on)
