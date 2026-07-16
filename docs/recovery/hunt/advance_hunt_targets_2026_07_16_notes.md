# `OtAdvanceHuntTargets` Product recovery (2026-07-16)

## Scope and result

- Original: `Oregon32.exe` RVA `0x00013d20`, 1554 bytes (`0x612`), 406 instructions.
- Recovered source: `src/otwin/hunt/advance_hunt_targets.cpp`.
- Candidate: stock Visual C++ 4.0 `/O1`, 1541 bytes (`0x605`), 401 instructions.
- Status: policy-clean Product C++ WIP. The manifest remains `expected_status=wip`; no byte masks are claimed.

The source now implements the complete target-update loop: timeout handling, hit/fall animation, sound selection, sprite-buffer recomposition, removal/pathing, random state transitions, scare behavior, horizontal motion, frame wrapping, redraw, and projectile advancement. It uses Product dependencies and contains no ASM, `_emit`, `volatile`, `register`, dummy work, or translation-unit entropy.

## What matches structurally

The VC4 object has the original stack frame and reaches the state-6 dispatch at relative offset `0x3b0`, exactly where the original does. The entry, table setup footprint, timed-update gate, falling-target path, removal/redraw path, and normal target-animation path have the original control-flow and instruction layout. In particular, a scoped semantic pointer to `animation_frame` recovers the original `add edx,0x0c` normal-animation shape without prohibited compiler steering.

After the remaining state-transition gap, the scare, motion, animation-wrap, redraw, projectile-call, and loop-tail blocks retain the original instruction shapes relative to their own block starts, but are globally shifted earlier by 13 bytes.

## Remaining 13 structural bytes

The residual is localized to two semantically equivalent VC4 scheduling choices:

1. State 6 to state 4 random-frame update: 2 bytes and one instruction short.
   - Original uses `CX` for the new frame, reloads the destination sprite from `[ebx]` into `EAX`, and stores through `[eax+0x0c]`.
   - The clean candidate uses `DX`, keeps the sprite pointer in `ECX`, and stores through `[ecx+0x0c]`.
   - The missing instruction is the original two-byte `mov eax,[ebx]` reload.

2. State 4 transition/redraw block: 11 bytes and four instructions short.
   - The original again uses `CX` for the random frame and reloads the destination pointer.
   - Its two predecessor branches prepare `slot_index` and `draw_context` separately, then converge only for the `this` load and redraw call.
   - The candidate retains the sprite pointer in `ECX`/frame in `DX` and hoists the common redraw argument setup into the shared successor.

Using `sprite_slots[slot_index]` for the destination proved that VC4 will select the desired `CX` accumulator, but it replaces the required two-byte `[ebx]` reload with a seven-byte indexed member load. That variant was not retained because it does not close the bytes and is less canonical than the cursor-based loop source.

## Verification

The dedicated Product build completed successfully in `artifacts/otmatch/vc40-advance-hunt-targets` and produced all three candidate DLL variants.

The verifier resolves the new Product symbol and object unambiguously:

- candidate symbol: `?OtAdvanceHuntTargets_00413d20_Product@HuntRuntimeState_004122b0_Product@@QAEXPAX@Z`
- candidate object: `src_otwin_hunt_advance_hunt_targets.obj`
- verification status: `allowed_wip`
- verifier errors: zero
- unmasked linked comparison: 639/1554 differing bytes

The unmasked linked count includes all relocation/address operands and then expands after the 13-byte structural shift, so it is not a measure of semantic distance. No masks were added because the candidate is not structurally exact.

## Follow-up target

A follow-up source-shape pass should focus only on making the random-frame destination expression reload `[ebx]` while preserving `CX` as the short accumulator. If that register choice converges, the duplicated predecessor argument preparation in the state-4 redraw block should follow naturally and remove the full 13-byte gap.
