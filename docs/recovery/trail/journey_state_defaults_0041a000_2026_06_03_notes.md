# Journey State Defaults 0041a000 Notes

Lane: `FUN_0041a000_0001a000` (`Oregon32.exe` RVA `0x0001a000`, size `0xfb`).

## Baseline classification

Required disasm diff against the hidden candidate:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0001a000 -Size 0xfb `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol '?OtJourneyInitStateDefaultsOrderedAlt2_0041a000@JourneyStateDefaults_0041a000_20260525@@QAEXXZ'
```

Result: `46 / 251` raw byte differences. The same hidden symbol in
`a\overlay-promote1\otwin-match-candidates.dll` also reports `46 / 251`.

`Alt2` was not byte-identical and not mask-only-valid. The disassembly shows
non-maskable instruction schedule drift at `0x78..0x9a`: VC4 hoists the party
loop cursor/count setup before the clears of `food_from_plants`,
`last_random_event`, `route_event`, and `location_state`. The route-loop setup
also initially loaded `g_lastTrailRoute_0043700c` before
`g_firstTrailRoute_00437008`, creating register/opcode drift at offsets `0xce`
and `0xd5`, not just address relocation bytes.

Nearby candidates from the same TU before shaping:

- `?OtJourneyInitStateDefaultsOrdered_0041a000@JourneyStateDefaults_0041a000_20260525@@QAEXXZ`: `62 / 251`.
- `?OtJourneyInitStateDefaultsOrderedAlt3_0041a000@JourneyStateDefaults_0041a000_20260525@@QAEXXZ`: `62 / 251`.
- `?OtJourneyInitStateDefaultsOrderedAlt4_0041a000@JourneyStateDefaults_0041a000_20260525@@QAEXXZ`: `77 / 251`.
- `@OtJourneyInitStateDefaults_0041a000_20260525@4`: `153 / 251`; struct layout offsets do not match this row.

## Source shaping

Kept the hidden `Alt2` as the best candidate and changed only its route-loop
locals:

```cpp
int last_route;
int route;
route = g_firstTrailRoute_00437008;
last_route = g_lastTrailRoute_0043700c;
```

This keeps `last_route` allocated in `esi` and `route` allocated in `edi`, while
loading `g_firstTrailRoute_00437008` first. The route loop now matches the
original instruction shape:

```asm
movsx edi, word ptr ds:[first_route]
movsx esi, word ptr ds:[last_route]
cmp   edi, esi
jg    done
push  edi
call  reset_route_segment
add   esp, 4
inc   edi
cmp   edi, esi
jle   loop
```

Final checked candidate:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0001a000 -Size 0xfb `
  -CandidatePath a\jlink_final\one-force.dll `
  -CandidateMapPath a\jlink_final\one-force.map `
  -CandidateSymbol '?OtJourneyInitStateDefaultsOrderedAlt2_0041a000@JourneyStateDefaults_0041a000_20260525@@QAEXXZ'
```

Result: `44 / 251` raw byte differences.

Hard residual offsets remain:

```text
0x78, 0x79, 0x7a, 0x7b, 0x7e, 0x81, 0x85, 0x86, 0x87, 0x88,
0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93,
0x94, 0x95, 0x97, 0x98, 0x99, 0x9a
```

These are not legal masks; they are real instruction order drift in the scalar
clears and party-loop setup.

Address-only relocation/call bytes visible in the final scratch PE diff:

- `0xcf..0xd2`: absolute address for `g_firstTrailRoute_00437008`.
- `0xd6..0xd9`: absolute address for `g_lastTrailRoute_0043700c`.
- `0xe0..0xe3`: `rel32` direct call to `OtResetRouteSegmentProgressCdecl_00418c90`
  / original `FUN_00418c90` equivalent. In the scratch PE only `0xe0..0xe1`
  differed, but the full `rel32` immediate is mask-eligible when instruction
  shape is otherwise closed.
- `0xf1..0xf4`: absolute address for `g_trailStatusDirty_0043b89c`.
- `0xf6..0xf9`: absolute address for `g_trailDailyStateDirty_0043b70c`.

These ranges do not make the current candidate mask-only-valid because the
`0x78..0x9a` schedule drift is still present.

## Probes and blockers

Probes attempted in the owned WIP TU:

- Explicit party cursor/count with `register` hints: worsened codegen, hoisting
  the cursor/count before the `event_cooldown` clear and using `eax/ecx` in the
  loop instead of the target `ecx/eax`.
- Empty inline-asm barrier after `route_event`: delayed the cursor setup but
  changed the zero register/prologue (`eax`/`edx` drift) and inserted an extra
  `xor esi, esi`; not viable.
- Fallthrough C label/goto: compiled identically to the current `Alt2` party
  schedule; no improvement.
- Delayed `random_event_slot` assignment: no codegen change.

The blocker is VC4 scheduling the party-loop `lea ecx, [esi+0x116]` and
`mov eax, 5` before the final scalar clears. The original wants:

```asm
mov [esi+0xa0], dx
mov [esi+0xa8], edx
mov [esi+0x9e], dx
lea ecx, [esi+0x116]
mov [esi+0x9c], dx
mov eax, 5
mov [esi+0x9a], dx
mov [esi+0x96], dx
```

The best current `Alt2` still emits:

```asm
lea ecx, [esi+0x116]
mov [esi+0xa0], dx
mov eax, 5
mov [esi+0xa8], edx
mov [esi+0x9e], dx
mov [esi+0x9c], dx
mov [esi+0x9a], dx
mov [esi+0x96], dx
```

## Artifact caveats

The full monolithic rebuild currently fails at the link step in this shared WIP
worktree:

- `artifacts\otmatch\vc40`: `link.exe` command line too long.
- `a\jsd2r1`: `LINK : fatal error LNK1141: failure during build of exports file`.

The final `44 / 251` check uses `a\jmanual_final\trail_small.obj` linked into
`a\jlink_final\one-force.dll` with `/FORCE:UNRESOLVED`. The unresolved symbols
belong to sibling functions in the same WIP TU. The checked `Alt2` target uses
only symbols defined in that object, so this scratch PE is suitable for
single-symbol byte/disasm inspection but not for full-manifest validation.

## 2026-06-04 continuation

