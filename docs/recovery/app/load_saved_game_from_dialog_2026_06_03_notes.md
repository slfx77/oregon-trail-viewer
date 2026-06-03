# OtLoadSavedGameFromDialog 2026-06-03 WIP Notes

Target: `OtLoadSavedGameFromDialog_0000c4e0`, `Oregon32.exe` RVA
`0x0000c4e0`, VA `0x0040c4e0`, size `0x2a4` / 676 bytes.

Current manifest row: `tools/otmatch/functions.vc40-real-cpp.csv` row 710
maps the function to `_OtLoadSavedGameFromDialog_0000c4e0_Wip` and records the
2026-05-21 drain-pass residual `668/676`. That symbol remains the active
manifest candidate; this pass did not edit the manifest.

Owned WIP source:
`src/otwin/_recovery/app/load_saved_game_from_dialog_20260603_wip.cpp`.
It is default-disabled behind
`OTWIN_ENABLE_LOAD_SAVED_GAME_FROM_DIALOG_20260603_WIP` and exposes
`_OtLoadSavedGameFromDialog_0000c4e0_20260603_Wip` only for focused probes.

## Dossier

- Exact scaffold:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp` contains
  `OtLoadSavedGameFromDialog_0000c4e0_Exact_RealCpp`, described as
  non-contiguous, 188 instructions.
- Prior WIP:
  `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp` currently models the
  row as `OtInitializeJourneyRuntime_0001a120_Wip(); cash=80000; return 1;`.
- Ghidra:
  `tools/ghidra/otwin32/output/onehundrednineteenth_graphics_decompile.c`
  names and describes the function. `onehundredeighteenth_graphics_decompile.c`
  carries the same body before the rename.
- Related patterns:
  `docs/recovery/trail/initialize_journey_runtime_2026_06_03_notes.md` is useful
  for the `/GX` cleanup-frame/new-expression shape around journey allocation.
  `src/otwin/trail/copy_trail_date_names.cpp` identifies `0x00419430` as the
  constructor-like date-name copy called after replacement journey allocation.
  `src/otwin/app/utility_stubs.cpp` contains the `GetOpenFileNameA` import thunk
  and the `0x00430a40` allocation wrapper.

Recovered behavior:

- Copy the save-file filter string (`"Oregon Trail games\0*.SAV\0"`) into a
  local filter buffer and zero a local `OPENFILENAMEA` (`0x4c` bytes).
- Read `Game Configuration` / `Game Dir` from `oregon.ini`, then run
  `GetOpenFileNameA` through the local thunk at `0x00430550`.
- Open the selected file read-only, reset the existing journey state through
  `0x0041a000`, read `0x158` bytes into `g_journeyState`, then read up to
  `0x7d00` journal bytes into the global-locked journal text handle.
- Close the file, null-terminate journal text at `bytesRead - 1`, unlock the
  handle, load the restored route descriptor from journey offset `0x8e`, and
  validate the loaded journey through `0x004194b0`.
- On invalid save: show the "not an Oregon Trail file" message, delete the old
  journey block, allocate `0x158` bytes, run the `0x00419430` constructor-like
  initializer if allocation succeeded, and store the replacement journey.
- On valid save: copy the selected file title to `DAT_00439650`, null the
  directory string at `nFileOffset - 1`, and update `Game Dir` in `oregon.ini`
  if the selected directory differs from the INI value.

## Original Byte Shape

Key original disassembly constraints:

- `/GX` EH prologue: `fs:[0]`, `push -1`, handler `0x0040c6ca`, then
  `sub esp,37Ch`.
- Local layout after the large-buffer fix:
  filter at `[ebp-7c]`, `OPENFILENAMEA` at `[ebp-60]`, file buffer at
  `[ebp-180]`, initial directory at `[ebp-284]`, file title at `[ebp-388]`.
- Filter copy is inline `rep movsd; movsw; movsb` for 27 bytes.
- `OPENFILENAMEA` zeroing is inline `rep stosd` over `0x13` dwords.
- `GetOpenFileNameA` is a direct call to thunk `0x00430550`.
- `ReadFile` is loaded once into `ebx` from the IAT slot and called twice via
  `call ebx`; `ebx` is also the early zero register and final loaded-result
  register.
- File handle is kept in `edi`.
- The invalid-save replacement allocation has a local EH state write and an
  inline delete cleanup funclet at `0x0040c6d4`.
- The successful directory comparison is VC4's inline `strcmp` shape, comparing
  two bytes per loop and ending with `sbb eax,eax; sbb eax,0ffh`.

## Builds And Measurements

The standard baseline command to `artifacts\otmatch\vc40` compiled all objects
but failed to link in the current dirty worktree:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

Focused `/GX` build command:

```powershell
& powershell -NoProfile -ExecutionPolicy Bypass -Command "& {
  .\tools\otmatch\build-match-candidates.ps1 `
    -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
    -OutputDirectory a\loadsg3 `
    -DefaultOptimization /Od -SemanticOptimization /O1 `
    -ExtraCompileFlags @('/DOTWIN_ENABLE_LOAD_SAVED_GAME_FROM_DIALOG_20260603_WIP=1','/GX')
}"
```

Best current result:

- Symbol: `_OtLoadSavedGameFromDialog_0000c4e0_20260603_Wip`
- Artifact: `a\loadsg3\otwin-match-candidates.dll`
- Map: `a\loadsg3\otwin-match-candidates.map`
- Candidate RVA: `0x00038690`
- Raw residual: `614 / 676`

Focused full-manifest summary against `a\loadsg3` is not promotion-grade:
`420/856` failures with `/GX` applied globally in the dirty worktree. The target
manifest row still fails there because the manifest row remains pointed at the
old root WIP symbol, not this isolated 2026-06-03 candidate.

Earlier probes:

- `a\loadsg0`: first behavior source without effective `/GX`, raw `649/676`;
  no EH prologue.
- `a\loadsg1`: effective `/GX`, raw `615/676`; got the EH prologue.
- `a\loadsg2`: fixed file buffer to `0x104` and reordered final OFN field
  stores, raw `614/676`; got `sub esp,37Ch` and aligned large locals.
- `a\loadsg3`: short-lived zero-register hint, raw `614/676`; no codegen
  improvement over `loadsg2`.

## Residual And Blockers

Not byte-closed and not promotable.

The best source now matches the broad prologue family, stack size, filter copy,
OFN zeroing, large local layout, journal-read tail, route/validate calls, and
inline `strcmp` family. The remaining mismatches are structural and cannot be
masked:

- The source does not force the original `xor ebx,ebx` after the filter copy.
  VC4 still uses immediate zero pushes in the early call setup.
- Register ownership differs: candidate keeps the file handle in `esi` and the
  cached `ReadFile` pointer in `edi`; original uses `edi` for the file handle
  and `ebx` for the cached `ReadFile` pointer.
- Branch layout differs: candidate emits inline early returns for cancel,
  unreadable, and read-failure paths; original routes cancel/read failure to the
  shared epilogue and places the unreadable-file message block at the tail.
- The invalid-save replacement allocation does not yet reproduce the original
  local EH state write and delete cleanup funclet schedule.
- Direct helper calls are local WIP stubs or local behavior names, not final
  subsystem helpers. Their operands would be legal mask candidates only after
  instruction shape closes.

No mask ranges are proposed for this WIP. Legal masks, after structural closure,
would be limited to the EH handler operand, data/string absolute operands,
IAT operands, and direct-call rel32 operands.
