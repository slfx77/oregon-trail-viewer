# OtInitializeJourneyRuntime 2026-06-03b WIP Notes

Target: `OtInitializeJourneyRuntime_0001a120`, `Oregon32.exe` RVA
`0x0001a120`, VA `0x0041a120`, manifest size `0x12e` / 302 bytes.
Current manifest row `tools/otmatch/functions.vc40-real-cpp.csv` row 777
still maps to `_OtInitializeJourneyRuntime_0001a120_Wip`.

Scope for this pass:
`src/otwin/_recovery/trail/initialize_journey_runtime_20260603b_wip.cpp`.
The TU is default-disabled behind
`OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260603B_WIP`.

## Dossier

- Manifest: `OtInitializeJourneyRuntime_0001a120`, original PE
  `Oregon32.exe`, RVA `0x0001a120`, size `0x12e`, candidate symbol
  `_OtInitializeJourneyRuntime_0001a120_Wip`, noted as a WIP semantic
  conversion with a 2026-05-21 `296/302` residual.
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`
  has `OtInitializeJourneyRuntime_0001a120_Exact_RealCpp`, non-contiguous,
  78 instructions. The scaffold bytes show a VC4 C++ EH prologue, journey
  constructor cleanup state, route raw allocation, grave constructor cleanup
  funclet, weather resource load, event table init, and post-init calls.
- Ghidra: `tools/ghidra/otwin32/output/onehundrednineteenth_graphics_decompile.c`
  names the target and describes allocation of journey, route descriptor, and
  grave-site runtime blocks, then loading `WEATHER`, initializing the event
  table, and loading the starting route descriptor.
- Metrics: `tools/ghidra/otwin32/output/function_metrics_oregon32_exe.csv`
  reports RVA `0x1a120`, size `0x12e`, 78 instructions, non-contiguous body
  count 289.
- Existing WIPs: `initialize_journey_runtime_20260602_wip.cpp` first got the
  EH/allocation shape to `96/302` under target-object `/GX`. The
  `20260603` pass improved the focused `/GX` residual to `94/302` for
  `_OtInitializeJourneyRuntime_0001a120_20260603_GlobalFirstArg` in
  `a/ijr1`.

Semantic read:

- Allocate `g_journeyState` with `operator new(0x158)` and run the
  constructor-like date-name copy path.
- Allocate `g_activeRouteDescriptor` with `operator new(0x13c)`.
- Allocate `g_graveSiteRuntime` with `operator new(0x48)` and run the
  constructor that initializes active grave index to `-1`.
- Load `FindResourceA(g_resourceModule, "WEATHER", 0x4b0)`, then
  `LoadResource`, then `LockResource`, storing the handle/data globals.
- Call the trail event table initializer, journey default-state initializer,
  starting route descriptor loader with route id `0`, and grave epitaph cache
  refresh when their globals are non-null.

## Build Status

The normal baseline build was attempted before edits:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

It compiled the current dirty tree but failed at link with
`LINK : fatal error LNK1141: failure during build of exports file` before this
WIP file existed. Full manifest verification was therefore blocked by the
pre-existing dirty-tree link failure.

Focused validation used the previously successful `a/ijr1` object set, compiled
only the assigned WIP object with `/GX`, and relinked to:

- Artifact: `a/ijr_b/otwin-match-candidates-gx.dll`
- Map: `a/ijr_b/otwin-match-candidates-gx.map`
- Object: `a/ijr_b/src_otwin__recovery_trail_initialize_journey_runtime_20260603b_wip.obj`

## Probe Results

Raw byte diffs against RVA `0x0001a120`, size `0x12e`:

- `_OtInitializeJourneyRuntime_0001a120_20260603b_GlobalFirstArg`: `100/302`
  in `a/ijr_b`; same source shape as the prior `20260603_GlobalFirstArg`
  carry-forward, but local helper/call displacement coincidences differ in this
  object layout.
- `_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterModule`: `99/302`.
- `_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterAssignInCall`:
  `99/302`.
- `_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterCommaNameAssign`:
  `99/302`.
- `_OtInitializeJourneyRuntime_0001a120_20260603b_TypeLocal`: `100/302`.
- `_OtInitializeJourneyRuntime_0001a120_20260603b_DirectThenLocal`: `150/302`.
- `_OtInitializeJourneyRuntime_0001a120_20260603b_DirectGlobals`: `151/302`.
- `_OtInitializeJourneyRuntime_0001a120_20260603b_VolatileGlobal`: `151/302`.

Best overall known residual remains the prior focused artifact:

- Symbol: `_OtInitializeJourneyRuntime_0001a120_20260603_GlobalFirstArg`
- Artifact: `a/ijr1/otwin-match-candidates-gx.dll`
- Map: `a/ijr1/otwin-match-candidates-gx.map`
- Raw diff: `94/302`

## Residual

The carry-forward/best shape matches the EH prologue, cleanup state stores,
allocation branches, grave delete funclet, weather call chain, post-init global
tests, and direct call forms. The blocker remains the weather argument
schedule:

```text
Original 0xbc-0xc6:
68 b0 04 00 00 8b 35 a8 90 43 00
push 4b0h; mov esi,[g_resourceModule]

