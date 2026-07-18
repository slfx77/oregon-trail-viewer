# General Store form population recovery (2026-07-18)

`OtPopulateGeneralStoreForm_00007a10` is recovered as readable Product C++ in
`src/otwin/trade/populate_general_store_form.cpp`. The reviewed source SHA-256
is `498cefa7d2ddcdf7a909cbd482b244e40a0eb0874a77194181efcb7333d69e7e`.
The original Oregon32.exe function at RVA `0x00007a10` is `0x58b` bytes and
445 instructions.

## Recovered behavior

The function populates the General Store dialog in four stages:

- it loads the current landmark name, appends `" General Store"`, and writes
  the dialog title when the route identifier is present;
- it writes either the seven store capacity limits or the party's current
  inventory to controls `0x5fa` through `0x600`, using the original `"Have"`
  label for the current-inventory view;
- it loads seven localized item labels and formats each route-adjusted unit
  price; and
- it formats the party's available cash for control `0x62f`.

The retained low-28-bit route-identifier test is the original presence
predicate. The descriptor stores the identifier in its low word, so it has the
same game meaning as a nonzero-landmark test. The price helper also retains the
original fixed one-dollar eighth-item rule. The display loop currently visits
items zero through six, but the same dormant case is independently present in
the accepted General Store totals routine; it is original behavior rather than
synthetic code-generation work.

The seven capacity/current-inventory writes are intentionally explicit. The
original dialog has a fixed seven-row layout, and VC4 emits those rows as
distinct straight-line regions rather than compiling a temporary array and a
shared loop. The capacity path writes `20`, `50`, `100`, `3`, `3`, `3`, and
`2000`. The inventory path writes oxen, clothing, ammunition boxes, spare
wheels, spare axles, spare tongues, and the signed 16-bit combined food total.

## Source-shape closure

The prior compact implementation emitted a `0x2c7`-byte candidate with 207
instructions and an incorrect `0x88`-byte frame. Recovering the fixed rows,
the shared seventh-row tail, the duplicated price arithmetic, and the
function-wide dialog lifetime produced the original layout:

| Property | Original | Recovered candidate |
| --- | ---: | ---: |
| Body size | `0x58b` | `0x58b` |
| Instructions | 445 | 445 |
| Stack frame | `0x6c` | `0x6c` |
| Return offset | `+0x58a` | `+0x58a` |

The major region boundaries also agree at `+0xb9`, `+0xc7`, `+0x235`,
`+0x3d8`, `+0x3f2`, and `+0x537`. A natural function-scope `register` alias
for the dialog handle recovers the original EBX/EBP lifetime allocation. It
does not add work or change behavior.

The current-source diagnostic is
`artifacts/otmatch/sessions/55pct-v6/lanes/a017-populate-have-target/instruction-shape.json`.
It reports 400 byte-exact instructions, 45 paired address-only instructions,
zero structural mismatches, zero offset drift, and zero mismatch islands.
The no-mask linked comparison is `179/1419`; the focused object contains
exactly 45 relocations, one for every non-exact instruction.

## Relocation-only mask

The 45 complete four-byte operands below are the only mask ranges:

```text
4-7 50-53 61-64 69-72 80-83 143-146 158-161 168-171 181-184
222-225 278-281 334-337 390-393 446-449 502-505 566-569
602-605 616-619 660-663 674-677 718-721 743-746 787-790
801-804 845-848 859-862 903-906 917-920 961-964 985-988
1026-1029 1033-1036 1081-1084 1088-1091 1144-1147
1151-1154 1199-1202 1206-1209 1253-1256 1260-1263
1297-1300 1304-1307 1337-1340 1384-1387 1391-1394
```

They comprise 32 absolute data/import operands and 13 direct `_itoa` call
operands. Four of the absolute operands are indirect USER32 calls, while the
remaining USER32 imports are loaded into registers before use. The import
operands resolve to the same USER32 functions on both
sides. The original non-import targets were reviewed against the source and
disassembly: active route `0x0043a094`, resource module `0x004390ac`, journey
state `0x00439d58`, application module `0x004390a8`, price table
`0x00439d08`, `_itoa` `0x00435fa0`, and the owned strings at `0x0043957c`,
`0x00439588`, `0x00439594`, and `0x0043959c`. No opcode, register, stack,
branch, literal, or non-address data is masked.

The source contains no ASM, naked function, `_emit`, volatile/dead shaping,
embedded instruction bytes, or fake dependency. Final acceptance still
requires the full schema-4 paired-operand matcher, strict original-side mask
audit, Product-source audit, and VC4 Product link.
