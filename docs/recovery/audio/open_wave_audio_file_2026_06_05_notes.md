# OtOpenWaveAudioFile_0000d110 2026-06-05 Probe

Target manifest row: `OtOpenWaveAudioFile_0000d110`, Oregon32.exe RVA
`0x0000d110`, size `0x000002c8`.

Current manifest candidate remains `_OtOpenWaveAudioFile_0000d110_Wip`.
The 2026-06-05 dashboard reports that manifest WIP at candidate RVA
`0x50650`, `689/712` raw diffs, residual class `broad`.

## Legal-Mask-Only Side Candidate

- Symbol: `_OtOpenWaveAudioFileBranchAligned_20260605_0000d110_RealCpp`
- Source: `src/otwin/_recovery/audio/open_wave_audio_file_20260605_wip.cpp`
- Candidate artifact: `a/open_wave_audio_file_20260605_probe4/otwin-match-candidates.dll`
- Candidate map: `a/open_wave_audio_file_20260605_probe4/otwin-match-candidates.map`
- Candidate object: `a/open_wave_audio_file_20260605_probe4/src_otwin__recovery_audio_open_wave_audio_file_20260605_wip.obj`
- Candidate RVA: `0x0003e3c0`
- Raw byte diff: `151/712`
- Diff artifacts:
  - `a/open_wave_audio_file_20260605_probe4/branch_success_first_disasm.txt`
  - `a/open_wave_audio_file_20260605_probe4/branch_success_first_bytes.txt`

Verification command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0000d110 -Size 0x2c8 `
  -CandidatePath a\open_wave_audio_file_20260605_probe4\otwin-match-candidates.dll `
  -CandidateMapPath a\open_wave_audio_file_20260605_probe4\otwin-match-candidates.map `
  -CandidateSymbol _OtOpenWaveAudioFileBranchAligned_20260605_0000d110_RealCpp
```

## Legal Mask Ranges

Ranges are inclusive offsets from the start of the `0x2c8` function body. Each
range is a relocation-like operand: absolute data/string address, IAT/import
pointer address, or direct-call `rel32`. The validation scratch check covered all
151 raw diff offsets with these ranges and found no uncovered byte offsets.

| Range | Justification |
| --- | --- |
| `0x005-0x008` | absolute address for `g_waveAudioDisabled_0040d110` |
| `0x01d-0x020` | absolute address for `g_audioBusy_0040cd60` |
| `0x028-0x02b` | IAT operand for `LoadCursorA` |
| `0x02f-0x032` | IAT operand for `SetCursor` |
| `0x071-0x074` | absolute address for `g_wavePlaybackActive_0040d110` |
| `0x077-0x07a` | absolute address for `g_waveStatusParams_0040d110.callback` |
| `0x07c-0x07f` | absolute address for `&g_waveStatusParams_0040d110` |
| `0x082-0x085` | absolute address for `g_waveStatusParams_0040d110.result` |
| `0x08c-0x08f` | absolute address for `g_waveOpenParams_0040d110.device_id` |
| `0x094-0x097` | absolute address for `g_waveStatusParams_0040d110.item` |
| `0x0a8-0x0ab` | IAT/import pointer operand for `mciSendCommandA` cached in `ebx` |
| `0x0b4-0x0b7` | absolute address for `g_waveStatusParams_0040d110.result` |
| `0x0bc-0x0bf` | direct-call `rel32` to `OtCloseWaveAudioDevice_0040d0a0_RealCpp` |
| `0x0c1-0x0c4` | absolute address for `g_midiAudioRoot_0040cd60` |
| `0x0c7-0x0ca` | absolute address for `g_waveCloseParams_0040d110.callback` |
| `0x0d4-0x0d7` | absolute address for `g_wavePlayParams_0040d110.callback` |
| `0x0da-0x0dd` | absolute address for `g_waveOpenParams_0040d110.callback` |
| `0x0e0-0x0e3` | absolute address for `g_waveOpenParams_0040d110.device_type` |
| `0x134-0x137` | absolute address for `g_waveStereoSuffix_0040d110` |
| `0x161-0x164` | absolute address for `&g_waveOpenParams_0040d110` |
| `0x17b-0x17e` | absolute address for `g_waveOpenParams_0040d110.element_name` |
| `0x186-0x189` | absolute address for `&g_wavePlayParams_0040d110` |
| `0x18b-0x18e` | absolute address for `g_waveOpenParams_0040d110.device_id` |
| `0x191-0x194` | absolute address for `g_wavePlayParams_0040d110.from` |
| `0x19b-0x19e` | absolute address for `g_wavePlayParams_0040d110.to` |
| `0x1af-0x1b2` | absolute address for `g_wavePlayParams_0040d110.to` |
| `0x1c0-0x1c3` | absolute address for `g_midiAudioRoot_0040cd60` |
| `0x1c5-0x1c8` | direct-call `rel32` to `OtCloseWaveAudioDevice_0040d0a0_RealCpp` |
| `0x21c-0x21f` | absolute address for `g_waveMonoSuffix_0040d110` |
| `0x24c-0x24f` | absolute address for `&g_waveOpenParams_0040d110` |
| `0x262-0x265` | absolute address for `g_waveOpenParams_0040d110.device_id` |
| `0x268-0x26b` | absolute address for `g_waveOpenParams_0040d110.element_name` |
| `0x274-0x277` | absolute address for `g_waveAudioDisabled_0040d110` success store |
| `0x280-0x283` | absolute address for `g_waveAudioDisabled_0040d110` failure store |
| `0x292-0x295` | absolute address for `g_outOfMemoryTitle_0040cd60` |
| `0x297-0x29a` | absolute address for `g_outOfMemoryMessage_0040cd60` |
| `0x29e-0x2a1` | IAT operand for `MessageBoxA` |
| `0x2a4-0x2a7` | absolute address for `g_audioBusy_0040cd60` |
| `0x2b5-0x2b8` | IAT operand for `LoadCursorA` |
| `0x2bc-0x2bf` | IAT operand for `SetCursor` |

## Source-Shape Notes

The prior direct-cursor candidate in
`src/otwin/_recovery/audio/open_wave_audio_file_d110_wip.cpp` measured
`155/712` raw diffs in the current `a/advance_trail_animation_promote_probe1`
artifact. Its remaining non-maskable blocker was the mono-open result tail:
VC4 emitted `je success; store disabled=1; ...; store disabled=0`, while the
original has `jne failure; store disabled=0; ...; store disabled=1`.

The 2026-06-05 probe keeps the readable direct-cursor body and spells the final
status store as a success-first no-`else` branch:

```cpp
if (open_error == 0) {
    g_waveAudioDisabled_0040d110 = 0;
    goto wave_open_done;
}
g_waveAudioDisabled_0040d110 = 1;
```

That makes VC4 emit the original branch orientation and removes the opcode and
immediate-value diffs at offsets `0x270`, `0x278`, and `0x284`. The remaining
151 raw diffs are legal relocation/IAT/direct-call operands only.

No manifest, backlog, product TU, or generated exact scaffold was edited in
this pass.
