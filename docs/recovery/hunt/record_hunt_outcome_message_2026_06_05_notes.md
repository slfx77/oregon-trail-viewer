# OtRecordHuntOutcomeMessage 0x00402fc0 Notes

Target: `OtRecordHuntOutcomeMessage_00002fc0`

- Original: `Oregon32.exe` RVA `0x00002fc0`, size `0x352` / 850 bytes.
- Manifest symbol: `_OtRecordHuntOutcomeMessage_00002fc0_Wip`.
- Source added: `src/otwin/_recovery/hunt/record_hunt_outcome_message_20260605_wip.cpp`.
- Gate: `OTWIN_ENABLE_RECORD_HUNT_OUTCOME_MESSAGE_20260605_WIP`, default `0`.

## Semantics

The helper formats the hunt-result journal/status message. It inspects the
primary, kept, and secondary pound counters in the hunt-result state, formats
one or two pound-count strings with `_itoa`, appends the singular/plural pounds
string resource (`0x3b8` or `0x3b9`) with `LoadStringA`, stores those temporary
stack strings into the message formatter substitution slots at `DAT_0043b6a0`
and `DAT_0043b6a8`, then formats one of the hunt-result message IDs:

`0x3c8`, `0x3c9`, `0x3cb`, `0x3cd`, `0x3ce`, `0x3cf`, `0x3d0`, or `0x3d1`.

## Validation

Enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\hom4 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RECORD_HUNT_OUTCOME_MESSAGE_20260605_WIP=1
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00002fc0 -Size 0x00000352 `
  -CandidatePath a\hom4\otwin-match-candidates.dll `
  -CandidateMapPath a\hom4\otwin-match-candidates.map `
  -CandidateSymbol _OtRecordHuntOutcomeMessage_00002fc0_20260605_Wip
```

Best measured result: `561 / 850` raw residual.

Probe history:

- Literal decompile-shaped first pass: `802 / 850`.
- Added VC4 `strlen`/`memset` intrinsics plus the original global/thiscall
  helper shapes: `563 / 850`.
- Changed living-member comparisons from `< 2` to `<= 1`: `561 / 850`.
- Early-return formatter-call shape: regressed to `771 / 850`, so it was not
  retained.

Default-disabled guardrail:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\homdef `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

- `a\homdef\otwin-match-candidates.map` contains no
  `RecordHuntOutcomeMessage_00002fc0_20260605` symbol.
- Full manifest summary from `a\homdef`: `match: 720`, `mismatch: 136`.

## Status

No byte-identical or legal-mask-only semantic candidate was found. The retained
WIP is useful as a first readable source floor, but the residual is still broad
and includes real control-flow and register/scheduling differences, so it is
not promotable.
