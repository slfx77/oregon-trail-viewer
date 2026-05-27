# OtOpenWaveAudioFile_0000d110 Recovery Note

Target manifest row: `OtOpenWaveAudioFile_0000d110`, original RVA `0x0000d110`,
size `0x2c8`.

Best no-ASM candidate from this pass:

- Symbol: `_OtOpenWaveAudioFileDirectCursor_0000d110_RealCpp`
- Source: `src/otwin/_recovery/audio/open_wave_audio_file_d110_wip.cpp`
- Object: `src_otwin__recovery_audio_open_wave_audio_file_d110_wip.obj`

Verification command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0000d110 -Size 0x2c8 `
  -CandidatePath artifacts\otmatch\vc40-audio-app-agent\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40-audio-app-agent\otwin-match-candidates.map `
  -CandidateSymbol _OtOpenWaveAudioFileDirectCursor_0000d110_RealCpp
```

Result:

- Candidate RVA: `0x0003d110`.
- Raw diff: `595 / 712`.
- Legal mask ranges: none. This is not a mask-only candidate.

The direct-cursor isolated variant recovers the original `sub esp, 78h` frame
and the first cursor/copy block better than the product WIP (`687 / 712`), but
it still diverges at real instruction scheduling:

- The original performs the second logical-name scan before the wave status
  global stores, then stores the nul terminator during the `mciSendCommandA`
  argument push sequence.
- VC4 keeps the source-level status stores before the second scan in this
  variant, then emits the terminator store after pushing the command/device
  arguments.
- Later stereo/mono open and play branches stay shifted, including branch spans
  and store ordering. These are opcode/register/schedule mismatches, not
  relocation, IAT, direct-call, or data-pointer operands.

Conclusion: no closure from this pass. The row remains a readable WIP candidate
only; do not promote or mask it.
