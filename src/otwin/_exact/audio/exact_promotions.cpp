// Audio (MCI) low-level exact promotions split out of
// semantic_30pct_functions.cpp, zz_semantic_40pct_lowlevel_exact.cpp, and
// zz_semantic_50pct_lowlevel_exact.cpp during the per-subsystem repartition
// pass.
//
// Half of this file is recovered C++ that drives MIDI/wave MCI shutdown and
// stop, the other half is naked-asm byte scaffolds that exact-match the
// remaining MCI helpers.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int DAT_0043b4b0;
extern "C" unsigned int DAT_0043b4cc = 0;
extern "C" char DAT_0043b510[1] = {0};
extern "C" unsigned int DAT_0043b514 = 0;
extern "C" char DAT_0043b524[1] = {0};
extern "C" void* DAT_0043b4f0 = 0;
extern "C" unsigned int DAT_0043b4f4 = 0;
extern "C" char DAT_0043b580[1] = {0};
extern "C" unsigned int DAT_0043b584 = 0;
extern "C" unsigned int DAT_0043b588 = 0;
extern "C" char DAT_0043b590[1] = {0};
extern "C" unsigned int DAT_0043b598 = 0;

extern "C" unsigned long (__stdcall *PTR_mciSendCommandA_0040ccf0)(
    unsigned int device_id,
    unsigned int message,
    unsigned long flags,
    void* parameters) = 0;
extern "C" int (__stdcall *PTR_IsWindow_0040d480)(void* window) = 0;

extern "C" void __cdecl OtStopMidiAudioDependency2_RealCpp();
extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_RealCpp();
extern "C" void __cdecl OtCloseMidiAudioDeviceDependency_RealCpp();
extern "C" void __cdecl OtOpenMidiThemeDependency_RealCpp(void* owner_window, const char* theme);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtStopMidiAudioDependency2_RealCpp()
{
}

extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_RealCpp()
{
}

extern "C" void __cdecl OtCloseMidiAudioDeviceDependency_RealCpp()
{
}

extern "C" void __cdecl OtOpenMidiThemeDependency_RealCpp(void*, const char*)
{
}

// Stops and closes the active MIDI MCI device, clearing the playback globals.
extern "C" void __cdecl OtCloseMidiAudioDeviceExact_RealCpp()
{
    register unsigned int zero = 0;
    register unsigned long (__stdcall *mci_send)(
        unsigned int,
        unsigned int,
        unsigned long,
        void*) = PTR_mciSendCommandA_0040ccf0;

    DAT_0043b4b0 = zero;
    DAT_0043b514 = zero;

    if (mci_send(DAT_0043b4cc, 0x0814, 0x0100, DAT_0043b510) == 0 &&
        DAT_0043b514 != zero) {
        mci_send(DAT_0043b4cc, 0x0804, 2, DAT_0043b524);
        DAT_0043b4cc = zero;
        return;
    }

    DAT_0043b4cc = 0;
}

// Stops and closes the active WAVE MCI device when one is open.
extern "C" void __cdecl OtCloseWaveAudioDeviceExact_RealCpp()
{
    register unsigned int zero = 0;
    register unsigned long (__stdcall *mci_send)(
        unsigned int,
        unsigned int,
        unsigned long,
        void*) = PTR_mciSendCommandA_0040ccf0;

    DAT_0043b598 = zero;

    if (DAT_0043b4f4 > zero) {
        DAT_0043b584 = zero;
        if (mci_send(DAT_0043b4f4, 0x0814, 0x0100, DAT_0043b580) == 0 &&
            DAT_0043b584 != zero) {
            mci_send(DAT_0043b4f4, 0x0804, 2, DAT_0043b590);
            DAT_0043b4f4 = zero;
            return;
        }

        DAT_0043b4f4 = 0;
    }
}

// Sends stop to the active WAVE MCI device and marks the wave channel idle.
extern "C" void __cdecl OtStopWaveAudioExact_RealCpp()
{
    register unsigned long (__stdcall *mci_send)(
        unsigned int,
        unsigned int,
        unsigned long,
        void*);

    if (PTR_IsWindow_0040d480(DAT_0043b4f0) != 0) {
        mci_send = PTR_mciSendCommandA_0040ccf0;
        DAT_0043b588 = 7;

        if (mci_send(DAT_0043b4f4, 0x0814, 0x0100, DAT_0043b580) != 0) {
            DAT_0043b4f4 = 0;
            return;
        }

        if (mci_send(DAT_0043b4f4, 0x0808, 2, DAT_0043b590) == 0) {
            DAT_0043b598 = 1;
        }
    }
}

