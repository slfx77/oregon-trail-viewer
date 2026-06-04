# OtUpdateRiverCrossingOverlay 2026-06-03 Probe Notes

Target:
- Function: `OtUpdateRiverCrossingOverlay`
- Original RVA: `0x00027e80`
- Original VA: `0x00427e80`
- Size: `0x72` / `114`
- Current manifest symbol:
  `?OtUpdateRiverCrossingOverlayAlt3_00427e80_RealCpp@RiverCrossingOverlayState_00427e80@@QAEXPAX0@Z`

Baseline:
- Initial VC4 candidate build succeeded to `artifacts/otmatch/vc40`.
- Full manifest match in the dirty checkout failed `171/856`, including this
  row. The manifest was already dirty before this pass, so the full summary is
  a worktree baseline caveat, not a clean promotion gate.
- Current manifest symbol measured from `artifacts/otmatch/vc40`:
  candidate RVA `0x00049ba0`, raw diff `93/114`.
- Current manifest raw diff offsets:
  `0x4, 0x5, 0x6, 0x7, 0x9, 0xa, 0xc, 0xd, 0xe, 0xf, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3b, 0x3c, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x5a, 0x5b, 0x5c, 0x5d, 0x5f, 0x60, 0x65, 0x66, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70, 0x71`.

Original critical shape:
```asm
83 EC 04              sub esp,4
A1 58 9D 43 00        mov eax,[00439D58]
66 83 78 56 00        cmp word ptr [eax+56h],0
53 56 57              push ebx / push esi / push edi
8B F1                 mov esi,ecx
8B 86 94 00 00 00     mov eax,[esi+94h]
66 83 40 28 02        add word ptr [eax+28h],2
8B 86 94 00 00 00     mov eax,[esi+94h]
8B 5C 24 18           mov ebx,[esp+18h]
66 FF 40 2A           inc word ptr [eax+2Ah]
53                    push ebx
8B 8E 90 00 00 00     mov ecx,[esi+90h]
66 83 41 28 02        add word ptr [ecx+28h],2
8B 8E 90 00 00 00     mov ecx,[esi+90h]
66 FF 41 2A           inc word ptr [ecx+2Ah]
8B CE                 mov ecx,esi
E8 ...                call OtRenderRiverCrossingBackdrop
```

New WIP file:
- `src/otwin/_recovery/river/update_river_crossing_overlay_20260603_wip.cpp`
- Default-disabled by `OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES 0`.
- The probe uses local no-op call targets and a dummy probe global so it can be
  linked in isolation; those call/global operands would be legal relocation
  differences only after instruction structure matches.

Standalone compare artifact:
- DLL: `artifacts/otmatch/river-overlay-20260603-single/update_river_crossing_overlay_20260603_wip.dll`
- MAP: `artifacts/otmatch/river-overlay-20260603-single/update_river_crossing_overlay_20260603_wip.map`
- OBJ: `artifacts/otmatch/river-overlay-20260603-single/update_river_crossing_overlay_20260603_wip.obj`
- Full default-disabled build later failed with `LINK : fatal error LNK1141`
  after unrelated in-flight WIP files appeared in the checkout, so final probe
  diffs used this one-TU DLL with the repo `diff-symbol-*` scripts.

Probe results:
- `?Alt34@RcoState603@@QAEXPAX0@Z`
  - Candidate RVA: `0x00001000`
  - Raw diff: `92/114`
  - Raw diff offsets:
    `0x4, 0x5, 0x6, 0x7, 0x9, 0xa, 0xc, 0xd, 0xe, 0xf, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3b, 0x3c, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x5a, 0x5b, 0x5c, 0x5d, 0x5f, 0x60, 0x65, 0x66, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70`.
  - Shape: same fundamental blocker as the manifest candidate.
