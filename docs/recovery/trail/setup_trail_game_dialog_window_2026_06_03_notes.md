# OtSetupTrailGameDialogWindow WIP - 2026-06-03

Target: `OtSetupTrailGameDialogWindow_0002ee60`, `Oregon32.exe` RVA
`0x0002ee60`, VA `0x0042ee60`, size `0x128`.

Manifest row remains unchanged and still points at
`_OtSetupTrailGameDialogWindow_0002ee60_Wip`. No manifest, backlog, generated
exact source, or product TU edits were made.

## Source

New guarded TU:
`src/otwin/_recovery/trail/setup_trail_game_dialog_window_20260603_wip.cpp`.

The TU defaults off:
`OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP` defaults to `0`.

## Build Notes

The normal long output path hit the Windows command-line limit after the dirty
tree accumulated many WIP files:

`Program 'link.exe' failed to run: The filename or extension is too long`

Using short output directories allowed the required repo build script to
complete.

Default-disabled verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory c `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Focused enabled `/GX` verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory b -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP=1','/GX')"
```

The retained `b` output was moved under ignored
`artifacts/otmatch/setup-ee60-20260603-gx` after diffing.

The default-disabled scratch build (`c`, removed after verification) leaves the
manifest-owned root WIP residual at `289/296`:

- Symbol: `_OtSetupTrailGameDialogWindow_0002ee60_Wip`
- Candidate RVA: `0x0004e500`

## Candidates

Focused artifact dir: `artifacts/otmatch/setup-ee60-20260603-gx`.

| Symbol | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `_OtSetupTrailGameDialogWindowTempsNewExpr_20260603_Wip` | `0x0005f150` | `247/296` |
| `_OtSetupTrailGameDialogWindowBaseUnitsLocalWidth_20260603_Wip` | `0x0005eed0` | `249/296` |
| `_OtSetupTrailGameDialogWindowExplicitInitResult_20260603_Wip` | `0x0005f010` | `250/296` |
| `_OtSetupTrailGameDialogWindowManualConstruct_20260603_Wip` | `0x0005f290` | `290/296` |

Best preserved WIP:
`_OtSetupTrailGameDialogWindowTempsNewExpr_20260603_Wip`.

Raw diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002ee60 -Size 0x128 `
  -CandidatePath artifacts\otmatch\setup-ee60-20260603-gx\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\setup-ee60-20260603-gx\otwin-match-candidates.map `
  -CandidateSymbol _OtSetupTrailGameDialogWindowTempsNewExpr_20260603_Wip `
  -DumpHex
```

Raw diff result:

- Original RVA: `0x0002ee60`
- Candidate RVA: `0x0005f150`
- Size: `296` bytes
- Differences: `247 / 296`
- First drift after legal EH handler operand is at the
  `GetDialogBaseUnits` load/call sequence:
  original `8B 3D <iat>; FF D7`, candidate `8B 1D <iat>; FF D3`.

## Mask Review

Not promotable. Some individual address operands are legal mask candidates in
isolation, but the surrounding instruction bytes do not match.

Legal address/import/direct-call operands present in the best WIP include:

- `0x0c-0x0f`: EH handler address operand.
- `0x28-0x2b`: `GetParent` IAT operand.
- `0x2f-0x32`: first `GetClientRect` IAT operand.
- `0x35-0x38`: `GetDialogBaseUnits` IAT operand, but offset `0x34` is a
  non-maskable ModRM/register drift (`edi` vs `ebx` load).
- Later `E8` direct-call operands for `OtScaleDialogChildFromDialogUnits`,
  allocation, constructor, and init are address operands, but they are not
  closure-ready because nearby stack/register scheduling is still different.

## Non-Maskable Blockers

- Base-unit function pointer register differs: original caches
  `GetDialogBaseUnits` in `edi` and calls `edi`; best WIP uses `ebx`.
- Width/height local/register roles are swapped before the child-control loops:
  original stores the low word in `[ebp-10]` and keeps the high word in `edi`;
  best WIP keeps the low word in `edi` and stores the high word in `[ebp-10]`.
- `SetWindowPos` argument scheduling differs. The original computes
  `x` in `ecx`, `y` in `edx`, then pushes height/width/y/x; best WIP computes
  temp width/height in `edx`/`ebx` and stores the base-unit high word during the
  push run.
- Both child-control loops have the same high/low base-unit argument inversion,
  so the loop bodies are instruction-shape mismatches, not address-only drift.
