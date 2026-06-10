# OtResolveBrokenSupplyEvent_00017190 WIP Notes

Target: `OtResolveBrokenSupplyEvent_00017190`

- PE/RVA/size: `Oregon32.exe`, VA `0x00417190`, RVA `0x00017190`, size `0x133`.
- Manifest row at start of pass: `_OtResolveBrokenSupplyEvent_00017190_Wip`, no masks.
- Current shared baseline from provided dashboard: `723/856` matched, `133` WIP mismatches.
- Reccmp provided report row: `_OtResolveBrokenSupplyEvent_00017190_Wip` at candidate `0x10070870`, `31.14%` similar.
- New owned source: `src/otwin/_recovery/trail/resolve_broken_supply_event_20260605_wip.cpp`.
- New gate: `OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260605_WIP`, default `0`.

## Baseline Checks

Provided candidate artifact:

```text
a\welcome_loss_promote_probe1
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00017190 -Size 0x133 `
  -CandidatePath a\welcome_loss_promote_probe1\otwin-match-candidates.dll `
  -CandidateMapPath a\welcome_loss_promote_probe1\otwin-match-candidates.map `
  -CandidateSymbol _OtResolveBrokenSupplyEvent_00017190_Wip `
  -DumpHex
```

Result:

```text
_OtResolveBrokenSupplyEvent_00017190_Wip
candidate RVA: 0x00070870
raw residual: 293/307
```

Focused disasm artifact:

```text
a\resolve_broken_supply_20260605_manifest_disasm.txt
```

## 2026-06-05 Probes

The retained 2026-06-04 `AF` source floor was rebuilt first:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\resolve_broken_supply_20260605_afbase `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260604_WIP=1
```

Result:

```text
_OtResolveBrokenSupplyEvent_00017190_20260604_AF_Wip
artifact: a\resolve_broken_supply_20260605_afbase
candidate RVA: 0x000690d0
raw residual: 93/307
```

The new 2026-06-05 TU adds source-only probes `A` through `H`. They keep the
`AF` behavior and delay-call schedule, then vary local declaration order,
`register` pressure, typed-versus-integer dialog pointer use, and a scoped
size/speed pragma probe.

Enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\resolve_broken_supply_20260605_probe1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260605_WIP=1
```

Diff summary:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_A_Wip` | `0x00068590` | `93/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_B_Wip` | `0x000686d0` | `93/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_C_Wip` | `0x00068810` | `93/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_D_Wip` | `0x00068950` | `93/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_E_Wip` | `0x00068a90` | `98/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_F_Wip` | `0x00068bd0` | `93/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_G_Wip` | `0x00068d10` | `93/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260605_H_Wip` | `0x00068e50` | `93/307` |

Best retained 2026-06-05 symbol:

```text
_OtResolveBrokenSupplyEvent_00017190_20260605_A_Wip
artifact DLL: a\resolve_broken_supply_20260605_probe1\otwin-match-candidates.dll
artifact map: a\resolve_broken_supply_20260605_probe1\otwin-match-candidates.map
candidate RVA: 0x00068590
raw residual: 93/307
```

Reccmp scratch manifest and report:

```text
a\resolve_broken_supply_20260605_reccmp_manifest.csv
a\resolve_broken_supply_20260605_reccmp_probe1\otmatch-reccmp-report.json
a\resolve_broken_supply_20260605_reccmp_probe1\otmatch-reccmp-report.html
```

Reccmp result:

```text
_OtResolveBrokenSupplyEvent_00017190_20260605_A_Wip is 64.37% similar to the original
```

Focused disasm artifact:

```text
a\resolve_broken_supply_20260605_probe1_A_disasm.txt
```

## Best Diff Details

Best raw diff offsets:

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

Justification: these are only `rel32` direct-call operands, absolute global
operands, or IAT/global-address operands in otherwise corresponding
instructions. They do not cover opcode, register, stack displacement, branch
condition, or instruction-order bytes.

With those ranges, the best `93/307` split remains `79` address/call/global
operand bytes plus `14` non-maskable instruction bytes:

```text
0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0xe, 0x3d, 0x46, 0x67,
0x7f, 0x9a, 0xa4, 0xb0
```

Representative hard disasm misses:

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

The prior `AF` delay-call schedule remains preserved:

```text
push 1; mov ecx,<dialog>; xor edi,edi
```

but the candidate still uses `EBP` for `<dialog>` where the target uses `EBX`.

## Default-Disabled Guardrail

Default build after adding the new TU:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\resolve_broken_supply_20260605_default `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Results:

- Map contains no `OtResolveBrokenSupplyEvent_00017190_20260605` symbols.
- Manifest symbol `_OtResolveBrokenSupplyEvent_00017190_Wip` remains
  `293/307`, candidate RVA `0x00070870`.
- Full summary with known WIP mismatches allowed: `723/856` matched,
  `133/856` mismatched.

## Conclusion

No byte-identical or legal-mask-only candidate was found. The 2026-06-05 probes
tie the retained `93/307` readable floor but do not move the hard allocator
split. The non-maskable blocker is still VC4 assigning the dialog pointer to
`EBP` and repair probability to `BX`; the original needs dialog in `EBX` and
repair probability in `BP`.
