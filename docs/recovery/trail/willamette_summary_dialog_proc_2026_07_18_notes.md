# Willamette summary dialog callback source-shape notes

OtWillametteValleySummaryDialogProc_00024f50 remains Product C++ WIP at
original RVA 0x00024f50. The 55pct-v5 baseline had 919 raw differences across
the 1089-byte function.

## Retained 55pct-v5 shape

The retained source makes two semantic details explicit:

- all twenty USER32/GDI32 declarations use dllimport, matching the original
  indirect IAT call ABI; and
- the unknown-message, destroy, and WM_COMMAND zero-return paths share an
  explicit lexical default label.

The combined dllimport-default-goto-return variant reduces the authoritative
raw residual from 919 to 579 bytes. The source remains ordinary C++ and keeps
the original observable callback behavior.

Retained source SHA-256:
d622cda64db2e6ad697c0b80b48edc0e2956b21eca74a75d2655ea438fa880d7.

Evidence is under:

- artifacts/otmatch/sessions/55pct-v5/lanes/a003-willamette-callback/
  followup-results.csv
- artifacts/otmatch/sessions/55pct-v5/lanes/a003-willamette-callback/
  followup-results.evidence.json

## Rejected/redundant shapes

- Adding dllimport without first anchoring the early default epilogue shifts
  the body and regresses the raw score to 991.
- Merely moving default to the first lexical switch label compiles
  byte-identically to the baseline.
- Explicit gotos without dllimport improve only to 881.
- Recasting the WM_COMMAND control ID as signed short regresses the combined
  result from 579 to 586.

Do not repeat these dimensions without new disassembly evidence. The next
batch should start from the retained 579-byte candidate and target only the
remaining structural islands.

## DRAWITEM structural follow-up

The current candidate object covers `0x438` of the original `0x441` bytes, so
the full-span structural verifier correctly fails closed on a nine-byte
shortfall. A common-prefix audit showed that the original WM_DRAWITEM block is
17 bytes longer, while its direct signed-short WM_COMMAND comparison is nine
bytes shorter. Three focused, ordinary-C++ shapes tested that size ledger:

| Shape | Raw/hard residual | Candidate size |
| --- | ---: | ---: |
| Retained baseline | `579/1089` | `0x438` |
| Original action-1/action-2 DRAWITEM topology | `568/1089` | `0x449` |
| DRAWITEM plus signed-short WM_COMMAND | `589/1089` | `0x440` |
| Above plus draw-item-before-state lifetime | `638/1089` | `0x440` |

The literal DRAWITEM topology is a small raw improvement, but it overshoots the
original by eight bytes and retains the wrong register allocation. Combining
the signed-short comparison nearly closes the size ledger but regresses the
byte match and remains one byte short. Hoisting the draw-item lifetime regresses
further. None satisfies the required `0x441` body or a full-span structural
proof, so the retained `579/1089` source remains unchanged.

Durable evidence and restoration records are under
`artifacts/otmatch/sessions/55pct-v5/lanes/a005-willamette-drawitem/`.
Do not retry these three combinations without new type or register-lifetime
evidence.

## Shared owner and accepted cleanup thunks

The initializer and callback now share the sole packed definition in
`src/otwin/trail/willamette_valley_summary_dialog_state.h`. It has the three
canonical positioned-bitmap members and no user-declared aggregate
constructor. The obsolete constructor surrogate was removed from
`construct_dialog_bitmap_owner_states.cpp`, eliminating the cross-TU class
definition mismatch.

The callback's natural `/GX` output already emits the three original cleanup
funclets. Their accepted manifest rows now use stable callback-relative
locators and the real callback object:

| Original RVA | Callback offset | Owner member offset | Mask |
| --- | ---: | ---: | ---: |
| `0x25038` | `+0xe8` | `0x50` | `7-10` |
| `0x25043` | `+0xf3` | `0x28` | `7-10` |
| `0x25058` | `+0x108` | `0x00` | `4-7` |

A clean 535-TU VC4 build places them at candidate RVAs `0x8aa78`, `0x8aa83`,
and `0x8aa98`. Each focused comparison has zero hard differences. Manual
rel32 review shows every original thunk targets the positioned-bitmap
destructor at RVA `0xb760`, and every candidate thunk targets the corresponding
Product destructor at RVA `0x62de0`.

The full schema-4 matcher reports 729 passes, 127 allowed WIP rows, one
pre-existing promotion-ready WIP row, and zero verifier errors. All 29 rows
remaining on the graphics owner TU pass. Strict mask audit, Product source
policy, and the 238-object no-ASM Product EXE link also pass.

## `55pct-v9` final allocator probes and freeze

The accepted `wave-remove-hunt-slot-indexed` boundary measures 584/1089
maskless hard differences. Two final policy-clean hypotheses were compiled:
the second separator was written as `(point.x - rect.left) + rect.right`, and
the meaningful Win32 `wparam` parameter was marked `register`. Both produced
the exact same object, candidate body, difference offsets, 11 structural
islands, and `0x438` body size as the retained source. Because the register
probe did not alter ESI/EDI ownership, the conditional DRAWITEM combination
was not repeated.

Across the retained and rejected batches, eighteen meaningful variants cover
import declarations, shared returns, DRAWITEM topology, signed command IDs,
draw-item lifetime, separator arithmetic, and parameter register priority.
The source-shape search has reached a stable allocator plateau and is frozen.

Current bindings:

- source:
  `1f2481565332a72f7aa134fd9b35058de4cd79da55e6d7db87e0a43ecbb08396`
- Product object:
  `3e47268e9863e390f120177ff826890523e36769b38219edd77082117deb061e`
- linked candidate function:
  `4eb4ecd8b6acd3e0927144f6a0b89e4aebc393de83302fd39892a553c047e193`
- focused v9 evidence:
  `artifacts/otmatch/sessions/55pct-v9/lanes/willamette-callback-register/phase1-results.evidence.json`

Reopen only with original declaration, type, or PDB evidence, or a controlled
VC4 allocator result that demonstrably swaps the callback's ESI/EDI parameter
roles. Do not repeat the documented register, DRAWITEM, separator, or signed-ID
spellings.