- The `new` path keeps the broad `/GX` EH surface, but result storage/test uses
  `eax` in the best WIP while the original stores through `ecx` after
  constructor return.
- Successful init tail still emits an explicit `add esp,8` before the epilogue;
  original jumps to the shared epilogue and relies on `mov esp, ebp`.

No promotion or mask was attempted.

## Continuation Pass

Owned WIP source was extended only under the existing default-disabled
`OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP` gate. No manifest,
backlog, generated exact source, or product TU edits were made.

Default-disabled verification used a short output path to avoid the known
VC4/link command-line limit:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory s4 -DefaultOptimization /Od -SemanticOptimization /O1"
```

Full manifest summary on `s4`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath s4\otwin-match-candidates.dll `
  -CandidateMapPath s4\otwin-match-candidates.map `
  -CandidateLcmtPath s4\otwin-match-candidates-lcmt.dll `
  -CandidateLcmtMapPath s4\otwin-match-candidates-lcmt.map `
  -CandidateDllcrtPath s4\otwin-match-candidates-dllcrt.dll `
  -CandidateDllcrtMapPath s4\otwin-match-candidates-dllcrt.map `
  -SummaryOnly -AllowMismatches
```

Result: `698/856` matched, `158/856` failed. The manifest-owned setup row
remains `_OtSetupTrailGameDialogWindow_0002ee60_Wip` at candidate RVA
`0x0004ea40` with raw residual `289/296`.

Focused enabled `/GX` artifacts:

- `s1`: first new width/height lifetime probes.
- `s2`: SetWindowPos register/late-height/expression probes.
- `s3`: final retained WIP source shape for this pass.

The first attempted long artifact directory,
`a\setup-ee60-20260603-codex1`, reproduced the known linker failure:
`Program 'link.exe' failed to run: The filename or extension is too long`.

Final focused `/GX` build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory s3 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP=1','/GX')"
```

Final focused residuals from `s3`:

| Symbol | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `_OtSetupTrailGameDialogWindowWidthSlot_20260603_Wip` | `0x00060320` | `140/296` |
| `_OtSetupTrailGameDialogWindowDirectBaseUnits_20260603_Wip` | `0x00060460` | `140/296` |
| `_OtSetupTrailGameDialogWindowUnsignedHeight_20260603_Wip` | `0x000601e0` | `141/296` |
| `_OtSetupTrailGameDialogWindowOwnerAuto_20260603_Wip` | `0x000605a0` | `141/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotExpressions_20260603_Wip` | `0x00060960` | `244/296` |
| `_OtSetupTrailGameDialogWindowTempsNewExpr_20260603_Wip` | `0x000600a0` | `247/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotSizeTemps_20260603_Wip` | `0x00060be0` | `248/296` |
| `_OtSetupTrailGameDialogWindowBaseUnitsLocalWidth_20260603_Wip` | `0x0005fe20` | `250/296` |
| `_OtSetupTrailGameDialogWindowExplicitInitResult_20260603_Wip` | `0x0005ff60` | `250/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotRegisterWindow_20260603_Wip` | `0x000606e0` | `254/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeight_20260603_Wip` | `0x00060820` | `254/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotPositionTemps_20260603_Wip` | `0x00060aa0` | `260/296` |
| `_OtSetupTrailGameDialogWindowManualConstruct_20260603_Wip` | `0x00060d20` | `289/296` |

Best retained candidates:
`_OtSetupTrailGameDialogWindowWidthSlot_20260603_Wip` and
`_OtSetupTrailGameDialogWindowDirectBaseUnits_20260603_Wip`.

The `WidthSlot` variant is the more informative shape. It now matches the
original EH prologue/frame size, caches `GetDialogBaseUnits` in `edi`, stores
the low dialog-unit width in `[ebp-10]`, keeps high dialog-unit height in
`edi`, and matches both child-control loop bodies apart from direct-call
operands. The `DialogUnitWidthSlot_0042ee60_20260603` wrapper was the useful
source lever; it forced the width lifetime into the reusable stack slot without
growing the frame.

Raw diff command for the best WIP:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002ee60 -Size 0x128 `
  -CandidatePath s3\otwin-match-candidates.dll `
  -CandidateMapPath s3\otwin-match-candidates.map `
  -CandidateSymbol _OtSetupTrailGameDialogWindowWidthSlot_20260603_Wip `
  -DumpHex
```

