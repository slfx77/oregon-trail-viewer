# OtMoveControlToDialogCoords WIP Pass - 2026-06-03 Attempt 2

Scope: `OtMoveControlToDialogCoords` at original RVA `0x00001480`, size
`0x000000aa`.

Write lane:

- `src/otwin/_recovery/app/move_control_to_dialog_coords_20260603_attempt2_wip.cpp`
- Probes are default-disabled with
  `OT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES 0`.

Build/output directories used:

- Attempt batch 1: `a/mcdc1`
- Attempt batch 2: `a/mcdc2`
- Default-disabled verification: `a/mcdc_disabled`

Build commands used LegacyMsvc `C:\msdev`, default `/Od`, semantic `/O1`.
Enabled probe builds passed
`-ExtraCompileFlags /DOT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES=1`.
The default-disabled build also completed and linked, confirming the new TU is
inert unless the probe macro is enabled.

Measured attempt-2 probes:

- `_OtMoveControlToDialogCoordsAttempt2BaselineAliasOn_20260603_Wip`:
  `102/170`.
- `_OtMoveControlToDialogCoordsVolatileChildAliasOn_20260603_Wip`:
  `67/170`.
- `_OtMoveControlToDialogCoordsVolatileChildNoPointAliasOn_20260603_Wip`:
  `67/170`.
- `_OtMoveControlToDialogCoordsVolatilePointAliasOn_20260603_Wip`:
  `147/170`.
- `_OtMoveControlToDialogCoordsWidthHeightTempsAliasOn_20260603_Wip`:
  `102/170`.
- `_OtMoveControlToDialogCoordsRegisterGetVolatileChildAliasOn_20260603_Wip`:
  `89/170`.

Best attempt-2 probe:

- Symbol: `_OtMoveControlToDialogCoordsVolatileChildAliasOn_20260603_Wip`.
- Artifact dir: `a/mcdc1`.
- Candidate RVA: `0x00039500`.
- Raw diff count: `67/170`.
- Raw diff offsets:
  `0xe, 0xf, 0x10, 0x11, 0x1d, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x29, 0x36, 0x39, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x50, 0x53, 0x58, 0x5a, 0x5c, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x66, 0x67, 0x68, 0x6a, 0x6b, 0x6c, 0x6e, 0x70, 0x71, 0x72, 0x7e, 0x82, 0x85, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x97, 0x9a, 0x9e, 0x9f, 0xa0, 0xa1`.

Legal mask candidates on the best attempt-2 probe:

- `0x0e-0x11` / decimal `14-17`: `IsWindow` global pointer operand.
- `0x3d-0x40` / decimal `61-64`: `GetWindowRect` direct/global call
  operand.
- `0x9e-0xa1` / decimal `158-161`: `SetWindowPos` direct/global call
  operand.

Mask legality:

- The three ranges above are address operands and are legal mask candidates.
- The `GetDlgItem` address bytes are not legal masks on this probe. The
  volatile child-id read moves the control id before the pointer load, but VC4
  assigns the child id to `ebx` and the `GetDlgItem` pointer to `edi`; masking
  would cover real register and call-shape drift at `0x1d`, `0x26`, `0x29`,
  `0x36`, `0x39`, `0x97`, and `0x9a`.
- The `ScreenToClient` bytes are not legal masks because the pointer-load
  instruction is still scheduled before the first point `lea`; masking would
  cover instruction-order bytes at `0x41-0x4a`.

Non-maskable blocker:

Attempt 2 did not produce a promotable candidate. The best new probe improved
the early source-order story by forcing a volatile read of `control_id` before
loading the `GetDlgItem` pointer, but VC4 put that child id in `ebx` and moved
the function pointer to `edi`. The original requires `dialog` in `esi`,
`control_id` in `edi`, and `GetDlgItem` in `ebx`. Later drift matches the prior
blockers: `ScreenToClient` load before the first `lea`, `eax` instead of `ecx`
for the second point, and different rectangle adjustment/final `cx`/`cy`
register scheduling.

