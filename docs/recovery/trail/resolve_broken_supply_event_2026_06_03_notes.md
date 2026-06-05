# OtResolveBrokenSupplyEvent_00017190 WIP Notes

Target: `OtResolveBrokenSupplyEvent_00017190`

- PE/RVA/size: `Oregon32.exe`, VA `0x00417190`, RVA `0x00017190`, size `0x133`.
- Manifest symbol at start of this pass: `_OtResolveBrokenSupplyEvent_00017190_Wip`.
- Existing isolated WIP before this pass: `_OtResolveBrokenSupplyEvent_00017190_20260602_Wip`, gated by `OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260602_WIP`.
- New owned source: `src/otwin/_recovery/trail/resolve_broken_supply_event_20260603_wip.cpp`.
- New gate: `OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP`, default `0`.

## Build And Diff

Default dirty-tree baseline build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rbs0 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Baseline manifest-symbol diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00017190 -Size 0x133 `
  -CandidatePath a\rbs0\otwin-match-candidates.dll `
  -CandidateMapPath a\rbs0\otwin-match-candidates.map `
  -CandidateSymbol _OtResolveBrokenSupplyEvent_00017190_Wip `
  -DumpHex
```

Current dirty-tree manifest symbol measured `292/307` raw differences and
resolved to candidate RVA `0x00065a40` from
`src_otwin__recovery_trail_trail_state_scaffold_semantics_wip.obj`.

Prior isolated WIP build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rbs_old `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260602_WIP=1
```

`_OtResolveBrokenSupplyEvent_00017190_20260602_Wip` measured `98/307`, candidate
RVA `0x0005eeb0`.

New probe builds:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rbs1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP=1
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rbs2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP=1
```

Results:

- `_OtResolveBrokenSupplyEvent_00017190_20260603_A_Wip`: `98/307`, candidate RVA `0x0005eeb0` in retained artifact `a\rbs1`; best new WIP.
- `_OtResolveBrokenSupplyEvent_00017190_20260603_B_Wip`: `103/307`, candidate RVA `0x0005eff0` in `a\rbs1`.
- `_OtResolveBrokenSupplyEvent_00017190_20260603_C_Wip`: `103/307`, candidate RVA `0x0005f130` in `a\rbs1`.
- `_OtResolveBrokenSupplyEvent_00017190_20260603_D_Wip`: `111/307`, candidate RVA `0x0005f270` in `a\rbs2`.
- `_OtResolveBrokenSupplyEvent_00017190_20260603_E_Wip`: `111/307`, candidate RVA `0x0005f3b0` in `a\rbs2`.

Continuation from committed baseline `e41933e` used verified artifact
`a\current158b` for the manifest symbol:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00017190 -Size 0x133 `
  -CandidatePath a\current158b\otwin-match-candidates.dll `
  -CandidateMapPath a\current158b\otwin-match-candidates.map `
  -CandidateSymbol _OtResolveBrokenSupplyEvent_00017190_Wip
```

`_OtResolveBrokenSupplyEvent_00017190_Wip` measured `292/307`, candidate RVA
`0x00067260`.

Added isolated 20260603 variants `F` through `O` in
`src/otwin/_recovery/trail/resolve_broken_supply_event_20260603_wip.cpp`. They
remain behind `OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP`, whose
default is `0`.

Enabled full builds:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rbs3 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP=1
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rbs4_gx `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags @('/DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP=1','/GX')
```

Both enabled builds compiled the WIP object but failed final link with
`LINK : fatal error LNK1141: failure during build of exports file`; no linked
DLL or map was produced in `a\rbs3` or `a\rbs4_gx`, so no linked raw diff counts
were measured for `F` through `O`.

Object-level probe artifacts:

- `a\rbs_obj1` through `a\rbs_obj4`: direct VC4 `/O1` object compiles of the
  owned WIP file with the 20260603 gate enabled.
- `a\rbs_flag_default`, `a\rbs_flag_d2norecy`, `a\rbs_flag_d2norisc`,
  `a\rbs_flag_d2noimmreg`, `a\rbs_flag_d2nosched`, `a\rbs_flag_d2sched1`,
  `a\rbs_flag_d2cost0`, and `a\rbs_flag_d2cost1`: backend flag sweep objects.