Best source shape:
8b 35 <module> 68 b0 04 00 00
mov esi,[g_resourceModule]; push 4b0h
```

Those bytes are non-maskable instruction-order drift, not relocation/IAT/call
operands.

The direct-global probes proved VC4 can emit the first half of the desired
schedule:

```text
push 4b0h
mov eax,[g_resourceModule]
```

but then it uses `eax`/`ecx` reloads instead of preserving `esi`, shifting the
weather tail and post-call block. That is also non-maskable instruction/register
drift.

Legal masks after a future schedule fix are still limited to the EH handler
address, global/string/data operands, IAT operands for `FindResourceA`,
`LoadResource`, `LockResource`, and direct-call displacements. No mask was
applied in this pass, and the manifest/backlog/product/exact files were not
edited.

Conclusion: not byte-closed. Preserve this TU as the 2026-06-03b isolated WIP;
next work should find a pure VC4 C++ way to combine `push 4b0h` before the
module load with `esi` reuse through `LoadResource`.

## Continuation: focused source-shape probes

This pass kept using
`src/otwin/_recovery/trail/initialize_journey_runtime_20260603b_wip.cpp`
because the isolated 20260603b lane already existed. All new symbols remain
behind the default-disabled
`OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260603B_WIP` guard.

New source-only variants added:

- `_OtInitializeJourneyRuntime_0001a120_20260603b_TypeAssignInCall`
- `_OtInitializeJourneyRuntime_0001a120_20260603b_TypeCommaNameAssign`
- `_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterDirectThenLocal`
- `_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterLoadAssign`
- `_OtInitializeJourneyRuntime_0001a120_20260603b_TypeFirstLocal`
- `_OtInitializeJourneyRuntime_0001a120_20260603b_DirectFirstSecondAssign`
- `_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterDirectFirstSecondAssign`

Focused validation rebuilt only this WIP object with `/GX`, then relinked it
against the stable read-only `a/mcdc4_current_relink` object set:

- Artifact: `a/ijr_20260603c/otwin-match-candidates-gx-frombase.dll`
- Map: `a/ijr_20260603c/otwin-match-candidates-gx-frombase.map`
- Object:
  `a/ijr_20260603c/src_otwin__recovery_trail_initialize_journey_runtime_20260603b_wip.obj`

The normal focused build to `a/ijr_20260603c` compiled the objects but failed
at link with the pre-existing command-length style failure:
`link.exe` reported "The filename or extension is too long". A response-file
link of that fresh object set then hit a VC4 linker internal error in
`src_otwin__exact_generated_coverage_bulk_scaffold.obj` during Pass1, so this
pass used the prior successful relink directory only as a stable object base.

Final raw diffs for the focused `/GX` relink:

```text
_OtInitializeJourneyRuntime_0001a120_20260603b_TypeLocal: 86/302, RVA 0x000523b0
_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterAssignInCall: 89/302, RVA 0x00052650
_OtInitializeJourneyRuntime_0001a120_20260603b_GlobalFirstArg: 90/302, RVA 0x00051e70
_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterModule: 90/302, RVA 0x00052260
_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterCommaNameAssign: 90/302, RVA 0x000527a0
_OtInitializeJourneyRuntime_0001a120_20260603b_TypeAssignInCall: 90/302, RVA 0x000528f0
_OtInitializeJourneyRuntime_0001a120_20260603b_TypeCommaNameAssign: 90/302, RVA 0x00052a40
_OtInitializeJourneyRuntime_0001a120_20260603b_TypeFirstLocal: 90/302, RVA 0x00052e30
_OtInitializeJourneyRuntime_0001a120_20260603b_DirectFirstSecondAssign: 90/302, RVA 0x00052f80
_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterDirectFirstSecondAssign: 90/302, RVA 0x000530d0
_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterDirectThenLocal: 143/302, RVA 0x00052b90
_OtInitializeJourneyRuntime_0001a120_20260603b_DirectThenLocal: 144/302, RVA 0x00052110
_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterLoadAssign: 144/302, RVA 0x00052ce0
_OtInitializeJourneyRuntime_0001a120_20260603b_DirectGlobals: 145/302, RVA 0x00051fc0
_OtInitializeJourneyRuntime_0001a120_20260603b_VolatileGlobal: 145/302, RVA 0x00052500
```

The best raw count improved to `86/302` because adding isolated symbols changed
rel32/direct-call displacement coincidences in this focused artifact. It is
not a mask-only close. `TypeLocal` still emits:

```text
000000BC: 8B 35 ...        mov esi,[g_resourceModule]
000000C2: 68 B0 04 00 00  push 4B0h
```

The original remains:

```text
0041A1DC: 68 B0 04 00 00  push 4B0h
0041A1E1: 8B 35 ...        mov esi,[g_resourceModule]
```

Offsets `0xbc-0xc5` therefore remain non-maskable instruction-order drift.
The direct-first family emits `push 4B0h` first, but uses `eax`/`ecx` reloads
instead of preserving `esi`, so those variants trade the schedule blocker for
register/instruction-shape drift.

Diagnostic target-object C2 flag probes on `TypeLocal`:

```text
baseline:   86/302
/d2sched0:  86/302
/d2norecy:  86/302
/d2norisc:  86/302
/d2noimmreg:86/302
/d2noforder:86/302
/d2sched1:  137/302
/d2nosched: 140/302
```

The disabled default TU also compiled successfully without the WIP macro:

```powershell
cl.exe /nologo /c /Gd /Zl /O1 `
  /FoO:\a\ijr_20260603c\disabled_initialize_journey_runtime_20260603b_wip.obj `
  O:\src\otwin\_recovery\trail\initialize_journey_runtime_20260603b_wip.cpp
