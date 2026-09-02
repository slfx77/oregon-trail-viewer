# `OtRunRaftingRoundLoop` Product recovery (2026-09-02)

## Identity and result

- Identity: `Oregon32.exe|0x270b0`
- Original VA/RVA/extent: `0x004270b0` / `0x000270b0` / `0x28a`
- Original instruction count: 202
- Product source: `src/otwin/river/rafting_dialog_callback.cpp`
- Product object: `src_otwin_river_rafting_dialog_callback.obj`
- Candidate symbol:
  `?OtRunRaftingRoundLoop_Product_004270b0@RiverTradeDialogState_004277b0_20260604@@QAEHPAX@Z`
- Retained source SHA-256:
  `7198bc46741773a4c2adb2c5dbe2721540d994572b10fd25fe20fbd9b2bcd200`

The normal VC4 `/O1` candidate is 650 bytes and 202 instructions, the same
extent and instruction count as the original. The focused comparison has 145
raw differences. All 145 occur inside 39 complete four-byte address operands;
after those operands are excluded, all 494 compared bytes match.

The retained source-shape result is
`timestamp-and-reset-after-obstacles` in
`artifacts/otmatch/sessions/55pct-20260901-v2/lanes/rafting-round-loop/closing-results.evidence.json`.
It is a meaningful ordinary-C++ trial with zero hard differences and a passing
non-trusting restoration check. Its successful source hash is the retained
source hash above.

## Recovered semantics and ABI

The original entry copies `ECX` to the persistent state register and ends in
`ret 4`, establishing a member call with one stack argument (the dialog
window). The Product declaration preserves that ABI. Its `0x44`-byte local
area, saved-register order, message structure, eight palette entries, and
register-backed collision latch all have the original instruction shape.

The recovered loop:

- saves and rotates palette entries `0x71..0x78` on a 120 ms cadence;
- starts and restarts `wtrrush.wav` and closes the wave device on exit;
- pumps the Windows message queue and returns zero for `WM_QUIT`;
- moves and animates the raft, advances its obstacle sequence, begins a new
  obstacle session, and updates active obstacles;
- latches a collision, applies/formats the loss, and displays the rock-impact
  message once;
- ends when the lead party member is dead, or otherwise restores the raft and
  collided obstacle sprite regions before clearing the latch.

The source uses an `int` for the register-backed collision latch. VC4 4.x does
not accept native `bool`; the full-width value also reflects the original EDI
lifetime and generated instructions.

## Mask and target review

The schema-4 paired check recognizes every mask range at the same offset,
width, and operand kind in both images. The original-side audit validates all
39 ranges. No opcode, register, stack offset, local branch, or semantic
immediate is masked.

The HIGHLOW/data and import operands resolve to the expected palette, media
mode, journey-state, accelerator, audio-path, caption, and Win32 API targets.
The non-import direct calls were reviewed against the original disassembly and
the candidate map:

| Original target | Candidate semantic owner | Disposition |
|---|---|---|
| `0x0040d110` | `OtOpenWaveAudioFile_0000d110_RealCpp` | intended matched audio owner |
| `0x0040d3e0` | `OtPlayWaveAudioDirectImport_0040d3e0_RealCpp` | intended matched audio owner |
| `0x004267b0` | `OtMoveRaftTowardPointer_Product_004267b0` | intended Product rafting owner; callee remains WIP |
| `0x00426ad0` | `OtRiver_TickRaftAnimation_00426ad0_RealCpp` | intended matched animation owner |
| `0x00426880` | `OtRaftingObstacleAdvance_00426880_RealCpp` | intended matched sequence owner |
| `0x00426b70` | `OtRiver_BeginRaftSession_00426b70_RealCpp` | intended matched session owner |
| `0x00426c20` | `OtAdvanceRaftObstacles_Product_00426c20` | intended Product obstacle owner; callee remains WIP |
| `0x00416120` | `OtWelcomePartyNameCommit_20260605_Wip` | intended manifest-matched loss/message owner |
| `0x00401e70` | `OtRunSharedMessageDialog_00401e70_RealCpp` | intended matched dialog owner |
| `0x00410840` | `OtExtractSpriteRegionToBuffer_Product_00410840` | intended Product sprite owner; callee remains WIP |
| `0x00410a30` | `OtCompositeSpriteIntoBuffer_Product_00410a30` | intended Product sprite owner; callee remains WIP |
| `0x004106e0` | `OtBlitSpriteBuffer_Product_004106e0` | intended Product sprite owner; callee remains WIP |
| `0x0040d0a0` | `OtCloseWaveAudioDevice_0040d0a0_RealCpp` | intended matched audio owner |

The candidate map places the five locally reviewed WIP Product callees at
`0x1004e89d`, `0x1004ea4e`, `0x10087bd0`, `0x10087da0`, and `0x10087a70`.
Their member receivers and argument sequences match the original call sites.

## Dependency disposition

This promotion claims closure only for the 202-instruction caller. It does not
claim that the five WIP callees have independently matched their original
bodies. In particular, the current `0x267b0` Product helper uses a simpler
rectangular collision predicate than the original multi-band raft silhouette,
and the current `0x26c20` Product helper compresses some vertical speed bands
and off-screen redraw behavior. The three sprite helpers are readable Product
implementations but retain allocator/scheduling residuals. These limitations
remain visible in their own manifest rows and recovery notes; they are not
hidden by this caller's mask.

The promotion contract requires manual identity review for masked non-import
targets. It does not award the callees credit transitively. On that basis the
direct target mapping passes while the dependent identities correctly remain
in the WIP queue.

## Source-shape closure

The final four semantic shape changes were materializing the collision message
before its dialog call, spelling the surviving-party branch first, storing the
palette timestamp before snapshotting the first entry, and placing the
collision-latch reset after the begin/update calls. Those choices recover the
original call and push order, near collision branch, palette loop, latch
lifetime, epilogue, and `ret 4`. No artificial carrier, volatile steering,
inline assembly, `_emit`, naked body, widened mask, or recovery-only Product
translation unit is involved.