- `a\rbs_disabled_check`: direct VC4 `/O1` object compile with the gate omitted.
  `dumpbin /SYMBOLS` found no `OtResolveBrokenSupplyEvent_00017190_20260603`
  symbols, confirming the added variants are default-disabled.

Object-level findings for `F` through `O`:

- `F`, `G`, `H`, `J`, `K`, `L`, `M`, `N`, and `O` retain `0x133` text-section
  size and 16 relocations, but still allocate the dialog pointer through the
  `EBP` shape and keep repair probability in `BX` (`xor bx,bx`,
  `mov bx,0x32`, `movsx ecx,bx`) instead of the original `BP` sequence.
- `I` switches repair probability to 32-bit `EBX`, shortens the section to
  `0x131`, and is off-size.
- `K` is Ghidra-literal at the supply branch but changes the no-spare/spare
  branch order around the post-random result path, so it is structurally worse
  despite the `0x133` section size.
- `F` and `O` typed the event pointer; `G`, `J`, `L`, and `M` tried
  first-parameter/register and integer-address shapes; `H` split crossing type;
  `N` reordered register locals to target message/result/event allocation. None
  moved the dialog pointer into original `EBX` or moved repair probability to
  original `BP`.
- Backend flags `/d2norecy`, `/d2norisc`, `/d2noimmreg`, `/d2nosched`,
  `/d2sched1`, `/d2cost0`, and `/d2cost1` did not produce the original
  `mov ebx,[esp+0Ch]` prologue. `/d2sched1` only moved the initial
  `mov edi,3` earlier.

The best linked readable candidate remains
`_OtResolveBrokenSupplyEvent_00017190_20260603_A_Wip` at `98/307`. No
byte-identical or mask-only-valid close was found in this continuation.

Best raw diff offsets for `_OtResolveBrokenSupplyEvent_00017190_20260603_A_Wip`:

```text
0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0xe, 0x10, 0x11, 0x12,
0x13, 0x1a, 0x1b, 0x1c, 0x1d, 0x1f, 0x20, 0x26, 0x27,
0x28, 0x29, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x3d,
0x46, 0x49, 0x4a, 0x4b, 0x4c, 0x51, 0x52, 0x53, 0x54,
0x61, 0x62, 0x63, 0x64, 0x67, 0x6b, 0x6c, 0x6d, 0x6e,
0x75, 0x76, 0x77, 0x78, 0x7c, 0x7d, 0x7e, 0x7f, 0x80,
0x81, 0x83, 0x84, 0x85, 0x86, 0x88, 0x89, 0x8a, 0x8b,
0x9a, 0xa4, 0xaa, 0xab, 0xac, 0xb0, 0xe5, 0xe6, 0xe7,
0xe8, 0xef, 0xf0, 0xf1, 0xf2, 0xf4, 0xf5, 0xfa, 0xfb,
0xfc, 0xfd, 0xff, 0x100, 0x10f, 0x110, 0x111, 0x112,
0x11a, 0x11b, 0x11c, 0x11d, 0x127, 0x128, 0x129, 0x12a
```

## Non-Maskable Blockers

The best new WIP remains structurally close but is not promotable. The remaining
important drift is instruction/register shape, not just relocatable operands:

- Prologue/register setup differs. Original saves `EBX`/`ESI`, loads the dialog
  pointer into `EBX` from `[esp+0x0c]`, then saves `EDI`/`EBP`. Best WIP saves
  all four nonvolatile registers first and loads the dialog pointer into `EBP`
  from `[esp+0x14]`.
- Dialog-relative message-count accesses use `EBP` in the WIP where original
  uses `EBX`: `lea esi,[ebx+6]` versus `lea esi,[ebp+6]`.
- Repair probability stays in `BX` in the WIP, but original uses `BP`: `xor
  bp,bp`, `mov bp,0x32`, `mov bp,0x4b`, and `movsx ecx,bp`.
- The delay-call setup order remains different around original offsets
  `0x7c-0x81`: original emits `push 1; mov ecx,ebx; xor edi,edi`, while the
  WIP emits `xor edi,edi; push 1; mov ecx,ebp`.

These byte groups cannot be legally masked. Masking is still only appropriate
for address/import/direct-call operands after the instruction stream and
register choices match.

## Legal Mask Candidates If Register Closure Is Found

No masks were applied. If a future source shape fixes the non-maskable register
and schedule drift, these raw offset ranges are address/import/direct-call
operands in the current best WIP and would be legal mask candidates:

`0x10-0x13`, `0x1a-0x1d`, `0x1f-0x22`, `0x26-0x29`,
`0x2e-0x31`, `0x33-0x36`, `0x49-0x4c`, `0x51-0x54`,
`0x61-0x64`, `0x6b-0x6e`, `0x75-0x78`, `0x83-0x86`,
`0x88-0x8b`, `0xaa-0xad`, `0xe5-0xe8`, `0xef-0xf2`,
`0xf4-0xf7`, `0xfa-0xfd`, `0xff-0x102`, `0x10f-0x112`,
`0x11a-0x11d`, `0x127-0x12a`.

Justification: these ranges are `rel32` direct-call operands or absolute
global/IAT operands in otherwise corresponding call/global instructions. They
do not cover opcode, register, stack displacement, branch condition, or
instruction-order mismatches.

## 2026-06-04 Continuation

Scope note: concurrent dirty work was present in sibling trail WIP files during
this pass. Those files were not edited. Builds below used the short `O:\` repo
path because the longer workspace/output path can trip VC4/linker path limits.

Default-disabled verification after adding the 20260604 probe block:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\bs4f `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

- Artifact: `O:\a\bs4f`.
- `otwin-match-candidates.map` contains no
  `OtResolveBrokenSupplyEvent_00017190_20260604` symbols.
- The manifest WIP symbol still measures `292/307`:
  `_OtResolveBrokenSupplyEvent_00017190_Wip`, candidate RVA `0x00066e80`.
- A full manifest summary on this dirty tree reported `155/856` failures. This
  pass did not investigate those global failures because they include concurrent
  sibling WIP work outside the owned lane.

