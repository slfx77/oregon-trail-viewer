# OtSetupInitHuntDialog VC4 register-schedule audit (2026-07-16)

## Outcome

`OtSetupInitHuntDialog_00015380` remains an honest Product C++ WIP. The
readable implementation and all authentic dependencies are retained, but VC4
assigns the two long-lived callee-saved registers in the opposite roles from
the original function once the four positioned-bitmap members are modeled as
genuinely non-trivial objects.

No Product source or manifest change was made in this audit. The frozen source
SHA-256 is:

```text
B467966A83D8A9F13ABF53C25813446FF4B34C5EBA7CFE0F127A97B4AE0A5854
```

The existing manifest row correctly remains `wip`, with only validated address
operand masks.

## Residual

The 536-byte function has one consistent hard difference family after masks:

```text
Original: dialog=EDI, base_unit_x/allocation-result/zero=ESI
Product:  dialog=ESI, base_unit_x/allocation-result/zero=EDI
```

The focused linked comparison reports the affected instruction sites at:

```text
0x33 0x3c 0x54 0x83 0x8e 0x96 0x9c 0xa6 0xac 0xc6 0xd4 0xd8
0xf7 0x15b 0x17a 0x18f 0x196 0x1bf 0x1c6 0x1e2 0x200
```

Instruction order, control flow, stack layout, calls, field offsets, and the
generated `/GX` allocation cleanup remain otherwise aligned. The known exact
pre-authentic-model reference object is:

```text
a/checkpoint50_product_eh_probe3/src_otwin_hunt_setup_init_hunt_dialog.obj
```

## Isolated cause

A disposable VC4 probe reproduced the source and varied the bitmap member type
traits independently:

| Positioned-bitmap declaration | Main-function result |
| --- | --- |
| no user-declared constructor or destructor | exact register roles |
| constructor only | exact register roles |
| destructor only | fixed ESI/EDI role swap |
| constructor and destructor | fixed ESI/EDI role swap |

Declaring a destructor on the aggregate Hunt state instead produces the same
swap. This isolates the change to VC4's treatment of a destructible allocation
type, not to the visible setup logic or the member constructor calls.

Removing the positioned-bitmap destructor declaration would recover the old
bytes, but it would make the class model false and regress the authentic
constructor/destructor work. That is not an acceptable match technique.

## Clean probes exhausted

All probes were compiled with legacy MSVC `/Gd /Zl /O1 /GX`. The following
source-level variations either reproduced the same fixed swap or changed real
instructions without improving the match:

- twenty declaration-order layouts, including moving the state, geometry,
  cursor, and base-unit locals across the declaration block;
- direct, const, delayed, reference, aggregate, and class-based dialog aliases;
- early, at-allocation, const, aggregate-held, pointer-alias, and reference
  forms of the state pointer;
- swapped scalar declarations, `int`/`short`/handle-type experiments, direct
  and parenthesized `new`, and a typedef-named allocation type;
- explicit `GetDialogBaseUnits` function-pointer and named-zero forms;
- split cursor, parent-window, and base-unit temporaries, plus rectangle helper
  methods and inlined geometry expressions;
- alternate null-test spellings;
- destructor declaration placement, an explicit exception specification, an
  inline body, an explicit aggregate destructor, and an array representation
  for the four bitmap members.

The placement-new experiment was rejected: VC4 removed the target's normal
`new`-expression EH cleanup shape, so it was neither byte-close nor a suitable
semantic replacement.

No `register`, `volatile`, ASM, naked functions, `_emit`, dead dependencies,
dummy locals, or translation-unit entropy controls were used.

## Recommended revisit condition

Revisit this function only when broader recovery provides evidence for the
original Hunt-state class declaration or another authentic ownership form that
changes VC4's allocation lowering. Repeating local declaration churn is
unlikely to help: the destructor trait alone deterministically selects the
current register coloring.

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`6082de8f260250eef3eac23d9f9f31fdc91e501b73ead09d0adb4d1114543c2f`).
The hard-offset set remains 21/400 (140/536 raw); only linked operand values
changed. The refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`a62a69487de920e5a4c4d0db29fcb0ffc39d2ab8e8bc3989b77af51138f9ebac`.
This is provenance-only rebinding; the freeze disposition is unchanged.
