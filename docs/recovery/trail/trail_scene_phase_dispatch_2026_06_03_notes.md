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

## 2026-06-04 Worker Store-Result Probe Pass

Added retained probes `Alt195`-`Alt204` behind the existing default-disabled
`OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES` gate plus a new
default-disabled focused gate,
`OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260604_WORKER_PROBES`.

Probe intent:

- `Alt195`/`Alt196`: set `any_dispatched` from
  `(dispatch_flag = 0) + 1`, typed and raw-slot forms.
- `Alt197`/`Alt198`: set `any_dispatched` from
  `(dispatch_flag = 0) == 0`, typed and raw-slot forms.
- `Alt199`/`Alt200`: ternary result from the flag-store expression, typed and
  raw-slot forms.
- `Alt201`/`Alt202`: assign `any_dispatched` from the flag-store expression
  then increment it, typed and raw-slot forms.
- `Alt203`/`Alt204`: volatile flag-store expression plus one, typed and
  raw-slot forms.

The extra worker gate keeps normal `20260603_PROBES=1` builds at the previous
retained-probe set. Enable both macros to reproduce this batch.

Short scratch-root setup used for the full probe build:

```powershell
cmd /c subst S: O:\a\scene_phase_20260604_worker
New-Item -ItemType Junction -Path S:\src -Target O:\src
New-Item -ItemType Junction -Path S:\tools -Target O:\tools
```

Quick compile checks:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1 `
  /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260604_WORKER_PROBES=1 `
  /Foa\scene_phase_20260604_worker\quick\trail_scene_phase_dispatch_20260603_wip.quick.obj `
  src\otwin\_recovery\trail\trail_scene_phase_dispatch_20260603_wip.cpp

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1 `
  /Foa\scene_phase_20260604_worker\quick\trail_scene_phase_dispatch_20260603_wip.mainonly.obj `
  src\otwin\_recovery\trail\trail_scene_phase_dispatch_20260603_wip.cpp

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /Foa\scene_phase_20260604_worker\quick\trail_scene_phase_dispatch_20260603_wip.default.obj `
  src\otwin\_recovery\trail\trail_scene_phase_dispatch_20260603_wip.cpp
```

The default-disabled object remains tiny (`114` bytes), confirming these probes
do not affect normal candidate builds unless explicitly enabled.

Final full focused build:

```powershell
& S:\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory b5 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags @(
      '/DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1',
      '/DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260604_WORKER_PROBES=1')
```

Build output:

- `a/scene_phase_20260604_worker/b5/otwin-match-candidates.dll`
- `a/scene_phase_20260604_worker/b5/otwin-match-candidates.map`

Filtered scan:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories a\scene_phase_20260604_worker\b5 `
  -OutputCsv a\scene_phase_20260604_worker\b5\trail-dispatch-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260603' `
  -MaxDiff 140
```

New-probe results:

```text
Alt195  27/119  size 119
Alt196  23/119  size 119
Alt197  39/119  size 119
Alt198  24/119  size 119
Alt199  27/119  size 119
Alt200  24/119  size 119
Alt201  27/119  size 119
Alt202  24/119  size 119
Alt203  27/119  size 119
Alt204  37/119  size 119
```

`Alt196` is the lowest raw-count symbol in this build:
`_OtDispatchTrailScenePhaseCallbacksAlt196_00419200_RealCpp`, `23/119`,
offsets
`0x11-0x14 0x1b-0x1e 0x3a-0x3b 0x42-0x45 0x4c-0x54`.

The lower raw count is from legal operand-byte coincidences in this link: only
two gate-call rel32 bytes differ (`0x3a-0x3b`) even though the legal mask
concept remains the full `0x39-0x3c` operand. The hard block is unchanged.

Representative `Alt196` dispatch block:

```asm
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

This is not mask-valid: the flag store is scheduled before the selected
callback reload, so `0x4c-0x54` is instruction-order drift.

`Alt195`, `Alt199`, `Alt201`, and `Alt203` stayed on the readable typed
plateau at `27/119` in this link, with the same hard block as the manifest
candidate:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

This is also not mask-valid: `mov edi,1` is still hoisted before the
dispatch-flag store, so `0x4f-0x5a` remains instruction-order drift.

`Alt197` and `Alt204` changed register allocation/prologue bytes and are not
useful.

