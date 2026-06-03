# OtDispatchTrailScenePhaseCallbacks WIP Notes - 2026-06-02

Target: `OtDispatchTrailScenePhaseCallbacks`, Oregon32.exe RVA
`0x00019200`, size `0x77`.

Write scope used in this pass:

- `src/otwin/_recovery/trail/trail_scene_phase_dispatch_20260602b_wip.cpp`
- `docs/recovery/trail/trail_scene_phase_dispatch_2026_06_02_notes.md`

No manifest or backlog edits were made.

## Baseline

Existing manifest row:

- Candidate symbol: `_OtDispatchTrailScenePhaseCallbacks_00419200_RealCpp`
- Existing mask ranges: `17-20 27-30 57-60 66-69`
- Prior blocker: nonmaskable instruction schedule drift at `0x4f-0x5a`.

Live `artifacts/otmatch/vc40` one-symbol diff for the manifest candidate:
`26/119` raw in this link, with offsets:

`0x12 0x13 0x14 0x1c 0x1d 0x1e 0x39 0x3a 0x3b 0x3c 0x42 0x43 0x44 0x45 0x4f 0x50 0x51 0x52 0x53 0x54 0x55 0x56 0x57 0x58 0x59 0x5a`

The count is lower than the dashboard's `28/119` only because a few masked
operand bytes happen to match in this link. The residual shape is unchanged.

## Build And Scan

Fresh build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\trail-dispatch-20260602b `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Filtered scan:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories artifacts\otmatch\trail-dispatch-20260602b `
  -OutputCsv artifacts\otmatch\trail-dispatch-20260602b\trail-dispatch-20260602b-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_20260602b' `
  -MaxDiff 140
```

The new isolated source probes:

- `Alt81`: source assigns `any_dispatched` before clearing the dispatch flag.
- `Alt82`-`Alt87`: move the source assignment after the virtual dispatch or
  behind small control-flow variants, hoping VC4 would hoist `mov edi,1`
  only as far as after the global store.
- `Alt89`-`Alt94`: make `any_dispatched` syntactically depend on the
  just-cleared dispatch flag; nonvolatile reads fold to the plateau, volatile
  read adds real instructions.
- `Alt95`-`Alt98`: raw slot/function-pointer variants modeled after the
  Ghidra decompile, using a one-argument `__fastcall` dispatch pointer for
  the selected callback call.

Best retained candidates in the fresh build:

- `_OtDispatchTrailScenePhaseCallbacksAlt81_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt82_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt83_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt84_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt85_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt86_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt87_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt89_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt90_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt91_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt93_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt94_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt95_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt97_00419200_RealCpp`
- `_OtDispatchTrailScenePhaseCallbacksAlt98_00419200_RealCpp`

These all measure `27/119` raw in the fresh link, with offsets:

`0x11 0x12 0x13 0x14 0x1b 0x1c 0x1d 0x1e 0x39 0x3a 0x3b 0x3c 0x43 0x44 0x45 0x4f 0x50 0x51 0x52 0x53 0x54 0x55 0x56 0x57 0x58 0x59 0x5a`

Again, the apparent count depends on coincidental equality inside relocation
operands. The semantic residual is still the same four legal operand ranges
plus the nonmaskable twelve-byte schedule block.

Regressions:

- `Alt96`: `28/119`, but with the known `Alt7`-style shape that clears the
  flag before loading the callback.
- `Alt92`: `55/119`; volatile read keeps real extra instructions.
- `Alt88`: `110/119`; the selected-callback equality branch destroys the
  function shape.

## Blocker

Desired original block:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

Best current candidates still emit:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

The raw-slot `Alt96` family confirms the opposite near miss remains reachable:

```asm
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
BF 01 00 00 00        mov edi,1
8B 4D 00              mov ecx,dword ptr [ebp+0]
```

No retained source-only candidate produced the required
`mov ecx; flag store; mov edi,1; vtable load; call` order.

## Mask Legality

Legal existing/proposed operand masks, if the schedule ever closes:

- `0x11-0x14`: owner-window global store operand.
- `0x1b-0x1e`: callback-array global displacement.
- `0x39-0x3c`: direct call displacement for the gate dependency.
- `0x42-0x45`: runtime-state global load operand.
- `0x52-0x55`: dispatch-flag global store operand, only after the store is at
  the original instruction offset.

Current `0x4f-0x5a` cannot be masked. It includes opcode/order drift, not just
relocation or direct-call operand bytes.

## Verification Notes

Target-specific verification completed with:

- `diff-symbol-bytes.ps1` and `diff-symbol-disasm.ps1` for the manifest
  candidate.
- `scan-wip-alt-candidates.ps1` for
  `trail_scene_phase_dispatch_20260602b`.

A full manifest summary against the dirty worktree build reported
`181/856` failures. That is not a promotion signal for this row: the worktree
already contains many unrelated WIP edits and the new isolated source file also
changes link layout. No manifest/backlog promotion was attempted.
