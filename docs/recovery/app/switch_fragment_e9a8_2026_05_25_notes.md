# switchD_0042e0aa::caseD_3b9 / OtSwitchCaseFragment_0042e9a8

Target: Oregon32.exe RVA `0x2e9a8`, size `0x45`.

Readable semantics from the parent switch case:

```cpp
if (notify_code == 1 &&
    midi_device == notify_device &&
    wave_audio_enabled != 0 &&
    midi_playing != 0 &&
    audio_enabled != 0) {
    OtCloseWaveAudioDevice();
    OtPlayMidiAudio(0);
}
return 1; // via parent epilogue jump
```

Owned probe file: `src/otwin/_recovery/app/switch_fragment_e9a8_extra_wip.cpp`.

Best normal C++ subrange candidate tested: `_OtSwitchCaseFragment_0042e9a8_ArgOnlyWip`.

Raw diff:

- `66 / 69` differing bytes against original RVA `0x2e9a8`.
- Matching structure: compare notify code, load notify device, compare four globals, call close-wave helper, push `0`, call MIDI helper, clean stack, set `eax = 1`.
- Maskable bytes: global addresses and direct call rel32 operands.
- Hard mismatches: argument addressing is `[esp+0Ch]` / `[esp+10h]` instead of parent-frame `[ebp+10h]` / `[ebp+14h]`; branch span differs by one byte because of the ESP encodings; function ends in `ret` while original jumps to the parent epilogue at `0042e027`.

Conclusion: no mask-only normal C++ candidate found. The closest hard mismatch is a faithful standalone function body, but the target bytes are a parent switch subrange whose entry inherits the parent EBP frame and exits through a shared parent epilogue.
