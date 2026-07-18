# Store Extension dialog callback source-shape audit (2026-07-18)

`OtStoreExDialogProc_000096b0` remains an honest Product C++ WIP. The
retained implementation is
`src/otwin/trade/store_extension_dialog_runtime.cpp` at SHA-256
`a60ec93d688ec909fa3af9298a44354e9fb15612433387466be3840f06ef255e`.
The manifest requests `0x796` / 1942 bytes at Oregon32.exe RVA `0x000096b0`,
using candidate symbol `_OtStoreExDialogProc_004096b0_ProductWip@16` and
object `src_otwin_trade_store_extension_dialog_runtime.obj`. The row has no
mask and remains `wip`.

The retained VC4 build is instruction-for-instruction shape aligned with the
original: both sides contain 561 instructions, with identical mnemonics,
sizes, and offsets. Raw comparison still reports `471/1942` differing bytes:

- 268 bytes belong to paired absolute-address operands;
- 201 bytes belong to paired external `rel32` call operands;
- 2 bytes are genuine register-coloring differences;
- internal control-flow targets have no drift.

The final structural island is not maskable:

```text
+0x3a5 original:  8d 4d e0    lea ecx,[ebp-20h]
        candidate: 8d 45 e0    lea eax,[ebp-20h]
+0x3a8 original:  51          push ecx
        candidate: 50          push eax
```

The call is the ordinary semantic expression
`GetWindowRect(dialog, &dialog_rect)`. Because the residual is register
coloring rather than a relocated address or control target, it must not be
masked. No promotion credit is justified yet.

## Retained source recovery

The previous best trial had `717/1942` raw differences, a `0x38` frame, a
four-byte function-size excess, and widespread EBX/EDI coloring differences.
The retained source closes those issues with three meaningful changes:

1. The message-specific memory workspace is function-wide. It declares the
   parent rectangle, parent-center point, one shared dialog/erase rectangle,
   and state pointer in the order needed for the original `0x2c` frame. The
   same rectangle is used by `WM_ERASEBKGND` and `WM_INITDIALOG`.
2. `WM_DRAWITEM` and `WM_COMMAND` retain the recovered switch topology, and
   the action-2 control tests remain independent where the original emitted
   independent tests.
3. `WM_COMMAND` dispatches with
   `switch (static_cast<unsigned short>(wparam))`. This is the semantic Win32
   low-word operation. VC4 emits the original EAX accumulator encodings,
   restores the exact `0x796` size, and preserves the original EBX/EDI
   allocation in dialog initialization.

The retained evidence is under
`artifacts/otmatch/sessions/55pct-v6/lanes/a007-store-ex/`:

- `retained-final-vc40/` is the final warm VC4 build;
- `retained-final-disasm.json` records the 561/561 aligned result;
- `workspace-direct-short-cast-disasm.json` records the equivalent winning
  source-shape trial.

## Discarded probes

The following clean hypotheses were measured and rejected or found neutral:

- direct unsigned-int selector, per-case returns, and a two-stage command ID;
- function-wide or reordered base-unit declarations;
- direct dialog parameter and direct parameter plus `register` base units;
- one-use and shared rectangle-pointer aliases;
- dialog-alias declaration movement and `register` initialization;
- an inline rectangle member wrapper.

Several probes restored one local register choice but perturbed the otherwise
exact allocator graph. None was retained. No ASM, `volatile`, dead use, fake
dependency, embedded original byte sequence, or unexplained mask was used.

## Promotion boundary

The accepted StoreEx cleanup thunks remain owned by the real callback TU, but
the main `0x96b0` row must remain WIP until the ECX/EAX island closes. If this
lane is revisited, treat the last pair as graph-global VC4 register coloring:
identical direct `GetWindowRect` source expressions in sibling callbacks can
emit either ECX or EAX. Do not repeat the discarded local-alias probes and do
not convert the pair into mask debt.
