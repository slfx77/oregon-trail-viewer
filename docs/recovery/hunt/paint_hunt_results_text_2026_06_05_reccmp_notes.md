# OtPaintHuntResultsText_000027b0 reccmp WIP notes

Date: 2026-06-05

Target:
- Manifest row: `OtPaintHuntResultsText_000027b0`
- Program/RVA/size: `Oregon32.exe`, RVA `0x000027b0`, size `0x594`
- Original accepted symbol remains `_OtPaintHuntResultsText_000027b0_Wip`; the shared manifest was not edited.
- Sidecar WIP symbol: `_OtPaintHuntResultsText_000027b0_20260605_ReccmpWip`

Scope:
- Recovery source: `src/otwin/_recovery/hunt/paint_hunt_results_text_20260605_reccmp_wip.cpp`
- Scratch artifacts: `a/paint_hunt_results_text_20260605_*`
- Baseline reference artifact: `a/command_latch_product_promote_probe1`

Current readable behavior:
- Begins dialog painting, reads client rect and text metrics, sets transparent background mode.
- Formats the first result paragraph from total pounds, carried capacity, and kept pounds.
- Draws the shots-fired paragraph.
- Draws the extra warning paragraph when total pounds is nonzero.
- Ends painting through the normal Win32 API path.

Probe results:
- Baseline `a/command_latch_product_promote_probe1`, manifest placeholder symbol `_OtPaintHuntResultsText_000027b0_Wip`: `1390 / 1428` raw byte differences.
- Best observed raw artifact `a/paint_hunt_results_text_20260605_p2`, sidecar symbol `_OtPaintHuntResultsText_000027b0_20260605_ReccmpWip`: `1298 / 1428` raw byte differences, candidate `.text` for the symbol reports `0x596`.
- Current preserved source rebuild `a/paint_hunt_results_text_20260605_p8`, sidecar symbol `_OtPaintHuntResultsText_000027b0_20260605_ReccmpWip`: `1301 / 1428` raw byte differences, candidate RVA `0x00046c80`, symbol `.text` reports `0x5ab`.
- Narrow scalar-removal probe `a/paint_hunt_results_text_20260605_p9` regressed to `1318 / 1428`; source was reverted to the `p8` shape.

Build command used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\paint_hunt_results_text_20260605_p8 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_PAINT_HUNT_RESULTS_TEXT_20260605_RECCMP_WIP=1
```

Focused diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000027b0 -Size 0x594 -CandidatePath a\paint_hunt_results_text_20260605_p8\otwin-match-candidates.dll -CandidateMapPath a\paint_hunt_results_text_20260605_p8\otwin-match-candidates.map -CandidateSymbol _OtPaintHuntResultsText_000027b0_20260605_ReccmpWip
```

reccmp status:
- A one-row scratch manifest was created at `a/paint_hunt_results_text_20260605_p8/reccmp-sidecar-manifest.csv` so the wrapper could select the sidecar symbol without touching `tools/otmatch/functions.vc40-real-cpp.csv`.
- `tools/otmatch/run-reccmp-report.ps1` generated annotations and selection under `a/paint_hunt_results_text_20260605_p8/reccmp`.
- Actual reccmp execution is blocked in this environment because `reccmp-reccmp` is not on `PATH`, `RECCMP_RECCMP` is unset, and no `-ReccmpPath` was available. The wrapper was rerun with `-SkipRun` to preserve the scratch annotation summary.

Mask audit:
- This is not exact and is not mask-closed.
- Some differences are expected legal relocation/IAT/global/direct-call address bytes in the sidecar DLL.
- The remaining differences are not maskable because they include branch direction, instruction selection, register allocation, call materialization, and function length drift.

Non-maskable blockers:
- Entry pounds branch shape differs. Original uses `mov edx,[ebx+4]`, `test edx,edx`, then a zero jump. Current source keeps the total pounds value live in `esi` and emits the zero case before the nonzero case.
- Plural resource selection differs. Original uses the VC4 carry idiom `cmp ...,1` followed by `adc ebp,0ffh`; current readable C++ emits explicit branch/move selection. Earlier `p2` used an `sbb`/`neg`/`add` shape instead.
- Import-call materialization differs. The original mostly calls `LoadStringA` through direct IAT references and later caches `DrawTextA`; the sidecar probes do not reproduce that call pattern consistently.
- Kept/total comparison ordering differs in the carrying-capacity path, producing different conditional branch opcodes even when the semantic branch is equivalent.
- Final warning guard differs. Original uses unsigned `jbe` after comparing total pounds to zero; the preserved source emits the equality form. A probe that coaxed the unsigned guard worsened the overall body.
- Candidate body length still drifts beyond the original `0x594` bytes.

Next useful levers:
- Find a legal C expression that reproduces the `adc ebp,0ffh` resource-id idiom without inline assembly or byte scaffolding.
- Keep `results` anchored in `ebx` while forcing the original nonzero-first total-pounds branch.
- Revisit call-site structure for `LoadStringA`/`DrawTextA` after the branch and resource-id idioms are closer.
