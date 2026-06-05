# OtClipTrailForegroundSpan_000065d0 WIP Notes - 2026-06-04

Target:
- Original: `Oregon32.exe` RVA `0x000065d0`, VA `0x004065d0`, size `0xec` / 236 bytes.
- Current source-lane probe file:
  `src/otwin/_recovery/trail/clip_trail_foreground_span_20260603_wip.cpp`.
- No manifest, backlog, product source, exact generated file, or build script was edited.

Build context:
- Built from `O:\` with LegacyMsvc into the requested worker area
  `O:\a\foreground_span_20260604_worker`.
- The legacy linker failed on the long direct output path, so a short junction
  `O:\a\fsw -> O:\a\foreground_span_20260604_worker` was used for successful
  builds. Files physically reside under the requested worker directory.
- Default build:
  `powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\fsw\b2 -DefaultOptimization /Od -SemanticOptimization /O1`
- Probe build:
  `powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\fsw\p0 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_CLIP_TRAIL_FOREGROUND_SPAN_20260603_PROBES`
- Baseline manifest summary on `a\fsw\b2`: `154/856` failures in the current
  dirty WIP worktree; `OtClipTrailForegroundSpan_000065d0` remains one of them
  because the source manifest row still points at the older WIP symbol.

Mask-valid candidate:
- Symbol:
  `?OtClipTrailForegroundSpanAlt80_004065d0_RealCpp@TrailForegroundSpan_20260603_065d0@@QAEXPAXII@Z`
- Artifact directory:
  `O:\a\foreground_span_20260604_worker\p0`
  (also reachable during the build as `O:\a\fsw\p0`).
- Candidate RVA: `0x00059520`.
- Raw residual: `16/236`.
- Raw diff offsets:
  `0x13 0x14 0x3e 0x3f 0x46 0x47 0x89 0x8a 0x8b 0x8c 0x90 0x91 0x92 0x93 0xd8 0xd9`.
- Disassembly artifact:
  `O:\a\foreground_span_20260604_worker\p0\clip_alt80_disasm.txt`.
- Temporary masked manifest verification:
  `O:\a\foreground_span_20260604_worker\p0\clip_alt80_manifest.csv`
  rewired only this row to `Alt80` with the mask ranges below. The summary
  reported `152/856` remaining failures and did not list
  `OtClipTrailForegroundSpan_000065d0`.

Legal mask ranges for this candidate:
- Decimal `19-22` (`0x13-0x16`): direct call operand for
  `OtAdvanceTrailViewportStripScrollDependency_20260603_065d0`.
- Decimal `62-65` (`0x3e-0x41`): direct call operand for first
  `PositionedBitmap_20260603_065d0::OtBlitWrappedPositionedBitmapDependency_20260603_065d0`.
- Decimal `70-73` (`0x46-0x49`): direct call operand for
  `OtCreateTrailGroundBrushDependency_20260603_065d0`.
- Decimal `137-140` (`0x89-0x8c`): IAT/global pointer operand for
  `PTR_FillRect_20260603_065d0`.
- Decimal `144-147` (`0x90-0x93`): IAT/global pointer operand for
  `PTR_DeleteObject_20260603_065d0`.
- Decimal `216-219` (`0xd8-0xdb`): direct call operand for second
  `PositionedBitmap_20260603_065d0::OtBlitWrappedPositionedBitmapDependency_20260603_065d0`.

Interpretation:
- `Alt80` is mask-valid: after the legal direct-call and IAT operand ranges
  above, there are no remaining opcode, branch, register-allocation, stack, or
  displacement differences.
- This improved over the previously documented `Alt79` result in the current
  worktree. Re-measured `Alt79` was `15/236`, but it still retained the hard
  `0xa9` ModRM drift (`lea edx,[edi+ecx]` instead of original
  `lea edx,[ecx+edi]`).
- No new probe source was needed; the existing default-disabled `Alt80` body is
  the best semantic candidate to promote or reanchor in a serialized main-agent
  pass.