Existing 20260603 gate was remeasured from a linked short-path artifact:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\brokensupply_codex_20260604_gate03 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP=1
```

Results in `O:\a\brokensupply_codex_20260604_gate03`:

- `A`: `98/307`, RVA `0x0005fe70`.
- `B`: `103/307`, RVA `0x0005ffb0`.
- `C`: `103/307`, RVA `0x000600f0`.
- `D`: `111/307`, RVA `0x00060230`.
- `E`: `111/307`, RVA `0x00060370`.
- `F`: `111/307`, RVA `0x000604b0`.
- `G`: `98/307`, RVA `0x000605f0`.
- `H`: `98/307`, RVA `0x00060730`.
- `I`: `241/307`, RVA `0x00060870`.
- `J`: `103/307`, RVA `0x000609b0`.
- `K`: `132/307`, RVA `0x00060af0`.
- `L`: `103/307`, RVA `0x00060c30`.
- `M`: `103/307`, RVA `0x00060d70`.
- `N`: `98/307`, RVA `0x00060eb0`.
- `O`: `103/307`, RVA `0x00060ff0`.

Added gated 20260604 probes `P` through `X` in
`src/otwin/_recovery/trail/resolve_broken_supply_event_20260603_wip.cpp`.
They are gated by `OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260604_WIP`,
default `0`. The probes covered unsigned repair-probability pressure,
register-parameter pressure, non-register dialog-address pressure, explicit
supply-count lifetime, inverted choice branches, direct `int` dialog use,
`char*` dialog-byte use, and a delay-call argument side-effect schedule probe.

Enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\bs4q `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260604_WIP=1
```

Results in `O:\a\bs4q`:

- `_OtResolveBrokenSupplyEvent_00017190_20260604_P_Wip`: `98/307`,
  candidate RVA `0x0005fe70`.
- `_OtResolveBrokenSupplyEvent_00017190_20260604_Q_Wip`: `98/307`,
  candidate RVA `0x0005ffb0`.
- `_OtResolveBrokenSupplyEvent_00017190_20260604_R_Wip`: `98/307`,
  candidate RVA `0x000600f0`.
- `_OtResolveBrokenSupplyEvent_00017190_20260604_S_Wip`: `297/307`,
  candidate RVA `0x00060230`.
- `_OtResolveBrokenSupplyEvent_00017190_20260604_T_Wip`: `280/307`,
  candidate RVA `0x00060370`.
- `_OtResolveBrokenSupplyEvent_00017190_20260604_U_Wip`: `111/307`,
  candidate RVA `0x000604b0`.
- `_OtResolveBrokenSupplyEvent_00017190_20260604_V_Wip`: `103/307`,
  candidate RVA `0x000605f0`.
- `_OtResolveBrokenSupplyEvent_00017190_20260604_W_Wip`: `103/307`,
  candidate RVA `0x00060730`.
- `_OtResolveBrokenSupplyEvent_00017190_20260604_X_Wip`: `98/307`,
  candidate RVA `0x00060870`.

The best 20260604 probes tie the previous `98/307` best but do not improve the
blocking register allocation. `P`, `Q`, `R`, and `X` all retain:

```text
mov ebp,dword ptr [esp+14h]
mov ecx,ebp
lea esi,dword ptr [ebp+6]
xor bx,bx
xor edi,edi
push 1
mov ecx,ebp
mov bx,32h
mov bx,4Bh
movsx ecx,bx
```

The original still requires:

```text
mov ebx,dword ptr [esp+0Ch]
mov ecx,ebx
lea esi,dword ptr [ebx+6]
xor bp,bp
push 1
mov ecx,ebx
xor edi,edi
mov bp,32h
mov bp,4Bh
movsx ecx,bp
```

Best 20260604 raw diff offsets are unchanged from the prior best:

```text
0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0xe, 0x10, 0x11, 0x12,
0x13, 0x1a, 0x1b, 0x1c, 0x1d, 0x1f, 0x20, 0x26, 0x27,
0x28, 0x29, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x3d,
0x46, 0x49, 0x4a, 0x4b, 0x4c, 0x51, 0x52, 0x53, 0x54,
0x61, 0x62, 0x63, 0x64, 0x67, 0x6b, 0x6c, 0x6d, 0x6e,
0x75, 0x76, 0x77, 0x78, 0x7c, 0x7d, 0x7e, 0x7f, 0x80,
0x81, 0x83, 0x84, 0x85, 0x86, 0x88, 0x89, 0x8a, 0x8b,
0x9a, 0xa4, 0xaa, 0xab, 0xac, 0xb0, 0xe5, 0xe6, 0xe7,
0xe8, 0xef, 0xf0, 0xf1, 0xf2, 0xf4, 0xf5, 0xfa, 0xfb,
0xfc, 0xfd, 0xff, 0x100, 0x10f, 0x110, 0x111, 0x112,
0x11a, 0x11b, 0x11c, 0x11d, 0x127, 0x128, 0x129, 0x12a
```

Using the legal mask ranges already listed above, the best `98/307` diff splits
into `79` address/call-operand bytes and `19` non-maskable instruction bytes.
The non-maskable offsets are:

```text
0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0xe, 0x3d, 0x46, 0x67,
0x7c, 0x7d, 0x7e, 0x7f, 0x80, 0x81, 0x9a, 0xa4, 0xb0
```

No byte-identical or legal-mask-only candidate was found. The best readable
candidate remains the prior `98/307` shape, now tied by
`_OtResolveBrokenSupplyEvent_00017190_20260604_P_Wip`,
`Q`, `R`, and `X` in `O:\a\bs4q`. The blocker is still VC4 choosing `EBP` for
the dialog pointer and `BX` for repair probability, plus the delay-call setup
order `xor edi; push 1; mov ecx,ebp` instead of
`push 1; mov ecx,ebx; xor edi`.

## 2026-06-04 Agent2 Continuation

Scope stayed limited to this notes file plus temporary edits in:

- `src/otwin/_recovery/trail/resolve_broken_supply_event_20260603_wip.cpp`

The temporary source probes were removed before final verification because none
beat or tied the retained readable floor. No manifest, backlog, exact scaffold,
generated file, product source, or sibling WIP lane was edited.

Build path note:

- `O:\` was available.
- The requested long scratch shape was tried first:
  `a\resolve_broken_supply_20260604_agent2\baseline_04`.
- That build compiled but failed at link with
  `The filename or extension is too long`, so the remaining builds used the
  shorter unique scratch root `a\rbs604a2`.

Fresh 20260604 retained-probe verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rbs604a2\fin04 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260604_WIP=1
```

