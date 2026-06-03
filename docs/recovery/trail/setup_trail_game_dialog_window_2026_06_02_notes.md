# OtSetupTrailGameDialogWindow WIP - 2026-06-02

Target: `OtSetupTrailGameDialogWindow_0002ee60`, `Oregon32.exe` RVA
`0x0002ee60`, VA `0x0042ee60`, size `0x128`.

Manifest row: `tools/otmatch/functions.vc40-real-cpp.csv` row 849 currently
points at `_OtSetupTrailGameDialogWindow_0002ee60_Wip` with no mask. The row
notes the 2026-05-21 scaffold-drain residual `289/296`.

Tracked sources checked:

- Current accepted WIP symbol:
  `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp` is a stub that sets
  `g_drainTrailUi_00400000.initialized`, disables controls, and returns `1`.
- Exact bytes:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp` contains the
  generated `_emit` scaffold for the 296-byte original body.
- Ghidra artifacts generated under
  `artifacts/recovery/trail/setup_trail_game_dialog_window_20260602/`.

## Dossier

Ghidra decompilation identifies this as a WM_INITDIALOG-style setup helper:

- Caller: `OtTrailGameDialogProc @ 0x0042dff0`, call site `0x0042e73a`.
- Imports: `GetParent`, `GetClientRect`, `GetDialogBaseUnits`, `SetWindowPos`,
  `MessageBoxA`.
- Direct callees: `FUN_00401290` at `0x00401290`,
  `FUN_00430a40` at `0x00430a40`, `OtConstructTrailGameDialogState` at
  `0x0042efa0`, and `OtInitTrailGameDialog` at `0x0042c2e0`.
- Behavior:
  - Query parent client rect.
  - Inset the dialog by 10 pixels on all sides with `SetWindowPos(..., 4)`.
  - Query the dialog client rect.
  - Scale child controls `0x1068..0x107b` and `0x0fd2..0x0fe1` through
    `FUN_00401290(dialog, control, base_x, base_y)`.
  - Allocate `0x0a58` bytes, construct the trail-game dialog state, and store
    it into `DAT_0043bc00`.
  - On allocation/construct failure, show the allocation failure message.
  - Otherwise call `OtInitTrailGameDialog(DAT_004390a8, dialog)`.

The original body has VC4 EH/new cleanup shape:
`fs:[0]` setup, local EH state at `[ebp-4]`, allocation via `0x00430a40`,
constructor call to `0x0042efa0`, and an out-of-line cleanup landing pad after
the nominal `0x128`-byte function range that calls operator delete at
`0x00430730`.

## WIP Artifact

Source: `src/otwin/_recovery/trail/setup_trail_game_dialog_window_20260602_wip.cpp`.

The TU is default-disabled:
`OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260602_WIP` defaults to `0`.
Normal match-candidate builds therefore keep the manifest-owned root WIP symbol
unchanged.

Best semantic symbol:
`_OtSetupTrailGameDialogWindowTempsNewExpr_20260602_Wip`.

This variant uses readable C++ with a `new TrailGameDialogState_0042ee60`
expression and a class-local `operator new`, so VC4 emits the EH/new cleanup
surface. The constructor body delegates to the current
`OtConstructTrailGameDialogState_0002efa0_Wip` symbol only to keep the enabled
probe linkable; the setup function's byte shape is still the target under test.

## Validation

Commands were run from the repository root.

- Default build:
  `tools/otmatch/build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1`
- Default one-symbol diff:
  `_OtSetupTrailGameDialogWindow_0002ee60_Wip` remained `289/296`.
- Enabled no-`/GX` WIP build:
  `-OutputDirectory artifacts\otmatch\vc40-setup-ee60-wip`
  with `/DOTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260602_WIP=1`.
- Enabled `/GX` WIP build:
  `-OutputDirectory artifacts\otmatch\vc40-setup-ee60-wip-gx`
  with `/DOTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260602_WIP=1 /GX`.

Measured raw residuals:

| Symbol | Flags | Residual |
| --- | --- | --- |
| `_OtSetupTrailGameDialogWindow_0002ee60_Wip` | default `/O1` | `289/296` |
| `_OtSetupTrailGameDialogWindowNewExpr_20260602_Wip` | `/O1` | `291/296` |
| `_OtSetupTrailGameDialogWindowManualCtor_20260602_Wip` | `/O1` | `291/296` |
| `_OtSetupTrailGameDialogWindowNewExpr_20260602_Wip` | `/O1 /GX` | `250/296` |
| `_OtSetupTrailGameDialogWindowTempsNewExpr_20260602_Wip` | `/O1 /GX` | `247/296` |
| `_OtSetupTrailGameDialogWindowVolatileWidthNewExpr_20260602_Wip` | `/O1 /GX` | `258/296` |
| `_OtSetupTrailGameDialogWindowEarlyCounterNewExpr_20260602_Wip` | `/O1 /GX` | `248/296` |
| `_OtSetupTrailGameDialogWindowManualCtor_20260602_Wip` | `/O1 /GX` | `291/296` |

The enabled `/GX` build still reports an unrelated existing warning in
`trail_daily_status_message_wip.cpp`; it did not block the focused artifact.

## Mask/Blocker Notes

For the best symbol, the raw residual is `247/296`. Current mask-ready ranges
are limited to the aligned early relocation operands:

- `12-15`: compiler EH handler pointer.
- `40-43`: `GetParent` IAT operand.
- `47-50`: first `GetClientRect` IAT operand.
- `53-56`: `GetDialogBaseUnits` function-pointer operand.

Later import, global, string, and direct-call operands are not mask-ready yet
because source-shape drift shifts the instruction stream before those sites.

Hard blocker bytes begin before the first control loop:

- Around `0x33-0x3f`, original uses `edi` for the cached
  `GetDialogBaseUnits` pointer, stores the low word in `[ebp-10]`, then reuses
  `edi` for the high word. The best candidate still keeps the low word in
  `edi` and the high word in `[ebp-10]`.
- Around `0x43-0x72`, the original precomputes dialog `x/y` in `ecx/edx` and
  then pushes `SetWindowPos` arguments. The candidate computes a different
  temp sequence and shifts the `SetWindowPos` call.
- In both child-control loops, the candidate still pushes dialog-unit
  `height/width` in the opposite register/local role from the original.
- In the `new` block, the original uses `edi` for the allocation and `ecx` for
  the nullable constructed state. The candidate stores/tests through `eax`,
  even though `/GX` restores the broad EH shape.
- The successful-init tail emits an explicit `add esp,8` before the shared
  epilogue; the original relies on `mov esp, ebp` after jumping to the epilogue.

No promotion was attempted.
