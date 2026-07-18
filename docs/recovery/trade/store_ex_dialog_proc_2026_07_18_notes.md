# Store Extension dialog callback source-shape audit (2026-07-18)

`OtStoreExDialogProc_000096b0` remains an honest Product C++ WIP. The
retained implementation is
`src/otwin/trade/store_extension_dialog_runtime.cpp` at SHA-256
`684801ca714d0dabfd3d44456762f1c239def66d16959f62ce6c38da6442aaae`.
The manifest requests `0x796` / 1942 bytes at Oregon32.exe RVA `0x000096b0`,
using candidate symbol `_OtStoreExDialogProc_004096b0_ProductWip@16` and
object `src_otwin_trade_store_extension_dialog_runtime.obj`. There is no mask,
so every raw difference is also a hard difference.

The retained baseline has `1465/1942` raw and hard differing bytes. The best
focused source shape reduced that to `717/1942`, improving the raw matched
share from 24.6% to 63.1%, but it was not retained. The candidate remains four
bytes too long and has material frame and register differences, and the fixed
structural comparison does not provide full-size proof.

## Focused variants

The generated plans, source snapshots, results, and restoration evidence are
under
`artifacts/otmatch/sessions/55pct-v5/lanes/a007-store-ex-callback/`. All three
variants were meaningful, ordinary Visual C++ 4.0-compatible C++ changes.

| Variant | Raw/hard residual | Finding |
| --- | ---: | --- |
| `dispatch-topology` | `720/1942` | Dispatching owner-draw actions before their bodies, using three independent control-ID tests in both action-2 paths, and switching the three `WM_COMMAND` IDs recovered the original high-level branch topology and removed 745 residual bytes. |
| `topology-register-order` | `717/1942` | Materializing the erase DC after the cursor calls and `lparam` before `GetWindowLongA` improved three more bytes, but VC4 still assigned EBX and EDI opposite to the original in those regions. |
| `topology-order-local-layout` | `717/1942` | Reordering the `WM_INITDIALOG` declarations compiled with the same residual and the same `0x38` frame. Declaration order inside the case block is not the missing frame-layout lever. |

The trial-source SHA-256 values were, respectively,
`da3eb5c28c0992cb2303a3568d65c4787f41322185c7c30af244c43c72265f58`,
`5d5575c9afb6b632c3d6d0c11d24be9586566a25e1e98f4f6180d58c3c988293`,
and
`dd2fe3528539e7f34f2431f50231461f14b5ec6041a496eb2e376eebfd93c3f9`.

## Exact-size and topology gains

The retained `.otsem` section is `0x7a8` bytes. Each topology-based variant
reduced it to `0x79a`, a 14-byte gain, but the original function ends at
`0x796`.

The owner-draw correction is exact in length. The original first compares
`item_action` with 1 and 2 and then branches to the selected body. Its pressed
and unpressed action-2 paths use independent tests for IDs `0x12c`, `0x132`,
and `0x133`; the retained `else if` spelling emitted four redundant five-byte
jumps. The corrected spelling removes those 20 bytes and adds one byte for the
up-front action dispatch, a net 19-byte reduction. Consequently:

- `WM_DRAWITEM` begins at the original `+0x209`.
- `WM_INITDIALOG` moves from the retained `+0x36b` to the original `+0x358`.
- `WM_COMMAND` begins at the original `+0x6b2`.

The remaining four-byte excess is localized to `WM_COMMAND`. The original
keeps `wparam & 0xffff` in EAX, whose `and eax, imm32` and three
`cmp eax, imm32` encodings are each one byte shorter. The best candidate keeps
the selector in EBX, adding four bytes in total. It therefore reaches
`WM_CTLCOLORSTATIC` at `+0x721` instead of the original `+0x71d` and ends at
`+0x79a` instead of `+0x796`.

## Recovered and remaining frame/register facts

The original uses `sub esp,2ch`; every trial still uses `sub esp,38h`.
Disassembly establishes this local layout:

| Value | Original location | Best-candidate location |
| --- | --- | --- |
| destruction state pointer | `[ebp-10h]` | `[ebp-10h]` |
| shared erase/dialog rectangle | `[ebp-20h]` | separate erase rectangle at `[ebp-1ch]` and dialog rectangle at `[ebp-34h]` |
| parent-center point | `[ebp-28h]` | `[ebp-24h]` |
| parent rectangle | `[ebp-38h]` | `[ebp-44h]` |

