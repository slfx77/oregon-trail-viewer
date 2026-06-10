# Who Am I Field Focus Reccmp WIP Notes

Target:
- Function: `FUN_00429a70_00029a70`.
- Original: `Oregon32.exe` VA `0x00429a70`, RVA `0x00029a70`,
  size `0x000001e0` / 480 bytes.
- Existing manifest symbol remains `_OtWhoAmIFieldFocus_00029a70_Wip`.
- Isolated WIP source:
  `src/otwin/_recovery/app/who_am_i_field_focus_20260605_reccmp_wip.cpp`.
- Gate: `OTWIN_ENABLE_WHO_AM_I_FIELD_FOCUS_20260605_RECCMP`, default off.

Context read:
- Prior WIP source:
  `src/otwin/_recovery/app/who_am_i_field_focus_20260605_wip.cpp`.
- Prior notes:
  `docs/recovery/app/who_am_i_field_focus_2026_06_05_notes.md`.
- Exact scaffold:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`.
- Ghidra context:
  `tools/ghidra/otwin32/output/nineteenth_graphics_decompile.c`.

Retained build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\who_am_i_field_focus_20260605_reccmp_p4 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_WHO_AM_I_FIELD_FOCUS_20260605_RECCMP=1
```

Focused diff command used for the retained best:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath a\inspect\Oregon32.exe `
  -OriginalRva 0x00029a70 -Size 0x000001e0 `
  -CandidatePath a\who_am_i_field_focus_20260605_reccmp_p4\otwin-match-candidates.dll `
  -CandidateMapPath a\who_am_i_field_focus_20260605_reccmp_p4\otwin-match-candidates.map `
  -CandidateSymbol _OtWhoAmIFieldFocus_00029a70_20260605_ReccmpBottomCallWip
```

Result:
- Retained best symbol:
  `_OtWhoAmIFieldFocus_00029a70_20260605_ReccmpBottomCallWip`.
- Artifact:
  `a\who_am_i_field_focus_20260605_reccmp_p4\otwin-match-candidates.dll`.
- Candidate RVA: `0x0003c9f0`.
- Raw diff: `277 / 480`.
- reccmp: not measured for this lane. A one-off manifest would be needed for
  the isolated probe symbol, and the byte/disassembly diff already identifies
  non-maskable blockers.
- Existing shared report context:
  `a\aeal25_reccmp\otmatch-reccmp-report.json` has the old manifest
  `_OtWhoAmIFieldFocus_00029a70_Wip` at matching `0.06896551724137931`
  / recomp `0x10050439`; that is not this isolated p4 probe.

Raw diff offsets from the retained best:

```text
0x19-0x1c 0x22-0x25 0x2a-0x2d 0x30-0x33
0x37-0x3a 0x3e-0x41 0x46-0x49 0x4d-0x51
0x53 0x59-0x5c 0x65-0x68 0x71-0x74
0x82-0x85 0x89-0x8c 0x99-0x9c 0xe9-0xec
0x104-0x10d 0x111-0x14a 0x14c-0x1df
```

Probe table from `a\who_am_i_field_focus_20260605_reccmp_p4`:

```text
_OtWhoAmIFieldFocus_00029a70_20260605_ReccmpBottomCallWip       277/480  best retained
_OtWhoAmIFieldFocus_00029a70_20260605_ReccmpFirstDirectPenWip   277/480
_OtWhoAmIFieldFocus_00029a70_20260605_ReccmpBaselineWip         277/480
_OtWhoAmIFieldFocus_00029a70_20260605_ReccmpRectangleTempsWip   277/480
_OtWhoAmIFieldFocus_00029a70_20260605_ReccmpArgScheduleWip      284/480
_OtWhoAmIFieldFocus_00029a70_20260605_ReccmpWarmupVolatileFnPtrWip 299/480
_OtWhoAmIFieldFocus_00029a70_20260605_ReccmpWarmupIndirectPenWip   336/480
```

Why `ReccmpBottomCallWip` is retained over the other `277/480` ties:
- It keeps the final active-window compare as `cmp eax, esi`, matching the
  original at `0x00429c22`.
- The direct-pen/right register shape also matches the original around
  `CreatePen`, `SelectObject`, `Rectangle`, and `DeleteObject`.
- The remaining blockers are earlier field/local scheduling regions, not
  promotion-safe address operands.

Non-maskable blockers:
- Backdrop argument schedule. Original:
  `push 0; lea ecx, [eax+0xf0]; push 0; push edi; call 0040b7b0`.
  Candidate:
  `lea ecx, [eax+0xf0]; push 0; push 0; push edi; call ...`.
  This is instruction-order drift at offsets around `0x4d-0x58`, not an
  address operand.
- Bottom local calculation and stack timing. Original computes the quarter
  height in `eax`, pushes `&rect`, then adds `point.y` from `[esp+18h]`, pushes
  `0x131`, and stores bottom to `[esp+48h]`. Candidate loads `point.y` into
  `ecx` early from `[esp+14h]`, adds before the `&rect` push, and stores bottom
  early to `[esp+40h]`.
- Rectangle argument setup. Original loads bottom, top, and left before the
  argument pushes:
  `mov eax,[esp+40h]; mov ecx,[esp+18h]; mov edx,[esp+1ch]; push eax; ...`.
  Candidate pushes bottom before loading left and then reads left as
  `[esp+20h]` after the stack has moved.

Conclusion:
- No exact or mask-only-valid semantic candidate was found.
- Do not add masks for this lane. The retained differences include opcode,
  register, stack-displacement, and instruction-schedule bytes, not only legal
  relocation/IAT/global/direct-call/jump-table operands.
