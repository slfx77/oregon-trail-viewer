# Main Window Owned Resource Destructor Notes

Target: `FUN_00404730_00004730`, Oregon32.exe RVA `0x00004730`, size
`0x110`.

Current manifest symbol remains `_OtMainWindowOwnedResourceDtor_00004730_Wip`
in `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`.

## 2026-06-04 pass

Scratch build path: `M:\b6` via `M:\repo -> O:\`, physically under
`a\main_window_owned_resource_20260604_worker\b6`.

Final verification from the dirty worktree:

- Full manifest summary: `397/856` failures. This tree already has many
  unrelated dirty WIP/product/manifest changes, so this is not a clean
  promotion baseline.
- Manifest placeholder diff:
  `_OtMainWindowOwnedResourceDtor_00004730_Wip` at candidate RVA `0x0004d815`
  remains `261/272`.
- Semantic probe diff:
  `??1MainWindowOwnedResourceDtorCandidate_00404730@@UAE@XZ` at candidate
  RVA `0x0004563a` is `257/272` after this pass.

No byte-identical or mask-valid candidate was found. No mask ranges are
proposed; the remaining residual is dominated by non-maskable EH prologue,
instruction scheduling, and call-shape differences. Relocation/IAT/direct-call
operands would only become mask candidates after the instruction stream aligns.

## Source Change Kept

Changed the optional overlay release path in
`main_window_owned_resource_eh_probe.cpp` from:

```cpp
overlay->~MainWindowPositionedBitmap_00404730();
delete overlay;
```

to:

```cpp
overlay->~MainWindowPositionedBitmap_00404730();
operator delete(overlay);
```

The original instruction stream calls the positioned-bitmap destructor once,
then calls global `operator delete`. The previous source made VC4 emit a second
destructor call through the `delete` expression. Raw residual worsened from the
pre-edit semantic probe (`245/272`) to `257/272` because the shorter, more
accurate overlay block shifts the still-mismatched downstream stream; the
instruction shape of that block is nevertheless closer to the original.

## Probe Results

- Register-order schedule probes:
  - Swapping `load_cursor`/`set_cursor` declaration order put `LoadCursor` in
    `EDI` and `SetCursor` in `ESI`, matching the original register roles, but
    still loaded both imports too early and kept the busy-store too early.
  - Direct `PTR_SetCursor_00404730(...)` delayed the busy-store closer to the
    original, but regressed call shape to direct global calls and changed
    register allocation.
  - A combined delayed-`set_cursor` assignment collapsed back to the same shape
    as the register-order probe.
  - All schedule probes measured `257/272`; they were removed from the TU so
    they do not shift later linked recovery symbols.
- Flag probe:
  - Single-TU `/Od /GX` produces an inline SEH setup, but its prologue order,
    stack frame, locals, calls through stack slots, and long branches are broad
    regressions. `/O1 /GX` and `/O1 /GX /Oy-` keep the helper-call EH prologue.

## Current Shape Gaps

- Original starts with inline FS-chain setup:
  `mov eax, fs:[0]; push ebp; mov ebp, esp; push -1; push handler; push eax; ...`
  The semantic `/O1 /GX` destructor starts with `mov eax, handler; call
  __EH_prolog`.
- Original cursor setup keeps `LoadCursorA` in `EDI`, later loads `SetCursor`
  into `ESI`, and stores the busy flag between argument setup and the
  `LoadCursorA` call. Current semantic source either gets the register roles or
  the store placement, but not both with the original call form.
- The four positioned-bitmap cleanup funclet offsets still match the owner
  layout: `0x8c`, `0x64`, `0x3c`, `0x14`.

Promotion caveat: this TU also feeds the hardcoded cleanup-row lane for
`FUN_00405bb9`. Any accepted source-shape change here needs the normal
candidate-RVA reanchor pass before promotion. No manifest, backlog, product
source, generated exact file, or build script was edited in this pass.
