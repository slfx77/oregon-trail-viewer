# OtRestoreTrailViewAfterRiverCrossing recovery notes, 2026-06-03

Target: `OtRestoreTrailViewAfterRiverCrossing_0002c180`, original RVA
`0x0002c180`, size `0x157`.

Allowed WIP source:
`src/otwin/_recovery/trail/restore_trail_view_after_river_crossing_20260603_wip.cpp`.
The candidate is default-disabled behind
`OTWIN_ENABLE_RESTORE_TRAIL_VIEW_AFTER_RIVER_CROSSING_20260603_WIP`.

## Dossier

- Manifest row: `OtRestoreTrailViewAfterRiverCrossing_0002c180`,
  `Oregon32.exe`, VA `0x0042c180`, RVA `0x0002c180`, size `0x157`,
  current symbol `_OtRestoreTrailViewAfterRiverCrossing_0002c180_Wip`.
- Current manifest note: WIP semantic conversion replacing the `_emit`
  scaffold; prior drain-to-100 measurement was `329/343` raw residual on
  2026-05-21.
- Current scaffold owner:
  `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`.
  The scaffold body is only a placeholder that clears river/trail state and
  delegates to the resume-view WIP.
- Generated exact owner:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`,
  `OtRestoreTrailViewAfterRiverCrossing_0002c180_Exact_RealCpp`.
- Ghidra sources:
  `tools/ghidra/otwin32/output/thirtyfifth_graphics_decompile.c`,
  `tools/ghidra/otwin32/output/function_neighborhood_7.txt`,
  `tools/ghidra/otwin32/output/function_metrics_oregon32_exe.csv`.

## Recovered Shape

- This is a `__thiscall` trail-dialog method. `this` is copied to `edi`;
  owner window is copied to `esi` after stopping river-crossing sound.
- The active river-crossing state at `this + 0xa14` receives the initial
  stop-sound call and, when non-null, a destroy call before being deleted and
  cleared.
- `this + 0xa20` is the river-crossing/trail submode and is reset to zero
  before `OtSyncTrailActionControls(owner, 1)`.
- `this + 0xa0c` is a status/diary text object. It receives the
  river-crossing caption text through a `thiscall` dependency, matching the
  original `mov ecx,[edi+0xa0c]` schedule.
- `OtComputeTrailProgressRange(&start, &end)` writes two stack locals. The
  `end` local is used for the progress-meter reset.
- The render pass gets `dc = GetDC(owner)`, selects `DAT_004390bc`, realizes
  the palette, calls the travel-scene object at `this + 0xa10`, then resets
  the progress-meter object at `this + 0x78c`.
- The menu tail enables menu items 0 through 3 using `MF_GRAYED`/`0x400`,
  then redraws the parent menu bar.

## Validation

Build used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rtvr2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESTORE_TRAIL_VIEW_AFTER_RIVER_CROSSING_20260603_WIP=1
```

Best retained symbol:
`?OtRestoreTrailViewAfterRiverCrossing_20260603_RealCpp@TrailRestoreViewState_0042c180_20260603@@QAEXPAX@Z`

Artifact:
`a\rtvr2\otwin-match-candidates.dll`

Diff used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002c180 -Size 0x157 `
  -CandidatePath a\rtvr2\otwin-match-candidates.dll `
  -CandidateMapPath a\rtvr2\otwin-match-candidates.map `
  -CandidateSymbol "?OtRestoreTrailViewAfterRiverCrossing_20260603_RealCpp@TrailRestoreViewState_0042c180_20260603@@QAEXPAX@Z" `
  -DumpHex