The existing 2026-06-03 pass remains better overall:
`_OtMoveControlToDialogCoordsSharedPointAliasOn_20260603_Wip` at `64/170`.
No byte-identical or mask-only-valid semantic candidate was found in this
attempt.

## 2026-06-03 continuation

Build/output directories used:

- Revalidated existing 2026-06-03 probes: `a/mcdc3_base`
- Revalidated existing attempt-2 probes: `a/mcdc3_attempt2`
- New attempt-2 compile reached the move-control object in `a/mcdc3_new1`,
  then stopped in unrelated dirty trail code:
  `src/otwin/trail/event_handlers.cpp` references missing
  `JourneyState_00424e30::late_season_marker`.
- To measure only this lane without touching the trail worker files, the
  updated
  `src_otwin__recovery_app_move_control_to_dialog_coords_20260603_attempt2_wip.obj`
  from `a/mcdc3_new1` was relinked with the previous successful attempt-2
  object set in `a/mcdc3_relink1`.

New measured probes:

- `_OtMoveControlToDialogCoordsVolatileTouchThenGetAliasOn_20260603_Wip`:
  `147/170`.
- `_OtMoveControlToDialogCoordsVolatileRightBottomAliasOn_20260603_Wip`:
  `83/170`.
- `_OtMoveControlToDialogCoordsVolatileRightBottomTailTempsAliasOn_20260603_Wip`:
  `94/170`.
- `_OtMoveControlToDialogCoordsIndexedPointAliasOn_20260603_Wip`: `102/170`.

Revalidated reference candidates:

- `_OtMoveControlToDialogCoordsSharedPointAliasOn_20260603_Wip`: `64/170`
  in `a/mcdc3_base`, candidate RVA `0x00039840`.
- `_OtMoveControlToDialogCoordsPointAdvanceAliasOn_20260603_Wip`: `64/170`
  in `a/mcdc3_base`, candidate RVA `0x00039790`.
- `_OtMoveControlToDialogCoordsVolatileChildAliasOn_20260603_Wip`: `67/170`
  in `a/mcdc3_relink1`, candidate RVA `0x00038460`.

Best residual remains:

- Symbol: `_OtMoveControlToDialogCoordsSharedPointAliasOn_20260603_Wip`.
- Artifact dir: `a/mcdc3_base`.
- Raw diff count: `64/170`.
- Raw diff offsets:
  `0xe, 0xf, 0x10, 0x11, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x50, 0x53, 0x58, 0x5a, 0x5c, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x66, 0x67, 0x68, 0x6a, 0x6b, 0x6c, 0x6e, 0x70, 0x71, 0x72, 0x7e, 0x82, 0x85, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x9e, 0x9f, 0xa0, 0xa1`.

Legal mask candidates on the best residual are unchanged:

- `0x0e-0x11` / decimal `14-17`: `IsWindow` pointer operand.
- `0x3d-0x40` / decimal `61-64`: `GetWindowRect` direct/global call
  operand.
- `0x9e-0xa1` / decimal `158-161`: `SetWindowPos` direct/global call
  operand.

Hard blocker:

No new probe reached mask-only-valid. The `volatile` child-id probe still gets
the early control-id load before the `GetDlgItem` pointer load, but VC4 assigns
the child id to `ebx` and the function pointer to `edi`; the original needs
`edi` for the child id and `ebx` for `GetDlgItem`. The volatile right/bottom
probes recover more of the original accumulator ordering, but they lengthen or
shift the tail and regress the same non-maskable `GetDlgItem` and
`ScreenToClient` scheduling differences. The best `64/170` candidate remains
blocked by instruction-order/register drift, not by address operands.

## 2026-06-03 continuation 2

Build/output directories used:

- Focused attempt-2 revalidation: `a/mcdc4_current_relink`.
- New attempt-2 probe batches: `a/mcdc4_variants1_relink`,
  `a/mcdc4_variants2_relink`, and `a/mcdc4_variants3_relink`.
- Default-disabled single-TU compile check: `a/mcdc4_disabled_compile`.

Build method:

- Compiled only
  `src/otwin/_recovery/app/move_control_to_dialog_coords_20260603_attempt2_wip.cpp`
  with VC4 flags `/nologo /c /Gd /Zl /O1`.