Final enabled results from `a\rbs604a2\fin04`:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_P_Wip` | `0x00060190` | `98/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_Q_Wip` | `0x000602d0` | `98/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_R_Wip` | `0x00060410` | `97/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_S_Wip` | `0x00060550` | `297/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_T_Wip` | `0x00060690` | `280/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_U_Wip` | `0x000607d0` | `111/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_V_Wip` | `0x00060910` | `102/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_W_Wip` | `0x00060a50` | `103/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_X_Wip` | `0x00060b90` | `98/307` |

Best measured symbol:

```text
_OtResolveBrokenSupplyEvent_00017190_20260604_R_Wip
artifact: a\rbs604a2\fin04\otwin-match-candidates.dll
candidate RVA: 0x00060410
raw residual: 97/307
```

The one-byte improvement versus the earlier `98/307` note is not a new source
shape. It is a direct-call displacement coincidence: offset `0xaa`, previously
inside the legal `0xaa-0xad` call-operand range, happened to match in this
layout. The hard instruction/register bytes are unchanged.

Best raw diff offsets:

```text
0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0xe, 0x10, 0x11, 0x12,
0x13, 0x1a, 0x1b, 0x1c, 0x1d, 0x1f, 0x20, 0x26, 0x27,
0x28, 0x29, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x3d,
0x46, 0x49, 0x4a, 0x4b, 0x4c, 0x51, 0x52, 0x53, 0x54,
0x61, 0x62, 0x63, 0x64, 0x67, 0x6b, 0x6c, 0x6d, 0x6e,
0x75, 0x76, 0x77, 0x78, 0x7c, 0x7d, 0x7e, 0x7f, 0x80,
0x81, 0x83, 0x84, 0x85, 0x86, 0x88, 0x89, 0x8a, 0x8b,
0x9a, 0xa4, 0xab, 0xac, 0xb0, 0xe5, 0xe6, 0xe7, 0xe8,
0xef, 0xf0, 0xf1, 0xf2, 0xf4, 0xf5, 0xfa, 0xfb, 0xfc,
0xfd, 0xff, 0x100, 0x10f, 0x110, 0x111, 0x112, 0x11a,
0x11b, 0x11c, 0x11d, 0x127, 0x128, 0x129, 0x12a
```

Using the legal mask ranges already listed above, the best `97/307` diff
splits into `78` address/call-operand bytes and `19` non-maskable instruction
bytes. The non-maskable offsets remain:

```text
0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0xe, 0x3d, 0x46, 0x67,
0x7c, 0x7d, 0x7e, 0x7f, 0x80, 0x81, 0x9a, 0xa4, 0xb0
```

All residual bytes are therefore not legal masks. The legal mask ranges remain
only the prior relocation, IAT, global-address, and direct-call operand ranges:

```text
0x10-0x13, 0x1a-0x1d, 0x1f-0x22, 0x26-0x29,
0x2e-0x31, 0x33-0x36, 0x49-0x4c, 0x51-0x54,
0x61-0x64, 0x6b-0x6e, 0x75-0x78, 0x83-0x86,
0x88-0x8b, 0xaa-0xad, 0xe5-0xe8, 0xef-0xf2,
0xf4-0xf7, 0xfa-0xfd, 0xff-0x102, 0x10f-0x112,
0x11a-0x11d, 0x127-0x12a
```

Representative hard-miss disassembly is unchanged:

```text
candidate: mov ebp,dword ptr [esp+14h]
target:    mov ebx,dword ptr [esp+0Ch]

candidate: lea esi,dword ptr [ebp+6]
target:    lea esi,dword ptr [ebx+6]

candidate: xor bx,bx / mov bx,32h / mov bx,4Bh / movsx ecx,bx
target:    xor bp,bp / mov bp,32h / mov bp,4Bh / movsx ecx,bp

candidate: xor edi,edi; push 1; mov ecx,ebp
target:    push 1; mov ecx,ebx; xor edi,edi
```

Temporary source probes tried and removed:

| Probe | Artifact | Raw residual | Result |
| --- | --- | ---: | --- |
| `Y` | `a\rbs604a2\p1` | `298/307` | Union slot intended to share dialog pointer and returned supply count destroyed the useful layout. |
| `Z` | `a\rbs604a2\p1` | `190/307` | Single `int` dialog/supply slot regressed the tail and return shape. |
| `AA` | `a\rbs604a2\p1` | `298/307` | Union slot plus `#pragma optimize("a", on)` stayed a near-total miss. |
| `AB` | `a\rbs604a2\p1` | `170/307` | R-style body under `#pragma optimize("a", on)` regressed the middle/tail. |

