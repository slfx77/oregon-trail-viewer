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

2026-06-04 continuation:
- Owned WIP changed:
  `src/otwin/_recovery/river/update_river_crossing_overlay_20260603_wip.cpp`.
  Added default-disabled probes `Alt61`-`Alt89`; the probe macro remains
  `OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES 0`.
- Default-disabled compile check:
  `C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1
  /Fo:a\riveroverlay_20260604_default_disabled\update_river_crossing_overlay_20260603_wip.obj
  src\otwin\_recovery\river\update_river_crossing_overlay_20260603_wip.cpp`
  succeeded with probes disabled.
- Standalone enabled artifacts:
  - `a\riveroverlay_20260604_baseline\update_river_crossing_overlay_20260603_wip.dll`
  - `a\riveroverlay_20260604_alt61_75\update_river_crossing_overlay_20260603_wip.dll`
  - `a\riveroverlay_20260604_alt76_85\update_river_crossing_overlay_20260603_wip.dll`
  - `a\riveroverlay_20260604_alt86_89\update_river_crossing_overlay_20260603_wip.dll`
  - `/d2` sweep artifacts: `a\riveroverlay_20260604_d2_nojmp`,
    `a\riveroverlay_20260604_d2_nojsched`, `a\riveroverlay_20260604_d2_nofpeep`,
    `a\riveroverlay_20260604_d2_nocombine`, `a\riveroverlay_20260604_d2_nosched`,
    `a\riveroverlay_20260604_d2_norecy`, `a\riveroverlay_20260604_d2_norisc`,
    `a\riveroverlay_20260604_d2_noforder`, and
    `a\riveroverlay_20260604_d2_nostack`.
- Full candidate build attempts:
  - `a\riveroverlay_20260604_full` compiled this TU with probes disabled but
    failed before link completion with `Program 'link.exe' failed to run:
    The filename or extension is too long`.
  - Retried through the short `O:\rco604` junction into
    `a\riveroverlay_20260604_full_o`; compile reached link, then failed with
    `LINK : fatal error LNK1141: failure during build of exports file`.
  - No full manifest match was run from these failed full-build attempts.

Standalone residual table:

| Symbol | Artifact | Raw diff | Notes |
| --- | --- | ---: | --- |
| `?Alt34@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_baseline` | `92/114` | Existing best standalone shape; stack slot plus spill/test gate. |
| `?Alt40@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_baseline` | `92/114` | Same codegen as `Alt34` in this artifact. |
| `?Alt41@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_baseline` | `92/114` | Same codegen as `Alt34` in this artifact. |
| `?Alt48@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_baseline` | `108/114` | Register pointer-local variant remains worse. |
| `?Alt50@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_baseline` | `108/114` | Good later layer roles, but no gate/prologue. |
| `?Alt60@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_baseline` | `113/114` | Register journey pointer remains unusable. |
| `?Alt61@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `113/114` | Volatile plain-struct expression still becomes byte test. |
| `?Alt62@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `113/114` | Volatile unsigned field did not help. |
| `?Alt63@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `113/114` | Empty-if through volatile plain struct did not help. |
| `?Alt64@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `113/114` | Goto-to-next form did not help. |
| `?Alt65@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `101/114` | First probe to emit `cmp word ptr [eax+56h],0`, but no stack slot and has `je 00`. |
| `?Alt66@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `101/114` | Same residual class as `Alt65`. |
| `?Alt67@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `101/114` | Same residual class as `Alt65`. |
| `?Alt68@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `113/114` | Local-zero compare did not help. |
| `?Alt69@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `110/114` | Volatile global-zero compare worsened. |
| `?Alt70@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `108/114` | Direct-member no-gate body matches `Alt50` class. |
| `?Alt71@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `92/114` | Direct-member body plus gate local collapses to existing best class. |
| `?Alt72@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `108/114` | Layer-array local remains worse. |
| `?Alt73@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `108/114` | Explicit layer locals remain worse. |
| `?Alt74@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `107/114` | Short-circuit owner assignment worsened. |
| `?Alt75@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt61_75` | `113/114` | Subtract-zero read did not help. |
| `?Alt76@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt76_85` | `101/114` | Nonvolatile stack local did not reserve the original slot. |
| `?Alt77@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt76_85` | `94/114` | Stack slot plus exact word compare, but keeps owner-load/`je 00`/stack-test hard bytes. |
| `?Alt78@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt76_85` | `101/114` | Nonvolatile byte array did not reserve the original slot. |
| `?Alt79@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt76_85` | `94/114` | Same residual class as `Alt77`. |
| `?Alt80@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt76_85` | `108/114` | Body-neutral compare result was optimized away. |
| `?Alt81@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt76_85` | `103/114` | Volatile compare result adds hard stores. |
| `?Alt82@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt76_85` | `103/114` | Emits word compare plus `je 00`, but no stack slot and `mov esi,ecx` is delayed. |
| `?Alt83@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt76_85` | `101/114` | Register declaration reorder did not help. |
| `?Alt84@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt76_85` | `110/114` | Early dc assignment worsened. |
| `?Alt85@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt76_85` | `96/114` | Best diagnostic prologue: bytes `0x00-0x0c` match structurally except global operand, then real branch bytes diverge. |
| `?Alt86@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt86_89` | `113/114` | Comma expression through volatile plain struct did not help. |
| `?Alt87@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt86_89` | `113/114` | Comma expression through volatile field did not help. |
| `?Alt88@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt86_89` | `109/114` | Comma plus volatile stack local worsened. |
| `?Alt89@RcoState603@@QAEXPAX0@Z` | `a\riveroverlay_20260604_alt86_89` | `109/114` | Comma plus stack-slot read worsened. |

