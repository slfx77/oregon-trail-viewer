// Semantic audio-close register and scheduling trials.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include "audio_runtime.h"

extern "C" OtMciSendCommandProc PTR_mciSendCommandA_0040ccf0_45pct = 0;

extern "C" unsigned int g_midiPlaybackActive_45pct = 0;
extern "C" unsigned int g_midiPlaybackAvailable_45pct = 0;
extern "C" void* g_midiAudioOwnerWindow_45pct = 0;
extern "C" unsigned int g_midiDeviceId_45pct = 0;
extern "C" char g_midiStatusParams_45pct[1] = { 0 };
extern "C" unsigned int g_midiStatusResult_45pct = 0;
extern "C" unsigned int g_midiStatusItem_45pct = 0;
extern "C" char g_midiCloseParams_45pct[1] = { 0 };
extern "C" int (__stdcall *PTR_IsWindow_0040d480_45pct)(void* window) = 0;
extern "C" unsigned int g_waveAudioDisabled_45pct = 0;
extern "C" void* g_waveAudioOwnerWindow_45pct = 0;
extern "C" unsigned int g_wavePlayFrom_45pct = 0;
extern "C" char g_wavePlayParams_45pct[1] = { 0 };
extern "C" unsigned int g_waveDeviceId_45pct = 0;
extern "C" char g_waveStatusParams_45pct[1] = { 0 };
extern "C" unsigned int g_waveStatusResult_45pct = 0;
extern "C" unsigned int g_waveStatusItem_45pct = 0;
extern "C" char g_waveCommandParams_45pct[1] = { 0 };
extern "C" unsigned int g_wavePlaybackActive_45pct = 0;

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "user32.lib")

#pragma optimize("s", off)
#pragma optimize("t", on)

/**
 * Purpose: close the active wave MCI device after confirming it is still in a
 * closeable state, then clear the stored device id.
 *
 * Parameters: none.
 */
extern "C" void __cdecl OtCloseWaveAudioDevice_0040d0a0_RealCpp()
{
    register unsigned int zero = 0;
    volatile unsigned int* device_check = &g_waveDeviceId_45pct;

    g_wavePlaybackActive_45pct = zero;

    if (*device_check > zero) {
        g_waveStatusResult_45pct = zero;

        if (mciSendCommandA(
                g_waveDeviceId_45pct,
                0x0814,
                0x0100,
                g_waveStatusParams_45pct) == 0 &&
            g_waveStatusResult_45pct != zero) {
            mciSendCommandA(g_waveDeviceId_45pct, 0x0804, 2, g_waveCommandParams_45pct);
            g_waveDeviceId_45pct = zero;
            return;
        }

        g_waveDeviceId_45pct = 0;
    }
}

/**
 * Purpose: stop and close the active MIDI MCI device, then clear the active
 * device identifier regardless of whether the status query succeeds.
 *
 * Parameters: none.
 */
extern "C" void __cdecl OtCloseMidiAudioDeviceAlt1_0040ccf0_45pct()
{
    register unsigned int zero = 0;
    register unsigned long (__stdcall *mci_send)(
        unsigned int,
        unsigned int,
        unsigned long,
        void*) = PTR_mciSendCommandA_0040ccf0_45pct;
    unsigned int device = g_midiDeviceId_45pct;

    g_midiPlaybackActive_45pct = zero;
    g_midiStatusResult_45pct = zero;

    if (mci_send(device, 0x0814, 0x0100, g_midiStatusParams_45pct) == 0 &&
        g_midiStatusResult_45pct != zero) {
        mci_send(g_midiDeviceId_45pct, 0x0804, 2, g_midiCloseParams_45pct);
        g_midiDeviceId_45pct = zero;
        return;
    }

    g_midiDeviceId_45pct = 0;
}

/**
 * Purpose: stop and close the active MIDI MCI device, then clear the active
 * device identifier regardless of whether the status query succeeds.
 *
 * Parameters: none.
 */
extern "C" void __cdecl OtCloseMidiAudioDeviceAlt2_0040ccf0_45pct()
{
    register unsigned int zero = 0;
    register unsigned long (__stdcall *mci_send)(
        unsigned int,
        unsigned int,
        unsigned long,
        void*) = PTR_mciSendCommandA_0040ccf0_45pct;

    if ((
            g_midiPlaybackActive_45pct = zero,
            g_midiStatusResult_45pct = zero,
            mci_send(g_midiDeviceId_45pct, 0x0814, 0x0100, g_midiStatusParams_45pct)) == 0 &&
        g_midiStatusResult_45pct != zero) {
        mci_send(g_midiDeviceId_45pct, 0x0804, 2, g_midiCloseParams_45pct);
        g_midiDeviceId_45pct = zero;
        return;
    }

    g_midiDeviceId_45pct = 0;
}

