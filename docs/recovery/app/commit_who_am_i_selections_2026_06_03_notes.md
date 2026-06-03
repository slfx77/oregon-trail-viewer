# OtCommitWhoAmISelections_000294a0 recovery notes

Date: 2026-06-03

## Scope

- Target: `OtCommitWhoAmISelections_000294a0`
- Program: `Oregon32.exe`
- Original VA/RVA: `0x004294a0` / `0x000294a0`
- Size: `0x1a7` bytes
- Current manifest symbol: `_OtCommitWhoAmISelections_000294a0_Wip`
- Existing manifest residual: about `412/423` in the active WIP row; row text still mentions the older `421/423` drain rewrite measurement.
- Recovery source: `src/otwin/_recovery/app/commit_who_am_i_selections_20260603_wip.cpp`
- Candidate symbol: `_OtCommitWhoAmISelections_000294a0_20260603_Wip`

## Anchors

- Primary decompile: `tools/ghidra/otwin32/output/seventeenth_graphics_decompile.c:441`
- Caller context: `tools/ghidra/otwin32/output/sixteenth_graphics_decompile.c:433`
- Exact byte/disasm anchor only: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp:139788`

## Semantics Recovered

The candidate is readable C++ for the full dialog commit routine:

- Reads the wagon leader edit control `0x528`.
- Trims leading spaces and normalizes an invalid leader value to the empty-name string.
- Copies the leader name into journey state slot 0.
- Reads edit controls `0x529` through `0x52c`, trims leading spaces, compacts non-empty party names into subsequent slots, and leaves blank edits out.
- Fills remaining party slots with the empty-name string and marks their state words as `0x0f`.
- Scans occupation radio controls `0x51f` through `0x526` with `BM_GETCHECK` and dispatches the selected occupation to `OtSetOccupationAndStartingCash_00419760_RealCpp`.

## Focused Build And Diff

Build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-commit-whoami-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_WIP=1
```

Diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x000294a0 -Size 0x1a7 `
  -CandidatePath artifacts\otmatch\vc40-commit-whoami-20260603\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40-commit-whoami-20260603\otwin-match-candidates.map `
  -CandidateSymbol _OtCommitWhoAmISelections_000294a0_20260603_Wip -DumpHex
```

Best measured candidate:

- Candidate RVA: `0x00036970`
- Candidate object: `artifacts/otmatch/vc40-commit-whoami-20260603/src_otwin__recovery_app_commit_who_am_i_selections_20260603_wip.obj`
- Raw residual: `377/423`
- Candidate text size: `0x1b7`, which is `0x10` bytes longer than the original function.

The best source shape used:

```cpp
#pragma optimize("s", off)
#pragma optimize("t", on)
```

An `/O1` frame-pointer shape, including `#pragma optimize("y", on)`, regressed to `406/423` at candidate RVA `0x00036963`.

## Mask Status

Not mask-close. No mask ranges are proposed.

The diff still contains opcode, register allocation, branch displacement, instruction scheduling, and function-length drift. Those are not legal mask categories for this repo's semantic promotion rules.

Operands that would be legal mask candidates only after the instruction stream closes are:

- User32 IAT operands for `GetDlgItem`, `GetWindowTextA`, `SetWindowTextA`, and `SendMessageA`.
- Global data operands for the journey state pointer and the two string constants.
- Direct call operands for the bounded name-copy helper and the occupation setter.

## Hard Blockers

- Original pins the dialog handle in `ebx` for the whole routine. VC4 currently keeps it in `ecx` initially and reloads it from the stack later, while using `ebx` for the first trimmed string pointer and then the space character constant.
- Original uses `ebp` as the trimmed leader pointer before reusing it as the compact party-slot index. The candidate uses `ebx` for the leader pointer and only later moves the compact index into `ebp`.
- The inline `strcmp` body has the same logical structure, but the source/global pointer registers are swapped (`edx`/`cl` in the original, `ecx`/`dl` in the candidate).
- The invalid-leader branch has a `SetWindowTextA` schedule mismatch: original calls through the IAT directly; candidate loads the IAT target into `ebp` and calls `ebp`.
- The first copy into journey state schedules index setup differently. Original pushes copy args, then sets `ebp = 1` and `esi = ebp` before the call; candidate establishes `esi`/`ebp` around the copy and loads a persistent space constant into `ebx`.
- The final radio loop has reversed register roles. Original uses `edi` for the occupation index and `esi` for the `SendMessageA` function pointer; candidate uses `esi` for the index and `edi` for the function pointer.

## Next Leads

- Find a readable VC4 source shape that gives `ebx` ownership of the dialog handle without inline assembly.
- Explore whether splitting the leader normalization into a small helper or changing local declaration order can free `ebx` from the trim pointer and let `ebp` carry the pointer before becoming the compact index.
- Revisit final-loop declaration order and function-pointer materialization to try for original `edi` index / `esi` function pointer allocation.
