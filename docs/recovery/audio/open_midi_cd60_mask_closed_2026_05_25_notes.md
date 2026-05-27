# OtOpenMidiAudioFile_0000cd60 Mask-Closed Candidate

Candidate:

- `_OtOpenMidiAudioFileMaskClosed_0000cd60_RealCpp`
- Source: `src/otwin/_recovery/audio/open_midi_audio_file_cd60_mask_closed.cpp`

Validation:

- Built with `tools/otmatch/build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1`.
- Raw diff against original RVA `0x0000cd60`, size `0x16a`: `104 / 362`.
- Temporary one-row manifest: `artifacts\otmatch\vc40\open_midi_cd60_mask_closed_test.csv`.
- Masked result: `All function ranges matched: 1/1`.

Legal mask ranges:

```text
5-8 26-29 33-36 41-44 54-57 60-63 66-69 79-82 85-88 91-94 179-182 184-187 190-193 214-217 226-229 244-247 249-252 256-259 261-264 266-269 272-275 299-302 310-313 320-323 330-333 347-350
```

The mask covers only four-byte absolute operands for globals, string buffers,
MCI parameter blocks, imported API calls, and direct relocation/call operands.
No ASM, `_emit`, or raw byte arrays are used.