Final diff artifacts:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00019200 -Size 0x77 `
  -CandidatePath a\scene_phase_20260604_worker\b5\otwin-match-candidates.dll `
  -CandidateMapPath a\scene_phase_20260604_worker\b5\otwin-match-candidates.map `
  -CandidateSymbol _OtDispatchTrailScenePhaseCallbacksAlt196_00419200_RealCpp `
  -DumpHex

powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00019200 -Size 0x77 `
  -CandidatePath a\scene_phase_20260604_worker\b5\otwin-match-candidates.dll `
  -CandidateMapPath a\scene_phase_20260604_worker\b5\otwin-match-candidates.map `
  -CandidateSymbol _OtDispatchTrailScenePhaseCallbacksAlt196_00419200_RealCpp
```

Stored outputs:

- `a/scene_phase_20260604_worker/b5/Alt196.bytes.txt`
- `a/scene_phase_20260604_worker/b5/Alt196.disasm.txt`
- `a/scene_phase_20260604_worker/b5/Alt195.bytes.txt`
- `a/scene_phase_20260604_worker/b5/Alt195.disasm.txt`

Mask legality remains unchanged:

- Legal: `0x11-0x14`, owner-window global store operand.
- Legal: `0x1b-0x1e`, callback-array global displacement.
- Legal: `0x39-0x3c`, gate-dependency direct-call rel32.
- Legal: `0x42-0x45`, runtime-state global load operand.
- Not legal: `0x4c-0x54` for `Alt196`/raw-store-result family, because the
  dispatch-flag store is before the selected-callback reload.
- Not legal: `0x4f-0x5a` for `Alt195`/typed family, because `mov edi,1` is
  before the dispatch-flag store.

Promotable: no.

## 2026-06-04 Focused Store-Before-EDI Pass

Retained probes `Alt180`-`Alt189` behind the default-disabled
`OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES` gate in
`src/otwin/_recovery/trail/trail_scene_phase_dispatch_20260603_wip.cpp`.

Probe intent:

- `Alt180`/`Alt182`/`Alt184`: typed selected-callback reload with
  source-level result marking moved after the dispatch call or folded through
  call-containing comma/condition expressions.
- `Alt181`/`Alt183`/`Alt185`: raw global-index selected-callback reloads with
  the same after-dispatch/result-expression shapes.
- `Alt186`-`Alt188`: raw `*slot` selected-callback reloads with explicit
  fast-dispatch calls, testing whether using the slot value directly preserves
  the callback reload before the flag store.
- `Alt189`: typed slot plus explicit fast-dispatch call, with result marking
  after the dispatch call.

Quick one-TU compile:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1 `
  /Foa\tspd6\trail_scene_phase_dispatch_20260603_wip.quick.obj `
  src\otwin\_recovery\trail\trail_scene_phase_dispatch_20260603_wip.cpp
```

Focused full builds from `O:\`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\td5 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1

powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\td6 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1
```

Filtered scans:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories a\td5 `
  -OutputCsv a\td5\trail-dispatch-20260604-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260603' `
  -MaxDiff 140

powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories a\td6 `
  -OutputCsv a\td6\trail-dispatch-20260604-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260603' `
  -MaxDiff 140
```

New-probe results:

```text
Alt180  28/119  size 119
Alt181  25/119  size 119
Alt182  28/119  size 119
Alt183  25/119  size 119
Alt184  28/119  size 119
Alt185  25/119  size 119
Alt186  28/119  size 119
Alt187  28/119  size 119
Alt188  28/119  size 119
Alt189  28/119  size 119
```

`Alt181`, `Alt183`, and `Alt185` tie the existing raw-lowest family:

```text
Differences: 25 / 119
All diff offsets:
0x11 0x12 0x13 0x14 0x1b 0x1c 0x1d 0x1e
0x39 0x3a 0x3b 0x3c 0x42 0x43 0x44 0x45
0x4c 0x4d 0x4e 0x4f 0x50 0x51 0x52 0x53 0x54
```

Representative `Alt181` dispatch block:

```asm
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

This is not mask-valid: the whole dispatch-flag store is scheduled before the
selected-callback reload.

`Alt180`, `Alt182`, `Alt184`, and `Alt186`-`Alt189` all fold to the readable
plateau:

```text
Differences: 28 / 119
All diff offsets:
0x11 0x12 0x13 0x14 0x1b 0x1c 0x1d 0x1e
0x39 0x3a 0x3b 0x3c 0x42 0x43 0x44 0x45
0x4f 0x50 0x51 0x52 0x53 0x54 0x55 0x56 0x57 0x58 0x59 0x5a
```

