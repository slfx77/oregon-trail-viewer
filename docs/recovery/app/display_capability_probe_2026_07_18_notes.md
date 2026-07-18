# Indexed-display capability probe recovery — 2026-07-18

Target: `OtProbeIndexedDisplayCapability`, `Oregon32.exe` RVA `0x00003480`,
78 bytes / 29 instructions.

The retained Product implementation initializes the indexed-color flag,
acquires the main-window DC, checks `BITSPIXEL == 8` and `RC_PALETTE`, clears
the flag when either requirement fails, and releases the DC. It is ordinary
VC4-compatible C++ and contains no assembly, embedded machine bytes, fake
dependencies, unreferenced helper bodies, or volatile register shaping.

## Ownership consolidation

The previous exact result depended on placing an unreferenced duplicate of the
probe before the credited body. That compiler-entropy scaffold was removed and
the row was honestly demoted to WIP.

The original executable places five recovered main-window helpers as a
consecutive RVA cluster at `0x3320`, `0x3390`, `0x3410`, `0x3470`, and
`0x3480`. Their layouts and behavior are consistent with one
main-window/controller owner, so the Product tree now retains those five real
bodies in original-RVA order in
`src/otwin/app/main_window_transition_runtime.cpp`. This is an
evidence-motivated source-boundary reconstruction; RVA adjacency does not by
itself prove the original object-file boundary.

A bounded diagnostic that omitted the `0x3410` body closed the target
identically. The result therefore does not depend on that particular helper or
on an unreferenced duplicate. The consolidation also removes duplicate class,
global, import, and function ownership from three standalone files while
preserving the accepted `0x3320`, `0x3390`, `0x3410`, and `0x3470` identities.

## Verification

The integrated VC4 `/O1` body aligns all 29 original instructions with no
drift or structural mismatch: 24 instructions are raw-exact and five differ
only in complete four-byte address operands. COFF relocation evidence identifies
the five operands as:

- offsets `2-5` and `55-58`: `g_usesIndexedColorDisplay`;
- offsets `21-24`: imported `GetDC`;
- offsets `32-35`: imported `GetDeviceCaps`; and
- offsets `70-73`: imported `ReleaseDC`.

The manifest masks exactly those 20 bytes. The schema-4 matcher accepts the
row with all 58 unmasked bytes exact, and the strict original-image mask audit
classifies every range as a complete validated address operand.

Full-manifest verification reports 732 accepted rows, 124 expected WIP
mismatches, one matching but uncredited WIP, and zero verifier errors. The four
accepted predecessor identities and the neighboring `0x34d0` dialog teardown
remain accepted. Policy-compliant coverage increases by 29 instructions from
`33,146 / 64,499` (51.39%) to `33,175 / 64,499` (51.43%).

## Deferred ABI cleanup

A follow-up trial replaced the repeated consumer declarations with one shared
packed header and removed the older unreferenced `0x3470` implementation from
`utility_stubs.cpp`. That broader cleanup regressed this probe and
`OtSyncTrailActionControls_0002d080`, so it was fully restored under the
zero-regression rule. Canonicalizing those layout-equivalent declarations and
retiring the legacy duplicate remain a separate bounded cleanup; they must not
be mixed into another promotion without a full-manifest retest.

## Evidence

- Integrated VC4 build and schema-4 results:
  `artifacts/otmatch/sessions/55pct-v10/lanes/display-authentic-tu-integration/vc40/`
- Instruction/relocation diagnostic:
  `artifacts/otmatch/sessions/55pct-v10/lanes/display-authentic-tu-integration/display-probe-disasm.json`
- Five-real-body and omit-`0x3410` diagnostics:
  `artifacts/otmatch/diagnostics/display-authentic-tu-20260718/`
- Candidate object SHA-256:
  `17d95681dbb477b47bf55394a1dd59f94357528b8fb046299b819960faf6e26c`
- Retained source SHA-256:
  `f898d144ef7227361031e4dff11004116b9bfd5e5f45ff042f30545475c0973b`