/**
 * Purpose: stop and close the active MIDI MCI device, then clear the active
 * device identifier regardless of whether the status query succeeds.
 *
 * Parameters: none.
 */
extern "C" void __cdecl OtCloseMidiAudioDeviceAlt3_0040ccf0_45pct()
{
    register unsigned int zero = 0;
    unsigned int device = g_midiDeviceId_45pct;
    register unsigned long (__stdcall *mci_send)(
        unsigned int,
        unsigned int,
        unsigned long,
        void*) = PTR_mciSendCommandA_0040ccf0_45pct;

    g_midiPlaybackActive_45pct = zero;
    g_midiStatusResult_45pct = zero;

    if (mci_send(device, 0x0814, 0x0100, g_midiStatusParams_45pct) == 0 &&
        g_midiStatusResult_45pct != zero) {
        mci_send(g_midiDeviceId_45pct, 0x0804, 2, g_midiCloseParams_45pct);
        g_midiDeviceId_45pct = zero;
        return;
    }

    g_midiDeviceId_45pct = 0;
}

extern "C" void __cdecl OtCloseMidiAudioDeviceAlt4_0040ccf0_45pct()
{
    register unsigned int zero = 0;
    unsigned int device = g_midiDeviceId_45pct;

    g_midiPlaybackActive_45pct = zero;
    g_midiStatusResult_45pct = zero;

    if (mciSendCommandA(device, 0x0814, 0x0100, g_midiStatusParams_45pct) == 0 &&
        g_midiStatusResult_45pct != zero) {
        mciSendCommandA(g_midiDeviceId_45pct, 0x0804, 2, g_midiCloseParams_45pct);
        g_midiDeviceId_45pct = zero;
        return;
    }

    g_midiDeviceId_45pct = 0;
}

extern "C" void __cdecl OtCloseMidiAudioDeviceAlt5NoAsm_0040ccf0_RealCpp()
{
    register unsigned int zero = 0;

    g_midiPlaybackActive_45pct = zero;
    g_midiStatusResult_45pct = zero;

    if (mciSendCommandA(
            g_midiDeviceId_45pct,
            0x0814,
            0x0100,
            g_midiStatusParams_45pct) == 0 &&
        g_midiStatusResult_45pct != zero) {
        mciSendCommandA(g_midiDeviceId_45pct, 0x0804, 2, g_midiCloseParams_45pct);
        g_midiDeviceId_45pct = zero;
        return;
    }

    g_midiDeviceId_45pct = 0;
}

extern "C" void __cdecl OtCloseMidiAudioDeviceAlt7NoAsm_0040ccf0_RealCpp()
{
    register unsigned int zero = 0;
    volatile unsigned int* status_result = &g_midiStatusResult_45pct;

    g_midiPlaybackActive_45pct = zero;
    *status_result = zero;

    if (mciSendCommandA(
            g_midiDeviceId_45pct,
            0x0814,
            0x0100,
            g_midiStatusParams_45pct) == 0 &&
        *status_result != zero) {
        mciSendCommandA(g_midiDeviceId_45pct, 0x0804, 2, g_midiCloseParams_45pct);
        g_midiDeviceId_45pct = zero;
        return;
    }

    g_midiDeviceId_45pct = 0;
}

extern "C" void __cdecl OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp()
{
    register unsigned int zero = 0;

    g_midiPlaybackActive_45pct = zero;
    g_midiStatusResult_45pct = zero;

    if (mciSendCommandA(
            g_midiDeviceId_45pct,
            0x0814,
            0x0100,
            g_midiStatusParams_45pct) == 0 &&
        g_midiStatusResult_45pct != zero) {
        mciSendCommandA(g_midiDeviceId_45pct, 0x0804, 2, g_midiCloseParams_45pct);
        g_midiDeviceId_45pct = zero;
        return;
    }

    g_midiDeviceId_45pct = 0;
}

extern "C" void __cdecl OtStopMidiAudioDirectImport_0040d010_RealCpp()
{
    if (g_midiPlaybackAvailable_45pct == 0) {
        return;
    }

    if (IsWindow(g_midiAudioOwnerWindow_45pct) == 0) {
        g_midiDeviceId_45pct = 0;
        g_midiPlaybackActive_45pct = 0;
        return;
    }

    g_midiStatusItem_45pct = 7;
    if (mciSendCommandA(g_midiDeviceId_45pct, 0x0814, 0x0100, g_midiStatusParams_45pct) != 0) {
        g_midiDeviceId_45pct = 0;
        g_midiPlaybackActive_45pct = 0;
        return;
    }

    if (mciSendCommandA(g_midiDeviceId_45pct, 0x0808, 2, g_midiCloseParams_45pct) != 0) {
        g_midiPlaybackActive_45pct = 0;
    }
}