```

Conclusion remains not promotable. The best readable candidate for this pass
is `_OtInitializeJourneyRuntime_0001a120_20260603b_TypeLocal` in
`a/ijr_20260603c/otwin-match-candidates-gx-frombase.dll` at `86/302`, with
the same weather argument schedule blocker.

## Continuation: 2026-06-04 volatile and size-mode probes

Scope remained limited to
`src/otwin/_recovery/trail/initialize_journey_runtime_20260603b_wip.cpp`.
No manifest, backlog, product, exact, generated, or sibling WIP files were
edited.

Baseline status:

- `git status --short --branch` was clean on `main` before this pass.
- The existing `artifacts\otmatch\vc40` candidate is not a usable clean
  baseline for this row in the current checkout; `match-functions.ps1
  -SummaryOnly` reports `401/856` failures, including
  `OtInitializeJourneyRuntime_0001a120`.
- A fresh default-disabled build to
  `a\initjourney_codex_20260604_base` compiled the object set but hit the
  pre-existing command-length launch failure at `link.exe`.
- A response-file relink of that fresh object set then failed with
  `LINK : fatal error LNK1141: failure during build of exports file`.
- Replacing only this WIP object in the last successful
  `artifacts\otmatch\vc40` object set also failed with the same `LNK1141`.

New source-only variants added behind the existing default-disabled
`OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260603B_WIP` guard:

```text
_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterVolatileFirstArgAssign
_OtInitializeJourneyRuntime_0001a120_20260603b_VolatileFirstArgAssign
_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterVolatileTypeFirstArg
_OtInitializeJourneyRuntime_0001a120_20260603b_VolatileTypeFirstArg
_OtInitializeJourneyRuntime_0001a120_20260603b_SizeModeTypeLocal
_OtInitializeJourneyRuntime_0001a120_20260603b_SizeModeDirectThenLocal
```

Focused validation:

- Artifact object/disasm:
  `a\initjourney_codex_20260604_probe2\wip.obj` and
  `a\initjourney_codex_20260604_probe2\disasm.txt`.
- The checkout does not currently have `src\otwin\entropy_otwin.h`, so the
  focused object compile used the same effective path as the build script:
  no `/FI entropy_otwin.h`.
- A minimal forced PE was produced only to get approximate raw byte counts:
  `a\initjourney_codex_20260604_minlink\min.dll`,
  `a\initjourney_codex_20260604_minlink\min.map`.
  This link used `/FORCE:UNRESOLVED` and therefore leaves global operands
  unresolved; treat its counts as local shape comparisons, not final
  promotion evidence.

Forced-link raw diffs against RVA `0x0001a120`, size `0x12e`:

```text
_OtInitializeJourneyRuntime_0001a120_20260603b_TypeLocal: 97/302, RVA 0x000015b0
_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterVolatileFirstArgAssign: 97/302, RVA 0x00002420
_OtInitializeJourneyRuntime_0001a120_20260603b_VolatileTypeFirstArg: 97/302, RVA 0x00002810
_OtInitializeJourneyRuntime_0001a120_20260603b_VolatileFirstArgAssign: 98/302, RVA 0x00002570
_OtInitializeJourneyRuntime_0001a120_20260603b_RegisterVolatileTypeFirstArg: 98/302, RVA 0x000026c0
_OtInitializeJourneyRuntime_0001a120_20260603b_DirectThenLocal: 151/302, RVA 0x00001310
_OtInitializeJourneyRuntime_0001a120_20260603b_VolatileGlobal: 152/302, RVA 0x00001700
_OtInitializeJourneyRuntime_0001a120_20260603b_SizeModeTypeLocal: 283/302, RVA 0x00002955
_OtInitializeJourneyRuntime_0001a120_20260603b_SizeModeDirectThenLocal: 290/302, RVA 0x00002a89
```

Object-disassembly findings:

- The volatile first-argument assignment family still folds to the same
  non-maskable schedule as `TypeLocal`:

  ```text
  000000BC: 8B 35 ...        mov esi,[g_resourceModule]
  000000C2: 68 B0 04 00 00  push 4B0h
  ```

- The direct-global/direct-then-local family still gets the first half of
  the original schedule but loses the preserved `esi`:

  ```text
  000000BC: 68 B0 04 00 00  push 4B0h
  000000C1: A1 ...           mov eax,[g_resourceModule]
  ...
  000000D3: 8B 0D ...        mov ecx,[g_resourceModule]
  ```

- The size-mode variants are not close. `SizeModeTypeLocal` remains
  `mov esi` before `push 4B0h` and shifts the function shorter. The
  size-mode direct variant uses `push 4B0h` first but still uses `eax` plus
  later reloads, and the EH/allocation/postcall layout no longer aligns.

Additional target-object flag probes on `TypeLocal`:

```text
/O1:       same mov-esi-before-push schedule
/O2:       same mov-esi-before-push schedule
/O1 /Ob0:  same mov-esi-before-push schedule
/O1 /Gf:   same mov-esi-before-push schedule
/O1 /Oy-:  same mov-esi-before-push schedule
```

The default-disabled WIP still compiles:

```powershell
cl.exe /nologo /c /Gd /Zl /O1 `
  /Foa\initjourney_codex_20260604_disabled\disabled_initialize_journey_runtime_20260603b_wip.obj `
  src\otwin\_recovery\trail\initialize_journey_runtime_20260603b_wip.cpp