```

Retained candidate result: `95/343` raw residual.

Raw diff offsets:

```text
0x10, 0x11, 0x12, 0x13, 0x28, 0x29, 0x2f, 0x30, 0x31, 0x32,
0x34, 0x35, 0x36, 0x37, 0x3a, 0x3b, 0x3c, 0x48, 0x49, 0x4a,
0x4b, 0x4d, 0x4e, 0x4f, 0x50, 0x5f, 0x60, 0x61, 0x64, 0x65,
0x66, 0x67, 0x82, 0x83, 0x84, 0x85, 0x89, 0x8a, 0x8b, 0x8c,
0x92, 0x93, 0x94, 0x95, 0x98, 0x99, 0x9a, 0x9b, 0xa3, 0xa4,
0xa5, 0xa6, 0xaa, 0xab, 0xac, 0xad, 0xd3, 0xd4, 0xd5, 0xd6,
0xe5, 0xe6, 0xe7, 0xe8, 0xed, 0xee, 0xef, 0xf0, 0xf7, 0xf8,
0xf9, 0xfa, 0xfb, 0x100, 0x103, 0x104, 0x105, 0x106, 0x107,
0x109, 0x10d, 0x10e, 0x10f, 0x110, 0x11c, 0x11f, 0x12c, 0x12f,
0x13c, 0x13f, 0x145, 0x149, 0x14a, 0x14b, 0x14c
```

## Mask-Eligible Ranges

These original-offset ranges are legal only after the non-mask menu-tail
instruction bytes below close:

```text
10-13    direct call to OtStopSfxAndWaveAudioDependency_20260603
28-2b    direct call to OtSyncTrailActionControlsDependency_20260603
2f-32    River Crossing title string address
34-37    River Crossing body string address
3a-3d    direct call to OtRunSharedMessageDialog_00401e70_RealCpp
48-4b    status/caption string address
4d-50    direct call to OtUpdateTrailStatusTextDependency_20260603
5e-61    direct call to OtDestroyRiverCrossingStateDependency_20260603
64-67    direct call to operator delete / OtSmallFn_00430730
82-85    direct call to OtComputeTrailProgressRangeDependency_20260603
89-8c    GetDC IAT operand
92-95    DAT_004390bc palette global operand
98-9b    SelectPalette IAT operand
a3-a6    RealizePalette IAT operand
aa-ad    DAT_0043b650 caption short global operand
d3-d6    direct call to OtRenderTrailTravelSceneDependency_20260603
e5-e8    direct call to OtResetTrailMapProgressLineDependency_20260603
ed-f0    ReleaseDC IAT operand
f8-fb    GetParent IAT operand, but not the preceding modrm byte at f7
104-107  GetMenu IAT operand, but not the preceding modrm byte at 103
10d-110  EnableMenuItem IAT operand
149-14c  DrawMenuBar IAT operand
```

## Remaining Blockers

- Not promotable. The candidate is instruction-shape aligned through
  `ReleaseDC`, aside from maskable address/import/direct-call operands, but
  the menu tail has non-maskable register allocation drift.
- Original menu-tail import caching:

```text
push 400h
mov ebx,[GetParent]
push 0
push esi
call ebx
push eax
mov edi,[GetMenu]
call edi
push eax
mov ebp,[EnableMenuItem]
call ebp
```

- Retained candidate:

```text
push 400h
mov edi,[GetParent]
push 0
push esi
call edi
push eax
mov ebx,[GetMenu]
call ebx
push eax
mov ebp,[EnableMenuItem]
call ebp
```

- Non-maskable residual bytes are the `ebx`/`edi` modrm and indirect-call
  opcode bytes at offsets `0xf7`, `0x100`, `0x103`, `0x109`, `0x11c`,
  `0x11f`, `0x12c`, `0x12f`, `0x13c`, `0x13f`, and `0x145`.
- The earlier explicit function-pointer-local tail was worse (`233/343`) and
  loaded all three menu function pointers before the first menu-item pushes.
  The retained direct-import tail is closer and keeps the original length.

## 2026-06-03 Continuation

Reproduced the retained source from the short `O:\` repo path:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rtvr_c180_agent `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESTORE_TRAIL_VIEW_AFTER_RIVER_CROSSING_20260603_WIP=1
```

Diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002c180 -Size 0x157 `
  -CandidatePath a\rtvr_c180_agent\otwin-match-candidates.dll `
  -CandidateMapPath a\rtvr_c180_agent\otwin-match-candidates.map `
  -CandidateSymbol "?OtRestoreTrailViewAfterRiverCrossing_20260603_RealCpp@TrailRestoreViewState_0042c180_20260603@@QAEXPAX@Z" `
  -DumpHex
```

Result remains `95/343` raw residual with the same raw offsets listed above.

Additional probes compiled as single-TU VC4 object checks:

- Wrapping the HDC render/reset/release block in an inner scope was byte-neutral
  for the tail and did not change the retained `edi`/`ebx` import-cache swap.
- Rewriting the tail with explicit `parent`, `menu`, `item`, and `flags`
  locals delayed `push 400h` until after `GetParent`/`GetMenu`; this diverged
  from the original schedule and was discarded.
- Naming only `parent` as a register local also moved each `GetParent` call
  before `push 400h`; discarded.
- Routing only `GetParent` through a WIP function-pointer global made VC4 emit
  repeated `call dword ptr [PTR_GetParent...]` calls and grew the function;
  discarded.
- A `register GetParentFn get_parent = GetParent;` local is the closest new
  probe: it assigns `GetParent` to `ebx`, `GetMenu` to `edi`, and
  `EnableMenuItem` to `ebp`, matching the original register colors. However,
  VC4 hoists the `GetParent` IAT load before the first flags push:

```text
candidate probe:
mov ebx,[GetParent]
push 400h
push 0
push esi
call ebx
push eax
mov edi,[GetMenu]
call edi
push eax
mov ebp,[EnableMenuItem]
call ebp
```

  Original still requires:

```text
push 400h
mov ebx,[GetParent]
push 0
push esi
call ebx
push eax
mov edi,[GetMenu]
call edi
push eax
mov ebp,[EnableMenuItem]
call ebp
```

- Moving the `get_parent = GetParent` assignment into the first nested call or
  into a comma expression in the `item` argument did not prevent the hoist.
