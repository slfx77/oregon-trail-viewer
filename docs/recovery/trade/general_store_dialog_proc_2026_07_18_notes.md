# General Store dialog callback source-shape audit (2026-07-18)

`OtGeneralStoreDialogProc_00007340` remains an honest Product C++ WIP. The
retained source is
`src/otwin/trade/general_store_dialog_runtime.cpp` at SHA-256
`2a65b3784dff0117b796e2bfd0828f7a3790303cca4204142e0d46c0e114e3db`.
The current VC4 candidate has `815/1739` raw and hard differing bytes and no
mask. Its body ends at `+0x6c5`, six bytes before the requested `0x6cb` span.

The prologue and message dispatch agree instruction-for-instruction through
roughly `+0x286` once genuine address and internal-branch operands are
separated from structural bytes. The remaining body differs in register
allocation and command-dispatch topology, so there is not yet a defensible
address-only mask or promotion path.

## Rejected focused variants

The generated plan and durable trial evidence are retained under
`artifacts/otmatch/sessions/55pct-v5/lanes/a004-general-store-callback/`.
Every trial used the VC4 Product graph and restored the tracked source:

| Variant | Raw/hard residual | Result |
| --- | ---: | --- |
| `register-wparam-parameter` | `815/1739` | `register` on `wparam` compiled byte-identically. |
| `truthy-parent-message` | `815/1739` | Reversing the first-visit ternary spelling compiled byte-identically. |
| `fallthrough-quantity-range` | `841/1739` | Moving range checks after the switch regressed. |
| `topology-combined` | `841/1739` | The truthy ternary did not offset the range regression. |
| `full-combined` | `841/1739` | Adding `register wparam` was still byte-identical within the regressed shape. |
| `default-nested-quantity-range` | `841/1739` | Keeping nested range checks inside `default` produced the same regression. |

The retained source therefore remains the `815/1739` baseline. Do not repeat
these spelling permutations. A useful revisit needs new evidence for the
original long-lived EDI value or the compiler's seven-command dispatch shape,
not another broad expression-order batch.

The follow-up used the warm-baseline proof, reducing each meaningful compile
and focused comparison to about nine seconds after one non-trusting baseline
validation. No original game assets, ASM, volatile shaping, or byte-literal
oracle entered the Product source.