- Enabled probe builds used
  `/DOT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES=1`.
- Relinked the updated move-control object into a copied
  `a/mcdc3_relink1` object set by rewriting the previous response file to the
  new artifact directory. This avoided unrelated dirty trail source failures
  while keeping the lane measurement isolated.

Existing attempt-2 probes remeasured in `a/mcdc4_current_relink`:

- `_OtMoveControlToDialogCoordsAttempt2BaselineAliasOn_20260603_Wip`:
  `102/170`.
- `_OtMoveControlToDialogCoordsVolatileChildAliasOn_20260603_Wip`:
  `67/170`.
- `_OtMoveControlToDialogCoordsVolatileChildNoPointAliasOn_20260603_Wip`:
  `67/170`.
- `_OtMoveControlToDialogCoordsRegisterGetVolatileChildAliasOn_20260603_Wip`:
  `89/170`.
- `_OtMoveControlToDialogCoordsVolatilePointAliasOn_20260603_Wip`:
  `136/170`.
- `_OtMoveControlToDialogCoordsWidthHeightTempsAliasOn_20260603_Wip`:
  `102/170`.
- `_OtMoveControlToDialogCoordsVolatileTouchThenGetAliasOn_20260603_Wip`:
  `147/170`.
- `_OtMoveControlToDialogCoordsVolatileRightBottomAliasOn_20260603_Wip`:
  `83/170`.
- `_OtMoveControlToDialogCoordsVolatileRightBottomTailTempsAliasOn_20260603_Wip`:
  `94/170`.
- `_OtMoveControlToDialogCoordsIndexedPointAliasOn_20260603_Wip`: `102/170`.

New measured probes:

- `_OtMoveControlToDialogCoordsVolatileChildNoRegisterAliasOn_20260603_Wip`:
  `67/170`.
- `_OtMoveControlToDialogCoordsPlainChildFirstAliasOn_20260603_Wip`:
  `64/170`.
- `_OtMoveControlToDialogCoordsVolatileChildWindowLocalAliasOn_20260603_Wip`:
  `81/170`.
- `_OtMoveControlToDialogCoordsReloadPointAfterRectAliasOn_20260603_Wip`:
  `85/170`.
- `_OtMoveControlToDialogCoordsVolatileScreenLoadAliasOn_20260603_Wip`:
  `85/170`.
- `_OtMoveControlToDialogCoordsOriginalMathTempsAliasOn_20260603_Wip`:
  `147/170`.
- `_OtMoveControlToDialogCoordsRegisterParentVolatileChildAliasOn_20260603_Wip`:
  `67/170`.
- `_OtMoveControlToDialogCoordsRegisterParentPlainChildAliasOn_20260603_Wip`:
  `88/170`.
- `_OtMoveControlToDialogCoordsRegisterParentRegisterGetAliasOn_20260603_Wip`:
  `101/170`.
- `_OtMoveControlToDialogCoordsPlainChildFirstAliasOff_20260603_Wip`:
  `85/170`.
- `_OtMoveControlToDialogCoordsVolatileChildAliasOff_20260603_Wip`:
  `89/170`.
- `_OtMoveControlToDialogCoordsVolatileRightBottomStoreLeftAliasOn_20260603_Wip`:
  `87/170`.
- `_OtMoveControlToDialogCoordsVolatileRectStoresAliasOn_20260603_Wip`:
  `138/170`.

Best new attempt-2 probe:

- Symbol: `_OtMoveControlToDialogCoordsPlainChildFirstAliasOn_20260603_Wip`.
- Artifact dir: `a/mcdc4_variants3_relink`.
- Candidate RVA: `0x00038b70`.
- Raw diff count: `64/170`.
- Raw diff offsets:
  `0xe, 0xf, 0x10, 0x11, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x50, 0x53, 0x58, 0x5a, 0x5c, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x66, 0x67, 0x68, 0x6a, 0x6b, 0x6c, 0x6e, 0x70, 0x71, 0x72, 0x7e, 0x82, 0x85, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x9e, 0x9f, 0xa0, 0xa1`.

Legal mask candidates on the best new probe:

- `0x0e-0x11` / decimal `14-17`: `IsWindow` global pointer operand.
- `0x3d-0x40` / decimal `61-64`: `GetWindowRect` direct/global call
  operand.
- `0x9e-0xa1` / decimal `158-161`: `SetWindowPos` direct/global call
  operand.

Mask legality and caveats:

- The three ranges above are address operands and remain legal mask candidates.
- Applying only those legal ranges would still leave `52` non-maskable bytes.
- The `GetDlgItem` bytes are not legal masks on the best probe because VC4
  still emits the `GetDlgItem` pointer load before the `control_id` stack load.
  The volatile child-id variants reverse that instruction order, but then
  assign child id to `ebx` and the function pointer to `edi`; the original
  requires child id in `edi` and `GetDlgItem` in `ebx`.
- The `ScreenToClient` bytes are not legal masks because VC4 still loads the
  function pointer before the first point `lea`, and uses `eax` rather than
  the original `ecx` for the second point.
- Tail probes with volatile right/bottom loads recover more of the original
  accumulator order, but move `push 4` ahead of the rectangle stores or add
  volatile-store noise, regressing to `83/170`, `87/170`, or worse.

Promotable: no. The new attempt-2 lane now ties the prior cross-TU best at
`64/170`, but no byte-identical or mask-only-valid semantic candidate was
found in this pass.

## 2026-06-04 continuation

Build/output directories used:

- Full baseline attempt with absolute `O:\a\move_ctrl_20260604_baseline\vc40`
  failed before compile because `build-match-candidates.ps1` joins
  `-OutputDirectory` to the repo root and cannot accept an absolute drive path.
- Full baseline attempt with repo-relative
  `a\move_ctrl_20260604_baseline\vc40` compiled objects but failed to launch
  the linker from the long `C:\Users\...` path:
  `Program 'link.exe' failed to run: The filename or extension is too long`.
