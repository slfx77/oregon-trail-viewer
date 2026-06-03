// Notes-only dossier for OtRunPartyRecoveryEvent @ 0x004165f0.
//
// Do not compile this file into the match candidate. Promotion remains owned by
// the main agent after a byte-identical semantic candidate is found.

#if 0

Target:
- Symbol: OtRunPartyRecoveryEvent
- Original RVA: 0x000165f0
- Size: 0x8b / 139 bytes
- Current manifest row: @OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4
- Exact scaffold: src/otwin/_exact/trail/exact_promotions.cpp
- Readable subsystem source: src/otwin/trail/event_handlers.cpp
- Isolated WIP: src/otwin/_recovery/trail/party_recovery_event_wip.cpp
- Current WIP candidate symbol:
  @OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4

Behavior:
- Prime the active trail event context.
- Iterate five party member slots.
- For each pending recovery flag equal to 1:
  - Set the trail text argument to party_member_names[index].
  - Format string 0x2c8.
  - Clear the pending flag.
  - Send the trail-event message when there are living party members or the
    event's message_count is 1.

Known dependencies:
- g_journeyState: party member names at +0xc0, 15 bytes per name.
- TrailEventRunner pending flags at +0x2a, message_count at +0x06.
- g_trailEventRuntimeState.first_argument / OtSetTrailEventTextDependency.
- OtCountLivingPartyMembers_RealCpp(g_journeyState).
- PTR_SendMessageA_0040feb0(g_trailEventDialogWindow, 0x477, message_count,
  g_trailEventMessageBuffer).

Current best residual:
- Historical exact-scaffold baseline matched before this row was redirected to
  the WIP semantic symbol. This lane did not edit the shared manifest/backlog.
- 2026-06-02 retained-source build in artifacts/otmatch/agent-party-recovery:
  active WIP semantic candidate is candidate RVA 0x0005c7c0 and reports
  113/139 differing bytes raw, mostly because the diff tool counts relocation
  and direct-call operands.
- The hard, non-maskable class starts at the loop body:
  original:
    0f bf ef             movsx ebp,di
    39 5c ae 2a          cmp [esi+ebp*4+2a],ebx
    ...
    c7 44 ae 2a 00...    mov [esi+ebp*4+2a],0
    ...
    7c 8d                jl loop
  current WIP:
    0f bf c7             movsx eax,di
    8d 6c 86 2a          lea ebp,[esi+eax*4+2a]
    39 5d 00             cmp [ebp],ebx
    ...
    c7 45 00 00...       mov [ebp],0
    ...
    7c 8c                jl loop
- This is not maskable: it changes register roles and instruction shape. The
  one-byte loop displacement drift follows from the cached-address form.

Focused shaping attempts tried in party_recovery_event_wip.cpp:
1. Marked party_member_event_pending as volatile int[5].
   Result: no object-code change; VC4 still cached the flag address in EBP.
2. Replaced array access with explicit byte-offset reinterpret_cast expressions
   at +0x2a + index * 4.
   Result: no object-code change; optimizer normalized the expression back to
   the cached-address lvalue.
3. Made member_index a register int and restored readable array access.
   Result: no object-code change; EBP still holds the flag address, not index.
4. 2026-06-02 transient probes separated the pending load from the clear,
   varied typed/byte-offset access, toggled optimize("a") and optimize("p"),
   and tried volatile field/direct volatile byte-offset forms.
   Result: no retained source form beat the 113/139 tie.
5. The pre-existing volatile-pointer probe remains diagnostically useful:
   VC4 emits `movsx ebp,di` and scaled accesses, but caches `event + 0x2a`
   in EBX and changes the comparisons to immediates. That trades away the
   original's `ebx = 1` role and regresses to 134/139.

Sibling check:
- OtRunBrokenWagonAxleEvent WIP @ 0x000172d0 remains 90/113 raw residual.
- Its hard class is similar: original preserves journey in ECX, flags pointer
  in EDI, and spare flag in DX; current WIP picks EDX for the flags pointer and
  DI for the spare flag, with earlier source-register drift around g_journeyState.
- Likely common residual for this compact trail-event lane: VC4 source shape is
  semantically correct but consistently chooses cached lvalue/pointer register
  roles that differ from the original compiler input. The remaining bytes are
  not address masks until that register-role/scheduling choice is solved.

No byte-close candidate found in this pass. No masks are proposed.

#endif
