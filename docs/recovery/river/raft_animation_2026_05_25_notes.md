# OtRiver_TickRaftAnimation source-shaping notes

Target: `OtRiver_TickRaftAnimation` at original VA `0x00426ad0`
(`OriginalRva 0x00026ad0`, size `0x95`).

Selected candidate symbol:
`?OtRiver_TickRaftAnimation_00426ad0_RealCpp@RaftAnimationState_00426ad0@@QAEXPAX@Z`.

Final checked source shape is the direct-import product candidate in
`src/otwin/river/river_raft_animation.cpp`.

Final linked byte diff:

- Raw residual: `16/149`
- Diff offsets: `0x7, 0x8, 0x9, 0xa, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x42, 0x43, 0x44, 0x45`
- Legitimate mask candidates: `0x7-0xa` for the `timeGetTime` IAT operand,
  and `0x42-0x45` for the `StretchDIBits` IAT operand.
- Non-mask blocker: `0x18-0x1f`.

The blocker is the first `StretchDIBits` argument setup schedule. Original
emits:

```asm
push 0CC0020h
mov  ecx,dword ptr [esi+38h]
```

The best readable C++ shape emits:

```asm
mov  ecx,dword ptr [esi+38h]
push 0CC0020h
```

Source-only probes attempted:

- Removed the cached `bits` local and passed `state->bitmap_bits` directly.
  This got the raster-op push first, but worsened the first call to `29/149`
  by moving the timestamp store, bitmap-info load, and later constant pushes.
- Assigned `bits` in the `usage` argument with a comma expression. VC4 reduced
  this to the same worse direct-member schedule.
- Moved the timestamp store before the `bits` local. Same `29/149` schedule.
- Tried `const` and `volatile` local forms. `const` matched the 16-byte
  baseline; `volatile` added stack traffic.
- Tied the timestamp store and bitmap-bit load in the local initializer. This
  matched the worse direct-member schedule.
- Tried `#pragma optimize("g", off)` and `#pragma optimize("a", on)`.
  Both changed the prologue/register allocation too broadly.
- Tried an explicit frame-index local with direct bitmap members. This changed
  register roles and shortened the function, so it is not viable.
- Added focused extra WIP variants in
  `src/otwin/_recovery/river/river_tick_raft_animation_extra_wip.cpp` to alter
  local/register pressure around the first `StretchDIBits` call:
  non-register `bits`, `const` bits, register and stack `raster_op`, split
  SRCCOPY expression, volatile bits, direct `dc`, non-register
  `state`/`tick`/`elapsed`, raw offset load from `state + 0x38`, and an
  explicit `bits_slot`.
- Best extra symbols from the isolated VC4 `/O1` probe remain raw `16/149`:
  `Extra4`, `Extra7`, and `Extra13` all produce diff offsets
  `0x7 0x8 0x9 0xa 0x18 0x19 0x1a 0x1b 0x1c 0x1d 0x1e 0x1f
  0x42 0x43 0x44 0x45`.
- The full candidate build was blocked during this pass by unrelated dirty
  audio WIP (`src/otwin/_recovery/audio/open_midi_audio_file_cd60_wip.cpp`:
  `path` undeclared). The raft extra TU was compiled and linked in isolation
  with VC4 `/O1` for symbol-level comparison.

Conclusion: no no-ASM source-only variant found in this pass byte-closes the
function. Do not mask `0x18-0x1f`; it is real instruction-schedule drift, not
relocation/IAT/direct-call data.

## 2026-05-26 follow-up

Fresh candidate build: `artifacts/otmatch/vc40-raft-20260526`.

Rechecked current best:

- Symbol:
  `?OtRiver_TickRaftAnimationAlt11_00426ad0_RealCpp@RaftAnimationState_00426ad0@@QAEXPAX@Z`
- Raw residual: `16/149`
- Diff offsets:
  `0x7 0x8 0x9 0xa 0x18 0x19 0x1a 0x1b 0x1c 0x1d 0x1e 0x1f 0x42 0x43 0x44 0x45`