- Full baseline attempt from short subst path `R:\` into
  `a\move_ctrl_20260604_baseline_subst\vc40` compiled objects but hit the
  current shared full-link blocker:
  `LINK : fatal error LNK1141: failure during build of exports file`.
- Focused unchanged attempt-2 revalidation: `a\move_ctrl_20260604_probe0`.
- New focused probe batches: `a\move_ctrl_20260604_variants1`,
  `a\move_ctrl_20260604_variants2`, and
  `a\move_ctrl_20260604_variants3`.
- Default-disabled single-TU compile check:
  `a\move_ctrl_20260604_disabled_compile`.

Build method:

- Focused probe DLLs compile only
  `src/otwin/_recovery/app/move_control_to_dialog_coords_20260603_attempt2_wip.cpp`
  with VC4 flags `/nologo /c /Gd /Zl /O1` and
  `/DOT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES=1`, then link that object
  as a minimal `/DLL /NOENTRY` image for `diff-symbol-bytes.ps1`.
- The normal disabled compile omitted the probe macro and produced a 132-byte
  inert object, preserving default-disabled behavior.

Revalidated references:

- `_OtMoveControlToDialogCoordsPlainChildFirstAliasOn_20260603_Wip`:
  `64/170` in `a\move_ctrl_20260604_variants3`, candidate RVA `0x000017c0`.
- `_OtMoveControlToDialogCoordsVolatileChildAliasOn_20260603_Wip`:
  `67/170` in `a\move_ctrl_20260604_variants3`, candidate RVA `0x000010b0`.

New measured probes in `a\move_ctrl_20260604_variants3`:

- `_OtMoveControlToDialogCoordsPrecomputedPointsAliasOn_20260604_Wip`:
  `64/170`, candidate RVA `0x000020c0`.
- `_OtMoveControlToDialogCoordsCallAssignAliasOn_20260604_Wip`: `85/170`.
- `_OtMoveControlToDialogCoordsCallAssignLateArgsAliasOn_20260604_Wip`:
  `85/170`.
- `_OtMoveControlToDialogCoordsRegisterChildPlainAliasOn_20260604_Wip`:
  `85/170`.
- `_OtMoveControlToDialogCoordsRegisterRightBottomAliasOn_20260604_Wip`:
  `88/170`.
- `_OtMoveControlToDialogCoordsBottomRightDeclAliasOn_20260604_Wip`:
  `100/170`.
- `_OtMoveControlToDialogCoordsBottomFirstLoadAliasOn_20260604_Wip`:
  `102/170`.
- `_OtMoveControlToDialogCoordsDirectScreenAliasOn_20260604_Wip`: `119/170`.
- `_OtMoveControlToDialogCoordsPlainSizeFromArgsAliasOn_20260604_Wip`:
  `138/170`.
- `_OtMoveControlToDialogCoordsRegisterChildSizeFromArgsAliasOn_20260604_Wip`:
  `143/170`.
- `_OtMoveControlToDialogCoordsRegisterChildSizeTempsAliasOn_20260604_Wip`:
  `145/170`.

Best new 2026-06-04 probe:

- Symbol: `_OtMoveControlToDialogCoordsPrecomputedPointsAliasOn_20260604_Wip`.
- Artifact dir: `a\move_ctrl_20260604_variants3`.
- Candidate image: `a\move_ctrl_20260604_variants3\move-control-attempt2.dll`.
- Candidate map: `a\move_ctrl_20260604_variants3\move-control-attempt2.map`.
- Candidate RVA: `0x000020c0`.
- Raw diff count: `64/170`.
- Raw diff offsets:
  `0xe, 0xf, 0x10, 0x11, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x50, 0x53, 0x58, 0x5a, 0x5c, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x66, 0x67, 0x68, 0x6a, 0x6b, 0x6c, 0x6e, 0x70, 0x71, 0x72, 0x7e, 0x82, 0x85, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x9e, 0x9f, 0xa0, 0xa1`.

Mask legality:

- Legal mask candidates remain unchanged:
  `0x0e-0x11` (`IsWindow` pointer operand),
  `0x3d-0x40` (`GetWindowRect` pointer/call operand), and
  `0x9e-0xa1` (`SetWindowPos` pointer/call operand).
- Applying only those legal address ranges still leaves `52` non-maskable
  differing bytes.

2026-06-04 findings:

- `PrecomputedPointsAliasOn` ties the best `64/170` result, but VC4 folds the
  precomputed point locals back into the same `ScreenToClient` schedule, so it
  does not improve the non-maskable `0x41-0x4a` drift.
- `register child_id` and call-assignment probes recover more of the original
  arithmetic schedule, but they lengthen the function and shift the shared
  epilogue target from the original `0xa2` shape to `0xa6`, regressing to
  `85/170`.
- `DirectScreenAliasOn` forces LEA-before-call shape for the screen points, but
  emits direct global pointer calls instead of caching `ScreenToClient` in
  `ebp`; that regresses to `119/170`.
- Non-volatile `cx/cy` size expressions and width/height temps do not help;
  VC4 rewrites the tail and regresses to `138/170` or worse.

Promotable: no. No byte-identical or mask-only-valid semantic candidate was
found. The best 2026-06-04 probe only ties the previous `64/170` residual, and
the hard blockers remain real instruction-order/register-schedule differences,
not maskable address operands.

## 2026-06-04 tail-register continuation

Scope stayed limited to
`src/otwin/_recovery/app/move_control_to_dialog_coords_20260603_attempt2_wip.cpp`.
No manifest, backlog, exact scaffold, generated file, product TU, or notes
outside this file were edited by the worker pass.

Additional probes were added to test child-id load order, call-assignment
forms, and late tail argument registers. Best verified symbol:

```text
_OtMoveControlToDialogCoordsTailRegisterArgsAliasOn_20260604_Wip
artifact: O:\a\move_ctrl_codex_20260604_variants1
candidate RVA: 0x00002820
raw residual: 55/170
```

Legal masks still cover only these operand ranges:

```text
0x0e-0x11  IsWindow
0x3d-0x40  GetWindowRect
0x9e-0xa1  SetWindowPos
```

After those legal masks, `43` non-maskable bytes remain. The new tail-register
variant improves the final `SetWindowPos` argument setup versus the prior
`64/170` best, but the row is still blocked by real `GetDlgItem` load/control
ID order, `ScreenToClient` load/LEA order, and middle rectangle arithmetic
scheduling drift. No byte-identical or mask-only-valid semantic candidate was
found.

## 2026-06-04 worker continuation

Scope stayed limited to:

- `src/otwin/_recovery/app/move_control_to_dialog_coords_20260603_attempt2_wip.cpp`
- `docs/recovery/app/move_control_to_dialog_coords_2026_06_03_attempt2_notes.md`

Scratch/artifacts:

- `a\move_control_20260604_worker\probe0`: revalidated current best
  focused probe DLL.
- `a\move_control_20260604_worker\probe1` through `probe4`: new focused
  probe DLL batches.
- `a\move_control_20260604_worker\disabled_compile`: default-disabled
  single-TU compile check.

Focused build method:

```text
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES=1 /Fo<obj> src\otwin\_recovery\app\move_control_to_dialog_coords_20260603_attempt2_wip.cpp
C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /MAP:<map> /OUT:<dll> <obj>
```

Diff commands used the repo helpers:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x1480 -Size 0xaa -CandidatePath a\move_control_20260604_worker\probe4\move-control-attempt2.dll -CandidateMapPath a\move_control_20260604_worker\probe4\move-control-attempt2.map -CandidateSymbol <symbol> -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x1480 -Size 0xaa -CandidatePath a\move_control_20260604_worker\probe4\move-control-attempt2.dll -CandidateMapPath a\move_control_20260604_worker\probe4\move-control-attempt2.map -CandidateSymbol <symbol> -CandidateObjectPath a\move_control_20260604_worker\probe4\move_control_to_dialog_coords_20260603_attempt2_wip.obj
```

