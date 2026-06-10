# Main Window Owned Resource Destructor Notes

Target: `FUN_00404730_00004730`, Oregon32.exe RVA `0x00004730`,
size `0x110`.

Current manifest symbol remains `_OtMainWindowOwnedResourceDtor_00004730_Wip`.
No manifest, backlog, product-tree, or generated exact files were edited in
this pass.

## 2026-06-05 pass

Ghidra evidence:

- Generated focused local decompile:
  `tools/ghidra/otwin32/output/main_window_owned_resource_dtor_20260605_decompile.c`.
- Ghidra decompile names the first imported release call as `FreeLibrary` on
  `DAT_004390ac`; the older root probe symbol is still named
  `PTR_DeletePaletteObject_00404730`, so the new WIP source keeps that external
  symbol for codegen/linkage and documents the semantic meaning locally.
- Behavior: set busy cursor, release the resource-module/global handle, delete
  two mandatory GDI objects plus three optional GDI objects, destroy/delete the
  optional positioned-bitmap overlay, shut down journey runtime, restore arrow
  cursor, then run four positioned-bitmap member destructor cleanups.

Focused source:

- `src/otwin/_recovery/app/main_window_owned_resource_dtor_20260605_wip.cpp`
- Disabled by default; focused build enables it with
  `/DOTWIN_ENABLE_MAIN_WINDOW_OWNED_RESOURCE_DTOR_20260605`.

Build artifact:

- `artifacts/otmatch/main_window_owned_resource_dtor_20260605_p3/otwin-match-candidates.dll`
- Map:
  `artifacts/otmatch/main_window_owned_resource_dtor_20260605_p3/otwin-match-candidates.map`
- Build command used LegacyMsvc with `/GX` in `ExtraCompileFlags` for the
  focused comparison.

Final focused diffs:

- New app WIP destructor:
  `??1MainWindowOwnedResourceDtor_00404730_20260605@@UAE@XZ`
  at candidate RVA `0x00038640`: raw residual `257/272`.
- Existing root semantic probe:
  `??1MainWindowOwnedResourceDtorCandidate_00404730@@UAE@XZ`
  at candidate RVA `0x00047b8a`: raw residual `257/272`.
- Current manifest scaffold symbol in the same focused artifact:
  `_OtMainWindowOwnedResourceDtor_00004730_Wip`
  at candidate RVA `0x00050215`: raw residual `260/272`.

Verdict:

- Not byte-identical.
- Not mask-only. Remaining differences are structurally blocked by real
  code-shape drift:
  - original begins with inline FS-chain EH setup, while VC4 `/O1 /GX` emits
    the helper-call EH prologue (`mov eax, handler; call __EH_prolog`);
  - original initializes EH state through `mov dword [ebp-4],0` followed by
    byte state stores, while the candidate starts at state `3` after the helper
    prologue;
  - cursor setup still schedules the busy-flag store and import loads before
    the original's argument/call order.
- Relocation/IAT/direct-call operands would be mask candidates only after those
  instruction-shape differences close. No new masks are proposed.