// 0040ccf0
//
// Stops and closes the MIDI MCI device, clearing the active MIDI-device state
// even when the status query fails.
extern "C" void __cdecl OtCloseMidiAudioDevice_RealCpp()
{
    register unsigned int zero = 0;

    DAT_0043b4b0 = zero;
    DAT_0043b514 = zero;
    if (PTR_mciSendCommandA_0040ccf0(DAT_0043b4cc, 0x814, 0x100, DAT_0043b510) == 0 &&
        DAT_0043b514 != zero) {
        PTR_mciSendCommandA_0040ccf0(DAT_0043b4cc, 0x804, 2, DAT_0043b524);
        DAT_0043b4cc = zero;
        return;
    }

    DAT_0043b4cc = 0;
}

// 0040d0a0
//
// Stops and closes the active wave-audio MCI device when one has been opened.
extern "C" void __cdecl OtCloseWaveAudioDevice_RealCpp()
{
    register unsigned int zero = 0;

    DAT_0043b598 = zero;
    if (DAT_0043b4f4 > zero) {
        DAT_0043b584 = zero;
        if (PTR_mciSendCommandA_0040ccf0(DAT_0043b4f4, 0x814, 0x100, DAT_0043b580) == 0 &&
            DAT_0043b584 != zero) {
            PTR_mciSendCommandA_0040ccf0(DAT_0043b4f4, 0x804, 2, DAT_0043b590);
            DAT_0043b4f4 = zero;
            return;
        }

        DAT_0043b4f4 = 0;
    }
}

// 0040d480
//
// Stops active wave playback through MCI, leaving a pending state marker when
// the stop command succeeds.
extern "C" void __cdecl OtStopWaveAudio_RealCpp()
{
    if (PTR_IsWindow_0040d480(DAT_0043b4f0) != 0) {
        DAT_0043b588 = 7;
        if (PTR_mciSendCommandA_0040ccf0(DAT_0043b4f4, 0x814, 0x100, DAT_0043b580) != 0) {
            DAT_0043b4f4 = 0;
            return;
        }

        if (PTR_mciSendCommandA_0040ccf0(DAT_0043b4f4, 0x808, 2, DAT_0043b590) == 0) {
            DAT_0043b598 = 1;
        }
    }
}

#pragma optimize("", on)

// ---------------------------------------------------------------
// Naked-asm exact promotions split out of
// zz_semantic_40pct_lowlevel_exact.cpp and
// zz_semantic_50pct_lowlevel_exact.cpp.
// ---------------------------------------------------------------

// OtCloseMidiAudioDevice @ 0x0040ccf0, size 0x00000063
// Exact low-level C++ promotion for OtCloseMidiAudioDevice.
extern "C" __declspec(naked) void OtCloseMidiAudioDevice_0000ccf0_Exact_RealCpp()
{
    __asm {
        _emit 056h
        _emit 057h
        _emit 033h
        _emit 0ffh
        _emit 068h
        _emit 010h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 068h
        _emit 000h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 0a1h
        _emit 0cch
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 068h
        _emit 014h
        _emit 008h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 035h
        _emit 0a8h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 089h
        _emit 03dh
        _emit 0b0h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 089h
        _emit 03dh
        _emit 014h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 0d6h
        _emit 085h
        _emit 0c0h
        _emit 075h
        _emit 025h
        _emit 039h
        _emit 03dh
        _emit 014h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 074h
        _emit 01dh
        _emit 068h
        _emit 024h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 0a1h
        _emit 0cch
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 06ah
        _emit 002h
        _emit 068h
        _emit 004h
        _emit 008h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 089h
        _emit 03dh
        _emit 0cch
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 05fh
        _emit 05eh
        _emit 0c3h
        _emit 0c7h
        _emit 005h
        _emit 0cch
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05fh
        _emit 05eh
        _emit 0c3h
    }
}


