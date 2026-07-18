# Trade Offer dialog callback source-shape audit (2026-07-18)

`OtTradeOfferDialogProc_0000d580` remains an honest Product C++ WIP. The
retained implementation is
`src/otwin/trade/trade_offer_dialog_runtime.cpp` at SHA-256
`c05fbc1f2104b4ce77058f86714e84022309706734ee91164ca3eb8ec775f2ca`.
The manifest requests `0x94b` / 2379 bytes at Oregon32.exe RVA `0x0000d580`,
using candidate symbol `_OtTradeOfferDialogProc_0040d580_ProductWip@16`.
There is no mask, so every raw difference is also a hard difference.

Before the `55pct-v6` follow-up, the retained baseline had `2132/2379` raw and
hard differing bytes. The authentic function-wide workspace, branch-local
placement dimensions, and explicit draw-action topology reached `1812/2379`
in `55pct-v6`. The `55pct-v7` linked baseline measured `1813/2379`; the now
retained forward action labels and nested control-ID switches reduce that to
`1758/2379`. The candidate still lacks full-size structural proof, so this is
a WIP improvement rather than a match or coverage gain.

## Focused variants

The generated plans, results, and restoration evidence are under
`artifacts/otmatch/sessions/55pct-v5/lanes/a007-trade-offer/`. All three
variants were meaningful, ordinary Visual C++ 4.0-compatible C++ changes.

| Variant | Raw/hard residual | Finding |
| --- | ---: | --- |
| `hoisted-original-order` | `1828/2379` | Hoisting the shared POD workspace substantially improved the prefix and local lifetimes, but VC4 spilled `dialog_height` at `[ebp-2ch]` and emitted a `0x90`-byte frame rather than the original `0x8c`. |
| `hoisted-reverse-order` | `1828/2379` | Reversing the hoisted declarations compiled byte-identically to the first variant. Declaration order alone is not the remaining lever. |
| `hoisted-original-branch-dimensions` | `1821/2379` | Computing width and height inside both saved-placement branches removed the spill, restored the original frame and local layout, and improved seven more bytes. |

The third variant is the best measured shape, improving the raw/hard residual
by 311 bytes from the retained baseline. It is diagnostic evidence only, not a
promotion candidate. The first two rows and their hypotheses are recorded in
`results-hoisted.csv`; the third is in `results-branch-lifetimes.csv`. Their
respective trial-source SHA-256 values are
`6862851d5dbd95247c4875d346911a5a0665759a1d837f210f64dd8d2d06e86c`,
`1ad83bdc38ea120c07c3ee055f6d12e6df7a366fdce17782afd6a22c793860cd`,
and
`39899ae89c0f50e2e4717abd16fab81137db07c4bbe8f60094e4c5e028c24313`.

## Recovered frame and local layout

The retained source originally emitted `sub esp,88h`; the original callback
uses `sub esp,8Ch`. Hoisting the message workspace plus keeping the placement
dimensions branch-local made VC4 reproduce the original `0x8c` frame and these
stack locations:

| Value | Original and best-candidate location |
| --- | --- |
| dialog state pointer | `[ebp-10h]` |
| dialog rectangle | `[ebp-20h]` |
| placement point | `[ebp-28h]` |
| parent rectangle | `[ebp-38h]` |
| saved placement rectangle | `[ebp-48h]` |
| update rectangle | `[ebp-58h]` |
| paint structure | `[ebp-98h]` |

This confirms that the original uses one function-wide message workspace.
Block-scoped declarations in the retained source shorten unrelated lifetimes
and change both stack allocation and register selection.

## Structural-span caveat

The fixed structural disassembler correctly fails closed for the full
manifest window. Ghidra reports 639 instructions and 2162 / `0x872`
non-contiguous body bytes for the original callback, while the retained
candidate COFF symbol covers only `0x86d` of the requested `0x94b` bytes. The
manifest window therefore extends beyond the contiguous candidate symbol and
also represents original compiler-generated/non-body layout. A raw diff across
2379 bytes remains useful for source-shape direction, but it is not full-size
instruction-topology proof.

Do not promote or add a mask on this evidence. A future closure needs the
candidate symbol/layout to satisfy the complete manifest span, followed by a
successful fixed structural comparison and zero hard residual.

## First remaining topology divergence

After recovering the frame, message-case targets agree through most of the
prefix. `WM_SETCURSOR` still uses different register lifetimes: the original
uses EAX for `wparam` and ECX for the busy-state global, while the candidate
uses EDI and EAX. The larger decisive divergence starts in `WM_DRAWITEM`:

- The original materializes `lparam` / `draw_item` in EBX before calling
  `GetWindowLongA`, keeps the dialog handle in EDI, and keeps the returned state
  pointer in ESI.
- The candidate obtains the state first, materializes `draw_item` afterward,
  and consequently assigns different long-lived registers.
- The original item-action dispatch reaches the action-1 arm with `je`; the
  candidate nests that arm and emits an inverted `jne`, collapsing the branch
  topology. The candidate `WM_DRAWITEM` entry is one byte early (`+0x28e`
  versus `+0x28f`), and `WM_INITDIALOG` is about `0x20` bytes early (`+0x41d`
  versus `+0x43d`).