Representative `Alt180` dispatch block:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

This also remains nonmaskable: `mov edi,1` is still hoisted before the
dispatch-flag store.

Final best residual remains unchanged. Best raw symbols include
`_OtDispatchTrailScenePhaseCallbacksAlt107_00419200_RealCpp`,
`_OtDispatchTrailScenePhaseCallbacksAlt181_00419200_RealCpp`,
`_OtDispatchTrailScenePhaseCallbacksAlt183_00419200_RealCpp`, and
`_OtDispatchTrailScenePhaseCallbacksAlt185_00419200_RealCpp`, all `25/119`.
The manifest candidate
`_OtDispatchTrailScenePhaseCallbacks_00419200_RealCpp` remains a readable
`28/119` plateau candidate.

Legal operand masks remain unchanged:

- `0x11-0x14`: owner-window global store operand.
- `0x1b-0x1e`: callback-array global displacement.
- `0x39-0x3c`: gate-dependency direct call displacement.
- `0x42-0x45`: runtime-state global load operand.

The dispatch-flag store operand would become a legal relocation mask only if a
candidate emitted the original local order at offsets `0x4c`-`0x5f`:
`mov ecx,[ebp+0]`, flag store, `mov edi,1`, vtable load/call. No retained
probe in this pass reached that order.

Promotable: no.

### 2026-06-04 Continuation Pass

Artifacts:

- `a/dispatch_20260604a`: first continuation source batch, normal `/O1`
  build/scan with `Alt160`-`Alt171`.
- `a/dispatch_20260604b`: final continuation source batch, normal `/O1`
  build/scan with `Alt160`-`Alt179`.
- `a/dispatch_20260604_d2nosched`, `a/dispatch_20260604_d2norecy`,
  `a/dispatch_20260604_d2sched1`: one-TU backend-flag diagnostic objects
  and disassembly.
- `a/dispatch_20260604_d2nosched_probes`: corrected full `/d2nosched`
  probe build/scan.

New retained default-disabled probes in
`trail_scene_phase_dispatch_20260603_wip.cpp`:

- `Alt160`/`Alt161`: speed-favoring pragma probes around the typed and raw
  selected-callback forms.
- `Alt162`/`Alt163`: inline helper to clear the dispatch flag.
- `Alt164`: inline helper to compute the dispatched result after the flag
  clear.
- `Alt165`: inline pass-through helper for the selected callback.
- `Alt166`/`Alt167`: `do { ... } while (0)` dispatch-block wrappers.
- `Alt168`/`Alt169`: comma-expression dispatch-object/argument variants.
- `Alt170`/`Alt171`: single-iteration `for (;;)` dispatch-block wrappers.
- `Alt172`/`Alt173`: self-equality result expression.
- `Alt174`/`Alt175`: selected-callback subtraction result expression.
- `Alt176`/`Alt177`: volatile dispatch-flag pointer plus selected-callback
  equality expression.
- `Alt178`/`Alt179`: selected-callback bitwise result expression. These
  forced real `or al,1` work and are retained only as a negative probe.

Normal `/O1` scan results:

```text
a/dispatch_20260604a:
Alt163  25/119  size 119
Alt167  25/119  size 119
Alt169  25/119  size 119
Alt171  25/119  size 119
Alt164  27/119  size 119

a/dispatch_20260604b:
Alt173  25/119  size 119
Alt175  25/119  size 119
Alt172  28/119  size 119
Alt174  28/119  size 119
Alt176  28/119  size 119
Alt177  28/119  size 119
Alt178  56/119  size 124
Alt179  60/119  size 124
```

`Alt163`, `Alt167`, `Alt169`, `Alt171`, `Alt173`, and `Alt175` are ties with
the known raw family:

```text
Differences: 25 / 119
All diff offsets:
0x11 0x12 0x13 0x14 0x1b 0x1c 0x1d 0x1e
0x39 0x3a 0x3b 0x3c 0x42 0x43 0x44 0x45
0x4c 0x4d 0x4e 0x4f 0x50 0x51 0x52 0x53 0x54
```

Representative dispatch block for
`_OtDispatchTrailScenePhaseCallbacksAlt173_00419200_RealCpp`:

```asm
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

This is still not mask-only valid because the store instruction is scheduled
before the selected-callback reload. The hard drift remains `0x4c-0x54`.

`Alt164` is the best new typed-family result:

```text
Differences: 27 / 119
All diff offsets:
0x11 0x12 0x13 0x14 0x1b 0x1c 0x1d 0x1e
0x3a 0x3b 0x3c 0x42 0x43 0x44 0x45
0x4f 0x50 0x51 0x52 0x53 0x54 0x55 0x56 0x57 0x58 0x59 0x5a
```

Its dispatch block remains the readable plateau:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

The lower count is a coincidental direct-call byte match at `0x39`; the
dispatch block is still nonmaskable opcode/order drift at `0x4f-0x5a`.

Backend flag diagnostics:

- One-TU `/d2nosched` objects can emit the desired local sequence
  `mov ecx,[ebp+0]`, flag store, `mov edi,1`, vtable load/call.
- A corrected full `/d2nosched` probe build regressed the prologue and
  owner-window store order. Best full-build rows were `36/119` to `37/119`
  with hard drift at `0x00-0x10` plus the legal relocation/call bytes and the
  dispatch-flag operand bytes.
- `/d2sched1` moved the vtable load before `mov edi,1`; `/d2norecy` did not
  improve the local schedule.

The backend-flag route is diagnostic only. It does not produce a
byte-identical or mask-only-valid product candidate.

Mask legality is unchanged:

- `0x11-0x14`: owner-window global store operand.
- `0x1b-0x1e`: callback-array global displacement.
- `0x39-0x3c`: gate-dependency direct-call displacement.
- `0x42-0x45`: runtime-state global load operand.

No candidate in this continuation pass makes the dispatch-flag store operand
maskable without introducing other nonmaskable byte drift.

Promotable: no.

Exact non-maskable blocker:

- `Alt107`: the dispatch flag store is scheduled before
  `mov ecx,dword ptr [ebp+0]`; hard nonmaskable block `0x4c-0x54`.
- Readable plateau: `mov edi,1` is still hoisted before the dispatch-flag
  store; hard nonmaskable block `0x4f-0x5a`.

## 2026-06-03 Continued Worker Pass

Added retained probes `Alt129`-`Alt135` behind the same default-disabled
`OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES` gate in
`src/otwin/_recovery/trail/trail_scene_phase_dispatch_20260603_wip.cpp`.

Probe intent:

- `Alt129`-`Alt134`: combine the `Alt107` raw-slot shape with store-result
  and selected-callback dependencies, trying to force
  `mov ecx; flag store; mov edi,1`.
- `Alt135`: explicit inline-asm diagnostic for the desired five-instruction
  dispatch block, retained only to document that inline asm changes the
  surrounding VC4 allocation and is not a promotion-quality path.

Quick one-TU compile:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1 `
  /Foa\tspd\trail_scene_phase_dispatch_20260603_wip.quick2.obj `
  src\otwin\_recovery\trail\trail_scene_phase_dispatch_20260603_wip.cpp
```

`O:\` was available. The first full build attempt used the longer output
directory `a\otmatch\trail-scene-phase-dispatch-20260603-probes` and failed at
link with the dirty-tree path/command length limit:

```text
Program 'link.exe' failed to run: The filename or extension is too long
```

The same build succeeded with shorter output under `a\...`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\tspd `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1
```

Build output:

- `a\tspd\otwin-match-candidates.dll`
- `a\tspd\otwin-match-candidates.map`

Filtered scan:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories a\tspd `
  -OutputCsv a\tspd\trail-dispatch-20260603-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260603' `
  -MaxDiff 140
