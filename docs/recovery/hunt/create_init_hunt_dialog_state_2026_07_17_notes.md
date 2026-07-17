# OtCreateInitHuntDialogState policy-clean VC4 audit

Target: `Oregon32.exe` RVA `0x000122b0`, size `0x428` (1064 bytes,
288 instructions).

The retained Product source is
`src/otwin/hunt/create_init_hunt_dialog_state.cpp`, compiled by Visual C++ 4.0
with `/O1 /GX`.  It models the authentic `0x1cc` state, four nontrivial
positioned-bitmap members, resource loads, target selection, and twenty
sprite allocations.  The candidate main body is `0x427` bytes and 287
instructions.  The strict linked verifier reports 526/1064 differences with
no mask; most earlier differences are authentic address, call, import, and EH
operands, followed by a one-byte suffix shift.

The only structural instruction deficit begins at `+0x294`.  The original
loads the selected-target array address into `ecx`, later copies it with
`mov edi,ecx`, and performs the first initialization store through `[ecx]`.
The candidate assigns `edi` immediately and initializes the array through
EBP-relative operands, omitting the two-byte copy while using a one-byte-longer
first store.  The net result is one missing instruction and one byte.

Thirty-six retained isolated artifacts already cover RAII, calling
convention, cursor/import, scan-pointer, initialization-base, selection
aggregate, writer, reference, and optimization variants.  The 2026-07-17
bounded pass added the two remaining evidence-led forms:

1. a distinct `selected_init` pointer interleaved with target-table writes;
2. `selected_scan` reuse plus the only untried declaration-order swap.

Both remained `0x427`/287, retained `lea edi,[ebp-38h]`, omitted
`mov edi,ecx`, and hoisted the array address before `target_table[4]`.  The
Product source was restored exactly.  No ASM, volatile, fake dependency,
stale recovery probe, or mask was used.

Revisit only with new evidence for an authentic selected-target aggregate,
initializer abstraction, or caller-visible alias that requires VC4 to retain
both `ecx` and `edi` array bases.

The 2026-07-17 semantic-cleanup link changed this maskless function's linked
snapshot hash after an authentic Hunt member-ABI correction elsewhere in the
Product graph. A fresh extraction confirms the residual is still exactly
526/1064 and the retained source hash is unchanged. The current candidate PE
is `cd618227a7b757051455063969a47937262c8a8b375fe2d8389b4d33aa0f940c`;
the current function SHA-256 is
`dc2b2bde1b5e4fa5a8fbf177433dbf9e87a2038d124430ee971a0a729322ddb3`.
This refresh changes freeze provenance only, not the disposition or source.
