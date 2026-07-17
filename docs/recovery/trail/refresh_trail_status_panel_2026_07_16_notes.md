# OtRefreshTrailStatusPanel policy-clean VC4 audit

Target: `Oregon32.exe`, VA `0x0042d5d0`, RVA `0x0002d5d0`, size
`0x644` (1604 bytes, 557 instructions).

Measured baseline:

- Artifact: `a/checkpoint50_integrated_vc40_v9`
- Candidate: `TrailStatusPanelState_0042d5d0_ProductWip::OtRefreshTrailStatusPanel_0042d5d0_ProductWip`
- Canonical raw result: 382 differing bytes out of 1604; the manifest row has no mask.
- An isolated VC4 `/O1` compile produces a `0x639`-byte, 553-instruction function.

The raw score understates the recovered source shape. From `+0x000` through
`+0x588`, every instruction and branch byte matches. All 205 raw differences
in that prefix are contained in 56 authentic COFF relocation operands (224
operand bytes total; some linked bytes happen to agree). Those relocations are
the expected globals, IAT slots, string addresses, CRT/direct calls, gauge and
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
Policy-clean VC4 /O1 WIP: instruction-exact through +0x588 apart from 56 authentic relocation operands (205 raw differing bytes); closure is blocked at +0x589 by an original dead 40-byte stack-buffer clear and by the coupled motion-tail register/push lowering. No dead-code or mask-expansion workaround accepted.
```

## 2026-07-17 bounded follow-up

One additional policy-clean AST was identified and compiled with the official
source-shape runner: the nested motion-state conditional was passed directly
as `SetWindowTextA`'s second argument, with a comma assignment retaining the
lazy route-stop flag load. This was not one of the earlier branch-local or
inline-helper forms.

VC4 emitted exactly the retained 382 differing bytes at exactly the same
offsets. The runner restored the source and reproduced the boundary object,
candidate, and map. The lane is therefore paused, not frozen. Revisit only if
new semantic evidence explains the late clear or establishes a genuinely
different helper/lifetime boundary; formatting or macro permutations of the
same AST are not new hypotheses.
