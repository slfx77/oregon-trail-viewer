# Runtime Dialog Dispatch 00001570 Reccmp Notes

Date: 2026-06-05

Target:
- `FUN_00401570_00001570`, `Oregon32.exe`, VA `0x00401570`, RVA `0x00001570`, size `0x8a2` / 2210 bytes.
- Manifest row remains owned by the main manifest workflow and was not edited:
  `_OtRuntimeDialogDispatch_00001570_Wip`.
- Current reccmp baseline artifact:
  `artifacts/otmatch/vc40/reccmp-wip-current-20260605-command-latch`.
- Current residual dashboard:
  `artifacts/otmatch/vc40/wip-residuals-current-20260605-command-latch`.
- Baseline dashboard row: `_OtRuntimeDialogDispatch_00001570_Wip`,
  `2149 / 2210`, residual class `broad`.
- Baseline reccmp row: address `0x401570`,
  `_OtRuntimeDialogDispatch_00001570_Wip`, matching `0.13793103448275862`,
  recomp `0x100522c3`.

Owned source:
- `src/otwin/_recovery/app/runtime_dialog_dispatch_00001570_20260605_wip.cpp`
- Default-disabled gate:
  `OTWIN_ENABLE_RUNTIME_DIALOG_DISPATCH_00001570_20260605_WIP`.
- Focused comparison symbol:
  `_OtRuntimeDialogDispatch_00001570_20260605_Wip@16`.
- The source is semantic/readable WIP only. It is not promoted, not wired into
  the manifest, and does not replace the accepted exact scaffold.

Sources used:
- Exact scaffold disassembly:
  `a/runtime_dialog_dispatch_exact_disasm_probe.txt`.
- Ghidra decompile:
  `artifacts/recovery/reccmp_session_20260605/app_router_cluster_ghidra12_1.c`,
  function `FUN_00401570`.
- Current baseline reccmp and residual dashboard paths listed above.

Behavior recovered in the WIP:
- SEH-framed dialog dispatch for `WM_DESTROY`, `WM_PAINT`,
  `WM_ERASEBKGND`, `WM_DRAWITEM`, `WM_INITDIALOG`, `WM_COMMAND`, and
  `WM_CTLCOLOR*` messages.
- Six-positioned-bitmap state allocation and cleanup for OK/Yes/No default and
  pressed button images.
- Dialog text layout, button scaling/centering, palette/brush/font handling,
  and command result writes to `DAT_00439048`.

Focused probes:

`probe2` built before forcing helper inlining:

```powershell
& 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'a\runtime_dialog_dispatch_probe2' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/DOTWIN_ENABLE_RUNTIME_DIALOG_DISPATCH_00001570_20260605_WIP=1','/GX')

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00001570 -Size 0x000008a2 `
  -CandidatePath a\runtime_dialog_dispatch_probe2\otwin-match-candidates.dll `
  -CandidateMapPath a\runtime_dialog_dispatch_probe2\otwin-match-candidates.map `
  -CandidateSymbol _OtRuntimeDialogDispatch_00001570_20260605_Wip@16 `
  -DumpHex
```

Output:

```text
Original RVA:  0x00001570
Candidate RVA: 0x0003a240
Size:          2210 bytes
Differences:   2080 / 2210
```

`probe3` after adding `static __inline` and `#pragma inline_depth(255)`:

```text
Original RVA:  0x00001570
Candidate RVA: 0x0003a320
Size:          2210 bytes
Differences:   2024 / 2210
```

`probe4` after textually inlining the remaining `WM_INITDIALOG` case into the
dispatch switch:

```powershell
& 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'a\runtime_dialog_dispatch_probe4' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/DOTWIN_ENABLE_RUNTIME_DIALOG_DISPATCH_00001570_20260605_WIP=1','/GX')

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00001570 -Size 0x000008a2 `
  -CandidatePath a\runtime_dialog_dispatch_probe4\otwin-match-candidates.dll `
  -CandidateMapPath a\runtime_dialog_dispatch_probe4\otwin-match-candidates.map `
  -CandidateSymbol _OtRuntimeDialogDispatch_00001570_20260605_Wip@16 `
  -DumpHex
```

Output:

