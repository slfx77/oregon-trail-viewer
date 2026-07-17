# OtCreateInitHuntDialogState policy-clean VC4 audit

Target: `Oregon32.exe` RVA `0x000122b0`, size `0x428` (1064 bytes,
288 instructions).

The retained Product source is
`src/otwin/hunt/create_init_hunt_dialog_state.cpp`, compiled by Visual C++ 4.0
with `/O1 /GX`.  It models the authentic `0x1cc` state, four nontrivial
positioned-bitmap members, resource loads, target selection, and twenty
sprite allocations.  The candidate main body is `0x427` bytes and 287
instructions.  The current strict linked verifier reports 522/1064 differences with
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
Product graph. The later `55pct-v3` Product additions moved linked targets
again. The retained VC4 object remains byte-identical, while four constructor
REL32 operands each gained one incidental matching byte. The strict count is
therefore 522/1064 rather than 526/1064; this is relocation coincidence, not a
source or structural improvement. The current candidate PE is
`2e1f25963d750e1670a71edb7f7e7eb04718b48d81a47e643d108ff8fc8e148c`;
the current function SHA-256 is
`cbbba92d1a5e00b3e62c4d7d4c5f6cb20edb0fcdda026eb7f1730f314619c6b0`.
This refresh changes freeze provenance only, not the disposition or source.
