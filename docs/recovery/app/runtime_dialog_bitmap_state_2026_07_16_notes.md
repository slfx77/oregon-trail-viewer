# Shared-message dialog bitmap-state RAII recovery

The Product implementation in
`src/otwin/app/runtime_dialog_dispatch.cpp` now models the six positioned
bitmaps owned by the shared-message dialog as ordinary C++ members with
constructors and destructors. The dialog allocates the aggregate with `new`
and releases it with `delete`; VC4 therefore emits the same constructor
unwind cleanup shapes found at Oregon32.exe RVAs `0x164c` through `0x1689`.

This replaces manual aggregate initialization and destruction. It also removes
the extra `SetWindowLongA(dialog, 8, 0)` call from `WM_DESTROY`, which is not
present in the original callback.

## Product evidence

The aggregate constructor
`??0RuntimeDialogBitmapState_00401570@@QAE@XZ` is called by the canonical
Product callback. Its six member constructors provide real resource-safe
initialization; this is not a recovery-only owner or an unused layout probe.
The source is compiled with VC4 `/GX` so member construction has the original
unwind semantics.

The six manifest rows use symbol-relative anchors in
`src_otwin_app_runtime_dialog_dispatch.obj`:

| Original RVA | Constructor offset | Member offset | Raw differences |
| --- | --- | --- | --- |
| `0x164c` | `+0x83` | `0xc8` | rel32 bytes only |
| `0x165a` | `+0x91` | `0xa0` | rel32 bytes only |
| `0x1668` | `+0x9f` | `0x78` | rel32 bytes only |
| `0x1673` | `+0xaa` | `0x50` | rel32 bytes only |
| `0x167e` | `+0xb5` | `0x28` | rel32 bytes only |
| `0x1689` | `+0xca` | `0x00` | rel32 bytes only |

The masks cover only the generated direct-jump displacement to the positioned
bitmap destructor. Isolated and integrated VC4 `/O1 /GX` builds produced the
same constructor-relative offsets. Schema-3 verification reported all six
rows as passing with zero verifier errors, and the strict mask audit reported
zero debt, partial ranges, unexplained ranges, or full-function masks.