Backend flag spike:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rbs604a2\d2nr -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260604_WIP=1','/d2norecy') }"
```

`/d2norecy` regressed `_OtResolveBrokenSupplyEvent_00017190_20260604_R_Wip` to
`253/307`, so no backend-flag candidate was retained.

Default-disabled guardrail:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rbs604a2\def -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017190 -Size 0x133 -CandidatePath a\rbs604a2\def\otwin-match-candidates.dll -CandidateMapPath a\rbs604a2\def\otwin-match-candidates.map -CandidateSymbol _OtResolveBrokenSupplyEvent_00017190_Wip
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\rbs604a2\def\otwin-match-candidates.dll -CandidateMapPath a\rbs604a2\def\otwin-match-candidates.map -CandidateLcmtPath a\rbs604a2\def\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\rbs604a2\def\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\rbs604a2\def\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\rbs604a2\def\otwin-match-candidates-dllcrt.map -SummaryOnly -AllowMismatches
```

- Default-disabled map contains no `OtResolveBrokenSupplyEvent_00017190_20260602`,
  `20260603`, or `20260604` guarded probe symbols.
- Manifest row symbol `_OtResolveBrokenSupplyEvent_00017190_Wip` remains
  `292/307` raw residual at candidate RVA `0x000671a0`.
- Full manifest summary in the shared WIP tree: `Function match failures:
  153/856`, including `OtResolveBrokenSupplyEvent_00017190`.

Conclusion:

No byte-identical or mask-only-valid semantic body was found. The best measured
readable candidate remains the existing
`_OtResolveBrokenSupplyEvent_00017190_20260604_R_Wip` at `97/307` raw residual,
but the one-byte movement is mask-eligible displacement noise. The next blocker
is still the coupled VC4 allocator/scheduler choice: source forms that preserve
the original branch/call structure keep the dialog pointer in `EBP`, repair
probability in `BX`, and delay-call setup as `xor edi; push 1; mov ecx,ebp`
instead of the original `EBX`/`BP` split and `push; mov; xor` schedule.

## 2026-06-04 Worker Continuation

Scope stayed limited to:

- `src/otwin/_recovery/trail/resolve_broken_supply_event_20260603_wip.cpp`
- `docs/recovery/trail/resolve_broken_supply_event_2026_06_03_notes.md`
- `a\resolve_broken_supply_20260604_worker\...`

The direct build into the requested long scratch path:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\resolve_broken_supply_20260604_worker\b0 -DefaultOptimization /Od -SemanticOptimization /O1
```

failed at link with `The filename or extension is too long`. To keep writes
inside the requested scratch root while shortening paths seen by VC4, this pass
used `T:` mapped to `O:\a\resolve_broken_supply_20260604_worker`, then created a
scratch-only mini repo view at `T:\r` with junctions to `src`, `tools`, and
`Sample`. Artifact directories below therefore physically live under:

`O:\a\resolve_broken_supply_20260604_worker\r\...`

Default-disabled baseline from `T:\r\o0`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory o0 -DefaultOptimization /Od -SemanticOptimization /O1
```

- `_OtResolveBrokenSupplyEvent_00017190_Wip`: `292/307`, candidate RVA
  `0x000674b0`.
- Map contained no `OtResolveBrokenSupplyEvent_00017190_20260602`,
  `20260603`, or `20260604` guarded probe symbols.
- Shared dirty-tree full summary: `151/856` failures.