- `?Alt41@RcoState603@@QAEXPAX0@Z`
  - Candidate RVA: `0x00001100`
  - Raw diff: `92/114`
  - Same raw diff offsets as `Alt34`.
  - The explicit reload source compiled identically to `Alt34`; VC4 ignored
    the intended reload schedule.
- `?Alt40@RcoState603@@QAEXPAX0@Z`
  - Candidate RVA: `0x00001080`
  - Raw diff: `93/114`
  - Raw diff offsets:
    `0x4, 0x5, 0x6, 0x7, 0x9, 0xa, 0xc, 0xd, 0xe, 0xf, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3b, 0x3c, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x5a, 0x5b, 0x5c, 0x5d, 0x5f, 0x60, 0x63, 0x65, 0x66, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70`.
  - Shape: direct member access loses the stable `owner`/`dc` register roles;
    it loads owner into `edi` and dc into `ebx`, opposite of the original.

Additional 2026-06-03 pass:
- Added `Alt42`-`Alt60` to
  `src/otwin/_recovery/river/update_river_crossing_overlay_20260603_wip.cpp`.
  The probe block remains default-disabled by
  `OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES 0`.
- Final standalone artifact:
  `artifacts/otmatch/river-overlay-20260603-alt50/update_river_crossing_overlay_20260603_wip.dll`
- Final standalone map:
  `artifacts/otmatch/river-overlay-20260603-alt50/update_river_crossing_overlay_20260603_wip.map`
- Final standalone object:
  `artifacts/otmatch/river-overlay-20260603-alt50/update_river_crossing_overlay_20260603_wip.obj`
- Build shape:
  `C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES=1`
  plus `C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /DEBUG`.
  VC4 `link.exe` rejected the modern `/OPT:NOICF` option, so the standalone
  link used old-linker-compatible flags.
- Consolidated diff pass against the final artifact:

| Symbol | Candidate RVA | Raw diff | Result |
| --- | ---: | ---: | --- |
| `?Alt34@RcoState603@@QAEXPAX0@Z` | `0x00001000` | `92/114` | still best-known standalone shape |
| `?Alt40@RcoState603@@QAEXPAX0@Z` | `0x00001080` | `92/114` | still best-known standalone shape |
| `?Alt41@RcoState603@@QAEXPAX0@Z` | `0x00001100` | `92/114` | still best-known standalone shape |
| `?Alt42@RcoState603@@QAEXPAX0@Z` | `0x00001180` | `113/114` | volatile empty-if gate |
| `?Alt43@RcoState603@@QAEXPAX0@Z` | `0x000011f0` | `112/114` | volatile empty-if plus unused volatile local |
| `?Alt44@RcoState603@@QAEXPAX0@Z` | `0x00001260` | `113/114` | explicit address-form volatile empty-if |
| `?Alt45@RcoState603@@QAEXPAX0@Z` | `0x000012d0` | `113/114` | direct member access plus volatile empty-if |
| `?Alt46@RcoState603@@QAEXPAX0@Z` | `0x00001340` | `113/114` | direct member access plus unused volatile local |
| `?Alt47@RcoState603@@QAEXPAX0@Z` | `0x000013b0` | `113/114` | pointer-local reload plus volatile empty-if |
| `?Alt48@RcoState603@@QAEXPAX0@Z` | `0x00001420` | `108/114` | register pointer-local variant |
| `?Alt49@RcoState603@@QAEXPAX0@Z` | `0x00001480` | `113/114` | inverted volatile empty-if spelling |
| `?Alt50@RcoState603@@QAEXPAX0@Z` | `0x000014f0` | `108/114` | empty `switch` gate form |
| `?Alt51@RcoState603@@QAEXPAX0@Z` | `0x00001560` | `108/114` | `switch` with empty `case 0` |
| `?Alt52@RcoState603@@QAEXPAX0@Z` | `0x000015d0` | `108/114` | `switch` with empty `default` |
| `?Alt53@RcoState603@@QAEXPAX0@Z` | `0x00001640` | `113/114` | volatile `< 1` empty-if |
| `?Alt54@RcoState603@@QAEXPAX0@Z` | `0x000016b0` | `113/114` | volatile `<= 0` empty-if |
| `?Alt55@RcoState603@@QAEXPAX0@Z` | `0x00001720` | `113/114` | volatile `!= 0` empty-if |
| `?Alt56@RcoState603@@QAEXPAX0@Z` | `0x00001790` | `113/114` | volatile truthy empty-if |
| `?Alt57@RcoState603@@QAEXPAX0@Z` | `0x00001800` | `113/114` | direct volatile read cast to `void` |
| `?Alt58@RcoState603@@QAEXPAX0@Z` | `0x00001870` | `113/114` | volatile pointer local |
| `?Alt59@RcoState603@@QAEXPAX0@Z` | `0x000018e0` | `113/114` | non-volatile short local |
| `?Alt60@RcoState603@@QAEXPAX0@Z` | `0x00001950` | `113/114` | register journey pointer |

