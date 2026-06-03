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
