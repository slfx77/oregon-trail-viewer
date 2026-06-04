# OtCommitWhoAmISelections_000294a0 attempt2 notes

Date: 2026-06-03

## Scope

- Target: `OtCommitWhoAmISelections_000294a0`
- Program: `Oregon32.exe`
- Original VA/RVA: `0x004294a0` / `0x000294a0`
- Size: `0x1a7` bytes
- Current manifest symbol: `_OtCommitWhoAmISelections_000294a0_Wip`
- Attempt2 source: `src/otwin/_recovery/app/commit_who_am_i_selections_20260603_attempt2_wip.cpp`
- Enable macro: `OTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_ATTEMPT2_WIP`

## Context Used

- Existing attempt source:
  `src/otwin/_recovery/app/commit_who_am_i_selections_20260603_wip.cpp`
- Existing attempt notes:
  `docs/recovery/app/commit_who_am_i_selections_2026_06_03_notes.md`
- Ghidra decompile:
  `tools/ghidra/otwin32/output/seventeenth_graphics_decompile.c`
- Exact byte anchor:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`

## Attempt2 Shapes

The attempt2 TU keeps the same recovered behavior but tests narrower register
allocation shapes:

- `OtCommitWhoAmISelections_000294a0_A2_DirectParam_Wip`: uses the dialog
  parameter directly and declares the `SendMessageA` function pointer before
  the occupation index. This fixes the final-loop register roles relative to
  the first 2026-06-03 attempt: `esi` carries the `SendMessageA` pointer and
  `edi` carries the occupation index.
- `OtCommitWhoAmISelections_000294a0_A2_RegisterOwnerLate_Wip`: moves the
  register owner declaration later to test whether VC4 will give the dialog
  handle `ebx`.
- `OtCommitWhoAmISelections_000294a0_A2_RegisterIndexes_Wip`: adds register
  hints to the pointer and index locals.
- `OtCommitWhoAmISelections_000294a0_A2_RegisterParam_Wip`: adds a register
  hint directly to the dialog parameter.

## Focused Builds

Control rebuild of the existing attempt:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\cwai0 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_WIP=1
```

Attempt2 `/O1` build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\cwai1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_ATTEMPT2_WIP=1
```

Attempt2 `/O2` flag probe:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\cwai2 `
  -DefaultOptimization /Od -SemanticOptimization /O2 `
  -ExtraCompileFlags /DOTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_ATTEMPT2_WIP=1
```

## Measurements

Diff command form:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x000294a0 -Size 0x1a7 `
  -CandidatePath a\cwai1\otwin-match-candidates.dll `
  -CandidateMapPath a\cwai1\otwin-match-candidates.map `
  -CandidateSymbol _OtCommitWhoAmISelections_000294a0_A2_DirectParam_Wip -DumpHex
```

Measured candidates:

- Existing 2026-06-03 control:
  `_OtCommitWhoAmISelections_000294a0_20260603_Wip`,
  artifact `a\cwai0`, candidate RVA `0x00036970`, raw residual `378/423`.
- Attempt2 direct-param:
  `_OtCommitWhoAmISelections_000294a0_A2_DirectParam_Wip`,
  artifact `a\cwai1`, candidate RVA `0x00036970`, raw residual `378/423`.
- Attempt2 late-owner:
  `_OtCommitWhoAmISelections_000294a0_A2_RegisterOwnerLate_Wip`,
  artifact `a\cwai1`, candidate RVA `0x00036b30`, raw residual `378/423`.
- Attempt2 register-indexes:
  `_OtCommitWhoAmISelections_000294a0_A2_RegisterIndexes_Wip`,
  artifact `a\cwai1`, candidate RVA `0x00036cf0`, raw residual `378/423`.
- Attempt2 register-param:
  `_OtCommitWhoAmISelections_000294a0_A2_RegisterParam_Wip`,
  artifact `a\cwai1`, candidate RVA `0x00036eb0`, raw residual `378/423`.
- Attempt2 `/O2` direct-param:
  `_OtCommitWhoAmISelections_000294a0_A2_DirectParam_Wip`,
  artifact `a\cwai2`, candidate RVA `0x00036e00`, raw residual `378/423`.