Existing retained 20260604 probes were rebuilt from `T:\r\o4base`:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_P_Wip` | `0x000604a0` | `98/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_Q_Wip` | `0x000605e0` | `98/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_R_Wip` | `0x00060720` | `98/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_S_Wip` | `0x00060860` | `297/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_T_Wip` | `0x000609a0` | `280/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_U_Wip` | `0x00060ae0` | `111/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_V_Wip` | `0x00060c20` | `103/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_W_Wip` | `0x00060d60` | `103/307` |
| `_OtResolveBrokenSupplyEvent_00017190_20260604_X_Wip` | `0x00060ea0` | `98/307` |

New transient probes:

| Probe | Artifact | Raw residual | Result |
| --- | --- | ---: | --- |
| `AC` | `T:\r\o4ac` | `301/307` | Volatile probability forced memory traffic and destroyed the useful layout. |
| `AD` | `T:\r\o4ac` | `103/307` | Typed event pointer plus non-register probability did not move dialog out of `EBP`. |
| `AE` | `T:\r\o4ac` | `98/307` | Split crossing-type lifetime tied the old floor only. |
| `AG` | `T:\r\o4ag` | `98/307` | AF-style schedule with typed event pointer still used `EBP` for dialog. |
| `AH` | `T:\r\o4ag` | `98/307` | AF-style schedule with `int` parameter still used `EBP` for dialog. |
| `AI` | `T:\r\o4ag` | `93/307` | Tied AF in that layout; no register improvement over AF. |
| `AJ` | `T:\r\o4ag` | `107/307` | `char*` event-byte form regressed. |

Only `AF` was retained in the WIP TU. Its source moves `result_text_id = 0`
after the one-day delay call. That local is not visible to the callee, so the
ordinary behavior is unchanged, but promotion would need this sequencing caveat
called out.

Final retained enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory o4final -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260604_WIP=1
```

Final retained candidate:

```text
symbol: _OtResolveBrokenSupplyEvent_00017190_20260604_AF_Wip
artifact DLL: O:\a\resolve_broken_supply_20260604_worker\r\o4final\otwin-match-candidates.dll
artifact map: O:\a\resolve_broken_supply_20260604_worker\r\o4final\otwin-match-candidates.map
artifact object: O:\a\resolve_broken_supply_20260604_worker\r\o4final\src_otwin__recovery_trail_resolve_broken_supply_event_20260603_wip.obj
candidate RVA: 0x00061720
raw residual: 93/307
```

`AF` fixes the delay-call setup schedule from the prior candidate's:

```text
xor edi,edi; push 1; mov ecx,ebp
```

to:

```text
push 1; mov ecx,ebp; xor edi,edi
```

The original still has `mov ecx,ebx`, so the remaining delay-site hard byte is
only the `EBP` versus `EBX` ModRM byte.

Final `AF` raw diff offsets:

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

Using the existing legal mask ranges, final `AF` splits into `79`
address/call-operand bytes and `14` non-maskable instruction bytes. The
non-maskable offsets are:

```text
0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0xe, 0x3d, 0x46, 0x67,
0x7f, 0x9a, 0xa4, 0xb0
```

Decimal non-maskable offsets:

```text
2, 3, 4, 5, 6, 7, 14, 61, 70, 103, 127, 154, 164, 176
```

Legal mask-candidate ranges, in decimal, remain operand-only ranges:

```text
16-19, 26-29, 31-34, 38-41, 46-49, 51-54, 73-76,
81-84, 97-100, 107-110, 117-120, 131-134, 136-139,
170-173, 229-232, 239-242, 244-247, 250-253, 255-258,
271-274, 282-285, 295-298
```

These are still not sufficient for promotion because the remaining hard bytes
are instruction/register shape:

```text
candidate: mov ebp,dword ptr [esp+14h]
target:    mov ebx,dword ptr [esp+0Ch]

candidate: lea esi,dword ptr [ebp+6]
target:    lea esi,dword ptr [ebx+6]

candidate: xor bx,bx / mov bx,32h / mov bx,4Bh / movsx ecx,bx
target:    xor bp,bp / mov bp,32h / mov bp,4Bh / movsx ecx,bp

candidate: push 1; mov ecx,ebp; xor edi,edi
target:    push 1; mov ecx,ebx; xor edi,edi
```

Final default-disabled guardrail:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory o4def -DefaultOptimization /Od -SemanticOptimization /O1
```

- Default-disabled map contains no `OtResolveBrokenSupplyEvent_00017190_20260604_A`
  probe symbols.
- Manifest row symbol `_OtResolveBrokenSupplyEvent_00017190_Wip` remains
  `292/307`, candidate RVA `0x00067cc0`.
- Shared dirty-tree full summary: `153/856` failures, including
  `OtResolveBrokenSupplyEvent_00017190`.

Conclusion:

No byte-identical or legal-mask-only candidate was found. The retained
`_OtResolveBrokenSupplyEvent_00017190_20260604_AF_Wip` improves the readable
source floor from the prior hard residual count of `19` to `14` by matching the
delay-call schedule, but it is still blocked by VC4 assigning the dialog pointer
to `EBP` and repair probability to `BX` instead of the original `EBX`/`BP`
split.