## Continuation Mask Review

Not promotable. The improved `WidthSlot` candidate has legal address operands
in isolation, but still has non-maskable instruction scheduling and result
register drift.

Legal address operand ranges visible in the best WIP include:

- `0x0c-0x0f`: VC4 EH handler address.
- `0x28-0x2b`: `GetParent` IAT operand.
- `0x2f-0x32`: first `GetClientRect` IAT operand.
- `0x35-0x38`: `GetDialogBaseUnits` IAT operand; opcode/register shape now
  matches.
- `0x77-0x7a`: `SetWindowPos` IAT operand; call site aligns, but its argument
  schedule still does not.
- `0x82-0x85`: second `GetClientRect` IAT operand.
- Direct-call operands for both `OtScaleDialogChildFromDialogUnits` loop calls,
  allocation, constructor, and init are address operands in isolation.

Still non-maskable blockers:

- `SetWindowPos` setup differs. The original computes `x` in `ecx` and `y` in
  `edx`, pushes `4`, then converts high dialog units into `edi` before
  computing/pushing height and width. The best WIP has the correct live
  width/height roles but computes `top/right/bottom/left` in a different
  schedule before the push run.
- The C++ `new` path still orders the EH state write before `mov edi,eax`,
  uses `eax` as the initialized-state/global-store register, and emits a
  shorter null-construct branch. The original uses `mov edi,eax`, `mov ecx,0`,
  then writes EH state, moves constructor return into `ecx`, stores through
  `ecx`, and tests `ecx`.
- Successful init still emits `add esp,8` before the shared epilogue; original
  jumps directly to the epilogue and relies on `mov esp, ebp`.

No byte-identical or mask-only-valid readable C++ close was found.

## 2026-06-04 Continuation

Scope guard:

- Owned edits only:
  `src/otwin/_recovery/trail/setup_trail_game_dialog_window_20260603_wip.cpp`
  and this note.
- Initial `git status --short --branch` was clean. No manifest, backlog,
  generated exact source, product TU, or sibling WIP edits were made.
- All new probes remain under the existing default-disabled
  `OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP` gate.

Default-disabled verification:

- `a\setupdlg_codex_20260604_base` reproduced the known VC4 link command-line
  failure: `Program 'link.exe' failed to run: The filename or extension is too
  long`.
- Short-path default builds `d4` and final `l4` completed.
- Final manifest summary on `l4` remained `701/856` matched and `155/856`
  failed. The setup row remains the manifest-owned
  `_OtSetupTrailGameDialogWindow_0002ee60_Wip` root WIP.

Focused enabled `/GX` build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory k4 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP=1','/GX')"
```

Final focused residuals from `k4`:

| Symbol | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightRegisterControlPost_20260604_Wip` | `0x00060df0` | `105/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightPlainInitState_20260604_Wip` | `0x000612f0` | `105/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightPlainState_20260604_Wip` | `0x00060f30` | `107/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightZeroState_20260604_Wip` | `0x00061070` | `107/296` |
| `_OtSetupTrailGameDialogWindowWidthSlot_20260603_Wip` | `0x00060670` | `141/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightRegisterControl_20260604_Wip` | `0x00060cb0` | `158/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightGlobalNewZeroState_20260604_Wip` | `0x000611b0` | `256/296` |

Best retained candidate:
`_OtSetupTrailGameDialogWindowWidthSlotLateHeightRegisterControlPost_20260604_Wip`.

The useful source lever was declaring the control counter as `register` but
assigning `0x1068` only after the second `GetClientRect`. That keeps the owner
dialog in `esi`, keeps `GetDialogBaseUnits` in `edi`, prevents VC4 from caching
`GetClientRect` in `ebx`, and gives the original `SetWindowPos` schedule:
`x` in `ecx`, `y` in `edx`, `push 4`, `movzx edi,ax`, then height/width
pushes. The child-control loops now match instruction-for-instruction apart
from direct-call operands.

Raw diff command for the best WIP:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002ee60 -Size 0x128 `
  -CandidatePath k4\otwin-match-candidates.dll `
  -CandidateMapPath k4\otwin-match-candidates.map `
  -CandidateSymbol _OtSetupTrailGameDialogWindowWidthSlotLateHeightRegisterControlPost_20260604_Wip `
  -DumpHex
