# OtAdvancePartyHealthState_00019d40 Recovery Notes

Date: 2026-06-05

## Scope

- Target: `OtAdvancePartyHealthState_00019d40`
- Program: `Oregon32.exe`
- Original VA/RVA/size: `0x00419d40` / `0x00019d40` / `0x212`
- Manifest candidate: `_OtAdvancePartyHealthState_00019d40_Wip`
- Current shared baseline supplied for this pass: `724/856`, `132` WIP
  mismatches, candidate artifact `a/advance_trail_animation_promote_probe1`.
- Current reccmp row from
  `artifacts/otmatch/vc40/reccmp-wip-current-20260605-advance-trail-animation/otmatch-reccmp-report.json`:
  `_OtAdvancePartyHealthState_00019d40_Wip`, recomputed VA `0x10069290`,
  matching `0.6714801444043321`.
- Current residual dashboard row reports manifest-routed
  `_OtAdvancePartyHealthState_00019d40_Wip` at candidate RVA `0x69290`,
  raw `470/530`.

Work stayed isolated to:

- `src/otwin/_recovery/trail/advance_party_health_state_20260605_wip.cpp`
- this note file
- scratch artifacts under `a/advance_party_health_state_20260605_*`

No manifest, backlog, product TU, or exact scaffold edits were made.

## WIP Source

Added a default-disabled target TU:

- `src/otwin/_recovery/trail/advance_party_health_state_20260605_wip.cpp`
- Enable macro:
  `OTWIN_ENABLE_ADVANCE_PARTY_HEALTH_STATE_20260605_WIP`

The readable control symbol is:

- `?OtAdvancePartyHealthStateIndexed_20260605_Wip@JourneyHealthState_00419d40_20260605@@QAEXXZ`

It is a carry-forward of the 2026-06-04/05 indexed source floor, renamed into
the 20260605 isolated TU.

## Verification

Build command shape:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\advance_party_health_state_20260605_p1 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_ADVANCE_PARTY_HEALTH_STATE_20260605_WIP=1
```

Measured with `diff-symbol-bytes.ps1` and `diff-symbol-disasm.ps1`.

Best source-only candidate:

- Artifact: `a/advance_party_health_state_20260605_p1`
- Symbol:
  `?OtAdvancePartyHealthStateIndexed_20260605_Wip@JourneyHealthState_00419d40_20260605@@QAEXXZ`
- Candidate RVA: `0x00056f30`
- Raw diff: `44/530`

Tie:

- Artifact: `a/advance_party_health_state_20260605_p1`
- Symbol:
  `?OtAdvancePartyHealthStateShortageBp_20260605_Wip@JourneyHealthState_00419d40_20260605@@QAEXXZ`
- Candidate RVA: `0x00057150`
- Raw diff: `44/530`
- This declaration-order probe compiled to the same shortage-pressure schedule
  as the indexed control.

Worse source-only probe:

- Artifact: `a/advance_party_health_state_20260605_p1`
- Symbol:
  `?OtAdvancePartyHealthStateFinalOrder_20260605_Wip@JourneyHealthState_00419d40_20260605@@QAEXXZ`
- Candidate RVA: `0x00057370`
- Raw diff: `59/530`
- Explicit final-sum statements worsened the expression schedule.

Optimization probe:

- Artifact: `a/advance_party_health_state_20260605_o2`
- `/O2` kept the indexed and shortage symbols at raw `44/530`; it did not move
  the hard allocator choices.

Post-loop pressure diagnostic:

- Artifact: `a/advance_party_health_state_20260605_p2`
- Symbol:
  `?OtAdvancePartyHealthStateShortageBp_20260605_Wip@JourneyHealthState_00419d40_20260605@@QAEXXZ`
- Candidate RVA: `0x00057150`
- Raw diff: `303/530`
- This intentionally made the pressure accumulator reuse post-loop `BX == 5`.
  It recovered the original shortage divide register roles (`BX` pressure,
  `BP` shortage penalty, `CX` living-member count), but VC4 omitted the
  original `mov bx,5`, shortening the block and shifting the remaining tail.

Failed follow-up diagnostics:

- `a/advance_party_health_state_20260605_p3` and
  `a/advance_party_health_state_20260605_p4`: attempts to force `mov bx,5`
  through pure source assignments optimized back to the old raw `44/530`
  schedule.
- `a/advance_party_health_state_20260605_p5`: asm-assisted diagnostic worsened
  to raw `56/530` by perturbing the loop allocator, so no asm-assisted source
  was retained.

Reccmp context:

- Current reccmp report was used to select this row and confirm the current
  manifest-routed candidate quality (`matching ~= 0.67148`).
- Scratch target-selection annotations were generated under
  `a/advance_party_health_state_20260605_reccmp_existing`.

## Residual

No byte-identical or legal-mask-only candidate was found.

For the best readable symbol, raw diff offsets are:

```text
0xa, 0xd, 0x10, 0x15, 0x1a, 0x57, 0x58, 0x59, 0xdd, 0xde, 0xdf, 0xe7, 0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xee, 0xef, 0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xfa, 0xfd, 0x102, 0x105, 0x10f, 0x112, 0x19c, 0x1a1, 0x1b6, 0x1b7, 0x1b8, 0x1c2, 0x1c3, 0x1c4, 0x1fa, 0x1fb, 0x1fc
```

Potential legal masks after structural closure only:

- `0x57-0x5a`: rel32 displacement for the recovery-event call.
- `0xdd-0xe0`: rel32 displacement for the first living-member count call.
- `0x1b6-0x1b9`: rel32 displacement for the high-condition living-member
  count call.
- `0x1c2-0x1c5`: rel32 displacement for the event `0x22` trigger call.
- `0x1fa-0x1fd`: rel32 displacement for the starvation event `4` trigger call.

These are not proposed as masks yet because the residual still includes real
instruction-shape differences:

- Prologue/local zeroing: original emits `xor bx,bx; push ebp; xor edi,edi`
  and stores stack pressure locals from `DI`. The best source emits
  `xor di,di; push ebp; xor ebx,ebx` and stores them from `BX`.
- Shortage-pressure block: original uses `BX` as the running pressure, loads
  `shortage_health_penalty` into `BP`, calls the living-member counter, moves
  the result to `CX`, divides `BP / CX`, subtracts through `BX`, and stores
  `BX`. The best source still keeps the penalty in `BX`, moves literal `5`
  to `CX`, divides through `BP`, and stores `CX`.
- Final pressure sum: original adds food pressure, weather pressure, pace
  pressure, then sick count. The best source still emits pace before weather
  at offsets `0x198/0x19d` relative to the candidate symbol.

The next non-maskable blocker is finding a source constraint that keeps the
post-loop diagnostic's original shortage divide allocation while also forcing
the original `mov bx,5` without perturbing the loop/prologue allocator.