```

Conclusion remains not promotable. The best reliable candidate is still the
prior focused `_OtInitializeJourneyRuntime_0001a120_20260603b_TypeLocal`
artifact at `86/302`; today's probes did not produce a byte-identical or
mask-only-valid semantic C++ candidate. The non-maskable blocker is unchanged:
VC4 can either preserve `g_resourceModule` in `esi` and hoist the load before
the resource-type push, or emit `push 4B0h` first while using `eax`/`ecx`
reloads. Neither shape can be repaired by legal masks because the remaining
bytes are opcode/register/instruction-order differences, not relocation,
IAT, EH-handler, global-address, or direct-call operands.

## Continuation: 2026-06-04 nested-call and alias probes

Scope remained limited to
`src/otwin/_recovery/trail/initialize_journey_runtime_20260603b_wip.cpp`
and scratch under `a\initialize_journey_runtime_20260604_worker`.
No manifest, backlog, product, exact/generated, or build-script files were
edited.

Baseline/focused build notes:

- A guarded build from `O:\` to
  `a\initialize_journey_runtime_20260604_worker\base` compiled the object set,
  but the build script's direct `link.exe` launch failed with
  "The filename or extension is too long".
- A filename-only response-file relink from that object directory reached
  VC4 `link.exe`, but failed with the existing
  `src_otwin__exact_generated_coverage_bulk_scaffold.obj : error : Internal
  error during Pass1` issue. This pass therefore used object disassembly plus
  forced minimal links as diagnostic-only local-shape evidence, not promotion
  evidence.
- The WIP object was compiled with `/O1 /GX
  /DOTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260603B_WIP=1`.
- The default-disabled WIP still compiles:

```powershell
cl.exe /nologo /c /Gd /Zl /O1 `
  /FoO:\a\initialize_journey_runtime_20260604_worker\disabled\disabled.obj `
  O:\src\otwin\_recovery\trail\initialize_journey_runtime_20260603b_wip.cpp