- Declaring a `flags` register before `get_parent` made the register colors
  worse (`GetParent` in `ebp`, `EnableMenuItem` in `ebx`).

Conclusion: no byte-identical or mask-only-valid candidate was found. The
remaining blocker is a non-maskable VC4 scheduler/allocation tradeoff: direct
imports keep the original `push 400h` / load schedule but color `GetParent`
and `GetMenu` as `edi`/`ebx`; the readable `GetParentFn` local colors them as
`ebx`/`edi` but moves the `GetParent` load before `push 400h`. Neither the
register byte drift nor the load/push inversion is legally maskable.

## 2026-06-04 Worker Continuation

Reproduced the retained source from `O:\` before later unrelated worktree
changes entered the build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\restore_view_20260604_worker\v0 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags @(
    "/DOTWIN_ENABLE_RESTORE_TRAIL_VIEW_AFTER_RIVER_CROSSING_20260603_WIP=1",
    "/DOTWIN_RESTORE_TRAIL_VIEW_MENU_TAIL_20260604_VARIANT=0")
```

Diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002c180 -Size 0x157 `
  -CandidatePath a\restore_view_20260604_worker\v0\otwin-match-candidates.dll `
  -CandidateMapPath a\restore_view_20260604_worker\v0\otwin-match-candidates.map `
  -CandidateSymbol "?OtRestoreTrailViewAfterRiverCrossing_20260603_RealCpp@TrailRestoreViewState_0042c180_20260603@@QAEXPAX@Z" `
  -DumpHex
```

Best retained result remains `95/343` raw residual.

Best retained symbol:
`?OtRestoreTrailViewAfterRiverCrossing_20260603_RealCpp@TrailRestoreViewState_0042c180_20260603@@QAEXPAX@Z`

Best retained artifact:
`a\restore_view_20260604_worker\v0\otwin-match-candidates.dll`

The default source path is still variant `0` and compiles to the same retained
menu tail:

```text
push 400h
mov edi,[GetParent]
push 0
push esi
call edi
push eax
mov ebx,[GetMenu]
call ebx
push eax
mov ebp,[EnableMenuItem]
call ebp
```

Additional default-disabled full-method probes retained in the WIP TU:

- Variant `1`: explicit assignment-in-call `get_menu`/`get_parent`. This gives
  the original call registers (`GetParent` in `ebx`, `GetMenu` in `edi`,
  `EnableMenuItem` in `ebp`) but hoists both `GetMenu` and `GetParent` loads
  before `push 400h`.
- Variant `2`: explicit `enable_menu_item` local. This delays `GetParent` into
  `ebx` after the flags push, but hoists `EnableMenuItem` into `edi`, assigns
  `GetMenu` to `ebp`, and leaves the call order/register roles rotated.
- Variant `3`: initialized `get_menu` then `get_parent`. This matches variant
  `1` at the object level: correct registers, wrong pre-push load schedule.

Object-only probes discarded after inspection:

- Single function-pointer locals for only `GetParent` or `GetMenu`; VC4 folded
  them back to the retained direct-import tail.
- Three explicit function-pointer locals in several declaration orders; the
  closest variants got the original registers but loaded all imports before
  the first `push 400h`.
- Ghidra-literal `flags`, `item`, `parent_window`, and `menu` locals; these
  moved `GetParent`/`GetMenu` before the `MF_GRAYED` and item pushes.
- `volatile` function-pointer locals; these introduced stack temporaries and
  changed function length.
- Removing `register` from `state`, `owner`, or `crossing`, and adding it to
  `dc`; these were byte-neutral for the tail register allocation.
- Backend/optimization spikes on the isolated TU: `/d2norecy`, `/d2norisc`,
  `/d2noforder`, `/d2nosched`, `/d2nocombine`, `/d2nofpeep`, `/d2noimmreg`,
  `/Oa`, `/Og-`, `/Os`, `/Ot`, `/Ox`, `/O2`, and `/Oy-`. None produced a
  byte-identical or mask-only-valid tail; `/Og-` and `/Oy-` changed broader
  function shape and were discarded.

No mask-valid candidate was found. The mask-eligible ranges above remain
valid only after the menu-tail instruction bytes close. Current non-maskable
tail blockers remain the register/schedule bytes at `0xf7`, `0x100`, `0x103`,
`0x109`, `0x11c`, `0x11f`, `0x12c`, `0x12f`, `0x13c`, `0x13f`, and `0x145`
for the retained direct-import tail. The alternate variants trade those for
non-maskable import-load hoists before `push 400h` or rotated
`GetMenu`/`EnableMenuItem` call registers.

After the successful `v0` build, later full candidate builds in this worktree
were blocked by concurrent changes outside this lane: the build picked up new
river trade-offer-list sources and failed with an unresolved
`_OtConstructRiverTradeDialogStateDependency_004277b0_20260604` symbol, and
one retry hit LINK `LNK1141`. Those files were not edited in this lane; object
diagnostics for this WIP TU still compile from `O:\` under the assigned scratch
directory.