```text
Original RVA:  0x00001570
Candidate RVA: 0x0003a320
Size:          2210 bytes
Differences:   1749 / 2210
```

`probe5` after deleting unused helper text from the WIP source produced the
same final comparison and is the artifact matching the source left on disk:

```powershell
& 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'a\runtime_dialog_dispatch_probe5' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/DOTWIN_ENABLE_RUNTIME_DIALOG_DISPATCH_00001570_20260605_WIP=1','/GX')

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00001570 -Size 0x000008a2 `
  -CandidatePath a\runtime_dialog_dispatch_probe5\otwin-match-candidates.dll `
  -CandidateMapPath a\runtime_dialog_dispatch_probe5\otwin-match-candidates.map `
  -CandidateSymbol _OtRuntimeDialogDispatch_00001570_20260605_Wip@16 `
  -DumpHex
```

Output:

```text
Original RVA:  0x00001570
Candidate RVA: 0x0003a320
Size:          2210 bytes
Differences:   1749 / 2210
```

Disassembly verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00001570 -Size 0x000008a2 `
  -CandidatePath a\runtime_dialog_dispatch_probe5\otwin-match-candidates.dll `
  -CandidateMapPath a\runtime_dialog_dispatch_probe5\otwin-match-candidates.map `
  -CandidateSymbol _OtRuntimeDialogDispatch_00001570_20260605_Wip@16
```

Key output:

```text
Original:
  0040158B: 81 EC D4 00 00 00  sub         esp,0D4h
  00401594: 53                 push        ebx
  00401595: 56                 push        esi
  00401596: 57                 push        edi

Candidate:
  0000001B: 81 EC D8 00 00 00  sub         esp,0D8h
  00000024: 53                 push        ebx
  00000025: 56                 push        esi
  00000026: 57                 push        edi
```

Map check for probe5:

```text
0001:00039320 _OtRuntimeDialogDispatch_00001570_20260605_Wip@16 1003a320 f src_otwin__recovery_app_runtime_dialog_dispatch_00001570_20260605_wip.obj
0001:00039c00 _OtSaveGamePathDialogHelper_0000c880_20260605_Wip 1003ac00 f ...
```

No runtime-dialog helper symbols from the owned WIP remain in the probe5 map;
the candidate spans `0x8e0` bytes to the next external symbol, while the target
comparison size remains `0x8a2`.

Raw diff artifacts:
- `a/runtime_dialog_dispatch_probe2/runtime_dialog_dispatch_probe2_bytes.txt`
- `a/runtime_dialog_dispatch_probe2/runtime_dialog_dispatch_probe2_disasm.txt`
- `a/runtime_dialog_dispatch_probe3/runtime_dialog_dispatch_probe3_bytes.txt`
- `a/runtime_dialog_dispatch_probe3/runtime_dialog_dispatch_probe3_disasm.txt`
- `a/runtime_dialog_dispatch_probe4/runtime_dialog_dispatch_probe4_bytes.txt`
- `a/runtime_dialog_dispatch_probe4/runtime_dialog_dispatch_probe4_disasm.txt`
- `a/runtime_dialog_dispatch_probe4/otwin-match-candidates.map`
- `a/runtime_dialog_dispatch_probe5/runtime_dialog_dispatch_probe5_bytes.txt`
- `a/runtime_dialog_dispatch_probe5/runtime_dialog_dispatch_probe5_disasm.txt`
- `a/runtime_dialog_dispatch_probe5/otwin-match-candidates.map`

Mask assessment:
- Proposed mask ranges: none.
- Legal masks would cover relocation/IAT/direct-call address bytes only.
- The remaining mismatch is not limited to relocations. Probe5 still differs in
  frame size (`0xd4` original versus `0xd8` candidate), local stack offsets,
  branch displacements, jump-table placement, EH handler metadata, destructor
  island addresses, and generated expression ordering across the large
  `WM_INITDIALOG` and draw/command tails.

Blocker:
- Best preserved source is the default-disabled WIP file above.
- Non-maskable blocker: the current semantic C++ expresses the right dialog
  behavior and now compiles into a single dispatch body, but VC4 still emits a
  different monolithic frame and local layout from the original function. The
  broad residual includes real instruction-shape and control-flow differences,
  so this cannot be closed by legal masks.