```

Backend flag check against the best source shape:

| Flags | Artifact | Raw residual |
| --- | --- | ---: |
| `/GX` | `k4` | `105/296` |
| `/GX /Ow` | `j1` | `106/296` |
| `/GX /d2nosched` | `j2` | `168/296` |

Mask review:

Not promotable. The final best candidate has a large address-only prefix, but
the allocation/new tail still has real instruction-shape drift.

Legal address operand ranges in the aligned prefix include:

- `0x0c-0x0f`: VC4 EH handler address.
- `0x28-0x2b`: `GetParent` IAT operand.
- `0x2f-0x32`: first `GetClientRect` IAT operand.
- `0x35-0x38`: `GetDialogBaseUnits` IAT operand.
- `0x77-0x7a`: `SetWindowPos` IAT operand.
- `0x82-0x85`: second `GetClientRect` IAT operand.
- `0x8f-0x92` and `0xac-0xaf`: direct-call operands for the two
  `OtScaleDialogChildFromDialogUnits` loop calls.
- `0xc1-0xc4`: direct-call operand for allocation/operator new.

Non-maskable blockers:

- The C++ `new` sequence still emits
  `mov [ebp-4],0; mov edi,eax; mov eax,0; test edi,edi`, while the original
  emits `mov edi,eax; mov ecx,0; mov [ebp-4],0; test edi,edi`.
- The null-construct branch remains `je +0x07`; original is `je +0x09`
  because it has the extra `mov ecx,eax` after the constructor call.
- The candidate stores/tests the constructed state through `eax` with
  `mov [global],eax; test eax,eax`; original stores/tests through `ecx` with
  `mov [global],ecx; test ecx,ecx`.
- The successful init tail still emits `add esp,8` before the epilogue; the
  original jumps directly to the shared epilogue and relies on `mov esp, ebp`.
- The global-`new` probe was not useful (`256/296`), matching similar
  allocation-tail behavior seen in other VC4 recovery lanes.

No byte-identical or mask-only-valid readable C++ close was found in this pass.

## 2026-06-04 Worker Continuation

Scope guard:

- Initial `git status --short --branch` showed many unrelated dirty files in
  the shared tree. The setup-dialog WIP TU and this note were not dirty before
  this pass.
- Owned edits were limited to
  `src/otwin/_recovery/trail/setup_trail_game_dialog_window_20260603_wip.cpp`
  and this note.
- Scratch was kept under
  `a\setup_trail_game_window_20260604_worker\...`.

To satisfy both the scratch restriction and VC4's link command-line limit, this
pass used a junction-based scratch repo view:

- Physical scratch root:
  `O:\a\setup_trail_game_window_20260604_worker\repo`
- Junctions under that root: `src -> O:\src`, `tools -> O:\tools`,
  `Sample -> O:\Sample`
- Short drive: `S:` via `subst S: O:\a\setup_trail_game_window_20260604_worker\repo`

The first direct build to
`O:\a\setup_trail_game_window_20260604_worker\b0` reproduced the known linker
failure:

`Program 'link.exe' failed to run: The filename or extension is too long`

The short-drive default-disabled baseline build completed:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory b0 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Baseline full manifest summary from `S:\b0` was `705/856` matched and
`151/856` mismatched in the dirty shared tree. The manifest-selected setup row
remained `_OtSetupTrailGameDialogWindow_0002ee60_Wip` at candidate RVA
`0x0004ea40` with raw residual `289/296`.

### Focused Tail Probes

The retained WIP source was extended under the existing default-disabled
`OTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP` gate. No manifest,
backlog, generated exact source, product TU, or build-script edits were made.

Small source probes tried to make VC4 materialize the constructed state through
the original `ecx` tail:

- `OtSetupTrailGameDialogWindowWidthSlotLateHeightZeroInitState_20260604_Wip`
- `OtSetupTrailGameDialogWindowWidthSlotLateHeightIntResult_20260604_Wip`
- `OtSetupTrailGameDialogWindowWidthSlotLateHeightZeroIntResult_20260604_Wip`
- `OtSetupTrailGameDialogWindowWidthSlotLateHeightGlobalStoreExpr_20260604_Wip`

`OtInitTrailGameDialog_0002c2e0_Wip` was also changed to a `void` prototype in
the guarded WIP TU, matching the ignored-return use. This did not change the
post-init cleanup shape.

A placement-new/manual-allocation probe was attempted, but VC4 rejected the
standard global placement-new form (`new` did not resolve with two parameters,
and the matching placement delete form was rejected), so that unbuildable probe
was removed before final verification.

Final focused `/GX` build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory b3 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_SETUP_TRAIL_GAME_DIALOG_WINDOW_20260603_WIP=1','/GX')"
```

