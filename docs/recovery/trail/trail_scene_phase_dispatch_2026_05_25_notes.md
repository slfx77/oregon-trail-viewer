# OtDispatchTrailScenePhaseCallbacks WIP Notes - 2026-05-25

Target: `OtDispatchTrailScenePhaseCallbacks`, RVA `0x00019200`, size `0x77`.

Build used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\trail-dispatch-codex `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Best measured source remains the main
`_OtDispatchTrailScenePhaseCallbacks_00419200_RealCpp` body and many equivalent
alts at `28/119` raw residual. Diff offsets:

`0x11-0x14`, `0x1b-0x1e`, `0x39-0x3c`, `0x42-0x45`,
`0x4f-0x5a`.

The first sixteen bytes are relocation/direct-call operands. The hard residual
is the twelve-byte assignment-order block:

```asm
; original
8B 4D 00              mov ecx,dword ptr [ebp+0]
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]

; current best candidate
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

Useful diagnostic: existing `Alt7`/`Alt8` force the flag store before
`mov edi,1`, but VC4 then delays the callback load:

```asm
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
BF 01 00 00 00        mov edi,1
8B 4D 00              mov ecx,dword ptr [ebp+0]
```

New no-ASM source probes added in `trail_scene_phase_dispatch.cpp`:

- `Alt27`: comma-expression receiver, regressed to `40/119`.
- `Alt28`: comma-expression condition, stayed `28/119`.
- `Alt29`: scoped `#pragma optimize("g", off)`, regressed to `118/119`.
- `Alt30`: scoped `#pragma optimize("e", off)`, stayed `28/119`.
- `Alt31`: sticky `any_dispatched |= 1`, regressed to `59/119`.
- `Alt32`: sticky boolean `any_dispatched || 1`, stayed `28/119`.
- `Alt33`: removed `register` from `any_dispatched`, stayed `28/119`.

No candidate reached a relocation-only diff. The current blocker is specifically
the VC4 scheduler choosing either `load callback; set EDI; clear global` or
`clear global; set EDI; load callback`, but not the original
`load callback; clear global; set EDI` order from readable source.

Additional `trail_scene_phase_dispatch_wip2.cpp` probes, built to
`artifacts\otmatch\trail-dispatch-codex2`:

- `Alt34`-`Alt38`, `Alt40`-`Alt46`, and `Alt49` remained at `28/119`.
- `Alt39` regressed to `56/119`; `Alt47` to `55/119`; `Alt48` to `56/119`.
- `Alt50`: nonvolatile store cast, stayed `28/119`.
- `Alt51`: zero-offset callback pointer arithmetic, stayed `28/119`.
- `Alt52`/`Alt53`: constant-one `sizeof` assignments, stayed `28/119`.
- `Alt54`: `!zero` assignment, stayed `28/119`.
- `Alt55`: additive `any_dispatched += 1`, regressed to `59/119`.
- `Alt56`: predeclared `dispatched_value`, stayed `28/119`.
- `Alt57`: duplicate callback local, stayed `28/119`.
- `Alt58`: value dependency through `(int)selected_callback & zero`, stayed
  `28/119`.
- `Alt63`: `#pragma optimize("t", off)` plus a syntactic
  `selected_callback - selected_callback` store dependency; VC4 folded the
  dependency and stayed at `28/119` with `mov edi,1` still before the flag
  store.

Best residual remains:

`0x11-0x14`, `0x1b-0x1e`, `0x39-0x3c`, `0x42-0x45`,
`0x4f-0x5a`.

The first four ranges are legal relocation/direct-call operand drift. The final
range is still nonmaskable instruction schedule drift:

```asm
; original
8B 4D 00              mov ecx,dword ptr [ebp+0]
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]

; best wip2 candidates
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

If the instruction order closes, the dispatch-flag address operand itself would
be a legal 4-byte relocation mask at the store operand; it is not legal to mask
the current shifted `0x4f-0x5a` block because it contains opcode/order drift.
