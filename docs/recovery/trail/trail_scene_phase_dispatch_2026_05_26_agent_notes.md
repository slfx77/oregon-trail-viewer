# OtDispatchTrailScenePhaseCallbacks WIP Notes - 2026-05-26

Target: `OtDispatchTrailScenePhaseCallbacks`, RVA `0x00019200`, size `0x77`.

Scoped files touched in this pass:

- `src/otwin/_recovery/trail/trail_scene_phase_dispatch_wip2.cpp`
- `docs/recovery/trail/trail_scene_phase_dispatch_2026_05_26_agent_notes.md`

Fresh build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\trail-dispatch-codex-20260526-agent2 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Scan output:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories artifacts\otmatch\trail-dispatch-codex-20260526-agent2 `
  -OutputCsv artifacts\otmatch\trail-dispatch-codex-20260526-agent2\trail-dispatch-wip2-scan.csv `
  -ObjectPattern 'trail_scene_phase_dispatch_wip2' `
  -MaxDiff 80
```

New source-shape probes added in `trail_scene_phase_dispatch_wip2.cpp`:

- `Alt67`: selected callback cached, flag cleared, then `any_dispatched`
  formed through `zero; ++any_dispatched`. Result: `28/119`.
- `Alt68`: short temporary for the cleared flag and `temporary + 1`.
  Result: `118/119`.
- `Alt69`: selected callback cached, flag cleared, then boolean
  `zero == 0`. Result: `28/119`.
- `Alt70`: explicit fast-vtable local before flag clear. Result: `30/119`;
  this moved the vtable load before the flag store.
- `Alt71`: volatile flag pointer store. Result: `28/119`.
- `Alt72`: equality-gated `any_dispatched` assignment. Result: `54/119`.
- `Alt73`: size-mode/speed-off pragma variant. Result: `28/119`.
- `Alt74`: no-alias pragma variant. Result: `107/119`.

Best residual remains the established `28/119` set:

`0x11-0x14`, `0x1b-0x1e`, `0x39-0x3c`, `0x42-0x45`,
`0x4f-0x5a`.

The first four ranges are relocation/direct-call operands:

- `0x11-0x14`: owner-window global store operand.
- `0x1b-0x1e`: callback-array global displacement.
- `0x39-0x3c`: direct call to the gate dependency.
- `0x42-0x45`: runtime-state global load operand.

No symbol is byte-closed or relocation-only-mask-closed. The blocker is still
the nonmaskable scheduling block at `0x4f-0x5a`.

Desired original block:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

Best current readable candidates, including new `Alt67`, still emit:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

`Alt70` confirmed a nearby but still wrong schedule:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
FF 50 04              call dword ptr [eax+4]
```

If a future source shape produces `mov ecx`, flag store, `mov edi,1`, vtable
load, call in that exact order, the dispatch-flag store operand itself would
be maskable at original offsets `0x52-0x55`. The current shifted `0x4f-0x5a`
range is not maskable because it contains opcode and instruction-order drift.

## 2026-06-02 agent-scene-dispatch pass

Requested build directory:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-scene-dispatch `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Scan output:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File docs\recovery\scan-wip-alt-candidates.ps1 `
  -BuildDirectories artifacts\otmatch\agent-scene-dispatch `
  -OutputCsv artifacts\otmatch\agent-scene-dispatch\trail-dispatch-wip-scan-final.csv `
  -ObjectPattern 'trail_scene_phase_dispatch' `
  -MaxDiff 120
```

New retained C++ source-shape probes in
`src/otwin/_recovery/trail/trail_scene_phase_dispatch_wip2.cpp`:

- `Alt76`: dispatch-flag store uses `(short)(zero * any_dispatched)`;
  result `28/119`.
- `Alt77`: dispatch-flag store uses `(short)(any_dispatched & zero)`;
  result `28/119`.
- `Alt78`: dispatch-flag store uses `(short)(any_dispatched && zero)`;
  result `28/119`.
- `Alt79`: stores zero through comma expression that assigns
  `selected_callback = *slot` inside the store RHS; result `28/119`.
- `Alt80`: stores zero through `zero * (int)(selected_callback = *slot)`;
  result `28/119`.

All retained new probes have size `119` and the same raw diff offsets:

`0x11-0x14`, `0x1b-0x1e`, `0x39-0x3c`, `0x42-0x45`,
`0x4f-0x5a`.

The first four ranges remain legal relocation/direct-call operand drift:

- `0x11-0x14`: owner-window global store operand.
- `0x1b-0x1e`: callback-array global displacement.
- `0x39-0x3c`: direct call to the gate dependency.
- `0x42-0x45`: runtime-state global load operand.

No retained candidate is byte-identical or mask-only valid. The blocker remains
the nonmaskable `0x4f-0x5a` instruction-order block. The new dependency probes
still fold to:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
BF 01 00 00 00        mov edi,1
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

The desired original remains:

```asm
8B 4D 00              mov ecx,dword ptr [ebp+0]
66 89 1D xx xx xx xx  mov word ptr ds:[dispatch_flag],bx
BF 01 00 00 00        mov edi,1
8B 01                 mov eax,dword ptr [ecx]
FF 50 04              call dword ptr [eax+4]
```

An empty inline-asm scheduling-barrier probe was briefly tested and rejected:
VC4 changed whole-function allocation/shape, so it was not retained in source.
The row remains a scheduler blocker rather than a mask candidate.
