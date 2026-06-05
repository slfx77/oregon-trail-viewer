# OtRefreshTrailStatusPanel_0002d5d0 WIP Notes

Target: Oregon32.exe VA `0x0042d5d0`, RVA `0x0002d5d0`, size `0x644`.

Manifest row at investigation start:

```text
"OtRefreshTrailStatusPanel_0002d5d0","Oregon32.exe","0x0042d5d0","0x0002d5d0","0x00000644","","","_OtRefreshTrailStatusPanel_0002d5d0_Wip","","","WIP semantic conversion replacing the _emit scaffold; measured 1562/1604 residual on 2026-05-21 in the drain-to-50 scaffold rewrite and needs source-shape follow-up."
```

Owned WIP TU:

```text
src/otwin/_recovery/trail/refresh_trail_status_panel_20260603_wip.cpp
```

The TU is default-disabled behind `OTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260603_WIP`.

## Semantics

Ghidra named decompile: `tools/ghidra/otwin32/output/seventeenth_graphics_decompile.c`, `OtRefreshTrailStatusPanel @ 0042d5d0`.

Readable behavior:

- `this` is in `ecx`; owner dialog/window is the stack argument.
- Builds a desired text buffer and only calls `SetWindowTextA` when the current control text differs.
- Refreshes controls:
  - `0x1069`: current location name from journey state offset `0x124`.
  - `0x106c`: route/status composed from prefix string, route descriptor word `0` scaled by `0x10` plus string id `0xdb`, and suffix string.
  - `0x106d`: non-negative miles-to-next-landmark from journey offset `0x8a`.
  - `0x106f`: journey offset `0x5c`.
  - `0x1071`: sum of journey offsets `0xa4` and `0xa6`.
  - `0x1073`: resource string `journey[0xbe] / 0x23 + 0xb0`.
  - `0x1075`: resource string `journey[0x90] + 0x50`.
  - `0x1077`: resource string `journey[0x92] + 0x60`.
  - `0x1079`: resource string returned by `FUN_004195c0`.
  - `0x107b`: motion state string.
- Refreshes the panel graphics with `GetDC`, `SelectPalette`, `RealizePalette`, calls dependencies at `0x0042ad80` and `0x0042af80`, then `ReleaseDC`.
- Posts `0x47e` to `DAT_004390d0` when that window exists.

Motion text branch order:

1. `this + 0xa1c == 1` -> Stopped.
2. journey flags offset `0x5a` bit `0x10` -> Resting.
3. bit `0x20` -> Delayed.
4. `this + 0xa48 >= this + 0xa4c` -> Camping.
5. bit `0x40` -> Waiting.
6. `this + 0xa20 == 0` -> Moving.
7. Otherwise River crossing.

## Measurement Log

Build command used for enabled experiments:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rtsp1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260603_WIP
```

`a\rtsp1` map rows:

```text
?OtRefreshTrailStatusPanelWip1_20260603@TrailStatusPanelState_0042d5d0_20260603@@QAEXPAX@Z
  Candidate RVA 0x0005e660
  Raw diff 1556 / 1604

?OtRefreshTrailStatusPanelWip2_20260603@TrailStatusPanelState_0042d5d0_20260603@@QAEXPAX@Z
  Candidate RVA 0x0005ea60
  Raw diff 1521 / 1604
```

`Wip1` is the readable helper-based version. It is structurally too compact and
calls `RefreshControlTextIfChanged_0042d5d0`, so it cannot be masked.

`Wip2` is the repeated-block version. The prologue and first setup mostly line
up through the first `GetWindowTextA` call, but the first real non-maskable
blocker is at the compare:

```text
Original around 0x0042d615:
8d 44 24 14 8d 54 24 3c 8a 08 3a 0a 75 1a 0a c9 ...

Candidate Wip2 around candidate +0x45:
8d 44 24 14 8d 4c 24 3c 50 51 e8 ... 83 c4 08 85 c0 ...
```

That is a direct `strcmp` call where the original has VC4's inline two-byte
string compare loop. This is not mask-legal.

Second build after adding an explicit inline compare-loop variant:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rtsp2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260603_WIP
```

`a\rtsp2` map row:

```text
?OtRefreshTrailStatusPanelWip3_20260603@TrailStatusPanelState_0042d5d0_20260603@@QAEXPAX@Z
  Candidate RVA 0x0005eee0
  Raw diff 1484 / 1604
```

`Wip3` gets a closer first compare loop, but it still is not promotable. The
first compare block starts similarly but diverges in non-maskable instruction
shape:

```text
Original:
75 1a        jne mismatch
0a c9        or cl,cl
...
75 0e        jne mismatch
...
0a c9        or cl,cl
75 e4        jne loop
33 c0        xor eax,eax
eb 05        jmp test_result
1b c0        sbb eax,eax
83 d8 ff     sbb eax,0ffh

Candidate Wip3:
75 3a        jne out_of_line_mismatch
84 c9        test cl,cl
...
75 36        jne second_out_of_line_mismatch
...
84 c9        test cl,cl
75 e4        jne loop
33 c0        xor eax,eax
85 c0        test eax,eax
...
1b c0        sbb eax,eax
83 e0 fe     and eax,0feh
40           inc eax
```

The out-of-line mismatch tails and `test`/`and`/`inc` compare-result sequence
are opcode/control-flow differences, not address/import/direct-call operands,
so no legal mask can close this candidate.