Baseline status was rechecked from `O:\` in this worktree. A normal isolated
candidate build into `a\journeydefaults_codex_20260604_base` still compiles the
WIP TU and then fails at the monolithic link step with:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

The freshly compiled WIP object was linked alone with `/FORCE:UNRESOLVED` into
`a\journeydefaults_codex_20260604_alt2\one-force.dll`. The current best symbol
is still:

```text
?OtJourneyInitStateDefaultsOrderedAlt2_0041a000@JourneyStateDefaults_0041a000_20260525@@QAEXXZ
```

Fresh focused diff:

```text
Original RVA:  0x0001a000
Candidate RVA: 0x000012f0
Size:          251 bytes
Differences:   44 / 251
All diff offsets: 0x78, 0x79, 0x7a, 0x7b, 0x7e, 0x81, 0x85, 0x86, 0x87, 0x88, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x97, 0x98, 0x99, 0x9a, 0xcf, 0xd0, 0xd1, 0xd2, 0xd6, 0xd7, 0xd8, 0xd9, 0xe0, 0xe1, 0xf1, 0xf2, 0xf3, 0xf4, 0xf6, 0xf7, 0xf8, 0xf9
```

Mask-eligible ranges remain the same as the prior pass:

- `0xcf..0xd2`: absolute address for `g_firstTrailRoute_00437008`.
- `0xd6..0xd9`: absolute address for `g_lastTrailRoute_0043700c`.
- `0xe0..0xe3`: direct-call `rel32` to the route reset helper.
- `0xf1..0xf4`: absolute address for `g_trailStatusDirty_0043b89c`.
- `0xf6..0xf9`: absolute address for `g_trailDailyStateDirty_0043b70c`.

The remaining `0x78..0x9a` offsets are still real instruction-schedule drift,
not legal masks. `Alt2` emits:

```asm
lea ecx, [esi+0x116]
mov [esi+0xa0], dx
mov eax, 5
mov [esi+0xa8], edx
mov [esi+0x9e], dx
mov [esi+0x9c], dx
mov [esi+0x9a], dx
mov [esi+0x96], dx
```

The target still requires:

```asm
mov [esi+0xa0], dx
mov [esi+0xa8], edx
mov [esi+0x9e], dx
lea ecx, [esi+0x116]
mov [esi+0x9c], dx
mov eax, 5
mov [esi+0x9a], dx
mov [esi+0x96], dx
```

Additional probes on 2026-06-04 did not produce a byte-identical or
mask-only-valid candidate. Temporary default-disabled `Alt5` source probes were
compiled with `OTWIN_ENABLE_JOURNEY_DEFAULTS_0041A000_PROBES=1`, measured, and
then removed from the shared WIP TU because none beat the existing `Alt2`.

Probe results:

- Backend flags against `Alt2`: `/d2norecy`, `/d2norisc`, and `/d2noforder`
  stayed at `44/251`; `/d2nosched` regressed to `72/251`; `/d2noimmreg`
  regressed to `207/251`; `/d2sched1`, `/d2sched2`, and `/d2sched10` regressed
  to `74/251`.
- Optimizer flags against `Alt2`: `/O1 /Og`, `/O1 /Os`, `/O1 /Ot`, `/O2`, and
  `/Ox` stayed at `44/251`; `/O1 /Oa` and `/O1 /Oa /Og` regressed to `56/251`.
- Comma-initializer and dependency expressions for party cursor/count:
  `a\journeydefaults_codex_20260604_alt5`, `...\alt5_dep`; both `71/251`.
- Reversed declaration order for explicit cursor/count:
  `a\journeydefaults_codex_20260604_alt5_declorder`; `67/251`. This restored
  the `ecx` cursor / `eax` count pair but hoisted both setup instructions before
  `event_cooldown`.
- Empty-asm barrier after `route_event`:
  `a\journeydefaults_codex_20260604_alt5_declbarrier`; `137/251`. It delayed
  setup into the target neighborhood but forced `this` into `edx`, changed the
  zero register to `ax/si`, inserted an extra `xor esi, esi`, and shifted the
  tail.
- Explicit `register state = this` plus the same barrier:
  `a\journeydefaults_codex_20260604_alt5_regstate_barrier`; still `137/251`
  with the same `edx` base and zero-register drift.
- Volatile `route_event` store:
  `a\journeydefaults_codex_20260604_alt5_volroute`; `67/251`, no useful
  scheduling boundary.
- Source-order probes around the party loop:
  `a\journeydefaults_codex_20260604_alt5_loopbefore_tailclears` was `141/251`;
  `...\alt5_loop_between_location_travel` was `131/251`;
  `...\alt5_tail_before_food` was `45/251`.
- Local `route_event` pointer alias:
  `a\journeydefaults_codex_20260604_alt5_routeptr`; `44/251`, identical
  residual shape to `Alt2`.

Observed scheduling rule from the source-order probes: for a simple scalar
clear run immediately before the party `for` loop, VC4 emits the party
`lea`, then the first pending scalar store, then `mov eax,5`, then the
remaining pending scalar stores in source order. The target needs the
`food_from_plants`, `last_random_event`, and `route_event` stores to stay before
the `lea`, but no source-only barrier tested so far delays the `lea` without
also changing register allocation or emitting extra code.

## 2026-06-04 mask-closed candidate

Continued from the existing `44/251` `Alt2` plateau. A scratch-only permutation
scan under `a\journey_state_defaults_20260604_worker\scan*` found that direct
`last_random_event = 0` assignment plus source order `FELTDR` for the final six
tail clears gives the target VC4 schedule. The retained WIP source also keeps
the otherwise-unused `int* random_event_slot = &last_random_event;` local from
`Alt2`; without that local, this reduced probe's route-loop locals swap
`ESI`/`EDI` roles again.

```cpp
food_from_plants = 0;
route_event = 0;
location_state = 0;
travel_state = 0;
trade_state = 0;
last_random_event = 0;
```

VC4 schedules that source order as the original byte order:

```asm
mov [esi+0xa0], dx
mov [esi+0xa8], edx
mov [esi+0x9e], dx
lea ecx, [esi+0x116]
mov [esi+0x9c], dx
mov eax, 5
mov [esi+0x9a], dx
mov [esi+0x96], dx
```

Retained default-disabled WIP symbol:

```text
?OtJourneyInitStateDefaultsMaskClosedFELTDR_0041a000@JourneyStateDefaults_0041a000_20260525@@QAEXXZ
```

Focused validation artifact:

```text
Object: a\journey_state_defaults_20260604_worker\maskclosed_wip\trail_small.obj
DLL:    a\journey_state_defaults_20260604_worker\maskclosed_wip\one-force.dll
MAP:    a\journey_state_defaults_20260604_worker\maskclosed_wip\one-force.map
```

Focused diff:

```text
Original RVA:  0x0001a000
Candidate RVA: 0x000015f0
Size:          251 bytes
Differences:   18 / 251
All diff offsets: 0xcf, 0xd0, 0xd1, 0xd2, 0xd6, 0xd7, 0xd8, 0xd9,
0xe0, 0xe1, 0xf1, 0xf2, 0xf3, 0xf4, 0xf6, 0xf7, 0xf8, 0xf9
```

Legal mask ranges, decimal, for a future manifest promotion:

```text
207-210  g_firstTrailRoute_00437008 absolute address operand
214-217  g_lastTrailRoute_0043700c absolute address operand
224-227  direct-call rel32 operand for OtResetRouteSegmentProgressCdecl_00418c90
241-244  g_trailStatusDirty_0043b89c absolute address operand
246-249  g_trailDailyStateDirty_0043b70c absolute address operand
```

Only bytes inside those address/call operands differ. The instruction shape,
register allocation, branch layout, loop bodies, and scalar-clear order match
the original disassembly.

Build notes:

- The retained WIP candidate is under
  `OTWIN_ENABLE_JOURNEY_DEFAULTS_0041A000_PROBES`; default-disabled compile
  succeeded at
  `a\journey_state_defaults_20260604_worker\default_disabled\trail_small.obj`.
- The focused DLL is linked with `/FORCE:UNRESOLVED` because sibling functions
  in the shared WIP TU reference globals/imports outside this one-object link.
  This is suitable for single-symbol byte/disasm validation, not full-manifest
  acceptance.
- Per task scope, manifest/backlog/build scripts/product source were not edited.
  Promotion still needs the manifest row moved from `_OtJourneyInitStateDefaults_0001a000_Wip`
  to the retained symbol above, with the decimal masks listed here, followed by
  a full candidate build and manifest match in a clean integration pass.