`/d2` sweep on `Alt65`:
- Tested `/d2nojmp`, `/d2nojsched`, `/d2nofpeep`, `/d2nocombine`,
  `/d2nosched`, `/d2norecy`, `/d2norisc`, `/d2noforder`, and `/d2nostack`.
- Best remained `101/114`; `/d2nosched` regressed to `103/114`.
- None removed the zero-displacement branch or introduced the missing original
  stack reservation.

Updated blocker characterization:
- The exact prologue can now be produced by `Alt85`:
  `sub esp,4; mov eax,[global]; cmp word ptr [eax+56h],0; push ebx; push esi;
  push edi; mov esi,ecx`. The global operand alone would be maskable.
- Every source form found that emits the exact word compare needs the
  comparison result for a real `if`, so VC4 emits hard branch bytes (`je 00`,
  `jne`, or a branch/load/jump cluster) before the layer updates.
- Every branch-free/dead expression form either deletes the gate entirely or
  emits the older byte-test/spill shape.
- The current best raw residual remains `92/114` (`Alt34`/`Alt40`/`Alt41`/`Alt71`),
  but `Alt85` is the best retained diagnostic for the now-understood
  prologue problem.
- No byte-identical candidate found. No mask-only-valid candidate found:
  `Alt85` has real branch bytes and changed owner/dc register roles, and
  `Alt34`/`Alt71` still have non-maskable spill/test/register-schedule drift.

2026-06-04 Alt90-Alt99 continuation:
- Owned WIP changed:
  `src/otwin/_recovery/river/update_river_crossing_overlay_20260603_wip.cpp`.
  Added default-disabled probes `Alt90`-`Alt99`; the probe macro remains
  `OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES 0`.
- Rebuilt current standalone baseline under `O:\rco604_baseline`; confirmed
  `Alt34` and `Alt71` still measure `92/114`, and `Alt85` measures `96/114`.
- New standalone enabled artifacts:
  - `O:\rco604_alt90_94\update_river_crossing_overlay_20260603_wip.dll`
  - `O:\rco604_alt95_99\update_river_crossing_overlay_20260603_wip.dll`
- Default-disabled compile check:
  `C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1
  /Fo:O:\rco604_default_disabled\update_river_crossing_overlay_20260603_wip.obj
  src\otwin\_recovery\river\update_river_crossing_overlay_20260603_wip.cpp`
  succeeded.

