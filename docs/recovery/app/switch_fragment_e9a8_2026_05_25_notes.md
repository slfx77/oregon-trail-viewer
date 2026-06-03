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

## 2026-06-02 follow-up

Requested build output: `artifacts/otmatch/agent-switch-e9a8`.

Added diagnostic mnemonic probe in `switch_fragment_e9a8_extra_wip.cpp`:
`_OtSwitchCaseFragment_0042e9a8_NakedMnemonicWip`.

Current build result:

- Candidate RVA: `0x0003a1f0`.
- Raw diff: `28 / 69`.
- Diff offsets: `0xb, 0xc, 0xd, 0xe, 0x13, 0x14, 0x15, 0x16, 0x1c, 0x1d, 0x1e, 0x1f, 0x25, 0x26, 0x27, 0x28, 0x2d, 0x2e, 0x2f, 0x30, 0x34, 0x35, 0x36, 0x37, 0x41, 0x42, 0x43, 0x44`.
- Decimal mask ranges: `11-14`, `19-22`, `28-31`, `37-40`, `45-48`, `52-55`, `65-68`.

Disassembly shape matches the original fragment exactly:

- inherited parent-frame reads: `[ebp+10h]`, `[ebp+14h]`;
- same short branch directions and spans;
- same direct calls with `push 0` / `add esp, 4`;
- same `mov eax, 1`;
- same final direct `jmp` shape to the parent epilogue slot.

The remaining bytes are operand relocations only: four global addresses, two direct call rel32 operands, and the final parent-epilogue direct-jump rel32 operand. This is mask-only-valid as a switch-fragment probe, but it is intentionally not a normal standalone C++ closure because the original fragment is entered from the parent switch and exits through the parent's shared epilogue.
