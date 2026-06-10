# OtSetupTrailGameDialogWindow reccmp WIP - 2026-06-05

Target: `OtSetupTrailGameDialogWindow_0002ee60`, `Oregon32.exe` RVA
`0x0002ee60`, VA `0x0042ee60`, size `0x128`.

Scope guard:

- Owned source:
  `src/otwin/_recovery/trail/setup_trail_game_dialog_window_20260605_reccmp_wip.cpp`.
- Owned notes:
  `docs/recovery/trail/setup_trail_game_dialog_window_2026_06_05_reccmp_notes.md`.
- Scratch only under `a\setup_trail_game_dialog_window_20260605_*`.
- No manifest, backlog, generated exact source, product source, or shared
  scaffold edits.

## Baseline

Initial `git status --short --branch` showed many unrelated dirty files,
including the shared manifest and otmatch scripts. Those were treated as
baseline and not edited.

Manifest row 849 still selects:
`_OtSetupTrailGameDialogWindow_0002ee60_Wip`.

Baseline reference artifact:
`a\command_latch_product_promote_probe1`.

Baseline focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002ee60 -Size 0x128 `
  -CandidatePath a\command_latch_product_promote_probe1\otwin-match-candidates.dll `
  -CandidateMapPath a\command_latch_product_promote_probe1\otwin-match-candidates.map `
  -CandidateSymbol _OtSetupTrailGameDialogWindow_0002ee60_Wip `
  -DumpHex
```

Result: `289/296` raw differences. The baseline artifact contains only the
manifest-selected root WIP placeholder for this target at candidate RVA
`0x00051520`, so the June 5 probe starts from the prior readable isolated
source shape rather than the root placeholder.

## Source Shape

The June 5 WIP TU is default-disabled:
`OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260605_RECCMP_WIP` defaults to
`0`.

The retained readable semantics:

- Query parent client rect.
- Get dialog base units, store low word as width, keep high word as height.
- Inset the dialog by 10 pixels with `SetWindowPos(..., 4)`.
- Scale control ranges `0x1068..0x107b` and `0x0fd2..0x0fe1`.
- Allocate and construct the trail-game dialog state.
- Store the constructed state global.
- Show the allocation-failure message on null, otherwise call
  `OtInitTrailGameDialog`.

The WIP symbols isolate tail-shape probes around the same matched prefix:

| Symbol | Intent |
| --- | --- |
| `_OtSetupTrailGameDialogWindowBestPrefix_20260605_ReccmpWip` | Prior best prefix with `register` state. |
| `_OtSetupTrailGameDialogWindowPlainState_20260605_ReccmpWip` | Same prefix with non-register state. |
| `_OtSetupTrailGameDialogWindowRegisterResult_20260605_ReccmpWip` | Explicit register result local initialized before the `new` expression. |
| `_OtSetupTrailGameDialogWindowRegisterCopy_20260605_ReccmpWip` | Register allocation result copied through a second register local. |
| `_OtSetupTrailGameDialogWindowZeroInitResult_20260605_ReccmpWip` | Explicit zero initialized result local. |
| `_OtSetupTrailGameDialogWindowIntResult_20260605_ReccmpWip` | Pointer result forced through an `int` slot. |
| `_OtSetupTrailGameDialogWindowStoreExpression_20260605_ReccmpWip` | Global-store expression in the condition. |

## Build And Diff Log

Default-disabled verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\setup_trail_game_dialog_window_20260605_final_default `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Default-disabled focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002ee60 -Size 0x128 `
  -CandidatePath a\setup_trail_game_dialog_window_20260605_final_default\otwin-match-candidates.dll `
  -CandidateMapPath a\setup_trail_game_dialog_window_20260605_final_default\otwin-match-candidates.map `
  -CandidateSymbol _OtSetupTrailGameDialogWindow_0002ee60_Wip
```

Result: the active manifest-selected root WIP remains `289/296` at candidate
RVA `0x00051520`.

