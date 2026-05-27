// Reconstructed OTWIN32 audio helpers.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfortyseventh_audio_labeled_decompile.c
// - tools/ghidra/otwin32/output/onehundredfortyseventh_audio_neighborhood.txt
//
// Status:
// - This file records recovered control flow and API usage.
// - It is not compiled yet; Win32 types/globals are represented by their
//   recovered names until the original program-state structures are typed.

namespace otwin::reconstructed::audio {

// 0040ccf0
//
// Stops and closes the active MCI sequencer device used for MIDI playback.
// Recovered globals:
// - DAT_0043b4cc: MIDI MCI device id.
// - DAT_0043b4b0: MIDI playback-active flag.
// - DAT_0043b514: status result populated by MCI_STATUS.
//
// Original sequence:
// 1. Clear playback-active flag.
// 2. Query MCI_STATUS item 7 on the sequencer device.
// 3. If status succeeds and the device reports non-zero state, send MCI_CLOSE.
// 4. Clear the stored device id in every path.
void OtCloseMidiAudioDevice()
{
    // DAT_0043b4b0 = 0;
    // DAT_0043b514 = 0;
    // if (mciSendCommandA(DAT_0043b4cc, MCI_STATUS, MCI_STATUS_ITEM, &DAT_0043b510) == 0 &&
    //     DAT_0043b514 != 0) {
    //     mciSendCommandA(DAT_0043b4cc, MCI_CLOSE, MCI_WAIT, &DAT_0043b524);
    // }
    // DAT_0043b4cc = 0;
}

// 0040cd60
//
// Opens a disk MIDI file with MCI's sequencer device. The caller passes a
// filename relative to DAT_0043b528, the recovered game audio directory.
// This path is used as the fallback when wave-audio support is unavailable.
//
// 2026-05-25 WIP note: `OtOpenMidiAudioFile_0000cd60_RealCpp` built with
// legacy MSVC is within two non-relocation bytes of mask-only closure. The
// residual bytes are the first root-path copy count register:
//   - offset 0x6a: candidate `8B D1` vs original `8B C1`
//   - offset 0x77: candidate `8B CA` vs original `8B C8`
// All remaining 107 diffs in that build are absolute data/IAT operands.
// Chaining `strcpy`/`strcat` and assigning the `strcpy` return did not change
// this register choice; spelling the first copy with `strlen`/`memcpy`
// regressed the surrounding string-copy schedule.
//
// Important constants observed in the decompile:
// - MCI_OPEN = 0x0803
// - MCI_OPEN_TYPE | MCI_OPEN_ELEMENT | MCI_WAIT = 0x3202
// - device type = 0x20b, which is MCI_DEVTYPE_SEQUENCER
// - MCIERR_OUT_OF_MEMORY = 0x108
void OtOpenMidiAudioFile(/* HWND owner_window, const char* filename */)
{
    // DAT_00439100 = 1;                 // busy/loading flag
    // SetCursor(LoadCursorA(nullptr, IDC_WAIT));
    // DAT_0043b4b0 = 0;                 // not playing
    // DAT_0043b4c8 = owner_window;
    //
    // char path[100] = {};
    // strcpy(path, DAT_0043b528);        // audio root
    // strcat(path, filename);
    //
    // DAT_0043b4d0 = MCI_DEVTYPE_SEQUENCER;
    // DAT_0043b4d4 = path;
    // const auto open_error = mciSendCommandA(0, MCI_OPEN, 0x3202, &DAT_0043b4c8);
    // DAT_0043b508 = (open_error == 0);
    //
    // if (open_error == MCIERR_OUT_OF_MEMORY) {
    //     MessageBoxA(owner_window, "...not enough memory...", "Out of Memory", MB_ICONEXCLAMATION);
    // }
    //
    // Query status after open. If MCI reports -1, leave playback available;
    // otherwise disable MIDI availability.
    // DAT_0043b518 = 0x4003;
    // if (mciSendCommandA(DAT_0043b4cc, MCI_STATUS, MCI_STATUS_ITEM, &DAT_0043b510) != 0 ||
    //     static_cast<int16_t>(DAT_0043b514) != -1) {
    //     DAT_0043b508 = 0;
    // }
    //
    // DAT_00439100 = 0;
    // SetCursor(LoadCursorA(nullptr, IDC_ARROW));
}

// 0040ced0
//
// Starts MIDI sequencer playback. Passing -1 plays without resetting the start
// position; other values reset the start field to zero and use notify-style
// playback flags.
void OtPlayMidiAudio(/* int play_mode */)
{
    // DAT_0043b4b0 = 0;
    // if (DAT_0043b508 == 0) return;
    // if (!IsWindow(DAT_0043b4c8)) {
    //     DAT_0043b4cc = 0;
    //     return;
    // }
    //
    // DAT_0043b518 = 7;
    // if (mciSendCommandA(DAT_0043b4cc, MCI_STATUS, MCI_STATUS_ITEM, &DAT_0043b510) != 0) {
    //     DAT_0043b4cc = 0;
    //     return;
    // }
    //
    // DWORD_PTR play_flags;
    // if (play_mode == -1) {
    //     play_flags = MCI_NOTIFY;
    // } else {
    //     DAT_0043b4bc = 0;
    //     play_flags = MCI_NOTIFY | MCI_FROM;
    // }
    //
    // const auto error = mciSendCommandA(DAT_0043b4cc, MCI_PLAY, play_flags, &DAT_0043b4b8);
    // if (error == 0) {
    //     do {
    //         DAT_0043b518 = 4;
    //         mciSendCommandA(DAT_0043b4cc, MCI_STATUS, MCI_STATUS_ITEM, &DAT_0043b510);
    //     } while (DAT_0043b514 == 0x20c);
    //     DAT_0043b4b0 = 1;
    //     return;
    // }
    //
    // mciGetErrorStringA(error, buffer, sizeof(buffer));
    // MessageBoxA(nullptr, buffer_or_unknown_error, "Midi Error", 0);
}

// 0040d010
//
// Stops the active MIDI sequencer device if the owning window still exists.
void OtStopMidiAudio()
{
    // if (DAT_0043b508 == 0) return;
    // if (!IsWindow(DAT_0043b4c8)) {
    //     DAT_0043b4cc = 0;
    //     DAT_0043b4b0 = 0;
    //     return;
    // }
    //
    // DAT_0043b518 = 7;
    // if (mciSendCommandA(DAT_0043b4cc, MCI_STATUS, MCI_STATUS_ITEM, &DAT_0043b510) != 0) {
    //     DAT_0043b4cc = 0;
    //     DAT_0043b4b0 = 0;
    //     return;
    // }
    //
    // if (mciSendCommandA(DAT_0043b4cc, MCI_STOP, MCI_WAIT, &DAT_0043b524) != 0) {
    //     DAT_0043b4b0 = 0;
    // }
}

// 0040d0a0
//
// Stops and closes the active MCI wave-audio device.
// This is distinct from OtStopWaveAudio: the close helper destroys the device
// handle, while Stop preserves it for possible reuse.
void OtCloseWaveAudioDevice()
{
    // DAT_0043b598 = 0;
    // if (DAT_0043b4f4 != 0) {
    //     DAT_0043b584 = 0;
    //     if (mciSendCommandA(DAT_0043b4f4, MCI_STATUS, MCI_STATUS_ITEM, &DAT_0043b580) == 0 &&
    //         DAT_0043b584 != 0) {
    //         mciSendCommandA(DAT_0043b4f4, MCI_CLOSE, MCI_WAIT, &DAT_0043b590);
    //     }
    //     DAT_0043b4f4 = 0;
    // }
}

// 0040d110
//
// Opens a logical .wav clip. The logical name is copied to a small temporary
// buffer, then the final path is built from:
//
//     DAT_0043b528 + logical_basename + ".S"
//
// If opening the stereo `.S` file fails, the function closes any partial device
// and retries:
//
//     DAT_0043b528 + logical_basename + ".M"
//
// Both `.S` and `.M` files are ordinary RIFF/WAVE files despite the extension.
//
// 2026-05-25 WIP note: `OtOpenWaveAudioFile_0000d110_RealCpp` now exists as a
// readable no-ASM candidate in `src/otwin/audio/audio_device_management.cpp`.
// It compiles under legacy MSVC but is not a close source-shape match yet:
// measured `669/712` residual. The hard blocker is broader than relocations;
// the original interleaves extension stripping, stale-device close, repeated
// root/name/suffix string-copy intrinsics, stereo probe playback, and mono
// fallback in one VC4 schedule. The current readable spelling preserves that
// behavior but needs stack/register scheduling work before mask analysis is
// useful.
void OtOpenWaveAudioFile(/* HWND owner_window, const char* logical_wav_name */)
{
    // if (DAT_00439898 == 1) return;     // wave disabled after previous hard failure
    //
    // DAT_00439100 = 1;
    // SetCursor(LoadCursorA(nullptr, IDC_WAIT));
    //
    // char logical_name[20];
    // strcpy(logical_name, logical_wav_name);
    // strip_original_extension(logical_name);
    //
    // close stale wave device if status says one is active.
    //
    // char path[100] = {};
    // strcpy(path, DAT_0043b528);
    // strcat(path, logical_name);
    // strcat(path, ".S");
    // if (!OpenWaveDevice(path)) {
    //     OtCloseWaveAudioDevice();
    //     strcpy(path, DAT_0043b528);
    //     strcat(path, logical_name);
    //     strcat(path, ".M");
    //     if (!OpenWaveDevice(path)) {
    //         DAT_00439898 = 1;
    //     }
    // }
    //
    // if (last_error == MCIERR_OUT_OF_MEMORY) {
    //     MessageBoxA(owner_window, "...not enough memory...", "Out of Memory", MB_ICONEXCLAMATION);
    // }
    //
    // DAT_00439100 = 0;
    // SetCursor(LoadCursorA(nullptr, IDC_ARROW));
}

// 0040d3e0
//
// Starts playback on the currently opened wave-audio device.
void OtPlayWaveAudio()
{
    // if (DAT_00439898 == 1) return;
    //
    // DAT_0043b598 = 0;
    // if (!IsWindow(DAT_0043b4f0)) {
    //     DAT_0043b4f4 = 0;
    //     return;
    // }
    //
    // DAT_0043b588 = 7;
    // if (mciSendCommandA(DAT_0043b4f4, MCI_STATUS, MCI_STATUS_ITEM, &DAT_0043b580) != 0) {
    //     DAT_0043b4f4 = 0;
    //     return;
    // }
    //
    // DAT_0043b4e4 = 0;
    // if (mciSendCommandA(DAT_0043b4f4, MCI_PLAY, MCI_NOTIFY | MCI_FROM, &DAT_0043b4e0) == 0) {
    //     DAT_0043b598 = 1;
    // }
}

// 0040d480
//
// Stops wave playback while preserving the MCI device handle.
void OtStopWaveAudio()
{
    // if (!IsWindow(DAT_0043b4f0)) return;
    //
    // DAT_0043b588 = 7;
    // if (mciSendCommandA(DAT_0043b4f4, MCI_STATUS, MCI_STATUS_ITEM, &DAT_0043b580) != 0) {
    //     DAT_0043b4f4 = 0;
    //     return;
    // }
    //
    // if (mciSendCommandA(DAT_0043b4f4, MCI_STOP, MCI_WAIT, &DAT_0043b590) == 0) {
    //     DAT_0043b598 = 1;
    // }
}

// 00405e00
//
// Plays the current route/location audio cue. The route descriptor pointer at
// DAT_0043a094 holds the route id at word 0; the clip string id is:
//
//     route_id * 0x10 + 0xd1
//
// If wave support is enabled, that logical name is passed to
// OtOpenWaveAudioFile. Otherwise, the function rewrites the loaded name to end
// in `.mid` and opens the MIDI sequencer fallback.
void OtPlayCurrentRouteAudioCue(/* HWND owner_window */)
{
    // if (DAT_004390ec == 0) return;     // global audio disabled
    //
    // char clip_name[20] = {};
    // LoadStringA(DAT_004390ac, (*DAT_0043a094 * 0x10) + 0xd1, clip_name, sizeof(clip_name) - 1);
    //
    // if (DAT_00439108 != 0) {
    //     OtStopMidiAudio();
    //     OtOpenWaveAudioFile(owner_window, clip_name);
    //     OtPlayWaveAudio();
    //     return;
    // }
    //
    // OtCloseMidiAudioDevice();
    // strip_extension(clip_name);
    // strcat(clip_name, ".mid");
    // OtOpenMidiAudioFile(owner_window, clip_name);
    // OtPlayMidiAudio(0);
}

}  // namespace otwin::reconstructed::audio
