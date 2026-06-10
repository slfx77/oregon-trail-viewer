# OtClipTrailForegroundSpan_000065d0 WIP Notes - 2026-06-05

Target:
- Original: `Oregon32.exe` RVA `0x000065d0`, VA `0x004065d0`, size `0xec` / 236 bytes.
- Default manifest row still points at `?OtClipTrailForegroundSpanAlt4_004065d0_RealCpp@TrailForegroundSpan_000065d0@@QAEXPAXII@Z`.
- Source lane used for the close candidate: `src/otwin/_recovery/trail/clip_trail_foreground_span_20260603_wip.cpp`, default-disabled behind `OTWIN_ENABLE_CLIP_TRAIL_FOREGROUND_SPAN_20260603_PROBES`.
- No manifest, backlog, build script, exact, or generated file was edited.

Baseline:
- Existing default artifact: `artifacts/otmatch/vc40`.
- `diff-symbol-bytes.ps1` measured the manifest Alt4 symbol at `108/236` raw.
- `reccmp-reccmp` through `tools/otmatch/run-reccmp-report.ps1` reported the manifest Alt4 symbol at `62.67%` similarity.

Probe build:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\clip_fg_20260605_probe -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_CLIP_TRAIL_FOREGROUND_SPAN_20260603_PROBES
```

Best mask-valid candidate:
- Symbol: `?OtClipTrailForegroundSpanAlt80_004065d0_RealCpp@TrailForegroundSpan_20260603_065d0@@QAEXPAXII@Z`
- Candidate RVA: `0x00059760`.
- Raw residual: `16/236`.
- Raw diff offsets: `0x13 0x14 0x3e 0x3f 0x46 0x47 0x89 0x8a 0x8b 0x8c 0x90 0x91 0x92 0x93 0xd8 0xd9`.
- `diff-symbol-disasm.ps1` shows the instruction stream is byte-aligned after zeroing only relocation operands.
- Temp masked manifest `artifacts/otmatch/clip_fg_20260605_probe/clip_alt80_manifest.csv` reported `151/856` failures with `OtClipTrailForegroundSpan_000065d0` absent from the failure list.
- Reccmp one-row temp manifest report in `artifacts/otmatch/clip_fg_20260605_probe/reccmp-alt80` reported `92.00%` similarity.

Legal masks:
- Decimal `19-22` (`0x13-0x16`): direct call operand for `OtAdvanceTrailViewportStripScrollDependency_20260603_065d0`.
- Decimal `62-65` (`0x3e-0x41`): direct call operand for the first `PositionedBitmap_20260603_065d0::OtBlitWrappedPositionedBitmapDependency_20260603_065d0`.
- Decimal `70-73` (`0x46-0x49`): direct call operand for `OtCreateTrailGroundBrushDependency_20260603_065d0`.
- Decimal `137-140` (`0x89-0x8c`): IAT/global pointer operand for `PTR_FillRect_20260603_065d0`.
- Decimal `144-147` (`0x90-0x93`): IAT/global pointer operand for `PTR_DeleteObject_20260603_065d0`.
- Decimal `216-219` (`0xd8-0xdb`): direct call operand for the second `PositionedBitmap_20260603_065d0::OtBlitWrappedPositionedBitmapDependency_20260603_065d0`.

Comparison point:
- `Alt79` measured `15/236` raw in the same probe artifact, but still has hard offset `0xa9`: equivalent `lea edx,[edi+ecx]` encoding instead of original `lea edx,[ecx+edi]`.
- `Alt96` measured `28/236` raw and remains the source-x schedule comparison point.

Conclusion:
- `Alt80` is mask-only valid. All remaining byte differences are direct-call or IAT/global pointer operands; there are no remaining opcode, register-allocation, branch, stack-layout, member-displacement, or instruction-shape differences after the legal masks above.