Fresh continuation probes from the attempt2 lane on 2026-06-03 used `O:\` and
VC4 from `C:\msdev`. The disposable `a\cwai-a3-*` artifacts were removed after
measurement.

- Rebuilt attempt2 direct-param control:
  `_OtCommitWhoAmISelections_000294a0_A2_DirectParam_Wip`,
  artifact `a\cwai-a3-base`, candidate RVA `0x00036970`, raw residual
  `378/423`.
- Attempt2 direct-param with `/Og-` in `ExtraCompileFlags`: candidate RVA
  `0x00038450`, raw residual `408/423`. This flag changed the prologue/frame
  shape immediately and is a regression.
- Attempt2 direct-param with `/Oi-` in `ExtraCompileFlags`: candidate RVA
  `0x00036970`, raw residual `378/423`. Disabling intrinsics after `/O1` did
  not move the allocator shape for this TU.
- `OtCommitWhoAmISelections_000294a0_A2_OwnerFirst_Wip`: declares the
  register dialog owner before the local text buffer and preserves the attempt2
  final-loop declaration order. Candidate RVA `0x00037070`, raw residual
  `378/423`; the prologue still emits `mov ecx,[esp+18h]`.
- `OtCommitWhoAmISelections_000294a0_A2_OwnerFirstRegisterTrim_Wip`: also
  gives the trimmed-text pointer a register hint. Candidate RVA `0x00037230`,
  raw residual `378/423`; it still keeps the first trimmed pointer in `ebx`.
- `OtCommitWhoAmISelections_000294a0_A2_SplitBuffer_Wip`: spells the
  16-byte local buffer as first byte plus 15-byte tail. Candidate RVA
  `0x000373f0`, raw residual `383/423`; this shifts the stack/local schedule
  and is worse.
- `OtCommitWhoAmISelections_000294a0_A2_OwnerBits_Wip`: carries the dialog as
  a register-sized integer and casts at each `GetDlgItem` call. Candidate RVA
  `0x000375b0`, raw residual `406/423`; VC4 materializes an extra stack local
  with `mov eax,[esp+4]`, `sub esp,14h`, and `mov [esp+4],eax`.

Best preserved WIP is
`_OtCommitWhoAmISelections_000294a0_A2_DirectParam_Wip`: it is not closer by
raw residual, but it restores the final loop's original `esi` function-pointer
and `edi` occupation-index roles.

## Mask Status

Not promotable. No mask ranges are proposed.

The remaining differences are structural opcode/register/schedule/length drift,
not legal relocation operands. Legal masks would only be considered after the
instruction stream closes around:

- User32 IAT operands for `GetDlgItem`, `GetWindowTextA`, `SetWindowTextA`,
  and `SendMessageA`.
- Absolute data operands for `g_journeyState` and the local attempt string
  constants.
- Direct relative call operands for `OtCoverageFn_00430c50` and
  `OtSetOccupationAndStartingCash_00419760_RealCpp`.

## Non-Maskable Blockers

- Original pins the dialog handle in `ebx` immediately after saving `ebx`:
  `mov ebx,[esp+18h]`. All readable attempt2 shapes still emit
  `mov ecx,[esp+18h]`, then later reload the dialog from the stack.
- Original uses `ebp` for the trimmed leader pointer:
  `lea ebp,[esp+10h]`; attempt2 uses `ebx` for that pointer, which changes the
  trim loop opcodes and branch distances.
- Original inline `strcmp` uses `edx` for the leader-minimum string and `cl`
  for character loads. Attempt2 uses `ecx` for the string and `dl` for
  character loads.
- Original invalid-leader normalization calls `SetWindowTextA` through the IAT
  directly while keeping `ebx` as dialog. Attempt2 reloads the dialog from the
  stack and materializes the `SetWindowTextA` target in `ebp` before `call ebp`.
- Original pushes the trimmed leader pointer in `ebp`, then changes `ebp` to
  compact index `1` and copies it into `esi`. Attempt2 pushes `ebx`, initializes
  `esi`, then copies `esi` to `ebp`, leaving the schedule shifted.
- Original second-name trim loop compares against immediate `0x20` while `ebx`
  remains the dialog handle. Attempt2 loads `0x20` into `ebx` and compares
  against `bl`, which lengthens the candidate to `0x1b7` bytes versus original
  `0x1a7`.
- The best attempt2 final loop has the desired `esi`/`edi` roles, but it still
  reloads dialog into `ecx` before `GetDlgItem` and the loop-back displacement
  is `7c cc` instead of original `7c d0` because of earlier length drift.
- Continuation probes did not find a readable source spelling that makes VC4
  reserve `ebx` for the dialog. Owner-first and register-trim declaration
  changes are byte-identical in the decisive early schedule: candidate still
  emits `mov ecx,[esp+18h]`, `push ecx`, then `lea ebx,[esp+10h]` for the
  trimmed leader pointer. The original needs `mov ebx,[esp+18h]`, `push ebx`,
  then `lea ebp,[esp+10h]`.
- The integer-owner probe proves that forcing a non-pointer register spelling
  is not useful here: it adds a real stack slot and changes the function frame
  from the original `sub esp,10h`/local-at-`esp+10h` schedule. Those bytes are
  opcode, stack-layout, and register-allocation drift, not relocatable operands.

## Next Leads

- Find a source-only way to make VC4 reserve `ebx` for the dialog handle before
  the first call. The attempted `register` local, late owner declaration,
  register indexes, and register parameter hints did not move allocation.
- The 2026-06-03 continuation also ruled out owner-first declaration order,
  owner-first plus register trimmed pointer, split local-buffer spelling,
  register-sized integer owner spelling, `/Og-`, and `/Oi-`.
- If a future shape gets `ebx` dialog ownership, revisit the leader trim local:
  the original likely becomes reachable only when `ebx` is unavailable for the
  trimmed pointer, forcing `ebp`.
- Keep the direct-param final-loop declaration order; it is the only attempt2
  change that improved a clear original register role.
