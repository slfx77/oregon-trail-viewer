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