```

New-probe results:

```text
Alt129  28/119  size 119
Alt130  27/119  size 119
Alt131  28/119  size 119
Alt132  28/119  size 119
Alt133  28/119  size 119
Alt134  28/119  size 119
Alt135 116/119  size 118
```

Overall best raw symbol remains
`_OtDispatchTrailScenePhaseCallbacksAlt107_00419200_RealCpp` at `25/119`.

`Alt130` is the only distinct low-count new source probe. Its raw diff:

```text
Differences: 27 / 119
All diff offsets:
0x11 0x12 0x13 0x14 0x1b 0x1c 0x1d 0x1e
0x3a 0x3b 0x3c 0x42 0x43 0x44 0x45
0x4f 0x50 0x51 0x52 0x53 0x54 0x55 0x56 0x57 0x58 0x59 0x5a
```

`Alt130` does not improve the hard schedule. One direct-call operand byte
matches coincidentally in this link, but the dispatch block is still the
readable plateau:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

`Alt129`, `Alt131`, `Alt132`, `Alt133`, and `Alt134` all folded to the same
`28/119` readable plateau with offsets
`0x11-0x14 0x1b-0x1e 0x39-0x3c 0x42-0x45 0x4f-0x5a`.

`Alt135` emits the desired local dispatch block inside the inline asm, but
using inline asm forces VC4 into a frame-pointer shape and changes the whole
function:

```asm
55                    push ebp
8B 44 24 08           mov eax,dword ptr [esp+8]
8B EC                 mov ebp,esp
...
8B 4D 00              mov ecx,dword ptr [ebp+0]
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
...
33 C0                 xor eax,eax
```

It measures `116/119` with candidate size `118`, so it is useful only as a
diagnostic. It is not mask-valid and not promotion-quality.

### Continued Mask Legality

Legal operand masks remain unchanged:

- `0x11-0x14`: owner-window global store operand.
- `0x1b-0x1e`: callback-array global displacement.
- `0x39-0x3c`: gate-dependency direct call displacement. In `Alt130`,
  `0x39` happened to match, but the legal mask concept is still the full
  rel32 operand.
- `0x42-0x45`: runtime-state global load operand.

The dispatch-flag store operand would be legal to mask only if the source
candidate emitted the store at original offsets `0x4f-0x55` with surrounding
instruction order closed. No retained C++ source probe reached that state.

Hard blocker remains nonmaskable scheduling drift:

- Best raw `Alt107`: `flag store; mov ecx; mov edi,1` at `0x4c-0x54`.
- Best new source-only `Alt130`: `mov ecx; mov edi,1; flag store` at
  `0x4f-0x5a`.
- Inline-asm `Alt135`: local block can be written, but the function no longer
  has the original prologue, loop register allocation, tick-call shape, or
  return value.

Promotable: no.

## 2026-06-03 Continued Worker Pass 2

Added retained probes `Alt136`-`Alt159` behind
`OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES` in
`src/otwin/_recovery/trail/trail_scene_phase_dispatch_20260603_wip.cpp`.

Probe intent:

- `Alt136`-`Alt143`: selected-callback reload plus volatile dispatch-flag
  stores, testing whether volatile source constraints would keep `mov edi,1`
  after the flag clear.
- `Alt144`-`Alt151`: flag-clear condition/value expressions combined with the
  `Alt107` global-index selected-callback reload shape.
- `Alt152`-`Alt159`: global-index selected-callback reloads folded into the
  flag-clear expression while keeping the result assignment as a following
  statement.

Quick one-TU compile and object disassembly:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1 `
  /Foa\tspd4\trail_scene_phase_dispatch_20260603_wip.quick.obj `
  src\otwin\_recovery\trail\trail_scene_phase_dispatch_20260603_wip.cpp

C:\msdev\bin\dumpbin.exe /DISASM `
  a\tspd4\trail_scene_phase_dispatch_20260603_wip.quick.obj `
  > a\tspd4\trail_scene_phase_dispatch_20260603_wip.quick.disasm.txt
```

Final full build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\tspd4 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1
```

Build output:

- `a\tspd4\otwin-match-candidates.dll`
- `a\tspd4\otwin-match-candidates.map`

Filtered scan:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories a\tspd4 `
  -OutputCsv a\tspd4\trail-dispatch-20260603-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260603' `
  -MaxDiff 140
```

New-probe results:

```text
Alt136  28/119  size 119
Alt137  28/119  size 119
Alt138  28/119  size 119
Alt139  28/119  size 119
Alt140  40/119  size 119
Alt141  55/119  size 121
Alt142  55/119  size 121
Alt143  56/119  size 126
Alt144  40/119  size 119
Alt145  25/119  size 119
Alt146  28/119  size 119
Alt147  25/119  size 119
Alt148  40/119  size 119
Alt149  25/119  size 119
Alt150  28/119  size 119
Alt151  25/119  size 119
Alt152  38/119  size 119
Alt153  25/119  size 119
Alt154  25/119  size 119
Alt155  62/119  size 130
Alt156  59/119  size 123
Alt157  59/119  size 123
Alt158  25/119  size 119
Alt159  25/119  size 119
```

The new `25/119` candidates are raw-count ties with the earlier `Alt107`
family, not closures. Representative final diff for
`_OtDispatchTrailScenePhaseCallbacksAlt153_00419200_RealCpp`:

```text
Original RVA:  0x00019200
Candidate RVA: 0x000664b0
Size:          119 bytes
Differences:   25 / 119
All diff offsets:
0x11 0x12 0x13 0x14 0x1b 0x1c 0x1d 0x1e
0x39 0x3a 0x3b 0x3c 0x42 0x43 0x44 0x45
0x4c 0x4d 0x4e 0x4f 0x50 0x51 0x52 0x53 0x54
```

`Alt153` emits:

```asm
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

