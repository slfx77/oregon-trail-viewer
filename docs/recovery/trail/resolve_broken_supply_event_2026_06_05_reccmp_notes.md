# OtResolveBrokenSupplyEvent_00017190 Reccmp WIP Notes

Target: `OtResolveBrokenSupplyEvent_00017190`

- PE/RVA/size: `Oregon32.exe`, VA `0x00417190`, RVA `0x00017190`, size `0x133`.
- Manifest row at start of pass: `_OtResolveBrokenSupplyEvent_00017190_Wip`, no masks.
- Current dirty-tree baseline: many unrelated worker edits were present; none were reverted or edited.
- New owned source: `src/otwin/_recovery/trail/resolve_broken_supply_event_20260605_reccmp_wip.cpp`.
- New gate: `OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260605_RECCMP_WIP`, default `0`.

## Baseline

Fresh default build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\resolve_broken_supply_20260605_reccmp_base `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Full dirty-tree manifest summary:

```text
Function match failures: 130/856
```

Focused manifest-symbol diff:

```text
_OtResolveBrokenSupplyEvent_00017190_Wip
candidate RVA: 0x00070aa0
raw residual: 291/307
```

Focused disasm artifact:

```text
a\resolve_broken_supply_20260605_reccmp_base_manifest_disasm.txt
```

## Enabled Reccmp Probes

Enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\resolve_broken_supply_20260605_reccmp_probe2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260605_RECCMP_WIP=1
```

Probe results:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_ReccmpA_Wip` | `0x000687c0` | `93/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_ReccmpB_Wip` | `0x00068900` | `241/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_ReccmpC_Wip` | `0x00068a40` | `107/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_ReccmpD_Wip` | `0x00068b80` | `98/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_ReccmpE_Wip` | `0x00068cc0` | `98/307` |

Best retained checkpoint:

```text
symbol: _OtResolveBrokenSupplyEvent_00017190_20260605_ReccmpA_Wip
artifact DLL: a\resolve_broken_supply_20260605_reccmp_probe2\otwin-match-candidates.dll
artifact map: a\resolve_broken_supply_20260605_reccmp_probe2\otwin-match-candidates.map
candidate RVA: 0x000687c0
raw residual: 93/307
focused disasm: a\resolve_broken_supply_20260605_reccmp_probe2_A_disasm.txt
```

Reccmp scratch manifest/report:

```text
a\resolve_broken_supply_20260605_reccmp_probe2_manifest.csv
a\resolve_broken_supply_20260605_reccmp_probe2_reccmp\otmatch-reccmp-report.json
a\resolve_broken_supply_20260605_reccmp_probe2_reccmp\otmatch-reccmp-report.html
```

Reccmp result:

```text
_OtResolveBrokenSupplyEvent_00017190_20260605_ReccmpA_Wip is 64.37% similar to the original
```

`ReccmpA` is the retained AF-style checkpoint with the original delay-call
argument setup order. `ReccmpB` widened repair probability to `int`; this
destroyed the useful short-register layout. `ReccmpC` changed local order and
regressed. `ReccmpD` used an integer formal parameter and `ReccmpE` used a typed
event pointer; both lost the `93/307` floor.

## Best Diff Details

Best raw diff offsets for `ReccmpA`:

```text
0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0xe, 0x10, 0x11, 0x12,
0x13, 0x1a, 0x1b, 0x1c, 0x1d, 0x1f, 0x20, 0x26, 0x27,
0x28, 0x29, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x3d,
0x46, 0x49, 0x4a, 0x4b, 0x4c, 0x51, 0x52, 0x53, 0x54,
0x61, 0x62, 0x63, 0x64, 0x67, 0x6b, 0x6c, 0x6d, 0x6e,
0x75, 0x76, 0x77, 0x78, 0x7f, 0x83, 0x84, 0x85, 0x86,
0x88, 0x89, 0x8a, 0x8b, 0x9a, 0xa4, 0xaa, 0xab, 0xac,
0xb0, 0xe5, 0xe6, 0xe7, 0xe8, 0xef, 0xf0, 0xf1, 0xf2,
0xf4, 0xf5, 0xfa, 0xfb, 0xfc, 0xfd, 0xff, 0x100, 0x10f,
0x110, 0x111, 0x112, 0x11a, 0x11b, 0x11c, 0x11d, 0x127,
0x128, 0x129, 0x12a
```

Legal mask-candidate ranges if the hard register blockers close:

```text
0x10-0x13, 0x1a-0x1d, 0x1f-0x22, 0x26-0x29,
0x2e-0x31, 0x33-0x36, 0x49-0x4c, 0x51-0x54,
0x61-0x64, 0x6b-0x6e, 0x75-0x78, 0x83-0x86,
0x88-0x8b, 0xaa-0xad, 0xe5-0xe8, 0xef-0xf2,
0xf4-0xf7, 0xfa-0xfd, 0xff-0x102, 0x10f-0x112,
0x11a-0x11d, 0x127-0x12a
```

Justification: these bytes are only direct-call `rel32`, absolute global/data
address, or IAT/global-address operands in otherwise corresponding
instructions. They do not cover opcode, register, branch, stack-displacement,
or instruction-order bytes.

With those ranges, the `93/307` residual splits into `79` address/call/global
operand bytes and `14` non-maskable instruction bytes:

```text
0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0xe, 0x3d, 0x46, 0x67,
0x7f, 0x9a, 0xa4, 0xb0
```

Representative hard misses:

```text
target:    mov ebx,dword ptr [esp+0Ch]
candidate: mov ebp,dword ptr [esp+14h]

