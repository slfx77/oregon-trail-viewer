# OtOpenMidiAudioFile_0000cd60 Recovery Note

Candidate:

- `_OtOpenMidiAudioFileSeedDirectFirst_0000cd60_RealCpp`
- Source: `src/otwin/_recovery/audio/open_midi_audio_file_cd60_wip.cpp`

Validation:

- Built with `tools/otmatch/build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1`.
- Raw diff against original RVA `0x0000cd60`, size `0x16a`: `104 / 362`.
- Temporary one-row masked manifest under `artifacts\otmatch\open_midi_cd60_mask_test.csv`: `All function ranges matched: 1/1`.

Legal mask ranges:

```text
5-8 26-29 33-36 41-44 54-57 60-63 66-69 79-82 85-88 91-94 179-182 184-187 190-193 214-217 226-229 244-247 249-252 256-259 261-264 266-269 272-275 299-302 310-313 320-323 330-333 347-350
```

All masked bytes are four-byte absolute operands for globals, strings, parameter
blocks, or imported Win32/MCI calls. The `SeedMinusOne` source shape fixed the
first `strcpy` count-register drift at offsets `0x6a` and `0x77`; the
`SeedDirectFirst` source shape also fixed the initial `SetCursor` load/push
ordering, leaving only operand relocation differences.