Focused artifact paths:

- DLL: `S:\b3\otwin-match-candidates.dll`
- Map: `S:\b3\otwin-match-candidates.map`
- Object: `S:\b3\src_otwin__recovery_trail_setup_trail_game_dialog_window_20260603_wip.obj`

Physical paths are under:
`O:\a\setup_trail_game_window_20260604_worker\repo\b3\...`.

Final focused residuals from `b3`:

| Symbol | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightRegisterControlPost_20260604_Wip` | `0x00061680` | `107/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightPlainState_20260604_Wip` | `0x000617c0` | `107/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightPlainInitState_20260604_Wip` | `0x00061b80` | `107/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightZeroInitState_20260604_Wip` | `0x00061cc0` | `107/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightIntResult_20260604_Wip` | `0x00061e00` | `107/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightZeroIntResult_20260604_Wip` | `0x00061f40` | `107/296` |
| `_OtSetupTrailGameDialogWindowWidthSlotLateHeightGlobalStoreExpr_20260604_Wip` | `0x00062080` | `107/296` |

The apparent `105/296`, `106/296`, and `107/296` variation across nearby
builds is address-byte coincidence as the WIP symbol layout shifts. The
instruction shape is unchanged: the prefix through both child-control loops is
aligned, and the non-maskable drift starts in the C++ `new` tail.

Raw diff command for the final representative candidate:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002ee60 -Size 0x128 `
  -CandidatePath b3\otwin-match-candidates.dll `
  -CandidateMapPath b3\otwin-match-candidates.map `
  -CandidateSymbol _OtSetupTrailGameDialogWindowWidthSlotLateHeightPlainState_20260604_Wip `
  -DumpHex
```

Backend flag diagnostics against
`_OtSetupTrailGameDialogWindowWidthSlotLateHeightPlainState_20260604_Wip`:

| Flags | Artifact | Raw residual |
| --- | --- | ---: |
| `/GX` | `b3` | `107/296` |
| `/GX /d2norecy` | `c1` | `109/296` |
| `/GX /d2norisc` | `c2` | `109/296` |
| `/GX /d2noimmreg` | `c3` | `107/296` |
| `/GX /d2noforder` | `c4` | `107/296` |
| `/GX /d2sched1` | `c5` | `160/296` |

### Final Mask Review

Not promotable. No byte-identical or mask-only-valid semantic candidate was
found.

Address operands that are legal mask ranges in isolation in the aligned prefix:

- `12-15`: VC4 EH handler address operand.
- `40-43`: `GetParent` IAT operand.
- `47-50`: first `GetClientRect` IAT operand.
- `53-56`: `GetDialogBaseUnits` IAT operand.
- `119-122`: `SetWindowPos` IAT operand.
- `130-133`: second `GetClientRect` IAT operand.
- `143-146`: first `OtScaleDialogChildFromDialogUnits` direct-call operand.
- `172-175`: second `OtScaleDialogChildFromDialogUnits` direct-call operand.
- `193-196`: allocation/operator-new direct-call operand.
- `224-227`: constructor direct-call operand in isolation, but it is inside
  the non-maskable tail drift.

Non-maskable blockers remain:

- Original after allocation:
  `mov edi,eax; mov ecx,0; mov [ebp-4],0; test edi,edi`.
- VC4 WIP after allocation:
  `mov [ebp-4],0; mov edi,eax; mov eax,0; test edi,edi`.
- Original null branch is `je +0x09` because it has `mov ecx,eax` after the
  constructor call; WIP remains `je +0x07`.
- Original stores/tests the constructed state through `ecx`:
  `mov [global],ecx; test ecx,ecx`. WIP stores/tests through `eax`:
  `mov [global],eax; test eax,eax`.
- Original successful init tail calls `OtInitTrailGameDialog` and jumps
  directly to the epilogue; WIP still emits `add esp,8` before the jump.

Final default-disabled verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory bf `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Full manifest summary from `S:\bf` was `703/856` matched and `153/856`
mismatched in the dirty shared tree. The setup row remained the
manifest-selected `_OtSetupTrailGameDialogWindow_0002ee60_Wip` at candidate
RVA `0x0004f180` with raw residual `289/296`.