Additional standalone residual table:

| Symbol | Artifact | Raw diff | Notes |
| --- | --- | ---: | --- |
| `?Alt90@RcoState603@@QAEXPAX0@Z` | `O:\rco604_alt90_94` | `108/114` | Nonvolatile dummy assignment is optimized away; loses the gate/prologue shape. |
| `?Alt91@RcoState603@@QAEXPAX0@Z` | `O:\rco604_alt90_94` | `88/114` | Exact prologue plus hard `jne` and volatile dword stack store. |
| `?Alt92@RcoState603@@QAEXPAX0@Z` | `O:\rco604_alt90_94` | `113/114` | Nonvolatile compare result collapses to the old byte-test class. |
| `?Alt93@RcoState603@@QAEXPAX0@Z` | `O:\rco604_alt90_94` | `102/114` | Volatile compare result keeps arithmetic/store bytes after the compare. |
| `?Alt94@RcoState603@@QAEXPAX0@Z` | `O:\rco604_alt90_94` | `107/114` | Duplicate owner assignment deletes the gate and regresses to no-prologue body shape. |
| `?Alt95@RcoState603@@QAEXPAX0@Z` | `O:\rco604_alt95_99` | `97/114` | Volatile byte store shortens the branch payload but shifts the matching body less favorably. |
| `?Alt96@RcoState603@@QAEXPAX0@Z` | `O:\rco604_alt95_99` | `87/114` | New best raw diagnostic: exact prologue, exact post-gate body schedule, hard `jne` plus volatile word store in between. |
| `?Alt97@RcoState603@@QAEXPAX0@Z` | `O:\rco604_alt95_99` | `97/114` | Volatile byte read has the same non-maskable branch/read class as `Alt95`. |
| `?Alt98@RcoState603@@QAEXPAX0@Z` | `O:\rco604_alt95_99` | `97/114` | Volatile short read has the same non-maskable branch/read class as `Alt95`. |
| `?Alt99@RcoState603@@QAEXPAX0@Z` | `O:\rco604_alt95_99` | `97/114` | Volatile dword read has the same non-maskable branch/read class as `Alt95`. |

`Alt96` disassembly finding:
- `Alt96` matches the original instruction stream from function start through
  `mov esi,ecx`, except for the global operand bytes at offsets `0x04-0x07`.
- It then emits non-maskable bytes:
  `75 07; 66 c7 44 24 0e 00 00`
  (`jne` around a volatile word stack store).
- After that inserted branch/store block, the layer updates, owner load,
  backdrop call setup, sprite-layer calls, remaining-layer call, saved-register
  restores, local-stack release, and `ret 8` all follow the original schedule,
  but shifted by the inserted bytes.
- Legal mask closure is still not defensible. The global operand and direct
  call rel32 operands would be maskable only after the instruction stream
  aligns; the current residual includes real branch/store bytes and shifted
  call sites.

Updated best status:
- Best raw standalone symbol is now
  `?Alt96@RcoState603@@QAEXPAX0@Z` at `87/114`.
- No byte-identical candidate found.
- No mask-only-valid candidate found.

2026-06-04 Alt100-Alt123 worker continuation:
- Owned WIP changed:
  `src/otwin/_recovery/river/update_river_crossing_overlay_20260603_wip.cpp`.
  Added default-disabled probes `Alt100`-`Alt123`; the probe macro remains
  `OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES 0`.
- Rebuilt the pre-edit current standalone baseline under
  `O:\a\river_overlay_20260604_worker\baseline`; confirmed
  `?Alt96@RcoState603@@QAEXPAX0@Z` still measures `87/114`.
- New standalone enabled artifacts:
  - `O:\a\river_overlay_20260604_worker\alt100_113\update_river_crossing_overlay_20260603_wip.dll`
  - `O:\a\river_overlay_20260604_worker\alt100_113\update_river_crossing_overlay_20260603_wip.map`
  - `O:\a\river_overlay_20260604_worker\alt114_123\update_river_crossing_overlay_20260603_wip.dll`
  - `O:\a\river_overlay_20260604_worker\alt114_123\update_river_crossing_overlay_20260603_wip.map`
