# OtMoveControlToDialogCoords WIP Pass - 2026-06-02

Scope: `OtMoveControlToDialogCoords` at original RVA `0x00001480`, size
`0x000000aa`.

Build/output directories used:

- `/O1`: `artifacts/otmatch/agent-move-control`
- `/O2` comparison: `artifacts/otmatch/agent-move-control-o2`

Write lane:

- `src/otwin/_recovery/app/move_control_to_dialog_coords_20260602_wip.cpp`
- Probes are default-disabled with `OT_MOVE_CONTROL_20260602_ENABLE_PROBES 0`.

Baseline/current manifest symbol:

- `_OtMoveControlToDialogCoords_00401480_Semantic`: `103/170` under `/O1`.
- `_OtMoveControlToDialogCoords_00401480_Semantic`: `103/170` under `/O2`.

Measured probes:

- `_OtMoveControlToDialogCoordsSplitRectVolatileArgs_20260602_Wip`: `123/170`.
- `_OtMoveControlToDialogCoordsChildFirstSplitRect_20260602_Wip`: `107/170`.
- `_OtMoveControlToDialogCoordsScreenLocalPoints_20260602_Wip`: `85/170`.
- `_OtMoveControlToDialogCoordsOriginalExprVolatileArgs_20260602_Wip`: `103/170`.
- `_OtMoveControlToDialogCoordsOriginalExprNoTemps_20260602_Wip`: `109/170`.
- `_OtMoveControlToDialogCoordsScreenAfterFirstDirect_20260602_Wip`: `92/170`.
- `_OtMoveControlToDialogCoordsSplitRectArgExpr_20260602_Wip`: `108/170`.
- `_OtMoveControlToDialogCoordsChildFirstArgExpr_20260602_Wip`: `103/170`.
- `_OtMoveControlToDialogCoordsScreenLocalArgExpr_20260602_Wip`: `143/170`
  after final rebuild/disasm.
- `_OtMoveControlToDialogCoordsDirectGetSplitArg_20260602_Wip`: `156/170`.
- `_OtMoveControlToDialogCoordsRegisterChildDirectGet_20260602_Wip`: `156/170`.
- `_OtMoveControlToDialogCoordsStructExpr_20260602_Wip`: `109/170`.
- `_OtMoveControlToDialogCoordsStructNewArg_20260602_Wip`: `109/170`.
- `_OtMoveControlToDialogCoordsStructScreenLocal_20260602_Wip`: `137/170`.
- `_OtMoveControlToDialogCoordsScreenLocalPointsSizeMode_20260602_Wip`:
  `169/170`.
- `_OtMoveControlToDialogCoordsScreenLocalPointsAliasOn_20260602_Wip`:
  `64/170`.
- `_OtMoveControlToDialogCoordsOriginalExprAliasOn_20260602_Wip`: `103/170`.
- `_OtMoveControlToDialogCoordsNoTempsAliasOn_20260602_Wip`: `109/170`.
- `_OtMoveControlToDialogCoordsNewArgAliasOn_20260602_Wip`: `109/170`.

Best probe:

- Symbol: `_OtMoveControlToDialogCoordsScreenLocalPointsAliasOn_20260602_Wip`.
- Candidate RVA: `0x00039e80`.
- Raw diff offsets:
  `0xe, 0xf, 0x10, 0x11, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x50, 0x53, 0x58, 0x5a, 0x5c, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x66, 0x67, 0x68, 0x6a, 0x6b, 0x6c, 0x6e, 0x70, 0x71, 0x72, 0x7e, 0x82, 0x85, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x9e, 0x9f, 0xa0, 0xa1`.
- Legal decimal mask candidates on this probe only:
  `14-17` (`IsWindow` pointer operand),
  `61-64` (`GetWindowRect` pointer operand),
  `158-161` (`SetWindowPos` pointer operand).
- Mask legality: those three ranges are legal address operands. The
  `GetDlgItem` and `ScreenToClient` address bytes are not legal masks on the
  best probe because their instructions are schedule-shifted relative to the
  original; masking would cover opcode/register/stack-load bytes on one side.

Non-maskable blocker:

The best `/Oa` probe matches the original length, epilogue offset, and branch
distances, but it is not mask-only-valid.

- At offsets `0x1d-0x25`, VC4 still emits `mov ebx, [GetDlgItem]` before
  `mov edi, [esp+28h]`. The original loads `control_id` into `edi` first, then
  loads `GetDlgItem` into `ebx`.
- At offsets `0x41-0x4a`, the probe emits the `ScreenToClient` function-pointer
  load before the first point `lea`. The original emits `lea eax, [esp+10h]`,
  then loads `ScreenToClient` into `ebp`. The probe also uses `eax` for the
  second point where the original uses `ecx` (`0x50`, `0x53`).
- At offsets around `0x58-0x72`, scoped `/Oa` preserves length but algebraically
  rewrites the rectangle adjustment as `new_x/new_y - left/top + right/bottom`.
  The original loads `rect.right` into `eax` and `rect.bottom` into `ebp`,
  subtracts `left/top`, then loads `new_x/new_y` into `ecx/edx` and adds them.
- At offsets `0x7e`, `0x82`, and `0x85-0x91`, the probe stores adjusted
  `right/bottom` through different registers and computes final dimensions from
  cached/memory operands. The original stores `right` in `eax`, `bottom` in
  `ebp`, then reloads `rect.bottom` and `rect.right` for the `cy`/`cx` pushes
  and subtracts the `edx`/`ecx` new-coordinate registers.

No byte-identical or mask-only-valid semantic candidate was found in this pass.