target:    mov ecx,ebx
candidate: mov ecx,ebp

target:    lea esi,dword ptr [ebx+6]
candidate: lea esi,dword ptr [ebp+6]

target:    xor bp,bp / mov bp,32h / mov bp,4Bh / movsx ecx,bp
candidate: xor bx,bx / mov bx,32h / mov bx,4Bh / movsx ecx,bx
```

The AF-style delay-call setup is still preserved:

```text
push 1; mov ecx,<dialog>; xor edi,edi
```

but the candidate has `<dialog>` in `EBP` where the original has `EBX`.

## Default-Disabled Verification

Default-disabled build after adding the new TU:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\resolve_broken_supply_20260605_reccmp_disabled `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Results:

- Map contains no `OtResolveBrokenSupplyEvent_00017190_20260605_Reccmp` symbols.
- Manifest symbol `_OtResolveBrokenSupplyEvent_00017190_Wip` remains `291/307`,
  candidate RVA `0x00070aa0`.
- Full dirty-tree summary remains `130/856` failures, including this target.

## Conclusion

No byte-identical or legal-mask-only candidate was found in this pass. The best
checkpoint is preserved as `ReccmpA` in the new default-disabled WIP TU and
artifact `a\resolve_broken_supply_20260605_reccmp_probe2`. The concrete
non-maskable blocker is still the coupled VC4 allocator choice: source shapes
that keep the original branch and call schedule continue to allocate the dialog
pointer in `EBP` and repair probability in `BX`; the original requires the
dialog pointer in `EBX` and repair probability in `BP`.

## 2026-07-16 minimal-Product-TU audit

The current runnable Product body was measured before any probe work:

```text
symbol: _OtResolveBrokenSupplyEvent_00017190_ProductWip
candidate RVA: 0x00081860
original size: 307 bytes / 87 instructions
candidate body size: 311 bytes
raw residual: 256/307
first hard difference: 0x02
```

Its global `OtAddTrailDelayDays_00416380_RealCpp` call ends the event-pointer
lifetime before the repair branch. VC4 consequently allocates event/message/
result/probability to EDI/ESI/EBP/EBX, caches the two `SendMessageA` calls in
EDI, and grows the body beyond the original schedule.

Scratch-only minimal-TU probes live under ignored `a\rbs_natural` and were not
added to Product or the manifest. Modeling the delay call through the event
object, as the original caller's `ECX` setup indicates, and placing the result
assignment after that source-level call restores:

- the original 307-byte function size;
- direct IAT `SendMessageA` calls at both sites;
- the original delay-call instruction order; and
- the historical 14-hard-byte floor after address/call operands.

That shape still allocates event/message/result/probability to
EBP/ESI/EDI/EBX. The only non-address differences are the same coupled register
permutation documented above: the target requires EBX/ESI/EDI/EBP. Twenty-five
natural declaration, formal-parameter, signedness, and local-order variants
were compiled as one-function preprocessed TUs. Official `/O1`, `/O2`, `/Ox`,
`/Ow-`, and `/Oa` modes plus two Ghidra-literal local/branch forms were also
checked. None produced the EBX/EBP swap; `/Oa`, `/Og-`, widened-supply, and
literal forms regressed.

No context functions, symbol-order padding, dummy dependencies, function-
pointer surrogates, ASM, or backend-only register tricks were used. Per review,
the member-ABI improvement remains scratch-only because it cannot close the
row with legal masks. The Product source and manifest row are unchanged.
