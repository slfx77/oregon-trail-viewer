# OtDispatchTrailScenePhaseCallbacks WIP Notes - 2026-06-03

Target: `OtDispatchTrailScenePhaseCallbacks`, Oregon32.exe RVA
`0x00019200`, size `0x77`.

Write scope used in this pass:

- `src/otwin/_recovery/trail/trail_scene_phase_dispatch_20260603_wip.cpp`
- `docs/recovery/trail/trail_scene_phase_dispatch_2026_06_03_notes.md`

No manifest, backlog, exact, generated, or shared product TU edits were made.

## Baseline

Existing manifest row:

- Candidate symbol: `_OtDispatchTrailScenePhaseCallbacks_00419200_RealCpp`
- Existing mask ranges: `17-20 27-30 57-60 66-69`
- Prior hard blocker: the `0x4f-0x5a` instruction schedule drift where VC4
  hoists `mov edi,1` before the dispatch-flag store.

The 2026-06-02 notes and current object disassembly still match that baseline:

```asm
; original
8B 4D 00              mov ecx,dword ptr [ebp+0]
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]

; readable plateau
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

## New Probes

Added default-disabled probes behind
`OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES`.

Probe groups:

- `Alt99`-`Alt105`: isolated baseline, inline flag-clear helpers, selected
  callback folded into the flag-clear expression, and small local value
  dependency forms.
- `Alt106`: `#pragma optimize("g", off)` around the baseline body.
- `Alt107`: raw-slot selected-callback reload after the gate, retaining a
  one-argument fast virtual dispatch call.
- `Alt108`-`Alt109`: empty inline-asm scheduling barriers around the flag
  clear.
- `Alt110`-`Alt119`: pointer, volatile, address-equality, and selected-callback
  dependency forms.
- `Alt120`-`Alt124`: raw-slot and class-slot forms that consume the selected
  callback in the clear expression but dispatch through the slot expression.
- `Alt125`-`Alt128`: no-selected-source variants under speed/size pragmas.

## Build And Scan

Direct one-TU probe compile:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1 `
  /Foartifacts\otmatch\agent-scene-phase-20260603\trail_scene_phase_dispatch_20260603_wip.quick.obj `
  src\otwin\_recovery\trail\trail_scene_phase_dispatch_20260603_wip.cpp
```

The full build initially hit the current dirty-tree path-length limit at link
time. A temporary `subst O:` mapping shortened object paths without changing
the output location:

```powershell
cmd /c subst O: "C:\Users\mmc99\source\repos\OTWINRe"
powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-scene-phase-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1
```

Build output:

- `artifacts/otmatch/agent-scene-phase-20260603/otwin-match-candidates.dll`
- `artifacts/otmatch/agent-scene-phase-20260603/otwin-match-candidates.map`

Filtered scan:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories artifacts\otmatch\agent-scene-phase-20260603 `
  -OutputCsv artifacts\otmatch\agent-scene-phase-20260603\trail-dispatch-20260603-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260603' `
  -MaxDiff 140
```

Scan summary:

- Raw-lowest candidate:
  `_OtDispatchTrailScenePhaseCallbacksAlt107_00419200_RealCpp`, `25/119`,
  offsets `0x11-0x14 0x1b-0x1e 0x39-0x3c 0x42-0x45 0x4c-0x54`.
- Readable plateau candidates:
  `Alt99`, `Alt100`, `Alt101`, `Alt103`, `Alt104`, `Alt105`, `Alt110`,
  `Alt111`, `Alt113`, `Alt114`, `Alt115`, `Alt116`, `Alt118`, `Alt119`,
  `Alt123`, all `28/119`, offsets
  `0x11-0x14 0x1b-0x1e 0x39-0x3c 0x42-0x45 0x4f-0x5a`.
- Store-first/late-load plateau:
  `Alt120`, `Alt121`, `Alt122`, `Alt127`, `Alt128`, all `29/119`, with
  the hard block starting at `0x4c`.
- The conditional/address and pragma/asm barrier forms regressed in size or
  whole-function allocation.

## Best Raw Candidate

`diff-symbol-bytes.ps1` for
`_OtDispatchTrailScenePhaseCallbacksAlt107_00419200_RealCpp`:

```text
Original RVA:  0x00019200
Candidate RVA: 0x0006359b
Size:          119 bytes
Differences:   25 / 119
All diff offsets:
0x11 0x12 0x13 0x14 0x1b 0x1c 0x1d 0x1e
0x39 0x3a 0x3b 0x3c 0x42 0x43 0x44 0x45
0x4c 0x4d 0x4e 0x4f 0x50 0x51 0x52 0x53 0x54
```

Its dispatch block is:

```asm
; original
8B 4D 00              mov ecx,dword ptr [ebp+0]
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]

; Alt107
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

The lower raw count is not a promotion signal. The `0x4c-0x54` region contains
an opcode/order swap, not just relocation bytes.

## Mask Legality

Legal existing/proposed operand masks are unchanged:

- `0x11-0x14`: owner-window global store operand.
- `0x1b-0x1e`: callback-array global displacement.
- `0x39-0x3c`: direct call displacement for the gate dependency.
- `0x42-0x45`: runtime-state global load operand.

The dispatch-flag store operand would become maskable only if the instruction
schedule closed to the original offset. None of the 2026-06-03 candidates
reached that state. Do not mask `0x4c-0x54` for `Alt107`, and do not mask
`0x4f-0x5a` for the readable plateau candidates.

## Result

Best raw symbol:
`_OtDispatchTrailScenePhaseCallbacksAlt107_00419200_RealCpp`.

Best readable plateau remains equivalent to the manifest source; `Alt100` is
a representative `28/119` symbol in the 2026-06-03 probe object.

Promotable: no.

Exact non-maskable blocker:

- `Alt107`: the dispatch flag store is scheduled before
  `mov ecx,dword ptr [ebp+0]`; hard nonmaskable block `0x4c-0x54`.
- Readable plateau: `mov edi,1` is still hoisted before the dispatch-flag
  store; hard nonmaskable block `0x4f-0x5a`.
