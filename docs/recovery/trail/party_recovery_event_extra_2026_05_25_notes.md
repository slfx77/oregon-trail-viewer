# OtRunPartyRecoveryEvent extra WIP notes - 2026-05-25

Target: `OtRunPartyRecoveryEvent`, original RVA `0x000165f0`, size `0x8b`.

Owned WIP TU: `src/otwin/_recovery/trail/party_recovery_event_extra_wip.cpp`.

The active manifest symbol remains the pre-existing
`@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4`; this pass did not edit
the manifest or backlog.

Extra candidate symbols tried:

- `@OtRunPartyRecoveryEvent_000165f0_ExtraIndexOuter@4`: 120/139 raw diff.
- `@OtRunPartyRecoveryEvent_000165f0_ExtraVolatileFlags@4`: 134/139 raw diff.
- `@OtRunPartyRecoveryEvent_000165f0_ExtraByteOffsetFlags@4`: 113/139 raw diff.
- `@OtRunPartyRecoveryEvent_000165f0_ExtraNoSharedSend@4`: 127/139 raw diff.
- `@OtRunPartyRecoveryEvent_000165f0_ExtraGlobalOptOff@4`: 135/139 raw diff.
- `@OtRunPartyRecoveryEvent_000165f0_ExtraRegisterByteOffset@4`: 113/139 raw diff.
- `@OtRunPartyRecoveryEvent_000165f0_ExtraSplitFlagAccess@4`: 113/139 raw diff.
- `@OtRunPartyRecoveryEvent_000165f0_ExtraShortSubscript@4`: 113/139 raw diff.

Closest extra candidates tie the existing WIP at 113/139. The hard mismatch is
not maskable: VC4 still emits
`movsx eax,di; lea ebp,[esi+eax*4+2a]; cmp [ebp],ebx` and later
`mov [ebp],0`, while the original uses `movsx ebp,di` and scaled memory
operands `[esi+ebp*4+2a]` for both compare and clear. The remaining address,
direct-call, and IAT bytes are not worth masking until that register/instruction
shape is solved.

## 2026-06-02 agent-party-recovery retry

Built with `tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc
-VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\agent-party-recovery
-DefaultOptimization /Od -SemanticOptimization /O1`.

Retained-source result:

- Active symbol `@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4`
  is candidate RVA `0x0005c7c0`, residual `113/139`.
- Raw diff offsets:
  `0xf, 0x10, 0x15, 0x16, 0x17, 0x18, 0x1a, 0x1b, 0x1c,
  0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
  0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e,
  0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x38,
  0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41,
  0x42, 0x43, 0x44, 0x45, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e,
  0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,
  0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f, 0x60,
  0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
  0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70, 0x71, 0x72,
  0x73, 0x74, 0x75, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c,
  0x7d, 0x7e, 0x7f, 0x80, 0x81, 0x82, 0x83, 0x84, 0x85,
  0x86, 0x87, 0x88, 0x89, 0x8a`.

Transient probes were not retained because none improved the best residual:
local-pending temporaries, split typed access, short-index local pending,
temporary member-name local, `optimize("a")`/`optimize("p")` scoped forms,
cast-through-void, offset-base reload, volatile field, direct volatile byte
offset, and volatile pointer plus a register `one` constant.

The only new diagnostic signal came from the existing volatile-pointer style:
it can get the original `movsx ebp,di` index and scaled access form, but only by
caching `event + 0x2a` in EBX and switching the flag/message-count compares to
immediates. That loses the original `ebx = 1` role and regresses to 134/139, so
it is not a mask-only path. No byte-identical or mask-valid candidate was found.
