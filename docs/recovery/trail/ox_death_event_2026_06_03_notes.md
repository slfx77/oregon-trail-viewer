# OtRunOxDeathEvent 0x004164f0 notes, 2026-06-03

Target:

- Original row: `OtRunOxDeathEvent_000164f0`, Oregon32.exe RVA
  `0x000164f0`, size `0xca` / 202.
- Active manifest symbol:
  `?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ`.
- Active WIP source remains
  `src/otwin/_recovery/trail/ox_death_event_80pct_wip.cpp`.

Validation:

- Built with Legacy MSVC from `C:\msdev`, `/Od` default and `/O1`
  semantic, output under `artifacts/otmatch/agent-ox-death-20260603`.
- The added disabled probe TU plus concurrent untracked WIP files pushed the
  normal long repo path over the VC4 linker command length limit. Final
  default validation was built through a short `subst` repo root and still
  wrote the requested relative artifact path.
- Final active diff:
  candidate RVA `0x0005add0`, raw `79/202`.

Final active diff offsets:

`0x7 0x8 0x11 0x12 0x13 0x14 0x16 0x17 0x18 0x19 0x1b 0x1c 0x1d 0x1e 0x2a 0x2b 0x2c 0x2d 0x2e 0x2f 0x30 0x31 0x32 0x34 0x35 0x36 0x3b 0x3c 0x3d 0x3e 0x3f 0x40 0x41 0x42 0x43 0x44 0x45 0x46 0x47 0x48 0x4a 0x4c 0x4d 0x4e 0x4f 0x50 0x51 0x56 0x5b 0x5f 0x63 0x66 0x70 0x78 0x7b 0x7e 0x7f 0x80 0x81 0x92 0x93 0x94 0x95 0x97 0x98 0x99 0x9a 0xa8 0xa9 0xaa 0xab 0xb4 0xb5 0xb6 0xb7 0xc1 0xc2 0xc3 0xc4`

Mask assessment:

- Legal mask-only operand ranges in the active shape are:
  `0x07-0x0a`, `0x11-0x14`, `0x16-0x19`, `0x1b-0x1e`,
  `0x2a-0x2d`, `0x7e-0x81`, `0x92-0x95`, `0x97-0x9a`,
  `0xa8-0xab`, `0xb4-0xb7`, and `0xc1-0xc4`.
- The remaining bytes are not maskable. They include opcode, register, and
  instruction-schedule drift in the central state update, not only
  relocation/IAT/direct-call/global operands.

Disabled probe TU:

- Added `src/otwin/_recovery/trail/ox_death_event_20260603_wip.cpp`.
- It compiles to an empty object by default.
- Probe macros:
  `OTWIN_ENABLE_OX_DEATH_20260603_BASELINE`,
  `OTWIN_ENABLE_OX_DEATH_20260603_STATE_FIRST`,
  `OTWIN_ENABLE_OX_DEATH_20260603_FLAG_SPLIT`, and
  `OTWIN_ENABLE_OX_DEATH_20260603_POINTER_TRIPLET`.

Probe results:

- In the isolated 20260603 TU, the same-source baseline, split flag-mask, and
  pointer-triplet forms all landed at `144/202`. The state-first form landed
  at `168/202`.
- The isolated TU is not allocator-equivalent to the active
  `ox_death_event_80pct_wip.cpp` TU: even the same-source baseline moved the
  ox-count accumulator to `bp` and shortened the function to `0xc9` bytes.
  Treat these probes as negative evidence only.

Current blocker:

- Original central block keeps `ebp` as the ox-count pointer, reloads
  `g_journeyState` into `edi` before the count load, uses `dx` as the
  decremented ox-count accumulator, uses `ebx` for `&route_stop_flags`, keeps
  route flags in `cx`, and computes the no-oxen mask in `ax`.
- Active candidate keeps `ebp` as the ox-count pointer but uses `bx` as the
  ox-count accumulator, delays the second `g_journeyState` reload until after
  the decrement, uses `eax/ecx` for the state/flag pointer pair, keeps route
  flags in `dx`, and computes the mask in `di`.
- This remains a non-maskable allocator/schedule blocker, so the candidate is
  not promotable.
