# Trail Game Menu Dispatch / Draw Item WIP, 2026-06-04

## Target

- Manifest row: `FUN_00430000_00030000`
- Current manifest candidate: `_OtTrailGameMenuDispatch_00030000_Wip`
- Program / VA / RVA / size: `Oregon32.exe` / `0x00430000` /
  `0x00030000` / `0x171`
- Assigned WIP TU:
  `src/otwin/_recovery/trail/trail_game_menu_dispatch_20260604_wip.cpp`
- Guard: `OTWIN_ENABLE_TRAIL_GAME_MENU_DISPATCH_20260604_WIP`

Despite the inherited manifest name, the recovered behavior is the trail score
dialog owner-draw listbox item renderer. It fetches the score-list object from
`GetWindowLongA(window, 8)`, paints the selected/unselected list item rectangle,
draws the name and score columns with capped `DrawTextA` lengths, restores the
DC colors, and enables control `0x130` depending on the listbox selection count.

## Workspace Baseline

- The tree was already dirty in unrelated docs, WIP source, build-script, and
  manifest files at the start of this pass.
- No manifest, backlog, product-tree, exact scaffold, or build-script files were
  edited.
- A pre-edit summary match against existing `artifacts\otmatch\vc40` outputs
  reported `401/856` failures, so those artifacts were not a clean baseline.

## Build / Validation

The retained source is default-disabled because the root drain-to-0 WIP TU still
defines `_OtTrailGameMenuDispatch_00030000_Wip`. Enabling this file in the full
candidate build would duplicate the manifest symbol, so the enabled measurement
used a focused one-symbol harness. This is not full-manifest promotion evidence.

Focused VC4 harness, run from `O:\`:

```text
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Ob0 /DOTWIN_ENABLE_TRAIL_GAME_MENU_DISPATCH_20260604_WIP=1 /Foa\menu_dispatch_20260604_v3\trail_game_menu_dispatch.obj src\otwin\_recovery\trail\trail_game_menu_dispatch_20260604_wip.cpp
C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /MAP:a\menu_dispatch_20260604_v3\trail_game_menu_dispatch.map /OUT:a\menu_dispatch_20260604_v3\trail_game_menu_dispatch.dll a\menu_dispatch_20260604_v3\trail_game_menu_dispatch.obj
```

Best focused artifact paths:

```text
a\menu_dispatch_20260604_v3\trail_game_menu_dispatch.dll
a\menu_dispatch_20260604_v3\trail_game_menu_dispatch.map
a\menu_dispatch_20260604_v3\trail_game_menu_dispatch.obj
```

Best focused diff:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00030000 -Size 0x171 -CandidatePath a\menu_dispatch_20260604_v3\trail_game_menu_dispatch.dll -CandidateMapPath a\menu_dispatch_20260604_v3\trail_game_menu_dispatch.map -CandidateSymbol _OtTrailGameMenuDispatch_00030000_Wip
```

Result: `_OtTrailGameMenuDispatch_00030000_Wip` measured `260 / 369` raw
differences. The function size is exactly `0x171`.

A default-disabled full candidate build was also attempted from `O:\` with:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\menu_dispatch_20260604_full_disabled -DefaultOptimization /Od -SemanticOptimization /O1
```

It compiled through the new WIP TU, then failed at full link with:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

## Legal Mask Notes

No usable promotion mask set is proposed. The candidate still has non-maskable
instruction scheduling, register, branch, and stack-slot drift.

Isolated operand ranges in the best focused artifact that are individually
legal relocation/global/IAT operands once surrounding instruction shape matches:

- `16-19`: `GetWindowLongA` call operand.
- `284-287`: restore `SetTextColor` call operand.
- `299-302`: restore `SetBkColor` call operand.
- `318-321`: `SendMessageA` call operand.
- `324-327`: `EnableWindow` function-pointer/global load operand.

These ranges are not sufficient for promotion because adjacent non-maskable
bytes still differ.

## Hard Blockers

- The original caches `GetTextColor` through `ebp` (`mov ebp, [IAT]`, then
  `call ebp`) before reusing `ebp` for the item rectangle. The retained C++
  still emits a direct indirect-IAT call, which also keeps the saved text and
  background color stack slots reversed relative to the original.
- In the selected-item color branch, the original pushes the `GetSysColor`
  index before loading the function pointer into `edi`; VC4 keeps scheduling the
  pointer load before the push.
- The retained exact-size shape inlines `strlen`, but VC4 pushes some
  `DrawTextA` arguments early and uses branchless `sbb/and/add` count selection.
  The original scans first, then pushes `0`, the rect pointer, and a
  branch-selected `-1` or cap count.
- The restore-color calls are aligned enough for their IAT operands to be
  individually maskable, but the source still restores through the opposite
  saved stack slots/registers.
- The tail mostly matches the `SendMessageA` / `EnableWindow(GetDlgItem(...))`
  flow, but the original loads both `EnableWindow` and `GetDlgItem` pointers
  before testing the selection count; the retained source loads only
  `EnableWindow` before the test and loads `GetDlgItem` after it.

## Probe Summary

- Existing root manifest WIP in `scaffold_drain_to_0_wip.cpp`:
  `_OtTrailGameMenuDispatch_00030000_Wip` measured `367 / 369` against current
  existing artifacts.
- Existing semantic draw-item probe in
  `trail_game_command_timer_cluster_wip.cpp` measured `333 / 369`; it had the
  right behavior but called out to `strlen` and ended early.
- `a\menu_dispatch_20260604_v1`: first retained owner-draw source with
  `strlen` intrinsic, `319 / 369`; structure close but four bytes too long.
- `a\menu_dispatch_20260604_v2`: direct ternary in `DrawTextA` arguments,
  `331 / 369`; over-shortened the function.
- `a\menu_dispatch_20260604_v3`: retained best, exact `0x171` size and
  `260 / 369` raw differences.

## Status

No byte-identical or legal-mask-valid C++ candidate was found. The retained WIP
is readable semantic C++ for the owner-draw dispatch behavior and is preserved
behind `OTWIN_ENABLE_TRAIL_GAME_MENU_DISPATCH_20260604_WIP` for future
source-shape work.