Additional disassembly findings:
- `Alt42`/`Alt43`: the volatile empty-if condition still lowers to
  `test byte ptr [eax+56h],0`, not the original
  `cmp word ptr [eax+56h],0`. The unused volatile local in `Alt43` did not
  force the original `sub esp,4` reservation.
- `Alt48`: the register pointer-local form puts layer 1 in `eax`, but merges
  the layer-1 x/y updates, drops the original stack reservation, and still
  uses the byte-test gate read.
- `Alt50`-`Alt52`: the empty `switch` forms delete the gate read entirely.
  They do produce a closer later schedule, with `eax` for layer 1, `ecx` for
  layer 0, and `mov ecx,esi` delayed until the backdrop call, but the missing
  prologue/gate read and different `mov esi,ecx` placement make the candidate
  non-maskable.
- The consolidated standalone rerun measured `Alt40` at `92/114`; the earlier
  `93/114` entry above came from the previous standalone artifact. The
  instruction-shape blockers remain the same either way.

Non-maskable blockers:
- Gate read: original is `cmp word ptr [eax+56h],0`. All useful semantic
  shapes still emit a word load, a stack spill, and a dead byte test:
  `mov ax,[eax+56h]`, `mov [esp+6],ax`, `test byte ptr [esp+0Eh],0`.
  These are opcode and stack-layout differences, not legal relocation bytes.
- Layer pointer registers: the near shape uses `ecx` for layer 1 and `eax` for
  layer 0, while the original uses `eax` for layer 1 and `ecx` for layer 0.
  It also moves `ecx=this` before the layer-0 add, while the original delays
  `mov ecx,esi` until immediately before the backdrop call.
- Call layout: because of the extra gate spill/test bytes and the layer-0
  schedule, direct-call instructions are shifted. The rel32 operands alone
  cannot be masked without masking real instruction-stream differences.
- `#pragma optimize("g", off)` trial produced a full EBP frame. `a`/`w`
  trials could move some layer work into `eax`, but merged and reordered the
  coordinate updates and broke the saved-register/argument schedule.

Mask assessment:
- No mask proposal is defensible for the current best probes.
- If a future source shape matches the instruction stream, legal mask ranges
  would be limited to the absolute global operand (`0x04-0x07`) and direct
  call rel32 operands at the matched call sites (`0x44-0x47`,
  `0x52-0x55`, `0x5c-0x5f`, `0x65-0x68`). The current candidates still
  differ in opcodes, stack slots, register allocation, and instruction order.

Promotion status:
- No promotable closure found.
- Do not promote `Alt34`, `Alt40`, or `Alt41`.
- Best readable semantic body remains the existing direct overlay update idea:
  advance layer 1 by `(x += 2, y += 1)`, advance layer 0 by `(x += 2, y += 1)`,
  render the backdrop, render layers 1 and 0, then render remaining layers.
  It still does not byte-close under VC4 source-only shaping.
