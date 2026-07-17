# Trail Divide dialog procedure: final three-byte allocator blocker

## Scope

This pass narrowly rechecked `OtTrailDivideDialogProc_0001c980` using the
policy-clean Product implementation in
`src/otwin/trail/trail_divide_dialog_runtime.cpp`.  The accepted compile
settings were Visual C++ 4.0 `/Gd /Zl /O1 /GX`; no ASM, `register`,
`volatile`, dead operations, or translation-unit entropy were used.

## Reconfirmed best clean result

- Original RVA and size: `0x0001c980`, `0x6b2` (1,714 bytes).
- Original instruction count: 472.
- Candidate `.otsem` size: 1,714 bytes.
- Candidate relocation records: 107.
- Raw differing bytes: 340.
- Non-relocation hard differences: exactly 3, at `+0x4c0`, `+0x4c3`, and
  `+0x4c6`.
- Restored candidate `.otsem` SHA-256:
  `aef13bf01b3ba9f1be9927176ebeb5594d2c842ecec09f3b4a78eaf0259340e0`.

The instruction schedule, size, branches, and operands are otherwise exact.
The three hard bytes are the ModR/M register fields immediately after the
`rep stosd` that clears the 164-byte dialog state:

```text
offset   original                         clean candidate
+0x4bf  8B 45 14  mov eax,[ebp+14h]     8B 7D 14  mov edi,[ebp+14h]
+0x4c2  89 03     mov [ebx],eax          89 3B     mov [ebx],edi
+0x4c4  66 83 38 03 cmp word [eax],3     66 83 3F 03 cmp word [edi],3
```

These are register-selection bytes, not address operands, so none is a legal
mask range.

## Evidence-based probes

The clean baseline already survived the earlier result-expression, member
type, `memset`, declaration-scope, and loop-shape sweeps.  This final pass
tested the remaining source hypotheses suggested by the observed code:

- canonical `BOOL`/`HWND`-style callback type identities;
- a literal Ghidra-style dword clear loop instead of intrinsic `memset`;
- a result-pointer value made live before the clear;
- direct and read-only predicate projections of `lparam`;
- base-class, union-member, and message-payload representations for the first
  state word; and
- signed `int`, `void*`, and pointer forms of the fourth callback parameter.

None preserved the already-exact body while changing the three ModR/M bytes.
Most canonicalized to the same EDI form; the object/union and pre-clear local
forms caused broad allocator drift.

One diagnostic is especially conclusive: declaring the fourth parameter as
`unsigned long` selects the desired EAX triplet at the exact offsets and keeps
the 1,714-byte size, but it leaves 53 other hard register-allocation bytes in
the paint, owner-draw, command, and color-control paths.  It is also not the
VC4 SDK callback type: `LPARAM` is `LONG`.  Attempts to localize that unsigned
type effect with a genuine message-specific alias did not preserve the body.
This demonstrates a whole-function VC4 allocator coupling, not a missing
cast at the result assignment.

Representative artifacts are under `a/wave50_traildivide_closure/`:

- `subagent_baseline.obj` and `subagent_restored_final.obj`: the stable
  three-byte clean result;
- `subagent_ulong_lparam.obj`: exact EAX triplet with 53 other hard bytes; and
- `subagent_literal_zero_loop.obj`: exact-size explicit clear loop, still EDI
  at the triplet and with additional command-path allocation drift.

## Used semantic enum follow-up

A final bounded pass replaced only meaningful, actually used message,
control, owner-draw, route-choice, window-position, and background-mode
constants.  Each type was introduced one at a time and compiled before the
next addition; no unused declaration was retained as allocator entropy.

| Clean source shape | Size | Hard differences |
| --- | ---: | ---: |
| Stable literal baseline | 1,714 | 3 |
| Individual one- or two-value draw/state/route/style enums | 1,714 | 3 |
| Four control IDs, or three to five dialog messages | 1,714 | 34 |
| All eight dialog messages | 1,715 | 544 |
| Message plus control types | 1,714 | 40 |
| Previous row plus typed draw action | 1,714 | 34 |
| Previous row plus typed draw state | 1,715 | 529 |
| Previous row plus route choice and window-position flag | 1,715 | 544 |
| Previous row plus transparent-background mode | 1,714 | 9 |

The closest cumulative enum result had hard offsets `+0x13b`, `+0x14d`,
`+0x167`, `+0x170`, `+0x184`, `+0x1ab`, `+0x4c0`, `+0x4c3`, and `+0x4c6`.
It therefore still contained the entire original EAX-versus-EDI triplet and
introduced six earlier register-allocation differences.  Removing a
single-value cursor enum from the same shape produced the identical object,
confirming that this was whole-function allocator drift rather than a
literal-specific correction.

The Product code shape remains the stable clean baseline. A later semantic
data-identity correction replaced a generic toll-failure string with the
original Barlow Toll Road / Columbia River message; it does not alter the
relocation-normalized instruction schedule. Current source SHA-256 is
`d8f01632777c21bb6dde5105c92682b4ae565c7e7cccf37bd4014f8a4120afc1`,
with the stable 1,714-byte `.otsem` SHA-256
`aef13bf01b3ba9f1be9927176ebeb5594d2c842ecec09f3b4a78eaf0259340e0`.

## Disposition

The manifest row remains an honest `wip` with no masks. The semantic message
correction is retained, while the code-generation plateau is unchanged.
Closing the row from here would require masking ModR/M bytes or introducing a
prohibited allocator nudge, so this function should remain frozen until new
source-level evidence appears.

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`b9b7d702ad567726a879fcb8e1c3c015decc214389f20cc38a2e93c0b820e446`).
The hard-offset set remains 389/1714; only linked operand values changed. The
refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`3eba941fa04b55a88467577f165ae6cdcc949f7dea9cef5fb5f3c35786e20e3e`.
This is provenance-only rebinding; the freeze disposition is unchanged.