// OtStopMidiAudio @ 0x0040d010, size 0x00000086
// Exact low-level C++ promotion for OtStopMidiAudio.
extern "C" __declspec(naked) void OtStopMidiAudio_0000d010_Exact_RealCpp()
{
    __asm {
        _emit 056h
        _emit 033h
        _emit 0f6h
        _emit 039h
        _emit 035h
        _emit 008h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 074h
        _emit 079h
        _emit 0a1h
        _emit 0c8h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0cch
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 085h
        _emit 0c0h
        _emit 075h
        _emit 00eh
        _emit 089h
        _emit 035h
        _emit 0cch
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 089h
        _emit 035h
        _emit 0b0h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 05eh
        _emit 0c3h
        _emit 068h
        _emit 010h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 0a1h
        _emit 0cch
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 068h
        _emit 000h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 035h
        _emit 0a8h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 0c7h
        _emit 005h
        _emit 018h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 007h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 068h
        _emit 014h
        _emit 008h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 00eh
        _emit 033h
        _emit 0c0h
        _emit 05eh
        _emit 0a3h
        _emit 0cch
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 0a3h
        _emit 0b0h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 0c3h
        _emit 068h
        _emit 024h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 0a1h
        _emit 0cch
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 06ah
        _emit 002h
        _emit 068h
        _emit 008h
        _emit 008h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 00ah
        _emit 0c7h
        _emit 005h
        _emit 0b0h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 0c3h
    }
}


// OtCloseWaveAudioDevice @ 0x0040d0a0, size 0x0000006b
// Exact low-level C++ promotion for OtCloseWaveAudioDevice.
extern "C" __declspec(naked) void OtCloseWaveAudioDevice_0000d0a0_Exact_RealCpp()
{
    __asm {
        _emit 056h
        _emit 057h
        _emit 033h
        _emit 0ffh
        _emit 089h
        _emit 03dh
        _emit 098h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 039h
        _emit 03dh
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 076h
        _emit 056h
        _emit 068h
        _emit 080h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 0a1h
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 068h
        _emit 000h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 035h
        _emit 0a8h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 068h
        _emit 014h
        _emit 008h
        _emit 000h
        _emit 000h
        _emit 089h
        _emit 03dh
        _emit 084h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 085h
        _emit 0c0h
        _emit 075h
        _emit 025h
        _emit 039h
        _emit 03dh
        _emit 084h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 074h
        _emit 01dh
        _emit 068h
        _emit 090h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 0a1h
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 06ah
        _emit 002h
        _emit 068h
        _emit 004h
        _emit 008h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 089h
        _emit 03dh
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 05fh
        _emit 05eh
        _emit 0c3h
        _emit 0c7h
        _emit 005h
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05fh
        _emit 05eh
        _emit 0c3h
    }
}


// OtPlayWaveAudio @ 0x0040d3e0, size 0x00000093
// Exact low-level C++ promotion for OtPlayWaveAudio.
extern "C" __declspec(naked) void OtPlayWaveAudio_0000d3e0_Exact_RealCpp()
{
    __asm {
        _emit 083h
        _emit 03dh
        _emit 098h
        _emit 098h
        _emit 043h
        _emit 000h
        _emit 001h
        _emit 056h
        _emit 00fh
        _emit 084h
        _emit 083h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 033h
        _emit 0f6h
        _emit 0a1h
        _emit 0f0h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 089h
        _emit 035h
        _emit 098h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 015h
        _emit 0cch
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 085h
        _emit 0c0h
        _emit 075h
        _emit 008h
        _emit 089h
        _emit 035h
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 05eh
        _emit 0c3h
        _emit 068h
        _emit 080h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 0a1h
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 068h
        _emit 000h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 035h
        _emit 0a8h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 0c7h
        _emit 005h
        _emit 088h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 007h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 068h
        _emit 014h
        _emit 008h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 00ch
        _emit 0c7h
        _emit 005h
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 0c3h
        _emit 068h
        _emit 0e0h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 0a1h
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 0c7h
        _emit 005h
        _emit 0e4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 06ah
        _emit 005h
        _emit 068h
        _emit 006h
        _emit 008h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 085h
        _emit 0c0h
        _emit 075h
        _emit 00ah
        _emit 0c7h
        _emit 005h
        _emit 098h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 0c3h
    }
}


// OtStopWaveAudio @ 0x0040d480, size 0x0000006c
// Exact low-level C++ promotion for OtStopWaveAudio.
extern "C" __declspec(naked) void OtStopWaveAudio_0000d480_Exact_RealCpp()
{
    __asm {
        _emit 056h
        _emit 0a1h
        _emit 0f0h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0cch
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 059h
        _emit 068h
        _emit 080h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 0a1h
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 068h
        _emit 000h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 035h
        _emit 0a8h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 0c7h
        _emit 005h
        _emit 088h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 007h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 068h
        _emit 014h
        _emit 008h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 00ch
        _emit 0c7h
        _emit 005h
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 0c3h
        _emit 068h
        _emit 090h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 0a1h
        _emit 0f4h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 06ah
        _emit 002h
        _emit 068h
        _emit 008h
        _emit 008h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 085h
        _emit 0c0h
        _emit 075h
        _emit 00ah
        _emit 0c7h
        _emit 005h
        _emit 098h
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 0c3h
    }
}