This is the same nonmaskable order drift as `Alt107`: the flag store is before
the selected-callback reload. `Alt145`, `Alt147`, `Alt149`, `Alt151`,
`Alt154`, `Alt158`, and `Alt159` land in the same family.

The volatile-store variants `Alt136`-`Alt139` stayed on the readable plateau:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

`Alt152`, `Alt155`, `Alt156`, and `Alt157` forced extra register or branch
work and are not useful. `Alt152` also changed the loop/result register shape
in the one-TU object disassembly.

### Final Mask Legality For This Pass

Legal operand masks remain unchanged:

- `0x11-0x14`: owner-window global store operand.
- `0x1b-0x1e`: callback-array global displacement.
- `0x39-0x3c`: gate-dependency direct call displacement.
- `0x42-0x45`: runtime-state global load operand.

No new candidate makes the dispatch-flag store operand maskable. The final
best raw family differs at `0x4c-0x54` because the whole store instruction is
scheduled before `mov ecx,[ebp+0]`; the readable plateau differs at
`0x4f-0x5a` because `mov edi,1` is still before the store. Both are opcode and
instruction-order drift, not legal relocation/IAT/global/direct-call operand
differences.

Promotable: no.

## 2026-06-04 Codex Five-Lane Continuation

Write scope:

- `src/otwin/_recovery/trail/trail_scene_phase_dispatch_20260603_wip.cpp`
- `docs/recovery/trail/trail_scene_phase_dispatch_2026_06_03_notes.md`

No manifest, backlog, exact scaffold, generated scaffold, or product TU edits
were made.

Fresh probe baseline:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\scene_phase_codex_20260604_base `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1

powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories a\scene_phase_codex_20260604_base `
  -OutputCsv a\scene_phase_codex_20260604_base\trail-dispatch-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260603' `
  -MaxDiff 140
```

Baseline scan confirmed the current retained families:

- Best raw family: `Alt107`, `Alt145`, `Alt147`, `Alt149`, `Alt151`,
  `Alt152`, `Alt153`, `Alt154`, `Alt158`, `Alt163`, `Alt167`, `Alt169`,
  `Alt171`, `Alt173`, `Alt175`, `Alt181`, `Alt183`, `Alt185`; all
  `25/119`, size `119`, with offsets
  `0x11-0x14 0x1b-0x1e 0x39-0x3c 0x42-0x45 0x4c-0x54`.
- Best readable/product-shape family remains `28/119`, size `119`, with
  offsets `0x11-0x14 0x1b-0x1e 0x39-0x3c 0x42-0x45 0x4f-0x5a`.

Added retained default-disabled probes `Alt190`-`Alt194`:

- `Alt190`: typed selected callback, short-circuit `flag = 0 || result = 1`
  guard around the virtual dispatch.
- `Alt191`: typed selected callback, short-circuit `!(flag = 0) &&
  result = 1` guard.
- `Alt192`: typed selected callback, short-circuit expression that folds the
  dispatch call into the right operand.
- `Alt193`: typed selected callback, dispatch-flag store expressed as
  `zero & any_dispatched`, testing whether old-result dependence delays the
  `edi` mark.
- `Alt194`: raw condition/slot family with a typed selected callback and the
  `Alt190` short-circuit result guard.

Build and scan:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1 `
  /Foa\scene_phase_codex_20260604_q\trail_scene_phase_dispatch_20260603_wip.quick.obj `
  src\otwin\_recovery\trail\trail_scene_phase_dispatch_20260603_wip.cpp

powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\scene_phase_codex_20260604_5lanes `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1

powershell -NoProfile -ExecutionPolicy Bypass `
  -File O:\docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories a\scene_phase_codex_20260604_5lanes `
  -OutputCsv a\scene_phase_codex_20260604_5lanes\trail-dispatch-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260603' `
  -MaxDiff 140
```

New-probe results:

```text
Alt190  28/119  size 119
Alt191  28/119  size 119
Alt192  28/119  size 119
Alt193  28/119  size 119
Alt194  28/119  size 119
```

All five landed on the readable plateau:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

The original still requires:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

The best raw family remains `Alt107`/ties at `25/119`. Direct object disasm
for `Alt107` in `a\scene_phase_codex_20260604_5lanes` shows:

```asm
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

