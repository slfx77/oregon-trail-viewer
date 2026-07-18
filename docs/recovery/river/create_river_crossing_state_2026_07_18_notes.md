# OtCreateRiverCrossingState named sprite-lifetime recovery

Target: `Oregon32.exe` RVA `0x000285a0`, size `0x5c5` (1,477 bytes,
422 instructions through the original `ret 0Ch`).

The Product constructor remains a readable VC4-compatible C++ WIP. It owns the
recovered resource selection, bitmap loading, sprite setup, caption-window
creation, and audio initialization directly, without ASM, `_emit`, naked
functions, volatile shaping, fake dependencies, dead work, embedded original
data, or semantic masks.

## Retained source shape

Two authentic local lifetimes now preserve each newly allocated sprite across
its slot assignment, initialization helper call, and `active_state` write:

- `wagon_sprite` owns the primary wagon sprite value.
- `crossing_sprite` owns the optional crossing-effect sprite value.

Keeping both locals with the existing nested resource-choice branches contracts
the full maskless linked residual from 1,044 to 662 bytes, a reduction of 382
bytes (36.6%). The candidate has 423 complete instructions through `ret 0Ch`,
versus 422 in the original. This is therefore a strong WIP improvement, not a
verified match and not eligible for coverage credit.

The retained source SHA-256 is
`e5226e8de4c7c2f2ca6c7b6e9bd69ab36bd79e94b68d272dcd6565cc5c2d676c`.
The primary ignored diagnostic is
`artifacts/otmatch/sessions/55pct-v6/lanes/a013-river-state-local-wave/retained-nested-both-disasm.json`.

## Bounded six-variant wave

All measurements cover all 1,477 linked bytes. Instruction windows stop only
at the largest common complete-instruction boundary when a clipped instruction
cannot be decoded.

| Variant | Hard differences | Original/candidate instructions | Exact/address-only/structural | Islands |
| --- | ---: | ---: | ---: | ---: |
| Retained baseline | 1,044 | 417/420 | 79/9/342 | 7 |
| Ternary choices + wagon local | 1,210 | 409/408 | 33/3/386 | 6 |
| Ternary choices + crossing local | 1,237 | 399/401 | 30/3/387 | 3 |
| Ternary choices + both locals | 1,225 | 415/413 | 32/3/400 | 2 |
| Nested choices + wagon local | 1,076 | 411/411 | 79/9/338 | 7 |
| Nested choices + crossing local | 1,077 | 415/417 | 79/9/348 | 7 |
| **Nested choices + both locals** | **662** | **416/417** | **213/36/190** | **15** |

Adding `register` to the existing resource local on top of the winner is
byte-identical at 662 differences and is not retained. The remaining broad
structural clusters are `[74,96)`, `[167,343)`, `[346,371)`, and `[557,900)`;
later residuals are small encoding-only islands through offset `0x472`.

Reopen this lane only with new type, ownership, or lifetime evidence for those
clusters. Promotion requires a zero hard residual over the complete function,
an audited relocation-only mask, deterministic VC4 Product builds, and the full
strict verification suite.

## Canonical state-layout extraction

The constructor body is unchanged, but its packed state definition now lives
in `src/otwin/river/river_crossing_state_runtime.h` and is shared by Product
consumers. The prior `e5226e8de4c7c2f2ca6c7b6e9bd69ab36bd79e94b68d272dcd6565cc5c2d676c`
source hash remains historical `55pct-v6` evidence; the current
implementation-TU SHA-256 is
`3850b6ee828e94bf57cb656f15356962537fdcf4229c8b52a4b324c17577dfe3`.
