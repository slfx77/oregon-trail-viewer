# OtPaintInitHuntDialog 0x004155b0 2026-06-03 Probe Notes

Target:

- Manifest row: `OtPaintInitHuntDialog_000155b0`
- Original: `Oregon32.exe` VA `0x004155b0`, RVA `0x000155b0`, size `0xf1`
- Current manifest candidate: `_OtPaintInitHuntDialogAlt4_004155b0_80pct@4`
- New owned WIP TU:
  `src/otwin/_recovery/hunt/paint_init_hunt_dialog_20260603_wip.cpp`
- The new TU is default-disabled behind
  `OTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP`.

## Baseline

The long requested artifact path first compiled but failed at link with Windows
command-line/path-length pressure from the current dirty recovery tree. Retried
with short output directories.

Default build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\hp1default `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Manifest-selected current row still does not close:

- Symbol: `_OtPaintInitHuntDialogAlt4_004155b0_80pct@4`
- Artifact dir: `a\hp1default`
- Candidate RVA: `0x000445f0`
- Raw diff: `221 / 241`

## Focused Probe Builds

Opt-in `/GX` probe build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& { & 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'a\hpgx1' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP=1') }"
```

Best new probes in `a\hpgx1`:

- `_OtPaintInitHuntDialogAlt8_004155b0_20260603_ZeroLocal`
  - Candidate RVA: `0x000443e0`
  - Raw diff: `69 / 241`
- `_OtPaintInitHuntDialogAlt9_004155b0_20260603_StoreExpr`
  - Candidate RVA: `0x000444f0`
  - Raw diff: `69 / 241`

