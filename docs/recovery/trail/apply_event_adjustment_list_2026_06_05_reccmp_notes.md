# OtApplyEventAdjustmentList_0001a430 reccmp WIP, 2026-06-05

## Scope

- Original: `Oregon32.exe` RVA `0x0001a430`, size `0x227`.
- Manifest candidate remains unchanged: `_OtApplyEventAdjustmentList_0001a430_Wip`.
- Isolated candidate:
  `src/otwin/_recovery/trail/apply_event_adjustment_list_20260605_reccmp_wip.cpp`.
- Guard:
  `/DOTWIN_ENABLE_APPLY_EVENT_ADJUSTMENT_LIST_20260605_RECCMP_WIP=1`.

## Best candidate

- Symbol:
  `?OtApplyEventAdjustmentList_0041a430_20260605_ReccmpWip@EventAdjustmentListApplier_0041a430@@QAEXXZ`
- Repo build artifact:
  `a/aeal25_build/otwin-match-candidates.dll`
- Candidate RVA in that artifact: `0x00057390`.
- Raw residual from repo `build-match-candidates.ps1` output: `302/551`.
- Focused one-file compile without the repo `/FI entropy_otwin.h`: `296/551`
  at `a/apply_event_adjustment_list_20260605_p4/apply_event.dll`.
- Mask-closed: no.

The new shape improves the prior focused best by forcing the oxen block to keep
two separate journey-state reloads and by reshaping the first wheel shortage
block. It is still not promotable because opcode/register/branch-length drift
starts immediately after the clamp prefix.

## Reccmp note

`tools/otmatch/run-reccmp-report.ps1` was run against the repo build output into
`a/aeal25_reccmp`. Because the manifest row still points at
`_OtApplyEventAdjustmentList_0001a430_Wip`, the generated reccmp JSON reports the
unchanged manifest symbol at `7.792207792207792%` similarity. The isolated
20260605 candidate is intentionally not in the manifest, so reccmp did not score
it separately.

## Maskable prefix operands

The clamp prefix still matches except for `g_journeyState_0041a430` absolute
operands. These are relocation/global address bytes and would be legal masks if
the rest of the function closed:

- Hex: `0x08-0x0b 0x23-0x26 0x3e-0x41 0x59-0x5c 0x74-0x77 0x8f-0x92 0xa9-0xac`
- Decimal: `8-11 35-38 62-65 89-92 116-119 143-146 169-172`

Later global-address operands are also maskable in principle, but the candidate
has non-maskable instruction-shape drift in the same regions, so no broader mask
set is useful.

## Non-maskable blockers

- First shortage block: original uses `lea esi,[ebx+0x5a]`,
  `mov dx,[esi]`, `mov bp,dx`, `and bp,1`, then xors/stores `dl/dx`.
  Candidate uses `lea edx,[ebx+0x5a]`, `mov bp,[edx]`, `mov si,bp`,
  `and si,1`, then xors/stores `bp`. Branch spans also differ
  (`je +0x25`/`jle +0x20` original versus `+0x26`/`+0x21` candidate).
- Wheel block: original keeps the flag pointer in `eax`, count pointer in
  `esi`, flags in `di`, and mask in `dx`. Candidate uses `edx`, `edi`,
  `ax`, and `si`, with a short `xor al,2`/`mov [edx],ax` sequence instead of
  `xor di,2`/`mov [eax],di`.
- Axle block: original uses `ebx` as count pointer, `ax` as count value,
  `edi` as flag pointer, `si` as flags, and `dx` as mask. Candidate uses
  `edi`, `si`, `eax`, `bx`, and `dx`.
- Tongue block: original uses `edi` as count pointer and `ax` as value;
  candidate uses `esi` and `di`. The mask/value tests and final store are
  therefore register-different even though the high-level behavior is the same.
- Function tail is still shifted: repo-build candidate text ends at `0x223`
  bytes before padding, while the original body is `0x227` bytes. The final
  food/cash update region contains opcode/register and layout differences, not
  only global-address operands.

## Verification commands

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\aeal25_build -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_APPLY_EVENT_ADJUSTMENT_LIST_20260605_RECCMP_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001a430 -Size 0x227 -CandidatePath a\aeal25_build\otwin-match-candidates.dll -CandidateMapPath a\aeal25_build\otwin-match-candidates.map -CandidateSymbol "?OtApplyEventAdjustmentList_0041a430_20260605_ReccmpWip@EventAdjustmentListApplier_0041a430@@QAEXXZ" -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\run-reccmp-report.ps1 -ReccmpPath "$env:TEMP\otwin-tool-spike\reccmp-venv\Scripts\reccmp-reccmp.exe" -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -CandidatePath a\aeal25_build\otwin-match-candidates.dll -CandidateMapPath a\aeal25_build\otwin-match-candidates.map -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OutputDirectory a\aeal25_reccmp
```

The build command completed and produced DLL/map files under `a/aeal25_build`,
but the shell wrapper timed out while waiting for output. A follow-up process
check showed no remaining `cl`, `c2`, or `link` processes.
