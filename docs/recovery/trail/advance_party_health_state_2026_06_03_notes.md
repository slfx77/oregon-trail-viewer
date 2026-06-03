# OtAdvancePartyHealthState_00019d40 Recovery Notes

Date: 2026-06-03

## Dossier

- Manifest row: `OtAdvancePartyHealthState_00019d40`, `Oregon32.exe`,
  VA `0x00419d40`, RVA `0x00019d40`, size `0x212` / 530 bytes.
- Current manifest candidate:
  `_OtAdvancePartyHealthState_00019d40_Wip`.
- Current manifest note: WIP semantic conversion, recorded residual
  `469/530` on 2026-05-21.
- Exact scaffold:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`,
  symbol `OtAdvancePartyHealthState_00019d40_Exact_RealCpp`.
- Ghidra source:
  `tools/ghidra/otwin32/output/wip_cluster_decompile.c`,
  `OtAdvancePartyHealthState @ 00419d40`.
- Existing readable WIP:
  `src/otwin/_recovery/trail/trail_daily_state_semantics_wip.cpp`.

## Behavior

This is a journey-state member/fastcall-shaped routine: `ECX` carries the
journey pointer, which the original immediately moves to `ESI`.

The function:

- Ticks five party-member recovery timers at `+0x10c`, skips healthy and dead
  marker `0x0f`, queues the party recovery follow-up when a timer reaches zero,
  and clears that member state at `+0x116`.
- Computes pace pressure from delay/route-stop state, pace `+0x92`, and weather
  code `+0x50`.
- Computes weather pressure from severity `+0x52`.
- Computes a food/shortage health pressure using living-member count and
  `shortage_health_penalty` at `+0x9a`.
- Computes food total from `+0xa4 + +0xa6`, with ration pressure from
  `ration_level` at `+0x90` or starvation pressure `0x10`.
- Decays and increments accumulated health pressure at `+0x120`.
- Recomputes party condition at `+0xbe`, caps it at `0x8b` after event `0x22`
  when living members remain, triggers event `4` when condition is above `0x82`
  and food is zero while oxen remain, then clears pending health penalty at
  `+0x122`.

## WIP Attempt

Added isolated TU:

- `src/otwin/_recovery/trail/advance_party_health_state_20260603_wip.cpp`

Best symbol:

- `?OtAdvancePartyHealthState_20260603_Wip@JourneyHealthState_00419d40_20260603@@QAEXXZ`

Reference alternate:

- `?OtAdvancePartyHealthStateIndexed_20260603_Wip@JourneyHealthState_00419d40_20260603@@QAEXXZ`

Artifact dir:

- `artifacts/otmatch/vc40/advance_party_health_state_20260603`

Verification performed:

- Direct VC4 compile of the isolated TU with `/Gd /Zl /O1`: passed.
- Forced isolated DLL link with unresolved helper calls: produced
  `advance_party_health_state_20260603.dll` and `.map`.
- `diff-symbol-bytes.ps1` against the best decorated symbol: raw residual
  `451/530`.
- Full candidate build was attempted before and after the WIP; it compiles this
  TU but still fails in current baseline with `LINK : fatal error LNK1141:
  failure during build of exports file`, so no full manifest match could be
  run.

## Improvements Over Prior Shape

- Corrected this function to a member/thiscall shape instead of the older cdecl
  stack-parameter shape.
- Corrected important journey offsets versus the older daily-state WIP:
  `+0x9a` is the shortage/health penalty used in the division, and food total
  is `+0xa4 + +0xa6`.
- Recovered the target branch thresholds for pace/weather pressure:
  weather code `3..9` increments pace pressure once, and `>=5` increments it
  again; weather severity `>3` stores `severity - 3`, while `<2` stores
  `2 - severity`.
- Recovered the final event thresholds and pending-penalty reset with the same
  high-level control flow as the exact scaffold.

## Residual Blockers

Not byte-closed. No masks are proposed.

The remaining differences are instruction-shape/register-schedule differences,
not legal relocation bytes:

- Original prologue starts `mov esi, ecx; xor bx, bx; push ebp; xor edi, edi`
  and zeros stack locals with `DI`. Best WIP emits `xor di, di; push ebp;
  xor ebx, ebx` and zeros locals with `BX`.
- Original loop computes member base with `movsx eax, bx; lea ebp, [esi+eax*2]`
  before reading member state. Best WIP uses `ECX` as the scale temp, reads
  `[esi+ecx*2+0x116]`, then materializes `EBP`.
- Original queues recovery with `push ebx`; best WIP pushes the scale temp
  `ECX`.
- Original shortage-pressure block uses `BX` as the running pressure result and
  `BP` for `shortage_health_penalty` loaded before the second living-member
  call. Best WIP loads the penalty into `BX`, moves literal `5` into `CX` after
  the call, and divides through `BP`.
- Original final sum adds ration, food pressure, weather pressure, pace
  pressure, then sick count. Best WIP adds sick count earlier, before the three
  stack-local pressure terms.

Potential legal masks after structural closure would be limited to the rel32
helper-call displacements for the recovery queue, living-member counter, and
event trigger calls. The current residual contains opcode/register/scheduling
drift, so masking would be invalid.