This is still nonmaskable: the dispatch-flag store is scheduled before the
selected-callback reload.

Mask legality remains unchanged:

- Legal: `0x11-0x14`, owner-window global store operand.
- Legal: `0x1b-0x1e`, callback-array global displacement.
- Legal: `0x39-0x3c`, gate-dependency direct-call rel32.
- Legal: `0x42-0x45`, runtime-state global load operand.
- Not legal: `0x4c-0x54` for the raw family, because it is instruction-order
  drift.
- Not legal: `0x4f-0x5a` for the readable family and `Alt190`-`Alt194`,
  because `mov edi,1` is still hoisted before the dispatch-flag store.

Verification:

- Probe-enabled full manifest summary for
  `a\scene_phase_codex_20260604_5lanes`: `157/856` failures. The pre-edit
  probe baseline in `a\scene_phase_codex_20260604_base` has the same
  `157/856`, so the extra two are probe-build layout/reanchor effects, not
  these five probes.
- Normal no-probe build in `a\scene_phase_codex_20260604_norm` verifies the
  expected baseline `155/856` failures.

Promotable: no.

## 2026-06-04 Phase Dispatch Worker Continuation

Write scope:

- `src/otwin/_recovery/trail/trail_scene_phase_dispatch_20260603_wip.cpp`
- `docs/recovery/trail/trail_scene_phase_dispatch_2026_06_03_notes.md`
- Scratch under `a/phase_dispatch_20260604_worker`

No manifest, backlog, product source, exact scaffold, generated scaffold, or
build-script edits were made.

Short scratch-root setup:

```powershell
cmd /c subst S: "C:\Users\mmc99\source\repos\OTWINRe\a\phase_dispatch_20260604_worker"
New-Item -ItemType Junction -Path S:\src -Target O:\src
New-Item -ItemType Junction -Path S:\tools -Target O:\tools
New-Item -ItemType Junction -Path S:\docs -Target O:\docs
New-Item -ItemType Junction -Path S:\Sample -Target O:\Sample
```

An initial long-path build to
`a\phase_dispatch_20260604_worker\base` failed at link with `LNK1141`, matching
the known VC4/export path-length behavior. Building from `S:\` succeeded.

Baseline main-probe build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File S:\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory b0 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1

powershell -NoProfile -ExecutionPolicy Bypass `
  -File S:\docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories b0 `
  -OutputCsv b0\trail-dispatch-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260603' `
  -MaxDiff 140
```

This inherited baseline matched the prior notes: best raw family `25/119`, best
typed/product-shape family `27/119` to `28/119` depending on coincidental call
operand bytes in the link.

Important command note: invoking `build-match-candidates.ps1` through
`powershell -File` accepted only the first `-ExtraCompileFlags` value in this
environment. The worker-gated builds below were run by invoking the script
directly from PowerShell with an array argument.

Added retained default-disabled worker probes `Alt205`-`Alt214` behind
`OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260604_WORKER_PROBES`.

Probe intent:

- `Alt205`/`Alt206`: clear the dispatch flag, then set the result from
  `g_trailScenePhaseDispatchFlag_00419200 + 1`, typed and raw-slot forms.
- `Alt207`/`Alt208`: clear the dispatch flag, then set the result from a
  comparison against the just-cleared global, typed and raw-slot forms.
- `Alt209`/`Alt210`: local `short` store-result temporary plus one, typed and
  raw-slot forms.
- `Alt211`/`Alt212`: result mark depends on selected-callback non-nullness,
  typed and raw-slot forms.
- `Alt213`/`Alt214`: result mark depends on comparing the selected callback
  back to the slot, typed and raw-slot forms.

Build and scan:

```powershell
& S:\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory b2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags @(
      '/DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1',
      '/DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260604_WORKER_PROBES=1')

powershell -NoProfile -ExecutionPolicy Bypass `
  -File S:\docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories b2 `
  -OutputCsv b2\trail-dispatch-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260603' `
  -MaxDiff 140
```

New-probe results:

```text
Alt205  27/119  size 119
Alt206  24/119  size 119
Alt207  27/119  size 119
Alt208  24/119  size 119
Alt209  27/119  size 119
Alt210  24/119  size 119
Alt211  54/119  size 120
Alt212  67/119  size 120
Alt213  55/119  size 126
Alt214  60/119  size 125
```

`Alt206`, `Alt208`, and `Alt210` are new raw-count ties with the raw family.
The lower `24/119` count is a link-address coincidence: one byte of the legal
gate-call rel32 operand matches in this build. Representative final diff for
`_OtDispatchTrailScenePhaseCallbacksAlt206_00419200_RealCpp`:

```text
Differences: 24 / 119
All diff offsets:
0x11 0x12 0x13 0x14 0x1b 0x1c 0x1d 0x1e
0x39 0x3a 0x3b 0x42 0x43 0x44 0x45
0x4c 0x4d 0x4e 0x4f 0x50 0x51 0x52 0x53 0x54
```

Representative `Alt206` dispatch block:

```asm
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