New probes measured from final artifact
`a\move_control_20260604_worker\probe4`:

- `_OtMoveControlToDialogCoordsTailRegisterChildCommaAliasOn_20260604_Wip`:
  `87/170`, candidate RVA `0x00002a30`.
- `_OtMoveControlToDialogCoordsTailRegisterPointCommaAliasOn_20260604_Wip`:
  `87/170`, candidate RVA `0x00002ae0`.
- `_OtMoveControlToDialogCoordsTailRegisterChildPointCommaAliasOn_20260604_Wip`:
  `91/170`, candidate RVA `0x00002b90`.
- `_OtMoveControlToDialogCoordsTailVolatileRectRegisterArgsAliasOn_20260604_Wip`:
  `53/170`, candidate RVA `0x00002c40`.
- `_OtMoveControlToDialogCoordsTailVolatileRectLateRegisterArgsAliasOn_20260604_Wip`:
  `53/170`, candidate RVA `0x00002cf0`.
- `_OtMoveControlToDialogCoordsTailVolatileRectLateMemoryArgsAliasOn_20260604_Wip`:
  `53/170`, candidate RVA `0x00002da0`.
- `_OtMoveControlToDialogCoordsTailVolatileRectVolatileLeftStoreAliasOn_20260604_Wip`:
  `53/170`, candidate RVA `0x00002e50`.
- `_OtMoveControlToDialogCoordsTailVolatileRectFinalRectArgsAliasOn_20260604_Wip`:
  `83/170`, candidate RVA `0x00002f00`.
- `_OtMoveControlToDialogCoordsTailVolatileRectVolatileArgsAliasOn_20260604_Wip`:
  `59/170`, candidate RVA `0x00002fb0`.

Best verified symbol:

```text
_OtMoveControlToDialogCoordsTailVolatileRectRegisterArgsAliasOn_20260604_Wip
artifact: O:\a\move_control_20260604_worker\probe4
candidate image: O:\a\move_control_20260604_worker\probe4\move-control-attempt2.dll
candidate map: O:\a\move_control_20260604_worker\probe4\move-control-attempt2.map
candidate object: O:\a\move_control_20260604_worker\probe4\move_control_to_dialog_coords_20260603_attempt2_wip.obj
candidate RVA: 0x00002c40
raw residual: 53/170
```

Raw diff offsets for the best symbol:

```text
0xe, 0xf, 0x10, 0x11, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x50, 0x53, 0x5c, 0x5e, 0x5f, 0x60, 0x62, 0x63, 0x64, 0x66, 0x67, 0x68, 0x6a, 0x6b, 0x6c, 0x6e, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x9e, 0x9f, 0xa0, 0xa1
```

Legal mask ranges remain:

```text
0x0e-0x11  IsWindow pointer operand
0x3d-0x40  GetWindowRect pointer/call operand
0x9e-0xa1  SetWindowPos pointer/call operand
```

Applying those three legal address ranges leaves `41` non-maskable differing
bytes.

Findings:

- `TailVolatileRectRegisterArgsAliasOn` improves the previous `55/170` best
  by recovering more of the middle rect arithmetic: it keeps the `right` and
  `bottom` accumulator registers aligned through the add pair.
- The comma-expression child and point probes did not fix the two large
  schedule blockers. VC4 still emits the `GetDlgItem` pointer load before the
  `control_id` stack load, and still emits the `ScreenToClient` function
  pointer load before the first point `lea`.
- The late x/y and volatile x/y probes did not produce the original argument
  load order. The best emitted math block still loads `new_x`/`new_y` before
  both subtractions and pushes `4` before the `rect[0]` store.
- The `GetDlgItem` bytes at `0x1d-0x25` are not maskable because the drift
  covers instruction order and register scheduling, not just the pointer
  operand.
- The `ScreenToClient` bytes at `0x41-0x4a`, plus `0x50` and `0x53`, are not
  maskable because the candidate has `mov ebp,[ScreenToClient]` before the
  first `lea` and uses `eax` for the second point where the original uses
  `ecx`.
- The middle math/store bytes at `0x5c-0x78` are not maskable because they are
  real load/sub/store/push scheduling differences.

Default-disabled verification:

- `C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Fo...` without
  `OT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES=1` produced a 132-byte
  object in `a\move_control_20260604_worker\disabled_compile`, confirming the
  WIP probes remain inert by default.

Promotable: no. No byte-identical or mask-only-valid semantic candidate was
found in this pass. Best measured result is now `53/170`, but the remaining
`41` bytes after legal masks are hard codegen differences.

## 2026-06-04 move-coords worker continuation

Scope stayed limited to:

- `src/otwin/_recovery/app/move_control_to_dialog_coords_20260603_attempt2_wip.cpp`
- `docs/recovery/app/move_control_to_dialog_coords_2026_06_03_attempt2_notes.md`

Scratch/artifacts:

- `O:\a\move_coords_20260604_worker\probe0`: unchanged focused revalidation.
- `O:\a\move_coords_20260604_worker\probe1`: new focused probe DLL batch.
- `O:\a\move_coords_20260604_worker\mode_od`,
  `O:\a\move_coords_20260604_worker\mode_o1_no_alias`, and
  `O:\a\move_coords_20260604_worker\mode_o2`: diagnostic compiler-mode probes.
- `O:\a\move_coords_20260604_worker\disabled_compile`: default-disabled
  single-TU compile check.

Focused build method:

```text
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES=1 /Fo<obj> src\otwin\_recovery\app\move_control_to_dialog_coords_20260603_attempt2_wip.cpp
C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /MAP:<map> /OUT:<dll> <obj>
```

New probes measured in final artifact
`O:\a\move_coords_20260604_worker\probe1`:

- `_OtMoveControlToDialogCoordsTailVolatileRectChildLoadFirstAliasOn_20260604_Wip`:
  `56/170`, candidate RVA `0x00003060`.
- `_OtMoveControlToDialogCoordsTailVolatileRectRegisterChildLoadFirstAliasOn_20260604_Wip`:
  `56/170`, candidate RVA `0x00003110`.
- `_OtMoveControlToDialogCoordsTailVolatileRectVolatilePointAliasOn_20260604_Wip`:
  `128/170`, candidate RVA `0x000031c0`.
- `_OtMoveControlToDialogCoordsTailVolatileRectNoPointAliasOn_20260604_Wip`:
  `53/170`, candidate RVA `0x00003290`.
- `_OtMoveControlToDialogCoordsTailVolatileRectAllVolatileStoresAliasOn_20260604_Wip`:
  `137/170`, candidate RVA `0x00003340`.

