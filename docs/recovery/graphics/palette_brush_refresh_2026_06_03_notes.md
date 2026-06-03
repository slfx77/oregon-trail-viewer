# FUN_004035b0 / Main Window Creation WIP

Owned WIP lane for `FUN_004035b0_000035b0` at RVA `0x000035b0`, size
`0x000000f4`.

## Dossier

- Manifest row: `FUN_004035b0_000035b0`.
- Current manifest symbol: `_OtPaletteBrushRefresh_000035b0_Wip`.
- Exact scaffold symbol: `_FUN_004035b0_000035b0_Exact_RealCpp`.
- Candidate symbol in this lane:
  `?OtCreateMainWindow_004035b0_20260603_Wip@MainWindowCreator_004035b0_20260603@@QAEXXZ`.
- Prior manifest note: placeholder WIP measured `238/244` residual on
  2026-05-21.
- Baseline build note: `tools\otmatch\build-match-candidates.ps1` failed in
  `artifacts\otmatch\vc40` because the current dirty workspace has enough WIP
  source files to exceed the `link.exe` command-line length. Re-running the
  same build into `a\pbrbase` succeeded.
- Baseline manifest note: `match-functions.ps1 -SummaryOnly -AllowMismatches`
  against `a\pbrbase` reports `445` matches and `411` mismatches in the
  current dirty workspace.

## Behavior Recovered

Despite the historical WIP name, the original bytes are not palette-brush
logic. The helper is a `thiscall` startup/main-window creation routine:

- If the main window class has not been registered and there is no previous
  application instance, call `OtRegisterMainWindowClass` and set the registered
  flag.
- Read `GetSystemMetrics(5)` and `GetSystemMetrics(6)` as base frame metrics.
- Fill an `OSVERSIONINFOA`-sized structure (`0x94`) and call `GetVersionExA`.
- On Windows major version greater than `3`, add `GetSystemMetrics(45)` and
  `GetSystemMetrics(46)`.
- Compute the window width as `frame_x * 2 + 0x280`.
- Compute the window height as `GetSystemMetrics(15) + GetSystemMetrics(4) +
  frame_y * 2 + 0x1b8`.
- Initialize a four-int saved-window rectangle with `x = 0`, `y = 0`, computed
  width, and computed height, then call the internal INI/window-placement
  helper at `0x00401110` with `"Oregon Trail Window"`.
- Call `CreateWindowExA(0, class, title, 0x00ca0000, x, y, width, height,
  0, 0, app_instance, this)`, store the handle at `this + 4`, and call
  `FatalAppExitA(0, error_text)` if creation fails.

## Current Status

Best preserved semantic source is in
`src/otwin/_recovery/graphics/palette_brush_refresh_20260603_wip.cpp`.
No manifest, backlog, exact scaffold, product-tree, or shared recovery files
were edited.

This attempt did not byte-close the function. The best verified candidate is
the packed-local-frame variant built in `a\pbr3`:

- Candidate symbol:
  `?OtCreateMainWindow_004035b0_20260603_Wip@MainWindowCreator_004035b0_20260603@@QAEXXZ`.
- Candidate RVA in `a\pbr3\otwin-match-candidates.dll`: `0x0003eaf0`.
- Raw residual: `126/244`.
- Legal mask ranges: not recorded because the function did not close.

The packed local frame (`total_chrome_height`, saved-window rect, then
`OSVERSIONINFOA`) fixed the important stack offsets through the metrics and
version block. The candidate now matches the original prologue, saved-register
order, local frame size (`0xa8`), metric call sequence after the first import
load, Windows version check, width calculation, and the metric-15/metric-4
chrome-total stack slot at `[esp+10]`.

## Verified Commands

Successful baseline build into a short path:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\pbrbase -DefaultOptimization /Od -SemanticOptimization /O1
```

Baseline manifest summary in the current dirty workspace:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\pbrbase\otwin-match-candidates.dll -CandidateMapPath a\pbrbase\otwin-match-candidates.map -CandidateLcmtPath a\pbrbase\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\pbrbase\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\pbrbase\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\pbrbase\otwin-match-candidates-dllcrt.map -SummaryOnly -AllowMismatches
```

Result: `445` matches, `411` mismatches.

Best candidate build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\pbr3 -DefaultOptimization /Od -SemanticOptimization /O1
```

Best candidate byte diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000035b0 -Size 0x000000f4 -CandidatePath a\pbr3\otwin-match-candidates.dll -CandidateMapPath a\pbr3\otwin-match-candidates.map -CandidateSymbol "?OtCreateMainWindow_004035b0_20260603_Wip@MainWindowCreator_004035b0_20260603@@QAEXXZ" -DumpHex
```

Result: `Differences: 126 / 244`.

Best candidate disassembly diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000035b0 -Size 0x000000f4 -CandidatePath a\pbr3\otwin-match-candidates.dll -CandidateMapPath a\pbr3\otwin-match-candidates.map -CandidateSymbol "?OtCreateMainWindow_004035b0_20260603_Wip@MainWindowCreator_004035b0_20260603@@QAEXXZ"
```

Result: `Differences: 126 / 244`.

An additional direct-import/register-tail probe was attempted after `a\pbr3`,
but the current full candidate build is now blocked by an unrelated compile
error outside this lane:

```text
src\otwin\_recovery\trail\talk_dialog_response_paint_20260603_wip.cpp(63) : error C2156: pragma must be outside function
src\otwin\_recovery\trail\talk_dialog_response_paint_20260603_wip.cpp(65) : error C2156: pragma must be outside function
```

The source was restored to the last verified `a\pbr3` shape.

## Concrete Blocker

The remaining blocker is VC4 register lifetime and scheduling in the final
third of the function:

- At offset `0x2d`, the candidate loads the cached `GetSystemMetrics` import
  pointer before `push 5`; the original emits `push 5` first and then loads
  the pointer into `ebp`.
- At offsets `0x80` through `0xa3`, the original preserves computed width in
  `ebx`, reloads the chrome total into `eax`, computes window height into
  `ebp`, zeros `edi`, stores rect `x` and `y`, pushes `&rect`, then stores
  height through the shifted `[esp+24]` slot. The candidate computes height in
  `ebx`, clobbering the width register, and schedules the rect `y` and
  `height` stores after `push &rect`.
- At the `CreateWindowExA` call tail, the original pushes height from `ebp`
  and width from `ebx`; the candidate reloads width/x/y from stack slots and
  uses `ebx` for height. This also leaves the candidate method at `0xf8`
  bytes versus the original `0xf4`.

The next likely coaxing path is to keep `frame_width` live in `ebx` across the
INI helper call while reusing `ebp` for `window_height` after the final metric
call, without losing the fixed packed-local stack layout.
