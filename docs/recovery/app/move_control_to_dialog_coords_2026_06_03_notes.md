# OtMoveControlToDialogCoords WIP Pass - 2026-06-03

Scope: `OtMoveControlToDialogCoords` at original RVA `0x00001480`, size
`0x000000aa`.

Write lane:

- `src/otwin/_recovery/app/move_control_to_dialog_coords_20260603_wip.cpp`
- Probes are default-disabled with
  `OT_MOVE_CONTROL_20260603_ENABLE_PROBES 0`.

Build/output directory used:

- `artifacts/otmatch/agent-move-control-20260603`
- Requested full build command used LegacyMsvc `C:\msdev`, default `/Od`,
  semantic `/O1`.

Validation caveat:

- The normal full candidate build compiles the new default-disabled TU, then
  fails during the final full-object link with
  `LINK : fatal error LNK1141: failure during build of exports file`.
- The same link failure reproduced before and after this file's final edits in
  the current dirty workspace. Target byte comparisons below therefore use
  isolated target/probe DLLs linked into the same artifact directory.

Baseline/current manifest symbol:

- `_OtMoveControlToDialogCoords_00401480_Semantic`: `103/170`.
- Measured from isolated `graphics-pipeline-only.dll` because the current
  full-object link fails before producing `otwin-match-candidates.dll`.

Prior best revalidated:

- `_OtMoveControlToDialogCoordsScreenLocalPointsAliasOn_20260602_Wip`:
  `64/170`.
- Candidate RVA in the isolated 2026-06-02 probe image: `0x00001a30`.

2026-06-03 measured probes:

- `_OtMoveControlToDialogCoordsChildFirstScreenLocalAliasOn_20260603_Wip`:
  `102/170`.
- `_OtMoveControlToDialogCoordsScreenLocalNewArgAliasOn_20260603_Wip`:
  `137/170`.
- `_OtMoveControlToDialogCoordsOrderedMathAliasOn_20260603_Wip`: `83/170`.
- `_OtMoveControlToDialogCoordsOrderedMathNewArgAliasOn_20260603_Wip`:
  `138/170`.
- `_OtMoveControlToDialogCoordsChildFirstOrderedMathNewArgAliasOn_20260603_Wip`:
  `136/170`.
- `_OtMoveControlToDialogCoordsPointAdvanceAliasOn_20260603_Wip`: `64/170`.
- `_OtMoveControlToDialogCoordsSharedPointAliasOn_20260603_Wip`: `64/170`.
- `_OtMoveControlToDialogCoordsTwoPointLocalsAliasOn_20260603_Wip`:
  `88/170`.
- `_OtMoveControlToDialogCoordsLateNewTempsAliasOn_20260603_Wip`: `68/170`.
- `_OtMoveControlToDialogCoordsRegisterChildIdAliasOn_20260603_Wip`:
  `85/170`.

Best 2026-06-03 probe:

- Symbol: `_OtMoveControlToDialogCoordsSharedPointAliasOn_20260603_Wip`.
- Isolated candidate image:
  `artifacts/otmatch/agent-move-control-20260603/move-control-20260603-enabled.dll`.
- Candidate map:
  `artifacts/otmatch/agent-move-control-20260603/move-control-20260603-enabled.map`.
- Candidate RVA: `0x000013f0`.
- Raw diff count: `64/170`.
- Raw diff offsets:
  `0xe, 0xf, 0x10, 0x11, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x50, 0x53, 0x58, 0x5a, 0x5c, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x66, 0x67, 0x68, 0x6a, 0x6b, 0x6c, 0x6e, 0x70, 0x71, 0x72, 0x7e, 0x82, 0x85, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x9e, 0x9f, 0xa0, 0xa1`.

Legal mask candidates on the best 2026-06-03 probe:

- `0x0e-0x11` / decimal `14-17`: `IsWindow` global pointer operand.
- `0x3d-0x40` / decimal `61-64`: `GetWindowRect` global/direct-call operand.
- `0x9e-0xa1` / decimal `158-161`: `SetWindowPos` global/direct-call operand.

Mask legality:

- The three ranges above are address operands and are legal mask candidates.
- The `GetDlgItem` bytes are not legal masks on the best probe because the
  candidate emits the function-pointer load before the `control_id` stack load;
  masking would cover instruction-order/opcode bytes.
- The `ScreenToClient` bytes are not legal masks on the best probe because the
  pointer-load instruction is schedule-shifted before the first `lea`; masking
  would cover real instruction-shape bytes.

Non-maskable blocker:

The best 2026-06-03 probe ties the 2026-06-02 best but is still not
mask-only-valid.

- At `0x1d-0x25`, VC4 emits `mov ebx, [GetDlgItem]` before loading
  `control_id` into `edi`; the original loads `control_id` first, then loads
  the `GetDlgItem` pointer.
- At `0x41-0x4a`, VC4 emits the `ScreenToClient` pointer load before the first
  point `lea`; the original emits `lea eax, [esp+10h]`, then loads
  `ScreenToClient` into `ebp`. VC4 also uses `eax` for the second point where
  the original uses `ecx`.
- Around `0x58-0x72`, `/Oa` keeps the correct length but rewrites the rectangle
  adjustment as `new_x/new_y - left/top + right/bottom`. The original loads
  `right/bottom`, subtracts `left/top`, then loads `new_x/new_y` and adds.
- Around `0x7e`, `0x82`, and `0x85-0x91`, VC4 stores adjusted `right/bottom`
  through different registers and computes final `cx/cy` from memory operands
  instead of the original's `ecx/edx` new-coordinate registers.

Promotable: no. No byte-identical or mask-only-valid semantic candidate was
found in this pass.