extern "C" void __cdecl OtPlayWaveAudioDirectImport_0040d3e0_RealCpp()
{
    if (g_waveAudioDisabled_45pct == 1) {
        return;
    }

    g_wavePlaybackActive_45pct = 0;

    if (IsWindow(g_waveAudioOwnerWindow_45pct) == 0) {
        g_waveDeviceId_45pct = 0;
        return;
    }

    g_waveStatusItem_45pct = 7;
    if (mciSendCommandA(g_waveDeviceId_45pct, 0x0814, 0x0100, g_waveStatusParams_45pct) != 0) {
        g_waveDeviceId_45pct = 0;
        return;
    }

    g_wavePlayFrom_45pct = 0;
    if (mciSendCommandA(g_waveDeviceId_45pct, 0x0806, 5, g_wavePlayParams_45pct) == 0) {
        g_wavePlaybackActive_45pct = 1;
    }
}

/**
 * Purpose: stop active wave playback through MCI and mark the wave channel as
 * having a pending stop when the command succeeds.
 *
 * Parameters: none.
 */
extern "C" void __cdecl OtStopWaveAudioAlt1_0040d480_45pct()
{
    register unsigned long (__stdcall *mci_send)(
        unsigned int,
        unsigned int,
        unsigned long,
        void*);

    if (PTR_IsWindow_0040d480_45pct(g_waveAudioOwnerWindow_45pct) != 0) {
        unsigned int device = g_waveDeviceId_45pct;
        g_waveStatusItem_45pct = 7;
        mci_send = PTR_mciSendCommandA_0040ccf0_45pct;

        if (mci_send(device, 0x0814, 0x0100, g_waveStatusParams_45pct) != 0) {
            g_waveDeviceId_45pct = 0;
            return;
        }

        if (mci_send(g_waveDeviceId_45pct, 0x0808, 2, g_waveCommandParams_45pct) == 0) {
            g_wavePlaybackActive_45pct = 1;
        }
    }
}

/**
 * Purpose: stop active wave playback through MCI and mark the wave channel as
 * having a pending stop when the command succeeds.
 *
 * Parameters: none.
 */
extern "C" void __cdecl OtStopWaveAudioAlt2_0040d480_45pct()
{
    register unsigned long (__stdcall *mci_send)(
        unsigned int,
        unsigned int,
        unsigned long,
        void*);

    if (PTR_IsWindow_0040d480_45pct(g_waveAudioOwnerWindow_45pct) != 0) {
        g_waveStatusItem_45pct = 7;
        unsigned int device = g_waveDeviceId_45pct;
        mci_send = PTR_mciSendCommandA_0040ccf0_45pct;

        if (mci_send(device, 0x0814, 0x0100, g_waveStatusParams_45pct) != 0) {
            g_waveDeviceId_45pct = 0;
            return;
        }

        device = g_waveDeviceId_45pct;
        if (mci_send(device, 0x0808, 2, g_waveCommandParams_45pct) == 0) {
            g_wavePlaybackActive_45pct = 1;
        }
    }
}

/**
 * Purpose: stop active wave playback through MCI and mark the wave channel as
 * having a pending stop when the command succeeds.
 *
 * Parameters: none.
 */
extern "C" void __cdecl OtStopWaveAudioAlt3_0040d480_45pct()
{
    register unsigned long (__stdcall *mci_send)(
        unsigned int,
        unsigned int,
        unsigned long,
        void*);

    if (PTR_IsWindow_0040d480_45pct(g_waveAudioOwnerWindow_45pct) != 0) {
        g_waveStatusItem_45pct = 7;

        if ((mci_send = PTR_mciSendCommandA_0040ccf0_45pct)(
                g_waveDeviceId_45pct,
                0x0814,
                0x0100,
                g_waveStatusParams_45pct) != 0) {
            g_waveDeviceId_45pct = 0;
            return;
        }

        if (mci_send(g_waveDeviceId_45pct, 0x0808, 2, g_waveCommandParams_45pct) == 0) {
            g_wavePlaybackActive_45pct = 1;
        }
    }
}

extern "C" void __cdecl OtStopWaveAudioDirectImport_0040d480_RealCpp()
{
    if (IsWindow(g_waveAudioOwnerWindow_45pct) != 0) {
        g_waveStatusItem_45pct = 7;

        if (mciSendCommandA(
                g_waveDeviceId_45pct,
                0x0814,
                0x0100,
                g_waveStatusParams_45pct) != 0) {
            g_waveDeviceId_45pct = 0;
            return;
        }

        if (mciSendCommandA(g_waveDeviceId_45pct, 0x0808, 2, g_waveCommandParams_45pct) == 0) {
            g_wavePlaybackActive_45pct = 1;
        }
    }
}