Focused enabled `/GX` probe build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\setup_trail_game_dialog_window_20260605_probe2 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260605_RECCMP_WIP=1','/GX')"
```

Final focused artifact:
`a\setup_trail_game_dialog_window_20260605_probe2`.

Measured residuals:

| Symbol | Artifact | Candidate RVA | Raw residual |
| --- | --- | ---: | ---: |
| `_OtSetupTrailGameDialogWindowBestPrefix_20260605_ReccmpWip` | `probe2` | `0x00068ab0` | `106/296` |
| `_OtSetupTrailGameDialogWindowRegisterResult_20260605_ReccmpWip` | `probe2` | `0x00068d30` | `107/296` |
| `_OtSetupTrailGameDialogWindowRegisterCopy_20260605_ReccmpWip` | `probe2` | `0x00068e70` | `107/296` |
| `_OtSetupTrailGameDialogWindowPlainState_20260605_ReccmpWip` | `probe1` | `0x00068bf0` | `107/296` |
| `_OtSetupTrailGameDialogWindowZeroInitResult_20260605_ReccmpWip` | `probe1` | `0x00068d30` | `107/296` |
| `_OtSetupTrailGameDialogWindowIntResult_20260605_ReccmpWip` | `probe1` | `0x00068e70` | `107/296` |
| `_OtSetupTrailGameDialogWindowStoreExpression_20260605_ReccmpWip` | `probe1` | `0x00068fb0` | `106/296` |

Best preserved WIP:
`_OtSetupTrailGameDialogWindowBestPrefix_20260605_ReccmpWip` in
`a\setup_trail_game_dialog_window_20260605_probe2`.

Best raw diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002ee60 -Size 0x128 `
  -CandidatePath a\setup_trail_game_dialog_window_20260605_probe2\otwin-match-candidates.dll `
  -CandidateMapPath a\setup_trail_game_dialog_window_20260605_probe2\otwin-match-candidates.map `
  -CandidateSymbol _OtSetupTrailGameDialogWindowBestPrefix_20260605_ReccmpWip `
  -DumpHex
```

Best disassembly command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002ee60 -Size 0x128 `
  -CandidatePath a\setup_trail_game_dialog_window_20260605_probe2\otwin-match-candidates.dll `
  -CandidateMapPath a\setup_trail_game_dialog_window_20260605_probe2\otwin-match-candidates.map `
  -CandidateSymbol _OtSetupTrailGameDialogWindowBestPrefix_20260605_ReccmpWip
```

`run-reccmp-report.ps1` was also attempted for the manifest-selected target
under `a\setup_trail_game_dialog_window_20260605_default\reccmp`. It generated
the selection CSV and annotation file, then stopped because `reccmp-reccmp` was
not available on `PATH`, via `RECCMP_RECCMP`, or via an explicit
`-ReccmpPath`.

## Mask Audit

Not promotable. The best candidate has an aligned prefix through both child
control loops, but the allocation/constructor tail still has real instruction
shape drift.

Legal address operand ranges in the aligned prefix:

- `0x0c-0x0f`: VC4 EH handler address.
- `0x28-0x2b`: `GetParent` IAT operand.
- `0x2f-0x32`: first `GetClientRect` IAT operand.
- `0x35-0x38`: `GetDialogBaseUnits` IAT/function-pointer operand.
- `0x77-0x7a`: `SetWindowPos` IAT operand.
- `0x82-0x85`: second `GetClientRect` IAT operand.
- `0x8f-0x92` and `0xac-0xaf`: direct-call operands for the two
  `OtScaleDialogChildFromDialogUnits` loop calls.
- `0xc1-0xc4`: allocation/operator-new direct-call operand.

Address-like bytes after `0xcb` are not closure-ready because the instruction
stream is already different.

## Non-Maskable Blockers

The prefix is useful and readable, but no byte-identical or mask-only-valid
semantic candidate was found.

Remaining blockers in the best WIP:

- Original after allocation:
  `mov edi,eax; mov ecx,0; mov [ebp-4],0; test edi,edi`.
- Best WIP after allocation:
  `mov [ebp-4],0; mov edi,eax; mov eax,0; test edi,edi`.
- Original null branch is `je +0x09` and then stores constructor return with
  `mov ecx,eax`; best WIP is `je +0x07` and keeps the new result in `eax`.
- Original global store/test uses `ecx`:
  `mov [global],ecx; test ecx,ecx`. Best WIP uses `eax`:
  `mov [global],eax; test eax,eax`.
- Original successful init tail calls `OtInitTrailGameDialog` and jumps
  directly to the shared epilogue. Best WIP emits `add esp,8` before the
  epilogue jump.

The `RegisterResult` and `RegisterCopy` probes did not move the tail into
`ecx`; both measured `107/296`.