The best candidate's erase rectangle spans through `[ebp-10h]`, overlaying the
state-pointer slot across disjoint case scopes. The original instead keeps the
state pointer separate and reuses one rectangle slot between `WM_ERASEBKGND`
and `WM_INITDIALOG`. That one shared function-wide workspace explains the
12-byte frame difference; merely reversing the block-local declarations cannot
produce it.

Register scheduling improved, but allocation remains non-identical:

- In `WM_ERASEBKGND`, the original holds the `LoadCursorA` import in EBX and
  materializes the DC in EDI after the cursor calls. The best candidate performs
  the DC load at the right time but uses EDI for the import and EBX for the DC.
- In `WM_DRAWITEM`, both now materialize `lparam` before `GetWindowLongA` and
  keep the returned state in ESI. The original keeps `draw_item` in EBX and
  control ID / `wparam` in EDI; the candidate uses EDI and EBX, respectively.
- In `WM_INITDIALOG`, the original keeps horizontal and vertical base units in
  EDI and EBX. The candidate uses EBX and EDI.
- In `WM_COMMAND`, the original selector is EAX while the candidate selector is
  EBX, accounting exactly for the four-byte size excess.

## Relocation and structural classification

The best candidate object has 123 `.otsem` relocations covering 492 operand
bytes. Of the 717 hard differences, 472 (65.8%) fall inside candidate
relocation operands and 245 fall outside them. Relocation membership does not
by itself prove that a target identity is correct, but the 245 outside bytes
prove that the residual is not address-only.

| Region | Total differences | In relocation operands | Outside relocation operands |
| --- | ---: | ---: | ---: |
| message dispatch | 12 | 4 | 8 |
| destroy and cleanup funclets | 47 | 44 | 3 |
| erase background | 62 | 52 | 10 |
| set cursor | 11 | 8 | 3 |
| owner draw | 86 | 52 | 34 |
| initialize dialog | 279 | 233 | 46 |
| command | 103 | 27 | 76 |
| remaining tail | 117 | 52 | 65 |

The command and tail counts are dominated by the four-byte selector-induced
shift. The draw and initialization non-relocation counts reflect the remaining
register and frame topology described above.

The fixed structural disassembler was exercised and failed closed rather than
overstating a match. A full `0x796` comparison rejects the retained candidate
because the instruction at function offset `0x795` extends beyond the requested
window. A prefix comparison then stops at offset `0x104`: the instruction
`cmp dword ptr ds:[00000000h],0` contains two numeric zero operands, so the
tool cannot uniquely assign the COFF `DIR32` relocation. The best trial is also
four bytes oversized, and no variant has full-size structural evidence.
Therefore no mask or promotion is justified.

## Next two narrow hypotheses

1. Hoist the state pointer, two rectangles, and point into a function-wide
   message workspace, and deliberately reuse the first rectangle for both
   `WM_ERASEBKGND` and the dialog rectangle in `WM_INITDIALOG`. This directly
   tests the observed `-10h`, `-20h`, `-28h`, `-38h` layout and `0x2c` frame;
   do not repeat block-local declaration-order permutations.
2. Remove the named `command` local and switch directly on
   `wparam & 0xffff` (or the equivalent VC4-compatible unsigned-short
   expression). The specific acceptance signal is EAX for the selector,
   removal of four bytes, `WM_CTLCOLORSTATIC` at `+0x71d`, and a section end at
   `+0x796`.

These should be tested separately and then cumulatively with generated focused
plans. Neither hypothesis authorizes retaining source unless the hard residual
reaches zero and the complete structural window verifies.

## Restoration proof

All trials were bound to checkpoint `checkpoint-01` and prior boundary run
`20260717T235300074Z-2362348b`. The three evidence files
`results-topology.evidence.json`, `results-ordering.evidence.json`, and
`results-locals.evidence.json` each record:

- restoration attempted and passed with `used_trusted_graph=false`;
- baseline and restored source SHA-256
  `684801ca714d0dabfd3d44456762f1c239def66d16959f62ce6c38da6442aaae`;
- baseline and restored normalized candidate SHA-256
  `167b63f0e5cc353b1b0e202caaf5c3cbe1ed6c59026a0a3a3e8c347d7120674f`;
- baseline and restored map SHA-256
  `54073c06f84cc96a70009b9dc8c0731e4cbf4ff583d72fa4412683eb37865aa2`;
- baseline and restored focused-object SHA-256
  `49e1f09d8429da6ae468dd962b15ab59a98ec966e2378af6db6e079e3dba4f52`;
- `promotion_eligible=false`.

No source or manifest change from these trials was retained, and no original
assets, ASM, volatile/dead shaping, fake dependency, broad permutation sweep,
or embedded-byte oracle was used.
