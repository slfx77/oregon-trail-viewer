# Willamette Valley summary initializer audit — 2026-07-18

Target: `OtInitWillametteValleySummaryDialog_000253a0`,
`Oregon32.exe` RVA `0x000253a0`, size `0xeb3` (3,763 bytes / 1,197
instructions in the initial audit; 1,205 complete instruction boundaries in
the final full-span structural audit).

The Product implementation in
`src/otwin/trail/init_willamette_valley_summary_dialog.cpp` remains readable,
ordinary Visual C++ 4.0-compatible C++. This audit used only semantic C++
source shapes: no ASM, `_emit`, naked functions, fake dependencies, volatile
shaping, dead work, or embedded original bytes.

The manifest row remains maskless WIP because the function is not exact. The
policy-clean source-shape improvements described below are retained, and the
shared bitmap-owner cleanup moves three already accepted compiler-generated
thunks to their genuine Product translation unit without changing coverage.

## Measured source shapes (initial `55pct-v5` audit)

The initial boundary had 3,601 raw/hard differences across all 3,763 bytes.
The focused trials were:

| Shape | Raw/hard residual | Equal bytes |
| --- | ---: | ---: |
| Restored Product baseline | `3601/3763` | 162 (4.31%) |
| Direct `g_journeyState` reloads | `3488/3763` | 275 (7.31%) |
| Direct reloads plus branch-only health assignments | `3482/3763` | 281 (7.47%) |
| Original frame lifetimes and direct score expressions | `3296/3763` | 467 (12.41%) |

The best spelling therefore recovered 305 additional equal bytes using only
the recovered expressions and lifetimes, without a policy exception.

## Recovered frame and health shape

The original prologue allocates a `0x1e0` local frame. The Product baseline
cached `g_journeyState` in a pointer local before the main frame allocation and
emitted a `0x1f0` frame. Replacing that cache with direct semantic global
reloads reduced the candidate frame to `0x1ec`.

The remaining twelve bytes were explained by three four-byte lifetimes that
the original does not retain:

- the health-class quotient persisted across later display work;
- the spare-wheel/axle/tongue sum was stored separately from `score_parts`;
  and
- the combined food total was stored separately from `score_parts`.

The original keeps the first health quotient in `AX` through the four class
tests, assigns health points only in those four branches, and recomputes the
quotient for the later string lookup. It also writes the spare-part and food
score expressions directly into the score array and recomputes their display
values later. Expressing those lifetimes in C++ restored the original
`sub esp,1e0h`, leaderboard address, downstream stack offsets, and the
16-bit `AX` compare sequence.

The first frame spelling removed the spare-part and food locals but missed
their two later display uses. VC4 correctly failed compilation with C2065 for
`spare_part_count` and `food_pounds`; no candidate or byte result was produced.
The runner restored and non-trustingly rebuilt the baseline. The corrected
spelling was the same source-shape hypothesis with the two later values
recomputed, as the original disassembly shows. It compiled and produced the
`3296/3763` result above.

## Restoration and evidence

Focused runner evidence is under
`artifacts/otmatch/sessions/55pct-v5/lanes/a006-willamette-init/`:

- `direct-results.csv` and `direct-results.evidence.json`;
- `direct-health-results.csv` and
  `direct-health-results.evidence.json`;
- `direct-frame-results.csv` and `direct-frame-results.evidence.json` for the
  compile-failed spelling; and
- `direct-frame-corrected-results.csv` and
  `direct-frame-corrected-results.evidence.json` for the measured final
  spelling.

The final evidence records a passing non-trusting restoration:

- baseline/restored source SHA-256:
  `7175b83ee238b7e003dae8e3447fb08ed3b78bc215cffc7423307e6ecf2cfb6f`;
- trial source SHA-256:
  `9fae14edcc5f0cfdc1cda522a46528549658db20ff8cd8388a8e54306e88cbb1`;
- baseline/restored focused object SHA-256:
  `81cc98101c469c1e7a28e79ec95cb67bd5c8ce72a2887871696484ec8d866873`;
- baseline/restored normalized candidate SHA-256:
  `65714236d6598488f6ca1eef0c0d4ac4aac7a2fd83cc599c819b03a177dc828e`;
  and
- baseline/restored normalized map SHA-256:
  `fe33129bfb37aa3fea2e782bd129133ad3fb0e852b1653dafe0f670277ad1af4`.

The source-shape evidence is diagnostic only. Its `successful_trial` is null
and `promotion_eligible` is false because the measured residual is nonzero.

## Structural verifier caveat (resolved in `55pct-v6`)

The earlier tool stopped at function offset `+0x292` on
`cmp dword ptr ds:[00000000h],0`: both the relocated address and immediate are
zero in the raw COFF instruction. Commit `044ffc2` added a narrow encoded-role
proof for the unprefixed `83 /digit [disp32],imm8` and
`c7 /0 [disp32],imm32` forms. It validates the opcode, ModR/M form, exact
relocation offset, instruction length, and a numeric-only bracket payload; all
other ambiguous encodings still fail closed. Positive zero/zero fixtures and
an unsupported `81` negative fixture pass under both PowerShell 7 and Windows
PowerShell.

