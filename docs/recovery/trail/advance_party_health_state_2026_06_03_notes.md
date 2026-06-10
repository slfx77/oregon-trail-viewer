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

## 2026-06-04 Continuation

Workspace baseline was already dirty outside this lane. Work stayed confined to
the isolated WIP TU and this note file, with scratch artifacts under
`a/advance_health_20260604_agent2` and short output directories under `a/ah2*`.

Verification and probes:

- Initial full build from `O:\` to the long scratch path compiled but failed to
  launch `link.exe` with `The filename or extension is too long`; short output
  directories were used after that.
- Full candidate build to `a\ah2` succeeded. A summary manifest match on the
  dirty workspace reported `153/856` function failures, including this target,
  so it was used only as a baseline-orientation signal.
- Manifest-routed candidate `_OtAdvancePartyHealthState_00019d40_Wip` diffed
  at raw `470/530` against RVA `0x00019d40`.
- Macro-enabled isolated build to `a\ah2e` kept the offset-oriented symbol as
  the best default source candidate:
  `?OtAdvancePartyHealthState_20260603_Wip@JourneyHealthState_00419d40_20260603@@QAEXXZ`
  at raw `456/530`. The indexed reference symbol diffed at raw `465/530`.
- Source-only probes using short-slot bases, explicit member-state locals,
  volatile member pointers, and explicit member-state pointers failed to beat
  the offset-oriented default candidate. The non-improving short-slot probe was
  removed rather than preserved in the TU.
- After removing the failed probe, a final default macro-enabled build to
  `a\ah2final` confirmed the offset-oriented symbol still diffs at raw
  `456/530`.
- `/d2norecy` with the isolated WIP stayed at raw `456/530`.
- Scratch-only `/d2nosched` with the same offset-oriented symbol produced the
  best measured raw residual, `103/530`, but this is not byte-closed and is not
  legal-mask-only. It moves the loop closer by materializing `EBP` before the
  member-state load:
  `movsx ecx,bx; lea ebp,[esi+ecx*2]; mov ax,[ebp+0x116]`.
  The remaining differences are still real opcode/register/scheduling drift,
  including prologue order, `xor ebx,ebx` versus `xor bx,bx`, stack-local
  zeroing, recovery-call cleanup/order, shortage-pressure registers, and final
  pressure-sum scheduling.

Useful commands from this continuation:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\ah2 -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\ah2\otwin-match-candidates.dll -CandidateMapPath a\ah2\otwin-match-candidates.map -CandidateLcmtPath a\ah2\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\ah2\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\ah2\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\ah2\otwin-match-candidates-dllcrt.map -SummaryOnly
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x19d40 -Size 0x212 -CandidatePath a\ah2\otwin-match-candidates.dll -CandidateMapPath a\ah2\otwin-match-candidates.map -CandidateSymbol _OtAdvancePartyHealthState_00019d40_Wip
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\ah2e -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_ADVANCE_PARTY_HEALTH_STATE_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x19d40 -Size 0x212 -CandidatePath a\ah2e\otwin-match-candidates.dll -CandidateMapPath a\ah2e\otwin-match-candidates.map -CandidateSymbol "?OtAdvancePartyHealthState_20260603_Wip@JourneyHealthState_00419d40_20260603@@QAEXXZ"
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\ah2final -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_ADVANCE_PARTY_HEALTH_STATE_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x19d40 -Size 0x212 -CandidatePath a\ah2final\otwin-match-candidates.dll -CandidateMapPath a\ah2final\otwin-match-candidates.map -CandidateSymbol "?OtAdvancePartyHealthState_20260603_Wip@JourneyHealthState_00419d40_20260603@@QAEXXZ"
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\ah2d2ns -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_ADVANCE_PARTY_HEALTH_STATE_20260603_WIP=1','/d2nosched') }"
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x19d40 -Size 0x212 -CandidatePath a\ah2d2ns\otwin-match-candidates.dll -CandidateMapPath a\ah2d2ns\otwin-match-candidates.map -CandidateSymbol "?OtAdvancePartyHealthState_20260603_Wip@JourneyHealthState_00419d40_20260603@@QAEXXZ"
```

No legal mask ranges are proposed. The next blocker is finding a source shape
or accepted per-function compiler lever that keeps the `/d2nosched` loop-base
improvement while recovering the original prologue/register allocation and the
later call-cleanup and pressure-sum schedules.

## 2026-06-04 Continuation C

Workspace baseline was still dirty outside this lane, with other workers adding
or changing unrelated WIP files during this pass. Work stayed confined to:

- `src/otwin/_recovery/trail/advance_party_health_state_20260603_wip.cpp`
- `docs/recovery/trail/advance_party_health_state_2026_06_03_notes.md`

Builds were run from the short `O:\` repo root with the LegacyMsvc VC4
toolchain. The resolved compiler/linker were `C:\msdev\bin\cl.exe` and
`C:\msdev\bin\link.exe`.

Verification:

- Baseline build to `a\ah4base` succeeded. Manifest-routed
  `_OtAdvancePartyHealthState_00019d40_Wip` remained raw `470/530`.
- Dirty workspace manifest summary on that baseline reported `397/856`
  failures, so it was not usable as a promotion signal.
- Macro-enabled default build before edits (`a\ah4e`) reproduced prior source
  candidates: offset-oriented raw `456/530`, indexed raw `465/530`.
- Macro-enabled `/d2nosched` build before edits (`a\ah4d2ns`) reproduced the
  prior offset-oriented improvement at raw `103/530`.
- Correcting this WIP TU's recovery-event helper prototype from `unsigned int`
  to `short` matched the real product definition and fixed the recovery-call
  argument register shape. With default scheduling in `a\ah4short`, the
  offset-oriented symbol improved to raw `58/530` and the indexed symbol became
  best at raw `46/530`.
- A local initialization-order probe changed the indexed function to initialize
  member/sick counters and pressure locals like the offset-oriented form. Final
  build `a\ah4final` confirmed the best symbol:
  `?OtAdvancePartyHealthStateIndexed_20260603_Wip@JourneyHealthState_00419d40_20260603@@QAEXXZ`
  at raw `44/530`.
- `/d2nosched` after the prototype fix was no longer best: offset-oriented raw
  `100/530`, indexed raw `88/530`.
- Explicit final-sum accumulation worsened the indexed candidate to raw
  `61/530`; that probe was removed. A food-pressure accumulator and
  register-living-member split did not move the residual; those probes were
  removed.

Final best artifact:

- `a\ah4final`

Final best raw diff:

- `44/530`

No mask ranges are proposed. The remaining residual is not mask-valid because
it still contains opcode/register/scheduling differences:

- Prologue/local initialization: original zeroes `BX`, pushes `EBP`, zeroes
  `EDI`, then zeroes stack pressure locals from `DI`; candidate zeroes `DI`,
  pushes `EBP`, zeroes full `EBX`, then zeroes locals from `BX`.
- Shortage-pressure block: original uses `BX` as the running pressure result,
  loads `shortage_health_penalty` into `BP` before the second
  `OtCountLivingPartyMembers_RealCpp` call, moves the result to `CX`, divides
  `BP / CX`, and stores `BX` to food pressure. Candidate still loads the
  shortage penalty into `BX`, puts literal pressure `5` in `CX` after the call,
  moves the living-member result to `BP`, divides through `BP`, and stores
  `CX`.
- Final condition sum: candidate still adds pace pressure before weather
  pressure, while the original adds food pressure, weather pressure, pace
  pressure, then sick count.

The diff also contains expected helper-call rel32 displacement bytes, but those
would only be legal to mask after the hard instruction-shape differences above
are closed.

## 2026-06-05 Reccmp Follow-Up

Reccmp ranked this row high among the remaining WIPs (`matching ~= 0.67`), so
the 2026-06-04 `44/530` indexed floor was revalidated in
`a\health_20260605_p1`:

- `?OtAdvancePartyHealthStateIndexed_20260603_Wip@JourneyHealthState_00419d40_20260603@@QAEXXZ`
  reproduced raw `44 / 530`.

Two transient guarded variants were tested and then pruned back out of the WIP
TU because neither improved the floor:

- `IndexedOrder2`: swapped local declaration order and used explicit
  condition-sum statements. It tied raw `44 / 530`.
- `IndexedOrder3`: additionally reversed the source order of the
  weather/pace additions and swapped the shortage-pressure register
  declarations. It also tied raw `44 / 530`.

The remaining non-maskable blocks are unchanged: prologue zeroing still emits
`xor di,di; push ebp; xor ebx,ebx` and stores stack pressure locals from `BX`
instead of the original `xor bx,bx; push ebp; xor edi,edi` with `DI` stores;
the shortage-pressure divide still keeps the penalty in `BX` and the pressure
constant in `CX` instead of original `BX` pressure plus `BP` penalty; the
weather/pace final-sum stack-slot order remains scheduler-driven. The rel32
call differences are legal mask candidates only after those hard bytes close.
