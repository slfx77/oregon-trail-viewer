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