```

New source-only variants added behind the existing default-disabled guard:

```text
_OtInitializeJourneyRuntime_0001a120_20260604_NestedGlobals
_OtInitializeJourneyRuntime_0001a120_20260604_NestedRegisterOuter
_OtInitializeJourneyRuntime_0001a120_20260604_NestedRegisterBoth
_OtInitializeJourneyRuntime_0001a120_20260604_PointerAliasNested
_OtInitializeJourneyRuntime_0001a120_20260604_RegisterPointerAliasNested
_OtInitializeJourneyRuntime_0001a120_20260604_PointerAliasSplit
_OtInitializeJourneyRuntime_0001a120_20260604_SizeModeNestedGlobals
_OtInitializeJourneyRuntime_0001a120_20260604_SizeModeNestedRegisterOuter
_OtInitializeJourneyRuntime_0001a120_20260604_SizeModeNestedRegisterBoth
```

Diagnostic forced-link artifacts:

- `a\initialize_journey_runtime_20260604_worker\nested1\min.dll`
- `a\initialize_journey_runtime_20260604_worker\nested1\min.map`
- `a\initialize_journey_runtime_20260604_worker\nested1\object-disasm.txt`
- `a\initialize_journey_runtime_20260604_worker\nested2\min.dll`
- `a\initialize_journey_runtime_20260604_worker\nested2\min.map`
- `a\initialize_journey_runtime_20260604_worker\nested2\object-disasm.txt`
- `a\initialize_journey_runtime_20260604_worker\alias1\min.dll`
- `a\initialize_journey_runtime_20260604_worker\alias1\min.map`
- `a\initialize_journey_runtime_20260604_worker\alias1\object-disasm.txt`

Forced-link raw byte counts are diagnostic only because `/FORCE:UNRESOLVED`
leaves global/IAT operands unresolved:

```text
_OtInitializeJourneyRuntime_0001a120_20260604_NestedGlobals: 158/302, RVA 0x00002960
_OtInitializeJourneyRuntime_0001a120_20260604_NestedRegisterOuter: 104/302, RVA 0x00002ab0
_OtInitializeJourneyRuntime_0001a120_20260604_NestedRegisterBoth: 104/302, RVA 0x00002c00
_OtInitializeJourneyRuntime_0001a120_20260604_PointerAliasNested: 156/302, RVA 0x00002d50
_OtInitializeJourneyRuntime_0001a120_20260604_RegisterPointerAliasNested: 156/302, RVA 0x00002eb0
_OtInitializeJourneyRuntime_0001a120_20260604_PointerAliasSplit: 155/302, RVA 0x00003010
_OtInitializeJourneyRuntime_0001a120_20260604_SizeModeNestedGlobals: 289/302, RVA 0x00002fb1
_OtInitializeJourneyRuntime_0001a120_20260604_SizeModeNestedRegisterOuter: 283/302, RVA 0x000030e9
_OtInitializeJourneyRuntime_0001a120_20260604_SizeModeNestedRegisterBoth: 283/302, RVA 0x0000321d
```

Object-disassembly findings:

- `NestedGlobals`, `PointerAliasNested`,
  `RegisterPointerAliasNested`, and `PointerAliasSplit` still match the
  direct-global family:

  ```text
  000000BC: 68 B0 04 00 00  push 4B0h
  000000C1: A1 ...           mov eax,[g_resourceModule]
  ...
  000000D3: 8B 0D ...        mov ecx,[g_resourceModule]
  ```

- `NestedRegisterOuter` and `NestedRegisterBoth` fold to the existing
  preserved-`esi` family:

  ```text
  000000BC: 8B 35 ...        mov esi,[g_resourceModule]
  000000C2: 68 B0 04 00 00  push 4B0h
  ```

- The size-mode nested variants are not close. The direct nested size-mode
  path uses `push 4B0h` first but either pushes/reloads the module from memory
  or uses `eax`, while the register size-mode paths still load `esi` before
  the resource-type push and also shift the function body shorter.

Conclusion remains not promotable. No byte-identical or mask-only-valid
semantic candidate was found. The only remaining differences that matter in
the closest family are still instruction-order/register-shape bytes, so there
are no new legal masks to apply beyond the previously documented
relocation/IAT/direct-call/address operand ranges.