This is not mask-valid: the flag store is scheduled before the selected
callback reload, so `0x4c-0x54` remains instruction-order drift.

`Alt205`, `Alt207`, and `Alt209` remained on the typed plateau:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

This is also not mask-valid: `mov edi,1` is still before the dispatch-flag
store.

Added retained default-disabled worker probes `Alt215`-`Alt222`.

Probe intent:

- `Alt215`/`Alt216`: clear the flag through
  `(short)(any_dispatched - any_dispatched)`, then set the result, typed and
  raw-slot forms.
- `Alt217`/`Alt218`: clear through
  `(short)(any_dispatched ^ any_dispatched)`, typed and raw-slot forms.
- `Alt219`/`Alt220`: reverse the source statements so the result assignment
  precedes the flag clear, typed and raw-slot forms.
- `Alt221`/`Alt222`: use `any_dispatched |= 1` after the clear, typed and
  raw-slot forms.

Final build and scan:

```powershell
& S:\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory b3 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags @(
      '/DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES=1',
      '/DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260604_WORKER_PROBES=1')

powershell -NoProfile -ExecutionPolicy Bypass `
  -File S:\docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories b3 `
  -OutputCsv b3\trail-dispatch-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260603' `
  -MaxDiff 140
```

New-probe results:

```text
Alt215  27/119  size 119
Alt216  24/119  size 119
Alt217  27/119  size 119
Alt218  24/119  size 119
Alt219  27/119  size 119
Alt220  24/119  size 119
Alt221  58/119  size 117
Alt222  60/119  size 117
```

Representative final raw symbol:
`_OtDispatchTrailScenePhaseCallbacksAlt216_00419200_RealCpp`, `24/119`,
size `119`. Its dispatch block is still the raw-family order:

```asm
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

Representative final typed symbol:
`_OtDispatchTrailScenePhaseCallbacksAlt215_00419200_RealCpp`, `27/119`,
size `119`. Its dispatch block is still the typed plateau:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

Final artifacts:

- `a/phase_dispatch_20260604_worker/b3/otwin-match-candidates.dll`
- `a/phase_dispatch_20260604_worker/b3/otwin-match-candidates.map`
- `a/phase_dispatch_20260604_worker/b3/src_otwin__recovery_trail_trail_scene_phase_dispatch_20260603_wip.obj`
- `a/phase_dispatch_20260604_worker/b3/trail-dispatch-scan.csv`
- `a/phase_dispatch_20260604_worker/b3/Alt216.bytes.txt`
- `a/phase_dispatch_20260604_worker/b3/Alt216.disasm.txt`
- `a/phase_dispatch_20260604_worker/b3/Alt215.bytes.txt`
- `a/phase_dispatch_20260604_worker/b3/Alt215.disasm.txt`

Default-disabled verification:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /FoS:\q\trail_scene_phase_dispatch_20260603_wip.default2.obj `
  S:\src\otwin\_recovery\trail\trail_scene_phase_dispatch_20260603_wip.cpp
```

The default object remains a tiny gate-disabled object, so these probes do not
affect normal candidate builds unless both probe defines are enabled.

Mask legality remains unchanged:

- Legal decimal range `17-20`: owner-window global store operand.
- Legal decimal range `27-30`: callback-array global displacement.
- Legal decimal range `57-60`: gate-dependency direct-call rel32. In the final
  `b3` link, `0x3c` happens to match for several raw probes, but the legal
  mask concept remains the full four-byte operand.
- Legal decimal range `66-69`: runtime-state global load operand.
- Not legal decimal range `76-84` (`0x4c-0x54`) for `Alt216` and the raw
  family, because the dispatch-flag store is before the selected-callback
  reload.
- Not legal decimal range `79-90` (`0x4f-0x5a`) for `Alt215` and the typed
  family, because `mov edi,1` is still before the dispatch-flag store.

Promotable: no. No candidate in this pass is byte-identical or mask-valid
without masking instruction-shape bytes.