- Enabled standalone build shape:
  `C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1
  /DOTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES=1
  /FoO:\a\river_overlay_20260604_worker\<artifact>\update_river_crossing_overlay_20260603_wip.obj
  O:\src\otwin\_recovery\river\update_river_crossing_overlay_20260603_wip.cpp`
  followed by
  `C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /DEBUG
  /OUT:O:\a\river_overlay_20260604_worker\<artifact>\update_river_crossing_overlay_20260603_wip.dll
  /MAP:O:\a\river_overlay_20260604_worker\<artifact>\update_river_crossing_overlay_20260603_wip.map
  O:\a\river_overlay_20260604_worker\<artifact>\update_river_crossing_overlay_20260603_wip.obj`.
- Default-disabled compile check:
  `C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1
  /FoO:\a\river_overlay_20260604_worker\default_disabled_after\update_river_crossing_overlay_20260603_wip.obj
  O:\src\otwin\_recovery\river\update_river_crossing_overlay_20260603_wip.cpp`
  succeeded.
- Final latest-artifact confirmations against
  `O:\a\river_overlay_20260604_worker\alt114_123`:
  - `?Alt96@RcoState603@@QAEXPAX0@Z`: candidate RVA `0x000029b0`,
    raw diff `87/114`.
  - `?Alt100@RcoState603@@QAEXPAX0@Z`: candidate RVA `0x00002bb0`,
    raw diff `87/114`.

Additional standalone residual table:

| Symbol | Artifact | Raw diff | Notes |
| --- | --- | ---: | --- |
| `?Alt100@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `87/114` | Ties `Alt96`; exact prologue and post-gate body schedule, but hard `je` plus volatile word store remains. |
| `?Alt101@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `93/114` | Self-assignment payload adds read/write noise. |
| `?Alt102@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `97/114` | Inverted volatile short read remains non-maskable. |
| `?Alt103@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `87/114` | Ties `Alt96`/`Alt100`; still has real branch/store bytes. |
| `?Alt104@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `87/114` | Same residual class as `Alt96`. |
| `?Alt105@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `87/114` | Goto-around-store form still leaves branch/store bytes. |
| `?Alt106@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `87/114` | Goto-around-store inverse ties the best raw class. |
| `?Alt107@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `110/114` | Branch-to-next plus stack-slot read regresses to byte-test gate and stack test. |
| `?Alt108@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `110/114` | Same regression class as `Alt107`. |
| `?Alt109@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `110/114` | Empty if/else plus stack-slot read did not preserve the word compare. |
| `?Alt110@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `110/114` | Nonvolatile compare result plus stack-slot read regressed. |
| `?Alt111@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `98/114` | Switch case payload remains hard control-flow/store code. |
| `?Alt112@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `97/114` | Switch default/case reorder did not help. |
| `?Alt113@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt100_113` | `109/114` | Loop-with-break form regressed. |
| `?Alt114@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt114_123` | `113/114` | Address-taking a volatile stack local did not reserve the stack slot; relational read became byte-test code. |
| `?Alt115@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt114_123` | `113/114` | `>= 0` dead relation did not produce a branch-free word compare. |
| `?Alt116@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt114_123` | `113/114` | `<= 0` dead relation did not help. |
| `?Alt117@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt114_123` | `113/114` | `> 0` dead relation did not help. |
| `?Alt118@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt114_123` | `113/114` | Explicit offset relation did not help. |
| `?Alt119@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt114_123` | `113/114` | Algebraic `gate - 1 == -1` did not help. |
| `?Alt120@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt114_123` | `113/114` | Logical-not dead expression did not help. |
| `?Alt121@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt114_123` | `113/114` | No-stack `< 0` relation did not help. |
| `?Alt122@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt114_123` | `113/114` | No-stack `>= 0` relation did not help. |
| `?Alt123@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt114_123` | `113/114` | No-stack algebraic compare did not help. |

Additional disassembly findings:
- `Alt100` matches the original from function start through `mov esi,ecx`,
  except for the global operand bytes at offsets `0x04-0x07`, then emits
  `74 07; 66 c7 44 24 0e 00 00`
  (`je` around a volatile word stack store). After the inserted block, the
  layer updates, owner load, render-call setup, restores, local-stack release,
  and `ret 8` follow the original schedule but are shifted.
- `Alt107` shows the branch-to-next/stack-slot idea is not useful: VC4 lowers
  the gate to `test byte ptr [eax+56h],0`, emits a second stack-byte test, and
  returns to the older register-schedule drift.
- `Alt114` shows address-taking a volatile local is optimized away for stack
  reservation purposes; the function starts with saved-register pushes and the
  dead relational gate read still lowers to `test byte ptr [eax+56h],0`.

Current hard-byte blockers:
- Best raw standalone remains `87/114`, now tied by
  `?Alt96@RcoState603@@QAEXPAX0@Z`,
  `?Alt100@RcoState603@@QAEXPAX0@Z`,
  `?Alt103@RcoState603@@QAEXPAX0@Z`,
  `?Alt104@RcoState603@@QAEXPAX0@Z`,
  `?Alt105@RcoState603@@QAEXPAX0@Z`, and
  `?Alt106@RcoState603@@QAEXPAX0@Z`.
- No byte-identical or mask-only-valid candidate found. The only maskable
  bytes in the best class would be the global load operand and direct-call
  rel32 operands after stream alignment, but the current candidates still have
  real inserted branch/store bytes at `0x12` and shifted call sites.
- Branch-free source expressions still either delete the gate or emit byte-test
  code. Source forms that force the exact word compare still make VC4 keep a
  real branch/payload before the overlay update body.

2026-06-04 Alt124-Alt135 worker continuation:
- Owned WIP changed:
  `src/otwin/_recovery/river/update_river_crossing_overlay_20260603_wip.cpp`.
  Added default-disabled probes `Alt124`-`Alt135`; the probe macro remains
  `OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES 0`.
- Probe focus:
  - empty `if/else` and branch-to-common-label forms after the volatile word
    gate read,
  - volatile stack-slot read/write payload variants,
  - duplicate first layer update in both branch arms,
  - `#pragma optimize("g", on)` / `#pragma optimize("a", off)` variants of
    the prior volatile-word-store class.
- Default-disabled compile check:
  `C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1
  /FoO:\a\river_overlay_20260604_worker\alt124_135_default_disabled\update_river_crossing_overlay_20260603_wip.obj
  O:\src\otwin\_recovery\river\update_river_crossing_overlay_20260603_wip.cpp`
  succeeded.
- Enabled standalone artifacts:
  - `O:\a\river_overlay_20260604_worker\alt124_135\update_river_crossing_overlay_20260603_wip.dll`
  - `O:\a\river_overlay_20260604_worker\alt124_135\update_river_crossing_overlay_20260603_wip.map`
  - `O:\a\river_overlay_20260604_worker\alt124_135\update_river_crossing_overlay_20260603_wip.obj`
- Enabled standalone build shape:
  `C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1
  /DOTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES=1
  /FoO:\a\river_overlay_20260604_worker\alt124_135\update_river_crossing_overlay_20260603_wip.obj
  O:\src\otwin\_recovery\river\update_river_crossing_overlay_20260603_wip.cpp`
  followed by
  `C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /DEBUG
  /OUT:O:\a\river_overlay_20260604_worker\alt124_135\update_river_crossing_overlay_20260603_wip.dll
  /MAP:O:\a\river_overlay_20260604_worker\alt124_135\update_river_crossing_overlay_20260603_wip.map
  O:\a\river_overlay_20260604_worker\alt124_135\update_river_crossing_overlay_20260603_wip.obj`.