The final verifier now covers all 3,763 bytes and all 1,205 instruction
boundaries. This is diagnostic structural evidence only and grants no
acceptance credit.

## Former next hypothesis

After the frame correction, the original and candidate instruction shapes
agree through function offset `+0x5c`, apart from linked address operands. The
first remaining root source-shape mismatch begins at `+0x5d` in the
`SetWindowPos` setup:

- the inline Product arguments make VC4 evaluate height, width, y, then x;
  while
- the original computes x first, retains x/y in registers, and interleaves the
  height/width work with the dialog-unit-height spill.

The next narrow trial should materialize parent-relative x and y scalar locals
before `SetWindowPos`, then inspect the prefix before changing any later code.
This is the same source-shape lever that closed
`OtInitGeneralStoreDialog_00008ca0`, but it remains an unmeasured hypothesis
for this function in the initial audit. The `55pct-v6` batch measured and
retained that shape as part of the cumulative result below.

## Retained `55pct-v6` source shape

The cumulative retained shape adds four ordinary semantic changes to the
earlier frame/lifetime correction:

- materialized parent-relative `x` and `y` values before `SetWindowPos`;
- expressed cash scoring as the recovered two-stage `(cash / 100) / 5`;
- expressed the 16-bit occupation dispatch as the original linear if-chain;
  and
- allowed VC4 to synthesize the natural three-member constructor and unwind
  ownership instead of declaring a separate aggregate constructor.

The retained source SHA-256 is
`38ae27c155ba83ec81f090ef83a0ade1c02e48fe426d56d41cf7dfcd2b3d998d`.
No ASM, `_emit`, naked function, volatile/dead shaping, fake dependency,
embedded original bytes, or compiler-entropy marker is present.

The linked retained batch measured `618/3763` raw differences. The final clean
ownership-consolidated link measures `645/3763` because more relocated address
bytes changed with link layout, while its instruction structure is identical:

- 1,205 original and candidate instructions, all aligned at zero drift;
- 1,037 exact instructions;
- 164 paired-address-only instructions covering 165 address operands; and
- four structural instructions in two islands.

The only non-address differences are the food-display register color at
function offsets `+0x9d0`, `+0x9da`, `+0x9e1`, and `+0x9e4`: the original uses
`CX` then pushes sign-extended `EAX`, while the candidate uses `AX` then pushes
sign-extended `ECX`. Six preceding-statement local shapes and six
assignment-in-argument shapes all plateaued at `643/3763` in the retained link
and were rejected. Do not repeat them without new register-lifetime evidence.

Evidence is under
`artifacts/otmatch/sessions/55pct-v6/lanes/a006-willamette-init/`. The final
clean structural record is `odr-clean-vc40/willamette-init-disasm.json`.

## Ownership consolidation and iteration timing

`willamette_valley_summary_dialog_state.h` is now the sole definition of the
packed `0x78` owner. The initializer and callback include it at their natural
declaration sites, and the synthetic graphics-TU aggregate constructor was
removed. The three existing accepted cleanup thunks are reanchored to the
genuine callback at `+0xe8`, `+0xf3`, and `+0x108`; each has zero hard bytes
after masking only its destructor jump operand, and all three fresh rel32
targets resolve to the positioned-bitmap destructor.

The two full cold acceptance builds compiled all 535 TUs in 182 and 160
seconds (the earlier lane seed took 226 seconds). Once the graph was validated,
a one-source warm rebuild used 534 cache hits and completed in 33 seconds; the
warm six-variant runner completed its entire batch in about 72 seconds after a
16-second setup. Future source-shape batches should therefore reuse one
validated graph and reserve a from-scratch build for the final acceptance
boundary.

## `55pct-v9` final return-color probe and freeze

The only remaining evidence-backed allocator hypothesis moved the food-total
calculation into a `static __inline int` helper with a named `short` subtotal.
The intended ABI effect was to retain the accumulator in `CX` and promote the
return through `EAX`. VC4 instead regressed the linked residual from 645/3763
to 670/3763. The runner restored the accepted source and object non-trustingly;
no trial source was retained.

At the accepted `wave-remove-hunt-slot-indexed` boundary, all 1,205 original
and candidate instructions remain aligned at zero drift. The only four
non-address structural differences are still the food-display register color
at `+0x9d0`, `+0x9da`, `+0x9e1`, and `+0x9e4`. Fifteen conservative meaningful
variants now cover the twelve short-lifetime/assignment forms, two int-lifetime
forms, and the inline return-color helper. The lane is frozen.

Current bindings:

- source:
  `38ae27c155ba83ec81f090ef83a0ade1c02e48fe426d56d41cf7dfcd2b3d998d`
- Product object:
  `6bf2fcc6b21cf226aafbe5906081fc2591350e170579198e2f1e9e63dff77033`
- linked candidate function:
  `49afb7a2ff03ec39ee1e7b4e11b17cb2d97158ec875849561feb0552999e2b97`
- final focused evidence:
  `artifacts/otmatch/sessions/55pct-v9/lanes/willamette-init-food-helper/focused-results.evidence.json`

Reopen only with original type, source, or PDB evidence, or a controlled VC4
allocator proof that naturally produces the CX-to-EAX schedule. Do not repeat
the documented short/int lifetime, assignment-in-argument, helper-return, or
register-hint shapes.