The `55pct-v7` forward-CFG batch tested the remaining action-dispatch
hypothesis. Draw-item assignment order remains byte-neutral, and explicit
forward labels alone regress. Nested control-ID switches plus early handled
returns are required for the retained improvement described below. Do not
repeat declaration-order or draw-item assignment-order permutations without
new lifetime evidence.

## Restoration proof

The trials were bound to checkpoint `checkpoint-01` and prior boundary run
`20260717T235300074Z-2362348b`. The runner restored the exact tracked source
bytes and performed non-trusting focused rebuilds after both trial batches:

- `results-hoisted.evidence.json`: restoration attempted and passed,
  `used_trusted_graph=false`; baseline/restored normalized candidate hash
  `93ad0d000a4f103da93fac2e98b7ef993e6545fb4d176500a1b9dff6111cd235`.
- `results-branch-lifetimes.evidence.json`: restoration attempted and passed,
  `used_trusted_graph=false`; baseline/restored normalized candidate hash
  `5a25b595f47f27f1a96367808893f1f4981db523a3783ee8774a6fb23d565120`.
- Both rebuilds reproduced map hash
  `54073c06f84cc96a70009b9dc8c0731e4cbf4ff583d72fa4412683eb37865aa2`
  and focused-object hash
  `b7f552d85793d8ec01a3d8e199456e6db9c8aa10ee1a4581b8de43176b87b4f1`.

Both evidence files correctly record `promotion_eligible=false`. No source or
manifest change from these trials was retained, and no ASM, volatile/dead
shaping, fake dependencies, or byte-literal oracle was used.

## Retained `55pct-v6` workspace and draw-action topology

The prior best workspace shape is now retained because it expresses an
authentic function-wide message workspace, reproduces the original `0x8c`
frame, and improves the complete maskless residual without changing behavior.
Dialog width and height remain branch-local in the two saved-placement arms,
which prevents VC4 from adding the incorrect `[ebp-2c]` spill.

Three further ordinary-C++ variants were measured over that source:

| Variant | Raw/hard residual | Result |
| --- | ---: | --- |
| Draw item before state fetch | `1821/2379` | Byte-neutral; not retained. |
| Explicit action topology and shared return | `1812/2379` | Improves nine bytes; retained. |
| Both changes | `1812/2379` | Draw-item load order remains neutral; only the action topology is retained. |

The retained DRAWITEM code spells action 1 as the explicit `else` arm of
`item_action != 1`, action 2 as the nested positive arm, pressed/default
rendering as an `if`/`else`, and one shared handled return. This preserves the
same visible behavior while recovering more of the original branch topology.
The linked candidate currently occupies `0x890` bytes before the next mapped
symbol, versus Ghidra's `0x872` non-contiguous original body and the manifest's
`0x94b` window. Promotion therefore remains blocked on exact boundary and
whole-body closure.

Authoritative batch and retained non-trusting restoration evidence is under
`artifacts/otmatch/sessions/55pct-v6/lanes/next-trade-offer/`. In particular,
`focused-results.csv` records the three-variant wave and
`retained-focused-results.evidence.json` binds the final source, object, map,
and normalized candidate hashes. Both source-shape runs restore exactly and
record `used_trusted_graph=false`. Do not repeat draw-item assignment order or
function-workspace declaration-order variants without new lifetime evidence.

## Retained `55pct-v7` forward action CFG

The bounded follow-up tested two semantic control-flow shapes over the clean
`55pct-v7` source:

| Variant | Raw/hard residual | Result |
| --- | ---: | --- |
| Named forward action labels | `1828/2379` | Regresses; labels alone do not select the original physical arm order. |
| Forward labels plus nested control-ID switches | `1758/2379` | Improves the v7 linked baseline by 55 bytes and is retained. |

The retained source first dispatches `item_action` to named default and
pressed-rendering paths. Each path uses an ordinary `switch (wparam)` and
returns immediately after a handled draw. The two `goto` statements do not
cross an initialization boundary, and the repeated default-rendering block
represents two genuinely distinct semantic paths in the original callback.
Behavior is unchanged for every action, pressed-state, and control-ID
combination.

Prefix structural evidence moves in the same direction as the raw result:

- exact aligned records increase from 111 to 124;
- paired address-only records increase from 34 to 42;
- structural records fall from 637 to 572; and
- maximum absolute drift falls from 128 bytes to 84 bytes.

The candidate now aligns the original `WM_DRAWITEM` entry at `+0x28f`, the
action dispatch at `+0x2bd`, and the following `WM_INITDIALOG` entry at
`+0x43d`. It is not closed: VC4 still lowers the first intended forward `je`
as `jne` plus fallthrough and places the action-2 comparison after the first
default arm. The function remains maskless WIP and receives no acceptance
credit.

The reproducible plans, focused results, linked variant object, and structural
proof are under
`artifacts/otmatch/sessions/55pct-v7/lanes/trade-offer-forward-cfg/`.
`results-02-forward-action-labels-nested-switches.evidence.json` records a
non-trusting restoration pass, and the retained full-source hash is the one
bound at the top of this note. No manifest or mask changed, and no ASM,
volatile/dead shaping, fake dependency, or embedded byte oracle was used.
