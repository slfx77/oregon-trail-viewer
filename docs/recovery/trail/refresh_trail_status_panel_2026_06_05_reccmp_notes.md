# OtRefreshTrailStatusPanel_0002d5d0 2026-06-05 reccmp WIP

Target: `Oregon32.exe`, VA `0x0042d5d0`, RVA `0x0002d5d0`, size `0x644` (1604 bytes).

Manifest row at investigation start:

```text
"OtRefreshTrailStatusPanel_0002d5d0","Oregon32.exe","0x0042d5d0","0x0002d5d0","0x00000644","","","_OtRefreshTrailStatusPanel_0002d5d0_Wip","","","WIP semantic conversion replacing the _emit scaffold; measured 1562/1604 residual on 2026-05-21 in the drain-to-50 scaffold rewrite and needs source-shape follow-up."
```

Current shared reccmp report context found under `a/aeal25_reccmp` still reports the scaffold row as:

```text
_OtRefreshTrailStatusPanel_0002d5d0_Wip (0x42d5d0) is 6.90% similar to the original
```

Ghidra source of truth:

- `tools/ghidra/otwin32/output/seventeenth_graphics_decompile.c`, `OtRefreshTrailStatusPanel @ 0042d5d0`
- `tools/ghidra/otwin32/output/function_metrics_oregon32_exe.csv`: 557 instructions, 1604 bytes

Prior local context:

- `docs/recovery/trail/refresh_trail_status_panel_2026_06_03_notes.md`
- `src/otwin/_recovery/trail/refresh_trail_status_panel_20260603_wip.cpp`

The prior lane established that the function semantics are readable, but the blocker is VC4 source shape around:

- owner window allocation (`ebx` in the original)
- cached `GetDlgItem` import pointer (`ebp` in the original)
- direct IAT calls for `GetWindowTextA` and `SetWindowTextA`
- intrinsic two-byte `strcmp` loops using `eax`/`edx` pointers and `cl`
- `rep stos`/`rep movs` expansion for the repeated status text buffers

This lane owns only:

```text
src/otwin/_recovery/trail/refresh_trail_status_panel_20260605_reccmp_wip.cpp
docs/recovery/trail/refresh_trail_status_panel_2026_06_05_reccmp_notes.md
```

The WIP TU is default-disabled behind:

```text
OTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260605_RECCMP_WIP
```

Initial probes:

- `?OtRefreshTrailStatusPanelReccmpA_20260605@TrailStatusPanelState_0042d5d0_20260605@@QAEXPAX@Z`
  - direct `GetDlgItem(...)` call shape, `register` owner alias, intrinsic `strcmp`/`strcpy`/`strcat`/`memset`
- `?OtRefreshTrailStatusPanelReccmpB_20260605@TrailStatusPanelState_0042d5d0_20260605@@QAEXPAX@Z`
  - explicit local `GetDlgItem` function pointer plus the same semantic body, intended to test whether VC4 can be pushed toward the original `call ebp` import schedule
- `?OtRefreshTrailStatusPanelReccmpC_20260605@TrailStatusPanelState_0042d5d0_20260605@@QAEXPAX@Z`
  - same as Probe A, but without the `register` owner alias; this lets VC4 allocate owner in `ebx` and cached `GetDlgItem` in `ebp`, matching the original top-level schedule
- `?OtRefreshTrailStatusPanelReccmpD_20260605@TrailStatusPanelState_0042d5d0_20260605@@QAEXPAX@Z`
  - same as Probe C, but writes the motion-state `SetWindowTextA` calls directly in each branch to test VC4's tail merge behavior

## Measurement Log

Build command for `probe1`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\refresh_trail_status_panel_20260605_reccmp_probe1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260605_RECCMP_WIP=1
```

Focused raw diffs:

```text
Probe A: Candidate RVA 0x00067e30, raw diff 501 / 1604
Probe B: Candidate RVA 0x00068470, raw diff 540 / 1604
```

`Probe A` reached the original intrinsic `strcmp` loop and most repeated buffer
work, but kept owner in `ebp` and cached `GetDlgItem` in `ebx`, the reverse of
the original.

Build command for `probe2`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\refresh_trail_status_panel_20260605_reccmp_probe2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260605_RECCMP_WIP=1
```

Best raw diff:

```text
Symbol: ?OtRefreshTrailStatusPanelReccmpC_20260605@TrailStatusPanelState_0042d5d0_20260605@@QAEXPAX@Z
Artifact: a\refresh_trail_status_panel_20260605_reccmp_probe2
Candidate RVA: 0x00068470
Raw diff: 471 / 1604
Disasm: a\refresh_trail_status_panel_20260605_reccmp_probe2\probeC_diff_disasm.txt
```

Probe C matches these important nontrivial byte-shape anchors:

- frame setup: `sub esp,54h`
- saved `this` slot at `[esp+4]` before callee-save pushes finish
- owner window in `ebx`
- cached `GetDlgItem` import pointer in `ebp`
- direct IAT calls for `GetWindowTextA`, `SetWindowTextA`, `GetDC`, `SelectPalette`, `RealizePalette`, `ReleaseDC`, `LoadStringA`, `IsWindow`, and `PostMessageA`
- direct-call sites for `strncpy`, `_itoa`, the two gauge methods, and the health string-id dependency
- intrinsic two-byte `strcmp` loops using `eax`/`edx` pointers and `cl`
- repeated `rep stos`, `repne scas`, and `rep movs` buffer work

Scratch one-row reccmp:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\run-reccmp-report.ps1 `
  -ManifestPath a\refresh_trail_status_panel_20260605_reccmp_probe2\scratch-manifest-refresh-trail-status-panel-probeC.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath a\refresh_trail_status_panel_20260605_reccmp_probe2\otwin-match-candidates.dll `
  -CandidateMapPath a\refresh_trail_status_panel_20260605_reccmp_probe2\otwin-match-candidates.map `
  -OutputDirectory a\refresh_trail_status_panel_20260605_reccmp_probe2\reccmp_probeC `
  -ReccmpPath .venv-reccmp\Scripts\reccmp-reccmp.exe
```

Result:

```text
?OtRefreshTrailStatusPanelReccmpC_20260605@TrailStatusPanelState_0042d5d0_20260605@@QAEXPAX@Z (0x42d5d0) is 90.55% similar to the original
Total effective accuracy 90.55% across 1 functions
```

Build command for `probe3`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\refresh_trail_status_panel_20260605_reccmp_probe3 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260605_RECCMP_WIP=1
```

Focused raw diffs:

```text
Probe C in probe3: Candidate RVA 0x00068470, raw diff 474 / 1604
Probe D in probe3: Candidate RVA 0x00068ab0, raw diff 473 / 1604
Disasm: a\refresh_trail_status_panel_20260605_reccmp_probe3\probeD_diff_disasm.txt
```

Probe D did produce `push imm32` branch arms for the motion text, but it did
not close the tail. It changed the flag/test schedule from the original
`mov ax,[...+5a]; test al,imm8` shape into `mov cx,[...+5a]; test cl,imm8`,
and it also moved the `this` reloads through `eax`. Those opcode/register
differences are not maskable, so Probe C remains the best WIP despite the
motion text materialization.

Follow-up source-shape work corrected the health-string dependency ABI from a
free `__cdecl` function to a `JourneyState` member call. That restores the
original `mov ecx,[journey]` / `push` / direct-call sequence around offset
`0x51b`; retain this declaration even though the whole function is not yet
promotable.

Moving the motion-state branch tree into a small inlined C++ helper recovered
the original volatile-register tail shape, including the `ax/al` flag tests,
branch-local `push imm32` text operands, and common call/return offsets. VC4
then globally exchanged the two long-lived callee-saved roles: owner window in
`ebp` and cached `GetDlgItem` in `ebx`, versus the original `ebx`/`ebp`. A
focused sweep of declaration order, parameter order, helper forms, explicit
function pointers, and `/d2` scheduling flags did not recover the original
allocation. The cleaned Probe D preserves this helper experiment for later
work; it remains WIP because the register swap changes non-maskable opcodes
throughout the function.

## Current Status

No promotable candidate found.

Best symbol:

```text
?OtRefreshTrailStatusPanelReccmpC_20260605@TrailStatusPanelState_0042d5d0_20260605@@QAEXPAX@Z
```

Best artifact:

```text
a\refresh_trail_status_panel_20260605_reccmp_probe2
```

Best measurements:

```text
Raw diff: 471 / 1604
Scratch reccmp: 90.55%
```

Remaining non-maskable blockers:

- Probe C still materializes the motion-state text as `mov eax, imm32` followed by a common `push eax`, while the original uses branch-local `push imm32` arms into the common `GetDlgItem`/`SetWindowTextA` tail.
- Probe D shows that source-level branch-local calls can recover `push imm32`, but it regresses the status-flag register schedule to `cx/cl` and changes related `this` reloads. Those are opcode/register/schedule differences, not legal relocation/IAT/global/direct-call masks.
- The remaining address-operand differences in Probe C are expected global, IAT, and direct-call operands and may become mask candidates only after the motion-tail opcode/register/schedule drift is closed.
- The inlined-helper Probe D closes the volatile tail schedule, but reverses
  the original `ebx`/`ebp` owner/import roles across the full body. This is a
  useful alternate frontier, not a legal mask opportunity.

Do not promote this row or add masks from this WIP. The current exact scaffold
remains the accepted manifest target.
