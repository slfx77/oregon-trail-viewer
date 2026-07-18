# Willamette Valley summary initializer audit — 2026-07-18

Target: `OtInitWillametteValleySummaryDialog_000253a0`,
`Oregon32.exe` RVA `0x000253a0`, size `0xeb3` (3,763 bytes / 1,197
instructions).

The Product implementation in
`src/otwin/trail/init_willamette_valley_summary_dialog.cpp` remains readable,
ordinary Visual C++ 4.0-compatible C++. This audit used only semantic C++
source shapes: no ASM, `_emit`, naked functions, fake dependencies, volatile
shaping, dead work, or embedded original bytes.

The manifest row remains maskless WIP. No source or manifest change was
retained because no trial reached zero hard residual.

## Measured source shapes

The current boundary has 3,601 raw/hard differences across all 3,763 bytes.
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

## Structural caveat

The fixed full-size structural disassembler fails closed on the current linked
candidate at function offset `+0x275`. A `coff_dir32` relocation whose linked
value is zero cannot be assigned uniquely because the instruction
`dword ptr ds:[00000000h],0` contains two numeric zero operands. Manual VC4
object disassembly is sufficient to establish the recovered prologue, frame,
stack offsets, and early health block, but it is not a substitute for a
full-span structural proof.

Consequently this audit makes no exact-match, mask, or promotion claim. If a
future source spelling reaches zero hard residual, the relocation ambiguity
must also be resolved or otherwise fail-closed full-size structural proof must
be produced before promotion.

## Next hypothesis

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
for this function.
