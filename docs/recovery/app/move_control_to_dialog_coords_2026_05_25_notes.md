# OtMoveControlToDialogCoords WIP Pass - 2026-05-25

Scope: `OtMoveControlToDialogCoords` at original RVA `0x00001480`, size
`0x000000aa`.

Baseline measured against `artifacts/otmatch/vc40-final-649`:

- `_OtMoveControlToDialogCoords_00401480_Semantic`: `103/170`.
- `_OtMoveControlToDialogCoords_00001480_Wip`: `112/170`.
- `_OtMoveControlToDialogCoordsDirectImport_00001480_Wip`: `164/170`.

Isolated trials built in `artifacts/otmatch/vc40-app-ui-worker`:

- `LocalScreen`: `154/170`. Caching `ScreenToClient` shortened the body and
  moved the import load before the first `lea`.
- `CallShape`: `137/170`. Delaying rect stores into the `SetWindowPos`
  argument expression preserved some tail shape, but still shortened the
  branch targets and changed the size arithmetic register plan.
- `OriginalMath`: `105/170`. Keeping explicit `right`/`bottom` temporaries was
  close to the existing best but VC4 still loaded `GetDlgItem` before
  `control_id` and algebraically rewrote the width/height math.
- `OriginalMathCallShape`: `121/170`.
- `NoXYTemps`: `107/170`.
- `ChildLocal`: `107/170`.

Follow-up scoped pass in `artifacts/otmatch/vc40-movecontrol-pass2`:

- Temporarily tested readable variants `RectReload`, `OriginalStores`,
  `VolatileRect`, `VolatileDirect`, and `VolatileDirectCached` in
  `src/otwin/_recovery/app/move_control_to_dialog_coords_wip.cpp`, then
  removed them because none closed the row.
- Best temporary symbol:
  `_OtMoveControlToDialogCoordsVolatileDirectCached_00001480_Wip`.
- Result: `53/170`.
- Legal mask candidates only covered IAT operands at the `IsWindow`,
  `GetWindowRect`, and `SetWindowPos` loads/calls. The remaining differences
  were non-maskable source-shape drift: `GetDlgItem` pointer load before
  `control_id`, `ScreenToClient` pointer load before the first `lea`, and
  rect store/push scheduling around the final `SetWindowPos` call.

Hard blocker:

The current best readable source still misses three real instruction-shape
choices. The original loads `control_id` into `edi` before loading the
`GetDlgItem` function pointer into `ebx`; VC4 schedules those in the opposite
order. The original loads `ScreenToClient` once into `ebp` and reuses it for
both calls; the readable variants either reload it or move the load too early.
Finally, the original computes adjusted `right`/`bottom` with `eax`/`ebp`,
then computes `cx`/`cy` from the stored rect during argument setup, while VC4
folds the algebra into different registers.

No source variant from this pass was byte-closed, and no manifest/backlog/build
files were edited.