- Legal mask candidates remain only `0x07-0x0a` for the `timeGetTime` IAT
  operand and `0x42-0x45` for the `StretchDIBits` IAT operand.
- Hard bytes remain `0x18-0x1f`:
  original `68 20 00 cc 00 8b 4e 38`, candidate
  `8b 4e 38 68 20 00 cc 00`.

Additional in-file probes were built in isolated artifact dirs and then removed
because none improved the best residual:

- `Alt12`: delayed bitmap-bits assignment using
  `*(void* volatile*)((char*)state + 0x38)` in the `usage` argument.
  Result: same `16/149` as `Alt11`.
- `Alt13`: delayed bitmap-bits assignment using a volatile pointer-to-member
  cast. Result: same `16/149` as `Alt11`.
- `Alt14`: volatile bitmap-bits slot local. Result: worsened to `22/149`
  because it changed saved-DC and IAT-call register allocation.
- `Alt15`: made the raster-op argument a comma expression that mentions
  `bits`. Result: same `16/149`.
- `Alt16`: register `raster_op` local. Result: same `16/149`.
- `Alt17`: stack `raster_op` local. Result: same `16/149`.
- `Alt18`: scoped `#pragma optimize("s", on)` / `("t", off)` around the
  `Alt11` source shape. Result: broad drift, `129/149`.

No exact-closing no-ASM source shape was found in this follow-up. The best
residual is still `Alt11` with only the two IAT operands maskable and the
first-call `push SRCCOPY` / `mov ecx,[esi+38h]` ordering as the non-maskable
blocker.

## 2026-05-27 — re-confirmed scheduler blocker

The 8 bytes at `0x18-0x1f` are identical instructions in reversed order: VC4
schedules the memory load before the constant push to overlap with the next
i486 pipeline stage. No source shape that ChatGPT tried (volatile bits slot,
const-qualified pointer, comma-expression raster op, register/stack raster
op locals, scoped pragmas) defeats the scheduler. Accepting `Alt11 16/149`
as the best-known shape; tracking the residual as scheduler-drift rather
than continuing source-shape probes.

## 2026-06-02 — agent-raft-tick-2 full-candidate sweep

Fresh candidate build: `artifacts/otmatch/agent-raft-tick-2`.

The current manifest symbol still measures `16/149`:

- Symbol:
  `?OtRiver_TickRaftAnimation_00426ad0_RealCpp@RaftAnimationState_00426ad0@@QAEXPAX@Z`
- Candidate RVA: `0x00048ec0`
- Diff offsets:
  `0x7 0x8 0x9 0xa 0x18 0x19 0x1a 0x1b 0x1c 0x1d 0x1e 0x1f 0x42 0x43 0x44 0x45`
- Legal decimal mask ranges remain only `7-10` for the `timeGetTime` IAT
  operand and `66-69` for the `StretchDIBits` IAT operand.
- Hard decimal bytes remain `24-31`: original
  `push 0CC0020h; mov ecx,dword ptr [esi+38h]`, candidate
  `mov ecx,dword ptr [esi+38h]; push 0CC0020h`.

Full linked variant sweep found no byte-identical or mask-only-valid source
candidate. The best linked shapes were all the same `16/149` residual:
base `0x00048ec0`, `Alt6` `0x000490a0`, `Alt11` `0x00049140`,
`Alt8` `0x00049280`, `Extra6` `0x0004a2d0`, `Extra9` `0x0004a4b0`,
`Extra12` `0x0004a690`, `Extra15` `0x0004a870`, `Extra18`
`0x0004aa50`, `Extra21` `0x0004ac30`, and `Extra30` `0x0004b1d0`.

`Alt5` proves VC4 can put `push 0CC0020h` first when the first call passes
`state->bitmap_bits` directly, but that form moves the timestamp store and
bitmap-info load earlier and swaps the saved DC/IAT registers, regressing the
full function to `34/149`. In the fresh full-candidate build, older isolated
extra probes `Extra4`, `Extra7`, and `Extra13` are `22/149` because they use
the same swapped EBX/EDI call-register shape.
