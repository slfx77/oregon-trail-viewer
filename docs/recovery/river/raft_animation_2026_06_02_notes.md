# OtRiver_TickRaftAnimation 2026-06-02 notes

Target: `OtRiver_TickRaftAnimation` at original VA `0x00426ad0`
(`OriginalRva 0x00026ad0`, size `0x95`).

Accepted source-shaping candidate:

- Source: `src/otwin/river/river_raft_animation.cpp`
- Symbol:
  `?OtRiver_TickRaftAnimation_00426ad0_RealCpp@RaftAnimationState_00426ad0@@QAEXPAX@Z`
- Build artifact: `artifacts/otmatch/agent-raft-tick-final`
- Candidate RVA in that artifact: `0x00049680`

The new closing lever is a scoped `#pragma optimize("w", on)` around only the
active product function. This reproduces the original first-call argument
schedule:

```asm
push 0CC0020h
mov  ecx,dword ptr [esi+38h]
```

Final raw diff:

- Differences: `8/149`
- Diff offsets:
  `0x7 0x8 0x9 0xa 0x42 0x43 0x44 0x45`
- Proposed manifest mask ranges, decimal: `7-10 66-69`
- Same ranges, hex: `0x07-0x0a 0x42-0x45`

Mask legality:

- `0x07-0x0a`: `timeGetTime` IAT operand in
  `call dword ptr ds:[imm32]`.
- `0x42-0x45`: `StretchDIBits` IAT operand in
  `mov edi,dword ptr ds:[imm32]`.
- All opcode, register, branch, stack-displacement, and immediate semantic
  bytes now match. No non-relocation bytes remain.

Probes checked during this pass:

- Current `artifacts/otmatch/vc40` baseline remained `16/149`.
- Global `/G3` and `/G4` builds remained `16/149`.
- Global `/G5` regressed to `126/149`.
- Global `/O2` remained `16/149`.
- Global `/Ow` proved the active source could reach mask-only `8/149`.
- A recovery-TU scoped `/Ow` probe was disabled because it fixed the schedule
  but swapped target-DC and `StretchDIBits` registers, leaving `14/149`.

Current full-manifest sanity run against the unedited manifest reported
`181/856` failures in the dirty shared worktree. `OtRiver_TickRaftAnimation`
still fails there only because `tools/otmatch/functions.vc40-real-cpp.csv`
does not yet include the two legal mask ranges above; that manifest is owned by
the main agent and was not edited in this pass.

## 2026-07-16 policy-clean promotion

The legacy exact shape still used `register` source hints, so the function was
recovered again under the stricter Product policy.  Four ordinary semantic
types now make the GDI contract explicit: a destination handle, RGB bitmap
color usage, the `SRCCOPY` raster operation, and the raft frame dimensions.
All are used by the two blits and optimize away under stock VC4 `/O1`; there is
no `register`, `volatile`, ASM, dummy work, or translation-unit-only helper.

The resulting 149-byte body reproduces the original EBX destination-DC and EDI
`StretchDIBits` allocation.  A focused linked comparison passes all 141
directly compared bytes.  Strict mask audit validates both four-byte ranges
(`7-10` and `66-69`) as complete import address operands, with zero debt.
Focused evidence is retained under `a/root_raft_semantic_types.*` and
`a/root_raft_focused_*` (ignored build output).