Revalidated best symbol in `probe1`:

```text
_OtMoveControlToDialogCoordsTailVolatileRectRegisterArgsAliasOn_20260604_Wip
artifact: O:\a\move_coords_20260604_worker\probe1
candidate image: O:\a\move_coords_20260604_worker\probe1\move-control-attempt2.dll
candidate map: O:\a\move_coords_20260604_worker\probe1\move-control-attempt2.map
candidate object: O:\a\move_coords_20260604_worker\probe1\move_control_to_dialog_coords_20260603_attempt2_wip.obj
candidate RVA: 0x00002c40
raw residual: 53/170
```

Raw diff offsets for the best symbol:

```text
0xe, 0xf, 0x10, 0x11, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x50, 0x53, 0x5c, 0x5e, 0x5f, 0x60, 0x62, 0x63, 0x64, 0x66, 0x67, 0x68, 0x6a, 0x6b, 0x6c, 0x6e, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x9e, 0x9f, 0xa0, 0xa1
```

Legal mask ranges remain unchanged:

```text
0x0e-0x11  IsWindow pointer operand
0x3d-0x40  GetWindowRect pointer/call operand
0x9e-0xa1  SetWindowPos pointer/call operand
```

Applying those three legal address ranges leaves `41` non-maskable differing
bytes.

Findings:

- The child-load-first variants forced the `control_id` stack load before the
  `GetDlgItem` pointer load, but VC4 again assigned `control_id` to `ebx` and
  the function pointer to `edi`; this regressed the reusable `GetDlgItem`
  call register from the original `ebx` shape and measured `56/170`.
- The no-point variant compiled to the same best residual pattern as
  `TailVolatileRectRegisterArgsAliasOn`, so removing the explicit point local
  does not affect the `ScreenToClient` load-before-LEA blocker.
- The volatile-point and all-volatile-store probes add real stack traffic and
  are not viable.
- Diagnostic compiler-mode probes did not expose a useful promotion path:
  `/Od` measured `165/170`; `/O1 /Ow-` and `/O2` both tied the `53/170` best
  on the current symbol. The manifest semantic mode remains `/O1`.

Default-disabled verification:

- `C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Fo...` without
  `OT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES=1` produced a 132-byte
  object in `O:\a\move_coords_20260604_worker\disabled_compile`.

Promotable: no. No byte-identical or mask-only-valid semantic candidate was
found in this pass. The best candidate remains
`_OtMoveControlToDialogCoordsTailVolatileRectRegisterArgsAliasOn_20260604_Wip`
at `53/170`; the remaining non-maskable bytes are still real register and
instruction scheduling differences, not address operands.

## 2026-07-16 Product migration

The runnable Product graph now uses the minimal pure-C++ implementation in
`src/otwin/app/move_control_to_dialog_coords_runtime.cpp`. It calls the live
USER32 imports directly and does not use function-pointer surrogates, aliasing
flags, neighboring probe functions, or translation-unit context shaping.

Full-graph VC4 measurement:

```text
symbol: _OtMoveControlToDialogCoords_00401480_Product
candidate RVA: 0x00039370
original size: 170 bytes
candidate body size: 158 bytes
raw residual: 152/170
first hard difference: 0x05
validated masks retained: none
```

The retained Product implementation is intentionally less byte-close than the
historical `53/170` recovery probe because that probe depended on surrogate
function-pointer globals and non-default alias/context conditions. The Product
shape is executable and semantically direct.

Hard codegen differences begin with the callee-saved register allocation. The
original assigns dialog/control-id/GetDlgItem to ESI/EDI/EBX; the minimal TU
assigns them to EDI/EBX/ESI. That permutation changes the first argument load,
both validation calls, the repeated `GetDlgItem` calls, and the final
`SetWindowPos` setup. The candidate also schedules both `ScreenToClient` calls
and the rectangle arithmetic differently, then ends 12 bytes before the
original body. No address mask is retained because the corresponding import
operands are not aligned at the same instruction offsets in the candidate;
masking the original operands would hide candidate opcodes or tail bytes.
