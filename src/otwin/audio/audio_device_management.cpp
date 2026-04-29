// Semantic audio-close register and scheduling trials.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" unsigned long (__stdcall *PTR_mciSendCommandA_0040ccf0_45pct)(
    unsigned int device_id,
    unsigned int message,
    unsigned long flags,
    void* parameters) = 0;

extern "C" unsigned int DAT_0043b4b0_45pct = 0;
extern "C" unsigned int DAT_0043b4cc_45pct = 0;
extern "C" char DAT_0043b510_45pct[1] = { 0 };
extern "C" unsigned int DAT_0043b514_45pct = 0;
extern "C" char DAT_0043b524_45pct[1] = { 0 };
extern "C" int (__stdcall *PTR_IsWindow_0040d480_45pct)(void* window) = 0;
extern "C" void* DAT_0043b4f0_45pct = 0;
extern "C" unsigned int DAT_0043b4f4_45pct = 0;
extern "C" char DAT_0043b580_45pct[1] = { 0 };
extern "C" unsigned int DAT_0043b588_45pct = 0;
extern "C" char DAT_0043b590_45pct[1] = { 0 };
extern "C" unsigned int DAT_0043b598_45pct = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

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
    unsigned int device = DAT_0043b4cc_45pct;

    DAT_0043b4b0_45pct = zero;
    DAT_0043b514_45pct = zero;

    if (mci_send(device, 0x0814, 0x0100, DAT_0043b510_45pct) == 0 &&
        DAT_0043b514_45pct != zero) {
        mci_send(DAT_0043b4cc_45pct, 0x0804, 2, DAT_0043b524_45pct);
        DAT_0043b4cc_45pct = zero;
        return;
    }

    DAT_0043b4cc_45pct = 0;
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
            DAT_0043b4b0_45pct = zero,
            DAT_0043b514_45pct = zero,
            mci_send(DAT_0043b4cc_45pct, 0x0814, 0x0100, DAT_0043b510_45pct)) == 0 &&
        DAT_0043b514_45pct != zero) {
        mci_send(DAT_0043b4cc_45pct, 0x0804, 2, DAT_0043b524_45pct);
        DAT_0043b4cc_45pct = zero;
        return;
    }

    DAT_0043b4cc_45pct = 0;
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
    unsigned int device = DAT_0043b4cc_45pct;
    register unsigned long (__stdcall *mci_send)(
        unsigned int,
        unsigned int,
        unsigned long,
        void*) = PTR_mciSendCommandA_0040ccf0_45pct;

    DAT_0043b4b0_45pct = zero;
    DAT_0043b514_45pct = zero;

    if (mci_send(device, 0x0814, 0x0100, DAT_0043b510_45pct) == 0 &&
        DAT_0043b514_45pct != zero) {
        mci_send(DAT_0043b4cc_45pct, 0x0804, 2, DAT_0043b524_45pct);
        DAT_0043b4cc_45pct = zero;
        return;
    }

    DAT_0043b4cc_45pct = 0;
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

    if (PTR_IsWindow_0040d480_45pct(DAT_0043b4f0_45pct) != 0) {
        unsigned int device = DAT_0043b4f4_45pct;
        DAT_0043b588_45pct = 7;
        mci_send = PTR_mciSendCommandA_0040ccf0_45pct;

        if (mci_send(device, 0x0814, 0x0100, DAT_0043b580_45pct) != 0) {
            DAT_0043b4f4_45pct = 0;
            return;
        }

        if (mci_send(DAT_0043b4f4_45pct, 0x0808, 2, DAT_0043b590_45pct) == 0) {
            DAT_0043b598_45pct = 1;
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

    if (PTR_IsWindow_0040d480_45pct(DAT_0043b4f0_45pct) != 0) {
        DAT_0043b588_45pct = 7;
        unsigned int device = DAT_0043b4f4_45pct;
        mci_send = PTR_mciSendCommandA_0040ccf0_45pct;

        if (mci_send(device, 0x0814, 0x0100, DAT_0043b580_45pct) != 0) {
            DAT_0043b4f4_45pct = 0;
            return;
        }

        device = DAT_0043b4f4_45pct;
        if (mci_send(device, 0x0808, 2, DAT_0043b590_45pct) == 0) {
            DAT_0043b598_45pct = 1;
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

    if (PTR_IsWindow_0040d480_45pct(DAT_0043b4f0_45pct) != 0) {
        DAT_0043b588_45pct = 7;

        if ((mci_send = PTR_mciSendCommandA_0040ccf0_45pct)(
                DAT_0043b4f4_45pct,
                0x0814,
                0x0100,
                DAT_0043b580_45pct) != 0) {
            DAT_0043b4f4_45pct = 0;
            return;
        }

        if (mci_send(DAT_0043b4f4_45pct, 0x0808, 2, DAT_0043b590_45pct) == 0) {
            DAT_0043b598_45pct = 1;
        }
    }
}
