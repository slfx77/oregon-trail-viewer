# OtInitializeJourneyRuntime 2026-06-05 WIP Notes

Target: `OtInitializeJourneyRuntime_0001a120`, `Oregon32.exe` RVA
`0x0001a120`, VA `0x0041a120`, manifest size `0x12e` / 302 bytes.
Current manifest row still maps to `_OtInitializeJourneyRuntime_0001a120_Wip`.

Scope for this pass:
`src/otwin/_recovery/trail/initialize_journey_runtime_20260605_wip.cpp`.
The TU is default-disabled behind
`OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260605_WIP` and contains only
source-shape probes for this one function.

## Baseline

- User-provided verified baseline: `723/856`, `133` WIP mismatches, candidate
  artifact `a\welcome_loss_promote_probe1`.
- Current residual dashboard:
  `artifacts\otmatch\vc40\wip-residuals-current-20260605-welcome-loss\wip-residual-dashboard.csv`
  reports this row at candidate RVA `0x505e0`, symbol
  `_OtInitializeJourneyRuntime_0001a120_Wip`, raw diff `296/302`.
- Current reccmp report:
  `artifacts\otmatch\vc40\reccmp-wip-current-20260605-welcome-loss\otmatch-reccmp-report.json`
  reports `_OtInitializeJourneyRuntime_0001a120_Wip` at original address
  `0x41a120`, recomp `0x100505e0`, matching `0.0`.
- Accepted generated scaffold remains byte-identical in the current candidate:
  `_OtInitializeJourneyRuntime_0001a120_Exact_RealCpp` in
  `a\welcome_loss_promote_probe1\otwin-match-candidates.dll` diffs `0/302`
  at candidate RVA `0x0001dd85`.

## Focused Artifacts

- Source checkpoint:
  `src\otwin\_recovery\trail\initialize_journey_runtime_20260605_wip.cpp`
- Notes checkpoint:
  `docs\recovery\trail\initialize_journey_runtime_2026_06_05_notes.md`
- Scratch/build directory:
  `a\initialize_journey_runtime_20260605_build1`
- Scratch notes/diffs:
  `a\initialize_journey_runtime_20260605_probe1`
- Exact scaffold disasm:
  `a\initialize_journey_runtime_20260605_probe1\exact_disasm.txt`
- Best semantic disasm:
  `a\initialize_journey_runtime_20260605_probe1\type_local_pass2_disasm.txt`
- Direct-first diagnostic:
  `a\initialize_journey_runtime_20260605_probe1\register_direct_then_local_bytes.txt`

Focused build flow:

1. Built the current dirty tree with
   `/DOTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260605_WIP=1` to
   `a\initialize_journey_runtime_20260605_build1`.
2. Recompiled only the 20260605 WIP object with `/O1 /GX`.
3. Relinked focused object sets with
   `a\initialize_journey_runtime_20260605_probe1\relink_ijr_variant.ps1`.
4. Diffed candidate symbols with `tools\otmatch\diff-symbol-bytes.ps1` and
   `tools\otmatch\diff-symbol-disasm.ps1`.

The default-disabled TU compiles cleanly:
`a\initialize_journey_runtime_20260605_probe1\disabled_initialize_journey_runtime_20260605_wip.obj`.

## Probe Results

Best pass-2 `/O1 /GX` relink:
`a\initialize_journey_runtime_20260605_build1\otwin-match-candidates-gx-pass2.dll`
and `.map`.

Raw byte diffs against RVA `0x0001a120`, size `0x12e`:

```text
_OtInitializeJourneyRuntime_0001a120_20260605_TypeLocal: 92/302, RVA 0x00063820
_OtInitializeJourneyRuntime_0001a120_20260605_RegisterTypeDirectFirstSecondAssign: 92/302, RVA 0x00064540
_OtInitializeJourneyRuntime_0001a120_20260605_CommaTypeLocal: 95/302, RVA 0x00063ac0
_OtInitializeJourneyRuntime_0001a120_20260605_NestedRegisterComma: 95/302, RVA 0x00063eb0
_OtInitializeJourneyRuntime_0001a120_20260605_RegisterCommaTypeLocal: 95/302, RVA 0x00063970
_OtInitializeJourneyRuntime_0001a120_20260605_RegisterCommaVolatile: 95/302, RVA 0x00063d60
_OtInitializeJourneyRuntime_0001a120_20260605_TypeFirstComma: 95/302, RVA 0x00064000
_OtInitializeJourneyRuntime_0001a120_20260605_DirectFirstSecondAssign: 96/302, RVA 0x00064150
_OtInitializeJourneyRuntime_0001a120_20260605_RegisterCommaImmediate: 96/302, RVA 0x00063c10
_OtInitializeJourneyRuntime_0001a120_20260605_RegisterDirectFirstSecondAssign: 96/302, RVA 0x000642a0
_OtInitializeJourneyRuntime_0001a120_20260605_TypeDirectFirstSecondAssign: 96/302, RVA 0x000643f0
_OtInitializeJourneyRuntime_0001a120_20260605_RegisterDirectThenLocal: 147/302, RVA 0x00064690
```

Per-object flag probes from the first source batch:

```text
/O1 /GX:       best 94/302
/O2 /GX:       best 94/302
/O1 /Ob0 /GX:  best 94/302
/O1 /Oy- /GX:  best 94/302
/Od /GX:       best 274/302
```

The apparent `92/302` improvement in pass 2 is call-displacement coincidence
after adding more isolated symbols. It is not a mask-only close.

## Residual

The closest family still matches the EH prologue, cleanup state stores,
allocation branches, grave constructor delete funclet, post-init global tests,
and direct call forms. The blocker remains in the weather resource setup.

Original bytes at offsets `0xbc-0xc6`:

```text
68 b0 04 00 00 8b 35 a8 90 43 00
push 4B0h; mov esi,[g_resourceModule]
```

Best `TypeLocal` and `RegisterTypeDirectFirstSecondAssign` still emit:

```text
8b 35 <g_resourceModule> 68 b0 04 00 00
mov esi,[g_resourceModule]; push 4B0h
```

Offsets `0xbc-0xc5` are therefore non-maskable instruction-order/opcode
drift. They are not relocation, IAT, global-address, EH-handler, or direct-call
operands.

The direct-first diagnostic proves the opposite tradeoff is still available but
not promotable:

```text
68 b0 04 00 00 a1 <g_resourceModule> ... 8b 0d <g_resourceModule>
push 4B0h; mov eax,[g_resourceModule]; later reload into ecx
```

That fixes the first push but loses the original `esi` preservation through
`FindResourceA` and `LoadResource`, shifting the tail from offset `0xc1`
onward with opcode/register drift.

## Legal Masks If Schedule Closes

No masks were applied in this pass. If a future candidate fixes the weather
instruction schedule, the legal ranges remain limited to address-bearing
operands:

- `0x0c-0x0f`: VC4 EH handler address.
- `0x1d-0x20`, `0x56-0x59`, `0x5c-0x5f`, `0x71-0x74`,
  `0x77-0x7a`, `0xb8-0xbb`, `0xc3-0xc6`, `0xc8-0xcb`,
  `0xdd-0xe0`, `0xe8-0xeb`, `0xf3-0xf6`, `0x102-0x105`,
  `0x113-0x116`: global, data, string, and store operands.
- `0xcf-0xd2`, `0xd7-0xda`, `0xe3-0xe6`: IAT operands for
  `FindResourceA`, `LoadResource`, and `LockResource`.
- `0x2b-0x2e`, `0x4a-0x4d`, `0x69-0x6c`, `0x81-0x84`,
  `0x9b-0x9e`, `0xa6-0xa9`, `0xed-0xf0`, `0xfc-0xff`,
  `0x10d-0x110`, `0x11c-0x11f`: direct call displacements.

Conclusion: no byte-identical or legal-mask-only semantic C++ candidate was
found. Keep the 20260605 WIP disabled by default. The non-maskable blocker is
still the weather-resource schedule: VC4 either preserves `g_resourceModule` in
`esi` but hoists the load before `push 4B0h`, or emits `push 4B0h` first while
using `eax`/`ecx` reloads instead of the original `esi` path.
