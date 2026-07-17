# OtRefreshTrailStatusPanel policy-clean VC4 audit

Target: `Oregon32.exe`, VA `0x0042d5d0`, RVA `0x0002d5d0`, size
`0x644` (1604 bytes, 557 instructions).

Measured baseline:

- Artifact: `a/checkpoint50_integrated_vc40_v9`
- Candidate: `TrailStatusPanelState_0042d5d0_ProductWip::OtRefreshTrailStatusPanel_0042d5d0_ProductWip`
- Canonical raw result: 383 differing bytes out of 1604; the manifest row has no mask.
- An isolated VC4 `/O1` compile produces a `0x639`-byte, 553-instruction function.

The raw score understates the recovered source shape. From `+0x000` through
`+0x588`, the first 500 of 557 instructions and every branch byte match. The
prefix contains 53 authentic COFF relocation operands covering 212 operand
bytes, of which 205 currently differ. The complete `.otsem` section contains
66 relocations: 53 in the prefix and 13 in the divergent tail. They are the
expected globals, IAT slots, string addresses, CRT/direct calls, gauge and
caption calls, and the accepted party-health member dependency.

The first non-relocation divergence is at `+0x589`. The original performs:

```text
lea edi,[esp+14h]
xor eax,eax
mov ecx,0Ah
rep stosd
```

This clears the 40-byte desired-text buffer after its final use. No subsequent
instruction reads that buffer. Reintroducing the clear would therefore be dead
source written only to shape the binary, which is outside the pure semantic C++
policy.

The following motion-text tree has a second VC4 source-shape tradeoff:

- The retained readable selection emits `this` through `eax`, flags through
  `cx/cl`, and `mov imm32` arms followed by one common `push eax`.
- Branch-local `SetWindowTextA` source retains the exact `ebx` owner and `ebp`
  cached-`GetDlgItem` roles in the matching prefix, but still emits the
  nonmatching `eax` and `cx/cl` tail schedule.
- Moving the branch tree into an inline helper recovers the original `ecx`,
  `ax/al`, and branch-local `push imm32` tail family, but globally swaps the
  long-lived owner/import roles (`ebp`/`ebx`) throughout the otherwise exact
  prefix.

No ASM, `register`, `volatile`, fake dependency, null call, dummy work, or mask
expansion closes both constraints. Keep this row as policy-clean Product WIP;
do not promote it. Suggested manifest note:

```text
Policy-clean VC4 /O1 WIP: instruction-exact through +0x588 apart from 53 authentic relocation operands (205 raw differing bytes); closure is blocked at +0x589 by an original dead 40-byte stack-buffer clear and by the coupled motion-tail register/push lowering. No dead-code or mask-expansion workaround accepted.
```

## 2026-07-17 bounded follow-up

One additional policy-clean AST was identified and compiled with the official
source-shape runner: the nested motion-state conditional was passed directly
as `SetWindowTextA`'s second argument, with a comma assignment retaining the
lazy route-stop flag load. This was not one of the earlier branch-local or
inline-helper forms.

VC4 emitted the same structural residual at exactly the same
offsets. The runner restored the source and reproduced the boundary object,
candidate, and map.

## 2026-07-17 freeze audit

A final evidence audit reconciled the earlier retained notes and artifacts:
seven Wip source shapes, four Probe A-D shapes, and the official
direct-conditional trial are twelve distinct compiled policy-clean
hypotheses, rather than the stale count of three.

The strongest historical member-helper form plus the trailing clear,
retained as `a/rts15.obj`, reaches the original 0x644-byte, 557-instruction
size and the AX/AL, branch-local-push tail family. Its 42 remaining
non-relocation instruction-byte differences are all explained by a
deterministic swap of the long-lived owner and GetDlgItem EBX/EBP roles across
the otherwise exact prefix. Direct forms without the prohibited clear preserve
those roles but produce a 0x63a-byte body, ten bytes short. The
direct-plus-clear `a/rts1.obj` frontier retains the wrong EAX/CX tail and emits
a 0x647-byte body, three bytes longer than the original 0x644-byte body. The
clear itself is a 13-byte, four-instruction operation whose result is never
read.

The current schema-4 snapshot is 384/1604 with no mask, candidate
function SHA-256
`aef657e73ba073bf75cd759c323b364f7fa896d313a1eb955a4be7a1d6cf07ee`.
The source is unchanged. With twelve distinct compiled forms and no new
semantic closure hypothesis, the lane is frozen. Revisit only with authentic evidence
for a different helper boundary, buffer lifetime, or owner allocation that
naturally explains both the late clear and tail schedule; do not retry the
exhausted direct, inline-helper, or member-helper families.

The `55pct-v3` refresh changed the linked count from 383 to 384 while retaining
a byte-identical VC4 object. Three moved address/call operands account for the
net change: `_strncpy` and the party-health helper each lost one incidental
matching byte, while the motion string gained one. This is relocation drift,
not a source-shape regression or a reason to reopen the lane.

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`f1a87ad764fb58d1695a58c895fff7cea6ccbacd453dd30c545b68f2a352bf64`).
The hard-offset set remains 384/1604; only linked operand values changed. The
refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`d89006a1f875c091789b1af7c206d1ce7bd7a2acd74bb0b5e5c955e87634d490`.
This is provenance-only rebinding; the freeze disposition is unchanged.