## Current Status

No promotable candidate found.

Best measured raw residual:

```text
Symbol: ?OtRefreshTrailStatusPanelWip3_20260603@TrailStatusPanelState_0042d5d0_20260603@@QAEXPAX@Z
Artifact dir: a\rtsp2
Candidate RVA: 0x0005eee0
Raw diff: 1484 / 1604
Legal masks: none proposed; blockers are non-maskable opcode/register/control-flow shape drift.
```

`Wip2` remains useful as the most readable source shape; `Wip3` documents the
inline-compare experiment. The next useful shaping axis is to reproduce VC4's
exact inline `strcmp` lowering without forcing out-of-line mismatch exits, then
work on register allocation for the cached `GetDlgItem` pointer (`ebp` in the
original; `edi` in `Wip3`) and DC lifetime register (`esi` in the original;
`ebp` in `Wip3`).

## 2026-06-04 Continuation

Scratch/artifacts for this pass are under:

```text
a\refresh_status_20260604_worker
```

Two full candidate builds from `O:\` were attempted with the requested WIP
define and short output paths:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\refresh_status_20260604_worker\b0 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260603_WIP=1

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\refresh_status_20260604_worker\b1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260603_WIP=1
```

Both builds compiled the target TU but failed during the final candidate DLL
link with:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

Because no `otwin-match-candidates.dll` or map was produced, no new raw
full-function residual could be measured for the 2026-06-04 probes. Focused
single-TU VC4 object compiles were used only to inspect compare/register shape:

```powershell
& C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260603_WIP=1 `
  /Foa\refresh_status_20260604_worker\<probe>.obj `
  O:\src\otwin\_recovery\trail\refresh_trail_status_panel_20260603_wip.cpp
```

Probes added, all still default-disabled behind
`OTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260603_WIP`:

```text
?OtRefreshTrailStatusPanelWip4_20260604@TrailStatusPanelState_0042d5d0_20260603@@QAEXPAX@Z
  Object/disasm: a\refresh_status_20260604_worker\w4.obj,
                 a\refresh_status_20260604_worker\w4_disasm.txt
  Result: VC4 intrinsic strcmp gives the compact original-style compare tail:
          short mismatch jumps, or al,al, xor eax,eax; jmp, and
          sbb eax,eax; sbb eax,0ffh.
  Blocker: register allocation regresses before the compare. Owner is edi,
           cached GetDlgItem is esi, and GetWindowTextA is loaded/called via
           ebx. Original needs owner ebx, cached GetDlgItem ebp, and direct
           GetWindowTextA IAT call.

?OtRefreshTrailStatusPanelWip5_20260604@TrailStatusPanelState_0042d5d0_20260603@@QAEXPAX@Z
  Object/disasm: a\refresh_status_20260604_worker\w5.obj,
                 a\refresh_status_20260604_worker\w5_disasm.txt
  Result: explicit compare_result local does not restore Wip3's surrounding
          pressure when strcmp is intrinsic.
  Blocker: owner is esi, cached GetDlgItem is edi, and GetWindowTextA is still
           loaded/called via ebx.

?OtRefreshTrailStatusPanelWip6_20260604@TrailStatusPanelState_0042d5d0_20260603@@QAEXPAX@Z
  Object/disasm: a\refresh_status_20260604_worker\w6.obj,
                 a\refresh_status_20260604_worker\w6_disasm.txt
  Result: Ghidra-style temporaries restore owner ebx and keep the compact
          intrinsic compare tail.
  Blocker: splitting the nested GetWindowTextA(GetDlgItem(...)) call changes
           the original argument schedule. The candidate calls GetDlgItem
           before pushing GetWindowTextA's buffer/count args, caches
           GetWindowTextA in edi, keeps GetDlgItem in esi, and compares through
           ecx/al instead of original eax/cl.

?OtRefreshTrailStatusPanelWip7_20260604@TrailStatusPanelState_0042d5d0_20260603@@QAEXPAX@Z
  Object/disasm: a\refresh_status_20260604_worker\w7.obj,
                 a\refresh_status_20260604_worker\w7_disasm.txt
  Result: register owner alias plus nested call shape keeps the compact
          intrinsic compare body.
  Blocker: allocation falls back to the Wip4 family: owner edi, cached
           GetDlgItem esi, GetWindowTextA ebx.
```

The original first compare block remains:

```text
8d 44 24 14     lea eax,[esp+14h]
8d 54 24 3c     lea edx,[esp+3ch]
8a 08           mov cl,[eax]
3a 0a           cmp cl,[edx]
75 1a           jne mismatch
0a c9           or cl,cl
...
33 c0           xor eax,eax
eb 05           jmp test_result
1b c0           sbb eax,eax
83 d8 ff        sbb eax,0ffh
85 c0           test eax,eax
```

The 2026-06-04 intrinsic probes prove the compact `strcmp` lowering is
reachable without hand-written compare code, but every source shape tried loses
at least one non-maskable property around it: owner/import register assignment,
direct-vs-indirect IAT call form, pointer/character register choice, or
argument schedule.

No mask-valid candidate was found. Legal masks remain limited to future
absolute data/IAT operands and direct-call rel32 operands after instruction
shape closes; none of the current opcode/register/control-flow/schedule
differences are maskable.
