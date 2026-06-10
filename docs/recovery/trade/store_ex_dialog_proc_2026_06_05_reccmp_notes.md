# OtStoreExDialogProc_000096b0 Reccmp Notes - 2026-06-05

## Target

- Function: `OtStoreExDialogProc_000096b0`
- Program: `Oregon32.exe`
- RVA: `0x000096b0`
- Active manifest size: `0x00000796` / 1942 bytes
- Current accepted WIP symbol: `_OtStoreExDialogProc_000096b0_Wip`
- Current semantic scratch symbol: `_OtStoreExDialogProc_000096b0_20260605_ReccmpWip@16`
- Source: `src/otwin/_recovery/trade/store_ex_dialog_proc_20260605_reccmp_wip.cpp`
- Gate: `OTWIN_ENABLE_STORE_EX_DIALOG_PROC_20260605_RECCMP_WIP`, default-disabled

The user handoff listed size `0x64e`, but the active manifest row, exact generated scaffold, and residual dashboard all use `0x796`. All verification here used the active manifest size.

## Baseline

Current artifact baseline:

- Candidate directory: `a/command_latch_product_promote_probe1`
- Residual dashboard: `artifacts/otmatch/vc40/wip-residuals-current-20260605-command-latch`
- Reccmp report: `artifacts/otmatch/vc40/reccmp-wip-current-20260605-command-latch`

Baseline dashboard row for this target showed residual `1889 / 1942` bytes and reccmp residual `1893` for `_OtStoreExDialogProc_000096b0_Wip`.

## Probe5 Candidate

Artifact directory:

- `a/store_ex_dialog_proc_20260605_probe5`

Build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\store_ex_dialog_proc_20260605_probe5 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_STORE_EX_DIALOG_PROC_20260605_RECCMP_WIP=1
```

Build result:

- Exit code: `0`
- Candidate PE: `a/store_ex_dialog_proc_20260605_probe5/otwin-match-candidates.dll`
- Map: `a/store_ex_dialog_proc_20260605_probe5/otwin-match-candidates.map`
- Map symbol: `_OtStoreExDialogProc_000096b0_20260605_ReccmpWip@16`
- Candidate RVA: `0x000528c0`

Semantic source adjustments retained in probe5:

- Corrected the heap state order to match original offsets:
  - `0x00`: control `0x132` up, descriptor `0x282c`
  - `0x28`: control `0x132` down, descriptor `0x282d`
  - `0x50`: control `0x133` up, descriptor `0x282e`
  - `0x78`: control `0x133` down, descriptor `0x282f`
  - `0xa0`: control `300` up, descriptor `0x2826`
  - `0xc8`: control `300` down, descriptor `0x2827`
- Updated draw-item dispatch and resize dimensions to use those offsets.

## Verification

Byte diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000096b0 -Size 0x796 -CandidatePath a\store_ex_dialog_proc_20260605_probe5\otwin-match-candidates.dll -CandidateMapPath a\store_ex_dialog_proc_20260605_probe5\otwin-match-candidates.map -CandidateSymbol _OtStoreExDialogProc_000096b0_20260605_ReccmpWip@16 -DumpHex
```

Byte diff result:

```text
Original RVA:  0x000096b0
Candidate RVA: 0x000528c0
Size:          1942 bytes
Differences:   1864 / 1942
```

Raw byte diff:

- `a/store_ex_dialog_proc_20260605_probe5/diff-symbol-bytes-store-ex.txt`

Disassembly diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000096b0 -Size 0x796 -CandidatePath a\store_ex_dialog_proc_20260605_probe5\otwin-match-candidates.dll -CandidateMapPath a\store_ex_dialog_proc_20260605_probe5\otwin-match-candidates.map -CandidateSymbol _OtStoreExDialogProc_000096b0_20260605_ReccmpWip@16 -CandidateObjectDirectory a\store_ex_dialog_proc_20260605_probe5 -ContextBytes 0
```

Raw disassembly diff:

- `a/store_ex_dialog_proc_20260605_probe5/diff-symbol-disasm-store-ex.txt`

Reccmp command used a one-row scratch manifest at `a/store_ex_dialog_proc_20260605_probe5/store-ex-reccmp-manifest.csv` with candidate symbol `_OtStoreExDialogProc_000096b0_20260605_ReccmpWip@16`.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\run-reccmp-report.ps1 -ManifestPath a\store_ex_dialog_proc_20260605_probe5\store-ex-reccmp-manifest.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -CandidatePath a\store_ex_dialog_proc_20260605_probe5\otwin-match-candidates.dll -CandidatePdbPath a\store_ex_dialog_proc_20260605_probe5\otwin-match-candidates.pdb -CandidateMapPath a\store_ex_dialog_proc_20260605_probe5\otwin-match-candidates.map -OutputDirectory a\store_ex_dialog_proc_20260605_probe5\reccmp -ReccmpPath .venv-reccmp\Scripts\reccmp-reccmp.exe -FullJson
```

Reccmp result:

```text
_OtStoreExDialogProc_000096b0_20260605_ReccmpWip@16 (0x4096b0) is 26.61% similar to the original

Total effective accuracy 26.61% across 1 functions (26.61% actual accuracy)
0 functions are aligned (0.00%)
```

Reccmp artifacts:

- `a/store_ex_dialog_proc_20260605_probe5/reccmp/otmatch-reccmp-report.json`
- `a/store_ex_dialog_proc_20260605_probe5/reccmp/otmatch-reccmp-report.html`
- `a/store_ex_dialog_proc_20260605_probe5/run-reccmp-store-ex.txt`

## Mask Assessment

No mask ranges are proposed.

The current differences are not restricted to relocation, IAT, or direct-call address bytes. The first byte differs in instruction shape:

- Original starts with a VC4 EH/SEH frame:
  - `64 A1 00 00 00 00`
  - `55 8B EC`
  - `6A FF`
  - `68 4B 9D 40 00`
  - `50`
  - `64 89 25 00 00 00 00`
- Candidate starts with a plain stdcall frame:
  - `8B 4C 24 08`
  - `83 EC 28`
  - `83 F9 15`
  - `53 56 57`

This is a non-maskable opcode, prologue, stack-frame, and control-flow mismatch. Later differences include early-return epilogues in the candidate, while the original jumps to a shared epilogue at the end of the EH-framed function. The candidate function body also ends before the original byte window and the diff spills into following helper code/padding, which is another non-maskable size/shape mismatch.

## Blocker

Probe5 is not byte-identical and is not legal-mask-only.

The precise blocker is the missing VC4 EH/SEH source shape. The original function is one EH-framed stdcall dialog proc with:

- FS chain setup at entry.
- EH handler pointer `0x00409d4b`.
- local EH state at `[ebp-4]`.
- single shared epilogue restoring `fs:[0]`.
- in-symbol cleanup funclets for the six `PositionedBitmap` members when destroying the heap state.

The semantic candidate currently compiles as a plain stdcall function with many early returns and normal C++ constructor/destructor calls outside the original in-symbol cleanup shape. Until the source is reshaped to emit the original EH prologue, local EH state transitions, cleanup funclets, and shared epilogue, remaining differences cannot be legally masked.

The best preserved source is left default-disabled in `src/otwin/_recovery/trade/store_ex_dialog_proc_20260605_reccmp_wip.cpp`.
