# OtHandleHuntShot 2026-06-05 WIP

Target:
- Row: `OtHandleHuntShot_00014620`
- Current manifest symbol: `_OtHandleHuntShot_00014620_Wip`
- Program/RVA/size: `Oregon32.exe` / `0x00014620` / `0x231`
- Current shared-root WIP residual: `553/561` raw bytes.

References used:
- Ghidra decompile: `tools/ghidra/otwin32/output/onehundredfiftyfirst_hunt_sprite_lifecycle_decompile.c`
- Ghidra neighborhood: `tools/ghidra/otwin32/output/onehundredfiftyfirst_hunt_sprite_lifecycle_neighborhood.txt`
- Existing hunt notes: `docs/recovery/hunt/hunt_sprites_notes.md`
- Exact byte anchor: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`

Behavior summary:
- Adjusts the pending hunt shot target by `x -= 0x14` and `y -= 0x1e`,
  stores the adjusted values back to state offsets `+0x168/+0x16c`, and
  rejects out-of-bounds shots.
- With no bullets, plays the empty-click sound at state offset `+0x98` when
  sound is enabled.
- With bullets, refuses to fire if an active projectile state `99` already
  exists in the ordered sprite list at `+0x17c`.
- Allocates an ordered projectile sprite with draw key `0`, initializes the
  projectile at `(0x121, 0x122)`, computes trajectory mode/slope/intercept,
  resets sprite blitter info, pushes existing target states `4` and `6` back
  to moving state `1`, plays the shot sound at `+0x94`, decrements bullets,
  increments shots fired, and records `timeGetTime()` at `+0x15c`.

WIP source:
- Added default-disabled one-function probe:
  `src/otwin/_recovery/hunt/handle_hunt_shot_20260605_wip.cpp`
- Enable only for focused measurement with:
  `/DOTWIN_ENABLE_HANDLE_HUNT_SHOT_20260605_WIP=1`
- Candidate symbol:
  `?OtHandleHuntShot_00014620_20260605_Wip@HuntRuntimeState_00414620_20260605@@QAEXXZ`

Measurements:
- Default-disabled LegacyMsvc build succeeded:
  `artifacts/otmatch/vc40/otwin-match-candidates.dll`
- Focused enabled probes:
  - probe1: `296/561`
  - probe2: `260/561`
  - probe3: `257/561` best
  - probe4: `287/561` regression; source restored to probe3 shape.
  - probe5: `257/561` final verification from restored source.
- Best artifact:
  `artifacts/otmatch/handle_hunt_shot_20260605_probe5/otwin-match-candidates.dll`
- Best candidate RVA: `0x00044120`
- Best raw residual ranges:
  `0x28, 0x37, 0x3f, 0x4d, 0x59-0x5c, 0x60, 0x64-0x66, 0x68-0x6a,
  0x9b, 0xae-0xaf, 0xb7, 0x128, 0x133-0x136, 0x138-0x155,
  0x158-0x15c, 0x15f-0x165, 0x168-0x187, 0x189-0x193, 0x195-0x19b,
  0x19d-0x1a7, 0x1a9-0x1bd, 0x1bf-0x1c3, 0x1c5-0x1e6, 0x1e8-0x214,
  0x217-0x22a, 0x22c-0x230`.

Mask audit and blockers:
- Not byte-identical and not legal-mask-only.
- Legal address-like candidates exist, but are overwhelmed by hard drift:
  `0x59-0x5c` is the sound-enabled global absolute operand, and helper call
  `rel32` operands appear around the allocation/reset calls.
- Do not mask the current result. Non-maskable drift includes:
  - Empty-shot and final-shot sound call schedule: original emits
    `push 0; mov edi, [sndPlaySoundA pointer]; push 0; call edi`; the probe
    loads the function pointer before both pushes.
  - Trajectory setup still keeps `shot_y - 0x122` in `EAX` where the original
    uses `EDX`, shortening that subtraction and shifting later code.
  - The target reaction loop uses `EAX/BX/BP` scheduling in the best probe
    instead of the original `EBX/AX/EBP` sequence.
  - The focused candidate is one byte longer in the compared window; final
    epilogue bytes drift instead of ending with the original `ret` at
    offset `0x230`.

Verdict:
- Blocked for promotion. The dated WIP captures readable semantics and
  improves the row from the shared WIP baseline, but the remaining
  `257/561` raw residual contains real instruction-shape and register
  allocation differences.
