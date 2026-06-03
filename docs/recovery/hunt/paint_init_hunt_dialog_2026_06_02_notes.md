# OtPaintInitHuntDialog 0x004155b0 Probe Notes

Target:

- Original: `Oregon32.exe` RVA `0x000155b0`, size `0xf1` / 241 bytes.
- Manifest row: `OtPaintInitHuntDialog_000155b0`.
- Current manifest candidate: `_OtPaintInitHuntDialogAlt4_004155b0_80pct@4`.
- Owned WIP TU: `src/otwin/_recovery/hunt/paint_init_hunt_dialog_80pct_wip.cpp`.

## 2026-06-02

Built the requested normal output directory:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-hunt-paint-init `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Final normal-build result:

- `_OtPaintInitHuntDialogAlt4_004155b0_80pct@4`
- Candidate RVA `0x00043e60`
- Residual `221 / 241`
- Broad drift starts after the shared FS-read/prologue bytes because the
  explicit `__try/__finally` shape emits an SEH frame that does not match the
  original VC4 C++ constructor-unwind frame.

Retained probe:

- `_OtPaintInitHuntDialogAlt5_004155b0_CxxNewDirectCdeclProbe`
- Normal-build candidate RVA `0x00043f80`
- Normal-build residual `231 / 241`
- It intentionally models the allocation as `new RawIndexedBitmap(...)` with
  class-local `operator new/delete` and direct assignment to
  `state->background_bitmap`.

Diagnostic build with `/GX`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-hunt-paint-init-gx `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /GX
```

The retained probe becomes structurally much closer under `/GX`:

- `_OtPaintInitHuntDialogAlt5_004155b0_CxxNewDirectCdeclProbe`
- Candidate RVA `0x00043f80`
- Residual `70 / 241`
- Diff offsets:
  `0xc 0xd 0xe 0xf 0x26 0x27 0x28 0x29 0x36 0x37 0x38 0x39 0x3f 0x40 0x41 0x42 0x47 0x48 0x49 0x4a 0x4e 0x4f 0x50 0x51 0x5f 0x60 0x65 0x66 0x67 0x68 0x6f 0x70 0x71 0x72 0x79 0x7a 0x7b 0x80 0x81 0x82 0x8a 0x93 0x94 0x95 0x96 0xac 0xad 0xb0 0xb1 0xb2 0xb3 0xb4 0xb5 0xb6 0xb9 0xba 0xbb 0xbc 0xbd 0xbe 0xbf 0xc0 0xc1 0xc2 0xc5 0xc6 0xdd 0xde 0xdf 0xe0`.

Mask-like byte groups in the `/GX` probe are handler/import/global/direct-call
operands, but the candidate is not mask-only. Candidate decimal operand spans:
`12-15`, `38-41`, `54-57`, `63-66`, `71-74`, `78-81`, `95-98`,
`101-104`, `111-114`, `147-150`, `172-175`, `197-200`, `221-224`.

Remaining hard blockers in the `/GX` probe:

- Allocation EH scheduling differs. Original:
  `mov edi,eax; mov ecx,0; mov [ebp-4],0; test edi,edi`.
  Probe:
  `mov [ebp-4],0; mov edi,eax; mov eax,0; test edi,edi`.
- Post-constructor scheduling differs. Original sets `ecx=eax`, closes the EH
  state, pushes `y`, stores `[esi+0x178]=ecx`, then pushes `x` and `dc`.
  Probe pushes `y` before `ecx=eax`, closes EH later, and stores from `eax`.
- The normal build does not enable C++ unwind semantics for this TU, so the
  same `new` source shape has no original-style C++ EH prologue. A C++ `try`
  probe without `/GX` forced a handler but expanded the frame/catch schedule and
  only reached `207 / 241`; it was not retained.

Conclusion: no byte-identical or mask-only-valid candidate was found. The useful
finding is that the original is best modeled as a VC4 C++ `new`/constructor
unwind pattern, but closing it likely requires either file-specific `/GX` in the
build pipeline plus source scheduling work, or another source construct that
emits constructor unwind without changing this TU's compile flags.

## 2026-06-02 Additional Worker Probe

Normal requested build after adding only default-disabled probes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-paint-hunt `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Final normal-build active row remains not closed:

- `_OtPaintInitHuntDialogAlt4_004155b0_80pct@4`
- Candidate RVA `0x00044a30`
- Residual `221 / 241`
- The normal map does not contain the disabled Alt5/Alt6/Alt7 probe symbols.

Added disabled probes in
`src/otwin/_recovery/hunt/paint_init_hunt_dialog_80pct_wip.cpp`, guarded by
`OTWIN_ENABLE_HUNT_PAINT_CXX_NEW_PROBE`:

- `_OtPaintInitHuntDialogAlt6_004155b0_CxxNewLocalCdeclProbe`
  names the `new` result local explicitly.
- `_OtPaintInitHuntDialogAlt7_004155b0_CxxNewRegisterLocalProbe`
  adds a `register` hint for that result local.

Diagnostic `/GX` build command used for the final probe artifact:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& { & 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'artifacts\otmatch\agent-paint-hunt-gx-probe-alt7' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_HUNT_PAINT_CXX_NEW_PROBE') }"
```

Closest diagnostic result:

- `_OtPaintInitHuntDialogAlt6_004155b0_CxxNewLocalCdeclProbe`
- Artifact dir `artifacts\otmatch\agent-paint-hunt-gx-probe-alt7`
- Candidate RVA `0x00044cb0`
- Residual `69 / 241`
- Diff offsets:
  `0xd 0xe 0xf 0x26 0x27 0x28 0x29 0x36 0x37 0x38 0x39 0x3f 0x40 0x41 0x42 0x47 0x48 0x49 0x4a 0x4e 0x4f 0x50 0x51 0x5f 0x60 0x65 0x66 0x67 0x68 0x6f 0x70 0x71 0x72 0x79 0x7a 0x7b 0x80 0x81 0x82 0x8a 0x93 0x94 0x95 0x96 0xac 0xad 0xb0 0xb1 0xb2 0xb3 0xb4 0xb5 0xb6 0xb9 0xba 0xbb 0xbc 0xbd 0xbe 0xbf 0xc0 0xc1 0xc2 0xc5 0xc6 0xdd 0xde 0xdf 0xe0`.

Mask-like operand spans in that diagnostic probe are still the expected
handler/import/global/direct-call bytes:

```text
12-15, 38-41, 54-57, 63-66, 71-74, 78-81,
95-98, 101-104, 111-114, 147-150, 172-175,
197-200, 221-224
```

Exact non-maskable drift after removing those legal operand spans:

```text
hex:     0x79 0x7a 0x7b 0x80 0x81 0x82 0x8a
         0xb0 0xb1 0xb2 0xb3 0xb4 0xb5 0xb6
         0xb9 0xba 0xbb 0xbc 0xbd 0xbe 0xbf
         0xc0 0xc1 0xc2
decimal: 121 122 123 128 129 130 138
         176 177 178 179 180 181 182
         185 186 187 188 189 190 191
         192 193 194
```

Instruction-shape blockers:

- Allocation EH scheduling still differs. Original emits
  `mov edi,eax; mov ecx,0; mov [ebp-4],0; test edi,edi`; Alt6 emits
  `mov [ebp-4],0; mov edi,eax; mov eax,0; test edi,edi`.
- The null-branch displacement differs (`je +0x27` vs `je +0x25`) because of
  that two-byte schedule shift.
- Post-load scheduling still differs. Original emits
  `mov ecx,eax; mov [ebp-4],-1; push 0x1e; mov [esi+0x178],ecx; push 0x14`;
  Alt6 emits
  `push 0x1e; mov ecx,eax; mov [ebp-4],-1; push 0x14; mov [esi+0x178],eax`.
- Alt7 regressed to `72 / 241` by swapping the `scene_variant_offset` and
  `scene_base_resource` read order before the resource-id add.

Small diagnostic backend-flag sweep with `/GX` and the probe macro:

```text
baseline:    Alt5 70/241, Alt6 69/241
/d2norecy:   Alt5 133/241, Alt6 133/241
/d2norisc:   Alt5 133/241, Alt6 133/241
/d2noimmreg: Alt5 70/241, Alt6 70/241
/d2nosched:  Alt5 145/241, Alt6 145/241
/d2sched1:   Alt5 147/241, Alt6 147/241
```

Conclusion: still no byte-identical or mask-only-valid candidate. A mask would
be illegal because the remaining drift is instruction order, branch displacement,
zero-register choice, and store-source register choice, not relocation/IAT/
direct-call/global-address operands.
