# General Store dialog callback source-shape audit (2026-07-18)

`OtGeneralStoreDialogProc_00007340` remains an honest Product C++ WIP. The
retained source is
`src/otwin/trade/general_store_dialog_runtime.cpp` at SHA-256
`0eddb3144bf1ec6e0c301e76078ddba12bb87da63b677b6a56c0ef3867e4d8f0`.
The current VC4 candidate has `818/1739` raw and hard differing bytes and no
mask. Its body ends at `+0x6c7`, four bytes before the requested `0x6cb` span.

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

That first batch therefore left the `815/1739` source in place. Do not repeat
those spelling permutations. A useful revisit needs new evidence for the
original long-lived EDI value or the compiler's seven-command dispatch shape,
not another broad expression-order batch.

## Retained parent-message branch

The leave-button source now spells the two semantic `PostMessageA` calls in
the two `GetPropA` branches. VC4 merges their common call tail and emits the
original `test` / conditional immediate-push sequence. This replaces the
candidate's branchless `cmp` / `sbb` / `and` / `add` lowering, grows the body
by the expected two bytes, and removes the only mnemonic-topology island in
that command arm. The linked raw residual rises from `815` to `818` because
the still-open four-byte command-tail drift changes downstream byte
alignment; the branch itself and its instruction schedule now agree with the
original. Evidence is retained in
`artifacts/otmatch/sessions/55pct-v5/lanes/a004-general-store-callback/duplicated-parent-message-disasm.json`.

Two function-scope command-local spellings compiled byte-identically. An
explicit message-assignment local retained the branchless lowering and
regressed to `818` without the original branch. Moving the command-switch
default to a common source `break`/label was byte-identical to the retained
branch variant and did not widen the remaining short lower-bound branch.
Do not repeat those probes.

The follow-up used the warm-baseline proof, reducing each meaningful compile
and focused comparison to about nine seconds after one non-trusting baseline
validation. No original game assets, ASM, volatile shaping, or byte-literal
oracle entered the Product source.