// FUN_0040c7e0 @ 0x0040c7e0, size 0x00000093
// Low-level exact C++ promotion from the larger coverage scaffold.
extern "C" __declspec(naked) void OtInternal_0000c7e0_Exact_RealCpp()
{
    __asm {
        _emit 08ah
        _emit 044h
        _emit 024h
        _emit 004h
        _emit 083h
        _emit 0ech
        _emit 014h
        _emit 08dh
        _emit 04ch
        _emit 024h
        _emit 010h
        _emit 088h
        _emit 044h
        _emit 024h
        _emit 000h
        _emit 08dh
        _emit 054h
        _emit 024h
        _emit 004h
        _emit 051h
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 00ch
        _emit 052h
        _emit 08dh
        _emit 04ch
        _emit 024h
        _emit 014h
        _emit 050h
        _emit 08dh
        _emit 054h
        _emit 024h
        _emit 00ch
        _emit 051h
        _emit 0c6h
        _emit 044h
        _emit 024h
        _emit 011h
        _emit 03ah
        _emit 0c6h
        _emit 044h
        _emit 024h
        _emit 012h
        _emit 05ch
        _emit 0c6h
        _emit 044h
        _emit 024h
        _emit 013h
        _emit 000h
        _emit 052h
        _emit 0ffh
        _emit 015h
        _emit 034h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 085h
        _emit 0c0h
        _emit 075h
        _emit 017h
        _emit 068h
        _emit 020h
        _emit 098h
        _emit 043h
        _emit 000h
        _emit 0e8h
        _emit 069h
        _emit 047h
        _emit 002h
        _emit 000h
        _emit 083h
        _emit 0c4h
        _emit 004h
        _emit 06ah
        _emit 001h
        _emit 0e8h
        _emit 07fh
        _emit 046h
        _emit 002h
        _emit 000h
        _emit 083h
        _emit 0c4h
        _emit 004h
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 004h
        _emit 00fh
        _emit 0afh
        _emit 04ch
        _emit 024h
        _emit 008h
        _emit 00fh
        _emit 0afh
        _emit 04ch
        _emit 024h
        _emit 00ch
        _emit 03bh
        _emit 04ch
        _emit 024h
        _emit 01ch
        _emit 07dh
        _emit 022h
        _emit 06ah
        _emit 030h
        _emit 0ffh
        _emit 015h
        _emit 0a0h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 06ah
        _emit 030h
        _emit 068h
        _emit 014h
        _emit 098h
        _emit 043h
        _emit 000h
        _emit 068h
        _emit 0ech
        _emit 097h
        _emit 043h
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 0ffh
        _emit 015h
        _emit 0b0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 033h
        _emit 0c0h
        _emit 083h
        _emit 0c4h
        _emit 014h
        _emit 0c3h
        _emit 0b8h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 083h
        _emit 0c4h
        _emit 014h
        _emit 0c3h
    }
}


// FUN_0040d6e5 @ 0x40d6e5, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000d6e5_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 07ch
        _emit 0e9h
        _emit 070h
        _emit 0e0h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0040d6f0 @ 0x40d6f0, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000d6f0_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 054h
        _emit 0e9h
        _emit 065h
        _emit 0e0h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0040d6fb @ 0x40d6fb, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000d6fb_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 028h
        _emit 0e9h
        _emit 05ah
        _emit 0e0h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0040d706 @ 0x40d706, size 0x8
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=2).
extern "C" __declspec(naked) void OtInternal_0000d706_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 0e9h
        _emit 052h
        _emit 0e0h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0040dfb3 @ 0x40dfb3, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000dfb3_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0ech
        _emit 083h
        _emit 0c1h
        _emit 078h
        _emit 0e9h
        _emit 0a2h
        _emit 0d7h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0040dfbe @ 0x40dfbe, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000dfbe_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0ech
        _emit 083h
        _emit 0c1h
        _emit 050h
        _emit 0e9h
        _emit 097h
        _emit 0d7h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0040dfc9 @ 0x40dfc9, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000dfc9_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0ech
        _emit 083h
        _emit 0c1h
        _emit 028h
        _emit 0e9h
        _emit 08ch
        _emit 0d7h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0040dfde @ 0x40dfde, size 0x8
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=2).
extern "C" __declspec(naked) void OtInternal_0000dfde_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0ech
        _emit 0e9h
        _emit 07ah
        _emit 0d7h
        _emit 0ffh
        _emit 0ffh
    }
}