- Full disabled candidate build:
  - Absolute `-OutputDirectory O:\a\river_overlay_20260604_worker\full_disabled_alt124_135`
    was rejected by the build script with `The given path's format is not
    supported`.
  - Relative `a\river_overlay_20260604_worker\full_disabled_alt124_135`
    reached link but failed with the old-linker command line/path limit:
    `Program 'link.exe' failed to run: The filename or extension is too long`.
  - Short relative retry `a\river_overlay_20260604_worker\f` succeeded and
    produced:
    - `O:\a\river_overlay_20260604_worker\f\otwin-match-candidates.dll`
    - `O:\a\river_overlay_20260604_worker\f\otwin-match-candidates.map`
    - `O:\a\river_overlay_20260604_worker\f\otwin-match-candidates-lcmt.dll`
    - `O:\a\river_overlay_20260604_worker\f\otwin-match-candidates-lcmt.map`
    - `O:\a\river_overlay_20260604_worker\f\otwin-match-candidates-dllcrt.dll`
    - `O:\a\river_overlay_20260604_worker\f\otwin-match-candidates-dllcrt.map`
- Full manifest summary against the disabled full build reported
  `151/856` failures, including `OtUpdateRiverCrossingOverlay`. The checkout
  already contained unrelated dirty WIP rows, so this is not a clean promotion
  gate for this function.

Additional standalone residual table:

| Symbol | Artifact | Raw diff | Notes |
| --- | --- | ---: | --- |
| `?Alt124@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `113/114` | Empty `if/else` with no payload regressed to the branch-free byte-test class. |
| `?Alt125@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `90/114` | Stack-slot self-assignment kept a stack slot but used byte-test code and shifted `mov esi,ecx`. |
| `?Alt126@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `113/114` | Both arms branch to the same label; VC4 deleted useful gate shape. |
| `?Alt127@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `91/114` | Common-label plus stack-slot payload remained non-maskable. |
| `?Alt128@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `93/114` | Else-only stack-slot self-assignment did not improve the exact-compare class. |
| `?Alt129@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `93/114` | Inverted else-only stack-slot self-assignment tied `Alt128`. |
| `?Alt130@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `94/114` | Both-arm stack-slot reads worsened. |
| `?Alt131@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `93/114` | Inverted both-arm stack-slot reads remained non-maskable. |
| `?Alt132@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `112/114` | Duplicating the first layer update in both arms badly changed the update schedule. |
| `?Alt133@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `113/114` | `#pragma optimize("g", on)` did not make the empty-if gate keep the word compare. |
| `?Alt134@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `87/114` | Ties the best raw class; exact prologue/body schedule with hard `jne` plus volatile word store. |
| `?Alt135@RcoState603@@QAEXPAX0@Z` | `O:\a\river_overlay_20260604_worker\alt124_135` | `87/114` | `#pragma optimize("g", on)` plus `#pragma optimize("a", off)` ties the best raw class. |

`Alt134`/`Alt135` disassembly finding:
- `Alt134` and `Alt135` match the original from function start through `mov esi,ecx`,
  except for the global operand bytes at offsets `0x04-0x07`.
- They then emit the same non-maskable payload as the prior best class:
  `75 07; 66 c7 44 24 0e 00 00`
  (`jne` around a volatile word stack store).
- After that inserted block, the layer updates, owner load, render-call setup,
  restores, local-stack release, and `ret 8` follow the original schedule but
  are shifted by the inserted bytes.

Updated best status:
- Best raw standalone remains `87/114`, tied by the previous
  `Alt96`/`Alt100` class and new `?Alt134@RcoState603@@QAEXPAX0@Z` /
  `?Alt135@RcoState603@@QAEXPAX0@Z`.
- No byte-identical candidate found.
- No mask-only-valid candidate found. The only defensible masks remain the
  global load operand (`0x04-0x07`) and direct-call rel32 operands after stream
  alignment, but the current best class still has real inserted branch/store
  bytes at `0x12` and shifted call sites, so masking would hide actual
  instruction-stream differences.
