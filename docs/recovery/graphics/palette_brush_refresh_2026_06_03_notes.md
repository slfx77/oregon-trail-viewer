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

This attempt did not byte-close the function. The best tested candidate was
the width-live packed-local-frame variant built in `a\pb7`:

- Candidate symbol:
  `?OtCreateMainWindow_004035b0_20260603_Wip@MainWindowCreator_004035b0_20260603@@QAEXXZ`.
- Candidate RVA in `a\pb7\otwin-match-candidates.dll`: `0x0003ece0`.
- Raw residual: `91/244`.
- Legal mask ranges: not recorded because the function did not close. Several
  operand bytes are relocation/IAT/direct-call-address candidates, but the
  remaining residual includes non-maskable instruction ordering and stack-store
  scheduling drift.
- Tested source shape:
  `CreateWindowExA(..., frame_width, window_height, ...)` now passes the
  computed width directly instead of reloading `locals.rect.width`, keeping
  width live in `ebx` through the create-window call tail.
- This source change was not retained in the default WIP body because it still
  does not close and shifts enough layout-anchor RVAs to require broad manifest
  reanchoring for no accepted-row gain.

The packed local frame (`total_chrome_height`, saved-window rect, then
`OSVERSIONINFOA`) fixed the important stack offsets through the metrics and
version block. The width-live change additionally fixed the method size
(`0xf4`) and the final `CreateWindowExA` push train from the height argument
through the call/store/failure branch. The candidate now matches the original
prologue, saved-register order, local frame size (`0xa8`), metric call sequence
after the first import load, Windows version check, width calculation, the
metric-15/metric-4 chrome-total stack slot at `[esp+10]`, and the final
create-window call shape once past the string/IAT operands.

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
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\pb7 -DefaultOptimization /Od -SemanticOptimization /O1
```

Best candidate byte diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000035b0 -Size 0x000000f4 -CandidatePath a\pb7\otwin-match-candidates.dll -CandidateMapPath a\pb7\otwin-match-candidates.map -CandidateSymbol "?OtCreateMainWindow_004035b0_20260603_Wip@MainWindowCreator_004035b0_20260603@@QAEXXZ" -DumpHex
```

Result: `Differences: 91 / 244`.

Raw diff offsets:

```text
0x9, 0xa, 0xb, 0x17, 0x18, 0x19, 0x1a, 0x1f, 0x20, 0x21, 0x22, 0x26, 0x27, 0x28, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x4e, 0x4f, 0x50, 0x51, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f, 0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x90, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa4, 0xa5, 0xa6, 0xac, 0xad, 0xae, 0xaf, 0xc6, 0xc7, 0xc8, 0xc9, 0xcb, 0xcc, 0xcd, 0xce, 0xd2, 0xd3, 0xd4, 0xd5, 0xde, 0xdf, 0xe0, 0xe1, 0xe5, 0xe6, 0xe7, 0xe8
```

Best candidate disassembly diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000035b0 -Size 0x000000f4 -CandidatePath a\pb7\otwin-match-candidates.dll -CandidateMapPath a\pb7\otwin-match-candidates.map -CandidateSymbol "?OtCreateMainWindow_004035b0_20260603_Wip@MainWindowCreator_004035b0_20260603@@QAEXXZ"
```

Result: `Differences: 91 / 244`.

Default no-probe manifest summary against `a\pb7` with the tested source shape:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\pb7\otwin-match-candidates.dll -CandidateMapPath a\pb7\otwin-match-candidates.map -CandidateLcmtPath a\pb7\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\pb7\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\pb7\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\pb7\otwin-match-candidates-dllcrt.map -SummaryOnly -AllowMismatches
```

Result: `match: 455`, `mismatch: 401`.

Probe attempts that produced identical `91/244` bytes and were not kept:

- assigning `GetSystemMetrics` inside the first function-pointer call target;
- splitting the chrome-height expression through a scoped temporary;
- assigning `locals.rect.y = locals.rect.x`;
- adding `register` to `window_height`.

Retained source change in this pass: none. The tested `frame_width` argument
shape is documented here only.

Main-agent integration note:

- The `401/856` summary above is specific to the non-retained test shape.
- After restoring the default WIP body and retaining only this note update, the
  full default build from `O:\` into `a\verify_to150_batch2_cleaned` verified
  the expected baseline: `match: 701`, `mismatch: 155`.

## Concrete Blocker

The remaining blocker is VC4 register lifetime and scheduling around the first
metric call and the rect-prep block:

- At offset `0x2d`, the candidate loads the cached `GetSystemMetrics` import
  pointer before `push 5`; the original emits `push 5` first and then loads
  the pointer into `ebp`.
- At offsets `0x78` through `0x88`, after `GetSystemMetrics(4)`, the original
  first adds `eax` into `[esp+10]`, stores width to `[esp+1c]`, reloads the
  chrome total into `eax`, then computes height with
  `lea ebp,[eax+edi*2+0x1b8]`. The candidate precomputes
  `lea ebp,[edi*2+0x1b8]`, then adds `eax` into `[esp+10]`, then adds the
  stack total into `ebp`.
- At offsets `0x8d` through `0xa3`, the original stores width, zeros rect
  `x` and `y`, pushes `&rect`, stores height through the shifted
  `[esp+24]` slot, then pushes the INI section. The candidate stores width
  after the `lea`, pushes `&rect` before storing `y`, pushes the INI section,
  and only then stores height through `[esp+28]`.

These are not legal mask candidates; they are real opcode/order/stack-slot
differences. The next likely coaxing path is a local-store scheduling lever
that preserves the `add [esp+10], eax; mov [esp+1c], ebx; mov eax,[esp+10];
lea ebp,[eax+edi*2+0x1b8]` sequence before the `FUN_00401110` call.

## 2026-06-04 Follow-up

Retained source changes in
`src/otwin/_recovery/graphics/palette_brush_refresh_20260603_wip.cpp`:

- The first metric call now uses a one-off cast call:
  `((GetSystemMetricsFn_004035b0)GetSystemMetrics)(5)`, then declares the
  cached `get_metric` local for the remaining calls. This moves the first
  metric sequence to the original instruction shape:
  `push 5; mov ebp, [GetSystemMetrics]; call ebp`.
- The `CreateWindowExA` width argument remains `frame_width` instead of
  `locals.rect.width`, preserving the width-live final push train.
- The placement-helper call keeps the rect-height assignment in the first
  argument expression. This did not improve bytes by itself, but it documents
  the intended `push &rect; store height; push section` scheduling target.

Verification was done in a scratch-only isolated harness because the current
dirty repo-wide `build-match-candidates.ps1` link still fails with
`link.exe`: filename or extension too long.

Scratch artifacts:

- Stub TU: `a\palette_brush_refresh_20260604_worker\harness\palette_stubs.cpp`.
- Best retained DLL:
  `a\palette_brush_refresh_20260604_worker\best_retained\palette.dll`.
- Best retained map:
  `a\palette_brush_refresh_20260604_worker\best_retained\palette.map`.
- Best retained object:
  `a\palette_brush_refresh_20260604_worker\best_retained\palette.obj`.
- Candidate symbol:
  `?OtCreateMainWindow_004035b0_20260603_Wip@MainWindowCreator_004035b0_20260603@@QAEXXZ`.
- Candidate RVA in the isolated DLL: `0x00001000`.
- Raw isolated residual: `88/244`.

Best retained byte diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000035b0 -Size 0x000000f4 -CandidatePath a\palette_brush_refresh_20260604_worker\best_retained\palette.dll -CandidateMapPath a\palette_brush_refresh_20260604_worker\best_retained\palette.map -CandidateSymbol "?OtCreateMainWindow_004035b0_20260603_Wip@MainWindowCreator_004035b0_20260603@@QAEXXZ" -DumpHex
```

Probe results not retained:

- Default retained body before this pass: isolated `124/244`.
- Width-live only: isolated `92/244`.
- Width-live plus cast first metric call: isolated `88/244`; retained.
- Empty asm barriers around rect setup: `125/244`; changed allocation and
  final call shape.
- Volatile rect-field stores: `167/244`; changed stack/register allocation.
- Late `get_metric` declaration with a materialized `5` value: `92/244`;
  did not move the IAT load.
- Volatile read of `total_chrome_height`, explicit `chrome_total` local,
  reassociated height arithmetic, shift form, and `(frame_height + 0xdc) * 2`:
  all remained `88/244`.
- Height-before-zero rect source order: `90/244`.
- Volatile placement-helper rect parameter: `88/244`; no codegen effect.
- Saved-rect pointer alias: `92/244`.
- `#pragma optimize("t", off)`: `233/244`; broad regression.

Remaining blocker after the retained improvement:

- The first `GetSystemMetrics(5)` schedule is now structurally aligned; only
  its IAT operand bytes differ in the isolated artifact.
- The hard non-maskable drift is now concentrated in the rect-prep block at
  `0x78` through `0xa7`. The original emits:
  `add [esp+10], eax; mov [esp+1c], ebx; mov eax, [esp+10];
  lea ebp, [eax+edi*2+0x1b8]; xor edi, edi; lea eax, [esp+14];
  mov [esp+14], edi; mov [esp+18], edi; push eax; mov [esp+24], ebp;
  push section; call`.
- The retained candidate still emits:
  `lea ebp, [edi*2+0x1b8]; add [esp+10], eax; add ebp, [esp+10];
  xor edi, edi; lea eax, [esp+14]; mov [esp+1c], ebx;
  mov [esp+14], edi; push eax; mov [esp+1c], edi; push section;
  mov [esp+28], ebp; call`.

No mask ranges are proposed for this candidate. Several residual byte groups
are legal address/IAT/direct-call operands in the isolated harness, but the
rect-prep block still contains opcode/order/stack-slot differences that cannot
be masked.