Second opt-in `/GX` probe build after local/register-order variants:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& { & 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'a\hpgx2' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP=1') }"
```

Best additional probes in `a\hpgx2`:

- `_OtPaintInitHuntDialogAlt12_004155b0_20260603_NewFirst`
  - Candidate RVA: `0x000447d0`
  - Raw diff: `69 / 241`
- `_OtPaintInitHuntDialogAlt13_004155b0_20260603_RegisterResult`
  - Candidate RVA: `0x000448e0`
  - Raw diff: `69 / 241`
- `_OtPaintInitHuntDialogAlt14_004155b0_20260603_VolatileAlias`
  - Candidate RVA: `0x000449f0`
  - Raw diff: `69 / 241`

`Alt11_DirectLoaded` intentionally removed C++ `new`; it regressed to
`232 / 241` because it lost the original-style C++ EH prologue.

## Raw Diff For Best Probe

Best representative symbol:
`_OtPaintInitHuntDialogAlt8_004155b0_20260603_ZeroLocal`

Artifact dir: `a\hpgx1`

Diff offsets:

```text
0xc, 0xd, 0xe, 0xf,
0x26, 0x27, 0x28, 0x29,
0x36, 0x37, 0x38, 0x39,
0x3f, 0x40, 0x41, 0x42,
0x47, 0x48, 0x49, 0x4a,
0x4e, 0x4f, 0x50, 0x51,
0x5f, 0x60,
0x65, 0x66, 0x67, 0x68,
0x6f, 0x70, 0x71, 0x72,
0x79, 0x7a, 0x7b,
0x80, 0x81, 0x82,
0x8a,
0x93, 0x94, 0x95, 0x96,
0xac, 0xad,
0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc1, 0xc2,
0xc6,
0xdd, 0xde, 0xdf, 0xe0
```

Mask-like operand ranges if the instruction schedule were otherwise closed:

```text
0x0c-0x0f   EH handler address pushed by the function prologue
0x26-0x29   USER32 GetWindowLongA IAT operand
0x36-0x39   USER32 BeginPaint IAT operand
0x3f-0x42   DAT_004390bc global palette operand
0x47-0x4a   GDI32 SelectPalette IAT operand
0x4e-0x51   GDI32 RealizePalette IAT operand
0x5f-0x62   direct call operand: raw bitmap free helper
0x65-0x68   direct call operand: object free/delete helper
0x6f-0x72   direct call operand: object allocation/operator new helper
0x93-0x96   DAT_004390ac application module/global operand
0xac-0xaf   direct call operand: raw bitmap load helper
0xc5-0xc8   direct call operand: raw bitmap blit helper
0xdd-0xe0   USER32 EndPaint IAT operand
```

These ranges are not sufficient for promotion because real instruction bytes
remain different outside address/import/direct-call operands.

## Non-Maskable Blockers

After removing the legal operand spans above, the remaining exact drift is:

```text
0x79, 0x7a, 0x7b,
0x80, 0x81, 0x82,
0x8a,
0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc1, 0xc2
```

Instruction-shape blockers:

- Allocation EH scheduling still differs. Original:
  `mov edi,eax; mov ecx,0; mov [ebp-4],0; test edi,edi`.
  Best probes emit:
  `mov [ebp-4],0; mov edi,eax; mov eax,0; test edi,edi`.
- The null branch is consequently `je +0x25` instead of original `je +0x27`.
- Post-load scheduling still differs. Original:
  `mov ecx,eax; mov [ebp-4],-1; push 0x1e; mov [esi+0x178],ecx; push 0x14`.
  Best probes emit:
  `push 0x1e; mov ecx,eax; mov [ebp-4],-1; push 0x14; mov [esi+0x178],eax`.

Conclusion: no promotable byte-identical or mask-only-valid candidate was found.
The best readable shape remains a VC4 `/GX` C++ `new`/constructor-unwind probe,
but it is blocked by instruction order, branch displacement, zero-register
choice, and store-source register choice.

## Continuation Probe

Initial workspace sanity:

- `git status --short --branch` reported `## main` plus untracked `a/` only.
- Current verified baseline artifact `a\current158b` still measures the
  manifest-selected `_OtPaintInitHuntDialogAlt4_004155b0_80pct@4` at
  `221 / 241` raw diff.
- Final scope check also showed unrelated dirty files in other recovery lanes
  plus extra untracked short artifact directories; they were not touched.

The full WIP-enabled `/GX` build to `a\pihd0` compiled objects but hit
`LNK1141` during export-file generation. The focused validation path was
therefore:

```powershell
# Compile only the owned WIP TU with /GX and the opt-in macro.
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX `
  /DOTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP=1 `
  /Fo a\<probe>\src_otwin__recovery_hunt_paint_init_hunt_dialog_20260603_wip.obj `
  src\otwin\_recovery\hunt\paint_init_hunt_dialog_20260603_wip.cpp

# Relink against copied a\current158b objects through short O:\ response paths.
C:\msdev\bin\link.exe @O:\a\<probe>\relink.rsp
```

New retained variants in
`src/otwin/_recovery/hunt/paint_init_hunt_dialog_20260603_wip.cpp`
remain default-disabled behind
`OTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP`:

- `_OtPaintInitHuntDialogAlt15_004155b0_20260603_GlobalNewLocal`
  - Artifact `a\pihd2c`, candidate RVA `0x00040480`
  - Raw diff `68 / 241`
- `_OtPaintInitHuntDialogAlt16_004155b0_20260603_GlobalNewStoreExpr`
  - Artifact `a\pihd2c`, candidate RVA `0x00040590`
  - Raw diff `67 / 241`
- `_OtPaintInitHuntDialogAlt17_004155b0_20260603_GlobalNewRegister`
  - Artifact `a\pihd2c`, candidate RVA `0x000406a0`
  - Raw diff `68 / 241`
- `_OtPaintInitHuntDialogAlt18_004155b0_20260603_GlobalNewFieldCall`
  - Artifact `a\pihd4`, candidate RVA `0x000407b0`
  - Raw diff `65 / 241`
- `_OtPaintInitHuntDialogAlt19_004155b0_20260603_GlobalNewSlot`
  - Artifact `a\pihd4`, candidate RVA `0x000408c0`
  - Raw diff `168 / 241`
- `_OtPaintInitHuntDialogAlt20_004155b0_20260603_InitRegisterLocal`
  - Artifact `a\pihd4`, candidate RVA `0x000409d0`
  - Raw diff `68 / 241`

`Alt18_GlobalNewFieldCall` is the best raw candidate. It replaces the
class-local `operator new/delete` wrapper with normal global `new/delete` and
calls blit through `state->background_bitmap`. The raw count improved only by
address-byte coincidences; the non-maskable instruction schedule stayed the
same as the prior `69 / 241` probes.

Small backend-flag sweep against `Alt16_GlobalNewStoreExpr`:

```text
/Ow          67 / 241  a\pihd3ow
/d2noimmreg 67 / 241  a\pihd3d2noimm
/d2cost0    67 / 241  a\pihd3d2cost0
/d2cost1    67 / 241  a\pihd3d2cost1
/Oi-        67 / 241  a\pihd3OiOff
/d2norecy   130 / 241 a\pihd3d2norecy
/d2norisc   130 / 241 a\pihd3d2norisc
/d2nosched  142 / 241 a\pihd3d2nosched
/d2sched1   144 / 241 a\pihd3d2sched1
/Og-        220 / 241 a\pihd3OgOff
```

Best `Alt18` diff offsets:

```text
0xd, 0xe, 0xf,
0x26, 0x27, 0x28, 0x29,
0x36, 0x37, 0x38, 0x39,
0x3f, 0x40, 0x41, 0x42,
0x47, 0x49, 0x4a,
0x4e, 0x50, 0x51,
0x5f, 0x60,
0x65, 0x66, 0x67,
0x6f, 0x70, 0x71,
0x79, 0x7a, 0x7b,
0x80, 0x81, 0x82,
0x8a,
0x93, 0x94, 0x95, 0x96,
0xac, 0xad,
0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc1, 0xc2,
0xc5, 0xc6,
0xdd, 0xde, 0xdf, 0xe0
```

Legal mask-like ranges are still only the EH handler pointer, IAT/global
operands, and direct call displacements:

```text
0x0c-0x0f   EH handler address pushed by the C++ EH prologue
0x26-0x29   USER32 GetWindowLongA IAT operand
0x36-0x39   USER32 BeginPaint IAT operand
0x3f-0x42   DAT_004390bc global palette operand
0x47-0x4a   GDI32 SelectPalette IAT operand
0x4e-0x51   GDI32 RealizePalette IAT operand
0x5f-0x62   direct call operand: raw bitmap free helper
0x65-0x68   direct call operand: object free/delete helper
0x6f-0x72   direct call operand: object allocation/operator new helper
0x93-0x96   DAT_004390ac application module/global operand
0xac-0xaf   direct call operand: raw bitmap load helper
0xc5-0xc8   direct call operand: raw bitmap blit helper
0xdd-0xe0   USER32 EndPaint IAT operand
```

After removing those legal operand bytes, `Alt18` still has the same hard
non-maskable drift:

```text
0x79, 0x7a, 0x7b,
0x80, 0x81, 0x82,
0x8a,
0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc1, 0xc2
```

Instruction-shape blockers:

- Allocation EH scheduling is still candidate
  `mov [ebp-4],0; mov edi,eax; mov eax,0; test edi,edi`
  vs original
  `mov edi,eax; mov ecx,0; mov [ebp-4],0; test edi,edi`.
- The null branch remains `je +0x25` instead of original `je +0x27`.
- Post-load scheduling is still candidate
  `push 0x1e; mov ecx,eax; mov [ebp-4],-1; push 0x14; mov [esi+0x178],eax`
  vs original
  `mov ecx,eax; mov [ebp-4],-1; push 0x1e; mov [esi+0x178],ecx; push 0x14`.

Conclusion: no byte-identical or mask-only-valid readable candidate was found.
The best retained candidate is
`_OtPaintInitHuntDialogAlt18_004155b0_20260603_GlobalNewFieldCall` in
`a\pihd4`, raw `65 / 241`, but it remains blocked by real instruction order,
branch displacement, zero-register choice, and store-source register choice.

## 2026-06-04 Continuation

Scope guard:

- Owned edits only:
  `src/otwin/_recovery/hunt/paint_init_hunt_dialog_20260603_wip.cpp`
  and this note.
- Initial `git status --short --branch` was clean. Later status showed
  unrelated dirty files in other recovery lanes; they were not touched.
- `O:\` was already available or mapped with `subst O: <repo>` for short-path
  experiments.

Default/full-image status:

- A default no-probe build to `a\paintinit_codex_20260604_base` compiled the
  source objects but failed at the main link with the known VC4 long command
  line/path pressure:
  `Program 'link.exe' failed to run: The filename or extension is too long`.
- Manual short-path relinks against the current source object set were also not
  usable; response-file relinks tripped VC4 internal Pass1 errors and direct
  short relinks reached `LNK1141` during export-file generation.
- The default-disabled TU was compiled by itself without the opt-in macro:
  `a\paintinit_codex_20260604_default_probe\paintinit_default.obj`, size
  `114` bytes, confirming the new probes remain inert in no-probe builds.
- Default no-probe manifest summary against the current baseline artifact
  `artifacts\otmatch\vc40` remains `155 / 856` failures, with
  `OtPaintInitHuntDialog_000155b0` still failing. This matches the current WIP
  repository state rather than a new failure from the disabled source.

Focused scratch probe method:

- Used a minimal focused DLL because the full candidate image could not be
  relinked in the current tree:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX `
  /DOTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP=1 `
  /Fo a\<probe>\paintinit_wip.obj `
  src\otwin\_recovery\hunt\paint_init_hunt_dialog_20260603_wip.cpp

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /Fo a\<probe>\paintinit_stub.obj a\<probe>\paintinit_stub.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG `
  /MAP:paintinit-min.map /PDB:paintinit-min.pdb /OUT:paintinit-min.dll `
  paintinit_wip.obj paintinit_stub.obj [throw_stub.obj] `
  user32.lib gdi32.lib kernel32.lib
```

- The scratch stubs define only `DAT_004390ac`, `DAT_004390bc`,
  `_except_list`, global `operator new/delete`, `__CxxFrameHandler`, and, for
  catch/size-pragma experiments only, `__CxxThrowException@8`/`__EH_prolog`.
- Minimal-link raw counts are higher than prior full-link counts because
  `_except_list`, IAT/global operands, and direct-call targets all move in the
  tiny DLL. Use them only to rank instruction shape, not as manifest-ready
  mask proposals.

New retained default-disabled variants:

- `_OtPaintInitHuntDialogAlt21_004155b0_20260604_DirectTryCatch`
  - Decompiler-shaped explicit global allocation, explicit loaded-result local,
    and C++ `try/catch` cleanup.
  - Artifact `a\paintinit_codex_20260604_min1`, candidate RVA `0x00001e60`
  - Raw diff `218 / 241`
  - Rejected: expands to a different EH/catch shape.
- `_OtPaintInitHuntDialogAlt22_004155b0_20260604_GlobalNewInitLocal`
  - Global `new`, explicit zeroed loaded-result local.
  - Artifact `a\paintinit_codex_20260604_min1`, candidate RVA `0x00001fa0`
  - Raw diff `76 / 241`
  - Ties the minimal-link best but does not improve instruction scheduling.
- `_OtPaintInitHuntDialogAlt23_004155b0_20260604_GlobalNewInitRegister`
  - Same as Alt22 with a `register` loaded-result local.
  - Artifact `a\paintinit_codex_20260604_min1`, candidate RVA `0x000020b0`
  - Raw diff `76 / 241`
  - Ties Alt22/Alt16 in minimal-link ranking.
- `_OtPaintInitHuntDialogAlt24_004155b0_20260604_GlobalNewAssignComma`
  - Chained assignment through a loaded-result local before blit.
  - Artifact `a\paintinit_codex_20260604_min1`, candidate RVA `0x000021c0`
  - Raw diff `79 / 241`
  - Rejected: small regression.
- `_OtPaintInitHuntDialogAlt25_004155b0_20260604_SizeStoreExpr`
  - Alt16-style store expression under local size-oriented pragmas.
  - Artifact `a\paintinit_codex_20260604_min2`, candidate RVA `0x000022c8`
  - Raw diff `224 / 241`
  - Rejected: emits `__EH_prolog` style and loses the original prologue shape.
- `_OtPaintInitHuntDialogAlt26_004155b0_20260604_SizeInitLocal`
  - Alt22-style explicit local under local size-oriented pragmas.
  - Artifact `a\paintinit_codex_20260604_min2`, candidate RVA `0x000023bd`
  - Raw diff `223 / 241`
  - Rejected: same `__EH_prolog` prologue regression.

Focused best new probe:

- Symbol: `_OtPaintInitHuntDialogAlt22_004155b0_20260604_GlobalNewInitLocal`
- Artifact dir: `a\paintinit_codex_20260604_min1`
- Candidate RVA: `0x00001fa0`
- Raw diff: `76 / 241` in the minimal focused DLL

Raw diff offsets for Alt22 in the minimal focused DLL:

```text
0x2, 0x3, 0x5,
0xc, 0xd, 0xe, 0xf,
0x14, 0x15, 0x17,
0x26, 0x27, 0x28, 0x29,
0x36, 0x37, 0x38, 0x39,
0x3f, 0x40, 0x41, 0x42,
0x47, 0x48, 0x49, 0x4a,
0x4e, 0x4f, 0x50, 0x51,
0x5f, 0x60,
0x65, 0x66, 0x67,
0x6f, 0x70, 0x71,
0x79, 0x7a, 0x7b,
0x80, 0x81, 0x82,
0x8a,
0x93, 0x94, 0x95, 0x96,
0xad,
0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc1, 0xc2,
0xc5, 0xc6,
0xdd, 0xde, 0xdf, 0xe0,
0xe7, 0xe8, 0xea
```

Scratch/minimal-link relocation-like ranges:

```text
0x02-0x05   _except_list/FS operand artifact from the focused stub DLL only
0x14-0x17   _except_list/FS operand artifact from the focused stub DLL only
0xe7-0xea   _except_list/FS operand artifact from the focused stub DLL only
```

The usual full-link legal operand ranges remain the same as the prior Alt18
analysis:

```text
0x0c-0x0f   EH handler address pushed by the C++ EH prologue
0x26-0x29   USER32 GetWindowLongA IAT operand
0x36-0x39   USER32 BeginPaint IAT operand
0x3f-0x42   DAT_004390bc global palette operand
0x47-0x4a   GDI32 SelectPalette IAT operand
0x4e-0x51   GDI32 RealizePalette IAT operand
0x5f-0x62   direct call operand: raw bitmap free helper
0x65-0x68   direct call operand: object free/delete helper
0x6f-0x72   direct call operand: object allocation/operator new helper
0x93-0x96   DAT_004390ac application module/global operand
0xac-0xaf   direct call operand: raw bitmap load helper
0xc5-0xc8   direct call operand: raw bitmap blit helper
0xdd-0xe0   USER32 EndPaint IAT operand
```

After removing the scratch-only artifacts and legal operand bytes, Alt22 has
the same hard non-maskable drift as the earlier best probes:

```text
0x79, 0x7a, 0x7b,
0x80, 0x81, 0x82,
0x8a,
0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc1, 0xc2
```

Instruction-shape blockers are unchanged:

- Allocation EH scheduling is still candidate
  `mov [ebp-4],0; mov edi,eax; mov eax,0; test edi,edi`
  vs original
  `mov edi,eax; mov ecx,0; mov [ebp-4],0; test edi,edi`.
- The null branch remains `je +0x25` instead of original `je +0x27`.
- Post-load scheduling is still candidate
  `push 0x1e; mov ecx,eax; mov [ebp-4],-1; push 0x14; mov [esi+0x178],eax`
  vs original
  `mov ecx,eax; mov [ebp-4],-1; push 0x1e; mov [esi+0x178],ecx; push 0x14`.

Conclusion: no byte-identical or mask-only-valid candidate was found on
2026-06-04. The best full-link candidate remains the prior
`_OtPaintInitHuntDialogAlt18_004155b0_20260603_GlobalNewFieldCall`
(`65 / 241` in `a\pihd4`, not present in this clean workspace). The best new
focused-source shape is
`_OtPaintInitHuntDialogAlt22_004155b0_20260604_GlobalNewInitLocal`,
but it only ties the existing minimal-link best and leaves the same real
instruction order, branch displacement, zero-register, and store-source
blockers.

## 2026-06-04 Worker Continuation

Scope guard:

- Owned source edits stayed in
  `src/otwin/_recovery/hunt/paint_init_hunt_dialog_20260603_wip.cpp`.
- Scratch artifacts were written under
  `a\paint_init_hunt_20260604_worker`.
- The opt-in guard remains inert in default builds: compiling the WIP TU
  without `OTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP` produced
  `a\paint_init_hunt_20260604_worker\default_guard\paintinit_default.obj`,
  114 bytes.
- Existing manifest-selected baseline was checked against
  `artifacts\otmatch\vc40`: `_OtPaintInitHuntDialogAlt4_004155b0_80pct@4`
  still measures `221 / 241`.

Focused scratch method:

- Compiled the owned WIP TU with VC4 `/O1 /GX` and the opt-in macro.
- Linked focused DLLs with local stubs for globals, allocation/free helpers,
  `_except_list`, `__CxxFrameHandler`, `_CxxThrowException`, and
  `_EH_prolog`.
- These focused DLLs are ranking artifacts only. Address/IAT/global/direct
  call operands differ from a full candidate image, and full-link raw counts
  are still represented by the prior `Alt18` note.

New retained default-disabled probes:

```text
_OtPaintInitHuntDialogAlt27_004155b0_20260604_VolatileFieldStore
  Artifact: a\paint_init_hunt_20260604_worker\min1
  Candidate RVA: 0x000024c0
  Raw diff: 77 / 241
  Result: folds to the Alt18/Alt22 schedule.

_OtPaintInitHuntDialogAlt28_004155b0_20260604_ReferenceSlot
  Artifact: a\paint_init_hunt_20260604_worker\min1
  Candidate RVA: 0x000025d0
  Raw diff: 206 / 241
  Result: regresses stack layout and stores through an extra slot local.

_OtPaintInitHuntDialogAlt29_004155b0_20260604_LoadedStoreExpr
  Artifact: a\paint_init_hunt_20260604_worker\min1
  Candidate RVA: 0x000026e0
  Raw diff: 76 / 241
  Result: ties the prior focused best; no instruction-shape improvement.

_OtPaintInitHuntDialogAlt30_004155b0_20260604_FieldReloadAfterStore
  Artifact: a\paint_init_hunt_20260604_worker\min1
  Candidate RVA: 0x000027f0
  Raw diff: 77 / 241
  Result: folds to the Alt18/Alt22 schedule.

_OtPaintInitHuntDialogAlt31_004155b0_20260604_BarrierFieldCall
  Artifact: a\paint_init_hunt_20260604_worker\min3
  Candidate RVA: 0x00002910
  Raw diff: 74 / 241
  Result: best new focused raw count, but not mask-valid.

_OtPaintInitHuntDialogAlt32_004155b0_20260604_BarrierLocalCall
  Artifact: a\paint_init_hunt_20260604_worker\min3
  Candidate RVA: 0x00002a20
  Raw diff: 75 / 241
  Result: same barrier-family schedule with a resource-id field-load swap.

_OtPaintInitHuntDialogAlt33_004155b0_20260604_PlacementNew
  Artifact: a\paint_init_hunt_20260604_worker\min3
  Candidate RVA: 0x00002b30
  Raw diff: 227 / 241
  Result: rejected; placement construction loses the original C++ EH prologue.
```

`Alt31_BarrierFieldCall` is the only new shape that moved the hard tail. It
changes the post-load block from the prior candidate:

```text
push 0x1e
mov ecx,eax
mov [ebp-4],-1
push 0x14
mov [esi+0x178],eax
```

to:

```text
mov [ebp-4],-1
mov [esi+0x178],eax
push 0x1e
mov ecx,eax
push 0x14
```

The original remains:

```text
mov ecx,eax
mov [ebp-4],-1
push 0x1e
mov [esi+0x178],ecx
push 0x14
```

`Alt31` focused diff offsets:

```text
0x2, 0x3, 0x5,
0xc, 0xd, 0xe, 0xf,
0x14, 0x15, 0x17,
0x26, 0x27, 0x28, 0x29,
0x36, 0x37, 0x38, 0x39,
0x3f, 0x40, 0x41, 0x42,
0x47, 0x48, 0x49, 0x4a,
0x4e, 0x4f, 0x50, 0x51,
0x60,
0x65, 0x66, 0x67,
0x6f, 0x70, 0x71,
0x79, 0x7a, 0x7b,
0x80, 0x81, 0x82,
0x8a,
0x93, 0x94, 0x95, 0x96,
0xac, 0xad,
0xb0, 0xb1, 0xb2, 0xb3, 0xb4,
0xb7, 0xb8, 0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0,
0xc5, 0xc6,
0xdd, 0xde, 0xdf, 0xe0,
0xe7, 0xe8, 0xea
```

Focused scratch-only relocation-like ranges:

```text
2-5     _except_list/FS operand artifact from the focused stub DLL only
20-23   _except_list/FS operand artifact from the focused stub DLL only
231-234 _except_list/FS operand artifact from the focused stub DLL only
```

Usual legal full-link operand ranges, decimal:

```text
12-15    EH handler address pushed by the C++ EH prologue
38-41    USER32 GetWindowLongA IAT operand
54-57    USER32 BeginPaint IAT operand
63-66    DAT_004390bc global palette operand
71-74    GDI32 SelectPalette IAT operand
78-81    GDI32 RealizePalette IAT operand
95-98    direct call operand: raw bitmap free helper
101-104  direct call operand: object free/delete helper
111-114  direct call operand: object allocation/operator new helper
147-150  DAT_004390ac application module/global operand
172-175  direct call operand: raw bitmap load helper
197-200  direct call operand: raw bitmap blit helper
221-224  USER32 EndPaint IAT operand
```

After removing scratch-only and legal operand bytes, `Alt31` still has
non-maskable instruction-shape drift at decimal offsets:

```text
121, 122, 123,
128, 129, 130,
138,
176, 177, 178, 179, 180,
183, 184, 185, 186, 187, 188, 189, 190, 191, 192
```

Conclusion: no byte-identical or mask-only-valid candidate was found in this
continuation. The best retained full-link candidate remains the prior
`_OtPaintInitHuntDialogAlt18_004155b0_20260603_GlobalNewFieldCall`
(`65 / 241` in the historical `a\pihd4` artifact, not present here). The best
new focused raw-count probe is
`_OtPaintInitHuntDialogAlt31_004155b0_20260604_BarrierFieldCall`
at `74 / 241` in
`a\paint_init_hunt_20260604_worker\min3`, but it is blocked by real
instruction ordering, zero-register choice, branch displacement, and
store-source differences. Do not promote or mask it.
