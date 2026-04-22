// Reconstructed OTWIN32 application/audio entry points.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfortyninth_audio_entrypoints_labeled_decompile.c
// - tools/ghidra/otwin32/output/onehundredfortyeighth_audio_entrypoints_neighborhood.txt
//
// Status:
// - Source notes only. This file is not part of the build.

namespace otwin::reconstructed::app {

// 004044f0
//
// Runtime initialization for the main application object. This function is the
// bridge from app startup into resource loading, palette setup, audio startup,
// accelerator loading, and journey-runtime initialization.
void OtInitializeApplicationRuntime()
{
    // Initialize four embedded positioned-bitmap objects in the app object.
    // Set the virtual dispatch pointer to the active application handler table.
    //
    // DAT_00439100 = 1;
    // SetCursor(LoadCursorA(nullptr, IDC_WAIT));
    //
    // DAT_004390ac = LoadLibraryA("oregon32.dll");
    // FatalAppExitA(...) if the DLL or mandatory resource 0xc8 cannot be loaded.
    //
    // Resource 0xc8/type RT_RCDATA stores DAT_00439108, the recovered wave-audio
    // support flag. When zero, startup falls back to MIDI.
    //
    // Initialize global settings, windows, palette, brushes, and menus.
    // ShowWindow(main_window, DAT_004390b8);
    // LoadAcceleratorsA(DAT_004390a8, "OTHOTKEYS");
    //
    // if (DAT_004390ec != 0) {
    //     if (DAT_00439108 == 0) {
    //         OtOpenMidiAudioFile(main_window, "logo.mid");
    //         OtPlayMidiAudio(0);
    //     } else {
    //         OtOpenWaveAudioFile(main_window, "logo.wav");
    //         OtPlayWaveAudio();
    //     }
    // }
    //
    // OtInitializeJourneyRuntime();
}

// 00404dd0
//
// Handles the application menu command range around options/help/about:
// - 0x78 opens a configuration dialog
// - 0x79 toggles another persisted/menu option through FUN_00405770
// - 0x7a toggles sound through OtToggleSoundEnabled
// - 0x7b and 0x7c open auxiliary dialogs
// - 0x7d opens the About dialog
void OtHandleApplicationMenuCommand()
{
    // switch (command_id) {
    // case 0x78: DialogBoxParamA(..., 0xcb, ..., FUN_0040bb30, 0); break;
    // case 0x79: FUN_00405770(); break;
    // case 0x7a: OtToggleSoundEnabled(); break;
    // case 0x7b: DialogBoxParamA(..., 0xd2, ..., FUN_00430350, 0); break;
    // case 0x7c:
    //     DialogBoxParamA(..., 0xc9, ..., FUN_00401f00, 0);
    //     if (IsWindow(DAT_004390c8)) PostMessageA(DAT_004390c8, 0x46c, 0, 0);
    //     break;
    // case 0x7d: DialogBoxParamA(..., 0xca, ..., FUN_00402140, 0); break;
    // }
}

// 00405720
//
// Toggles a menu checkmark for one item under submenu index 2, then redraws the
// main menu bar. Used by the sound toggle after writing oregon.ini.
void OtToggleMenuItemCheckState()
{
    // HMENU options = GetSubMenu(GetMenu(main_window), 2);
    // UINT state = GetMenuState(options, item_id, 0);
    // CheckMenuItem(options, item_id, (state & MF_CHECKED) == 0 ? MF_CHECKED : MF_UNCHECKED);
    // DrawMenuBar(main_window);
}

// 00405870
//
// Toggles the persisted Sound option.
//
// Recovered values:
// - DAT_004390e8: current sound-enabled flag.
// - strings at 00439508/0043950c are "on"/"off".
// - INI key: section "Game Configuration", key "Sound", file "oregon.ini".
void OtToggleSoundEnabled()
{
    // if (DAT_004390e8 == 0) {
    //     strcpy(value, "on");
    //     DAT_004390e8 = 1;
    //     if (DAT_004390c8 && !IsIconic(main_window)) {
    //         PostMessageA(DAT_004390c8, 0x468, 0, 0);
    //     }
    // } else {
    //     strcpy(value, "off");
    //     DAT_004390e8 = 0;
    //     if (DAT_004390c8 && !IsIconic(main_window)) {
    //         PostMessageA(DAT_004390c8, 0x469, 0, 0);
    //     }
    //     sndPlaySoundA(nullptr, 0);
    // }
    //
    // WritePrivateProfileStringA("Game Configuration", "Sound", value, "oregon.ini");
    // OtToggleMenuItemCheckState(0x7a, 3);
}

// 0041afa0
//
// About dialog procedure. It is not strictly an audio subsystem function, but
// the decompile shows it exercises the global wave path:
// - starts `theme.wav` when wave support and sound are enabled
// - swaps to `blup.wav` once during the timed ox animation
// - restarts `theme.wav` afterward
// - closes the wave device on dismissal and on pause/deactivation messages
void OtAboutDialogProc()
{
    // WM_INITDIALOG:
    // - allocate and configure an ox sprite blitter
    // - load art resources/descriptors 30000, 0x7531, 0x2826, 0x2827
    // - load rotating text resources rooted at 0x5dc0
    // - if (DAT_00439108 && DAT_004390ec) play "theme.wav"
    // - set timers 0x7531 and 0x7535
    //
    // WM_TIMER 0x7535:
    // - composite and blit the ox sprite
    // - advance frame/x position
    // - occasionally switch to one of the end frames using OtRandomBelow
    //
    // notification 0x3b9:
    // - when callback parameter is 1, switch once to "blup.wav"
    // - otherwise resume "theme.wav" if sound is enabled
    //
    // close/pause:
    // - OtCloseWaveAudioDevice()
    // - free sprite/raw bitmap/resource allocations
}

}  // namespace otwin::reconstructed::app

