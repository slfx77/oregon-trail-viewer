# OtClipTrailForegroundSpan_000065d0 WIP Notes

Target:
- Original: `Oregon32.exe` RVA `0x000065d0`, VA `0x004065d0`, size `0xec` / 236 bytes.
- Current manifest symbol: `?OtClipTrailForegroundSpanAlt4_004065d0_RealCpp@TrailForegroundSpan_000065d0@@QAEXPAXII@Z`.
- Output dir used for this pass: `artifacts/otmatch/agent-clip-foreground-span`.

Commands:
- Built with `tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\agent-clip-foreground-span -DefaultOptimization /Od -SemanticOptimization /O1`.
- Compared with `tools\otmatch\diff-symbol-bytes.ps1` and `tools\otmatch\diff-symbol-disasm.ps1` against original RVA `0x000065d0`, size `0xec`.

Best result from this pass:
- Candidate symbol: `?OtClipTrailForegroundSpanAlt7_004065d0_RealCpp@TrailForegroundSpan_000065d0@@QAEXPAXII@Z`.
- Candidate RVA: `0x000548e0`.
- Residual: `90/236`.
- Diff offsets:
  `0x13 0x14 0x18 0x24 0x3e 0x3f 0x46 0x47 0x63 0x64 0x65 0x66 0x67 0x68 0x69 0x6a 0x6b 0x6c 0x6d 0x6e 0x6f 0x70 0x71 0x72 0x74 0x7a 0x7e 0x82 0x85 0x8a 0x8b 0x8c 0x90 0x91 0x92 0x93 0x9f 0xa6 0xa8 0xa9 0xab 0xad 0xaf 0xb0 0xb4 0xb5 0xb7 0xb8 0xb9 0xba 0xbb 0xbc 0xbd 0xbe 0xbf 0xc0 0xc1 0xc2 0xc3 0xc4 0xc5 0xc6 0xc7 0xc8 0xc9 0xca 0xcb 0xcc 0xcd 0xce 0xcf 0xd0 0xd7 0xd8 0xd9 0xdc 0xdd 0xde 0xdf 0xe0 0xe1 0xe3 0xe4 0xe5 0xe6 0xe7 0xe8 0xe9 0xea 0xeb`.

Likely mask-only operand ranges if the hard instruction shape closes:
- Direct calls: decimal `19-22`, `62-65`, `70-73`, `217-220`.
- Import/pointer calls: decimal `137-140`, `144-147`.

What improved:
- `Alt4` stayed at `106/236` in the same isolated build.
- Adding a temporary for the fill-rect right edge reduced the first-branch fill setup to `93/236`.
- Keeping the explicit `source_x` local and mutating the clipped-width short in `Alt7` reduced the best residual to `90/236`.

Hard blocker:
- Original post-advance allocation is `route_strip_clip_x -> eax`, `foreground_clip_x -> ecx`.
- Best `Alt7` has `route_strip_clip_x -> ebx`, `foreground_clip_x -> ecx`, so the foreground role is correct but route remains wrong.
- Localizing `route_strip_clip_x` or both clip values forces an extra saved `ebp` and regresses to about `200+/236`.
- Remaining non-maskable drift is therefore dominated by the route register role plus fill-rect copy scheduling and the second clipping branch register schedule.

Follow-up worker pass (`artifacts/otmatch/agent-clip-span-2`):
- Added default-disabled probes in `src/otwin/_recovery/trail/clip_trail_foreground_span_20260602_wip.cpp` under `OTWIN_ENABLE_CLIP_TRAIL_FOREGROUND_SPAN_20260602_PROBES`.
- Standard build command: `tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\agent-clip-span-2 -DefaultOptimization /Od -SemanticOptimization /O1`.
- Best standard candidate: `?OtClipTrailForegroundSpanAlt22_004065d0_RealCpp@TrailForegroundSpan_20260602_065d0@@QAEXPAXII@Z`.
- Candidate RVA: `0x00056860`.
- Raw residual: `29/236`.
- Raw diff offsets:
  `0x13 0x14 0x18 0x1e 0x24 0x29 0x3e 0x3f 0x46 0x47 0x89 0x8a 0x8b 0x8c 0x90 0x91 0x92 0x93 0xa9 0xab 0xb0 0xb5 0xb8 0xbe 0xc1 0xca 0xcf 0xd8 0xd9`.
- Proposed decimal mask ranges if the hard drift closes:
  direct calls `19-22`, `62-65`, `70-73`, `216-219`; IAT operands `137-140`, `144-147`.
- Mask legality: all proposed ranges are relocation/direct-call or IAT operand bytes. They do not cover the remaining hard register/schedule drift.
- Remaining non-maskable offsets after those masks: `0x18 0x1e 0x24 0x29 0xa9 0xab 0xb0 0xb5 0xb8 0xbe 0xc1 0xca 0xcf`.
- Hard drift detail: `Alt22` gets the first-branch RECT copy and IAT call shape structurally aligned, and gets the second branch width roles to `BX`/`EDI`, but route/foreground are swapped as `ECX`/`EAX` instead of original `EAX`/`ECX`. This causes the initial load/compare/store drift and propagates through the second-branch `lea`/`cmp`/`sub`/`add`/store/source-x sequence.
- Comparison point: `Alt25` restores route/foreground in the second branch but emits `cmp ecx,eax; jle` for the first predicate and uses `ECX` as the source-x accumulator, leaving `31/236` raw and `15` hard bytes after the same legal masks.
- `/d2norecy` no-edit spike in `artifacts/otmatch/agent-clip-span-2-d2norecy` regressed `Alt22` to `68/236` and `Alt25` to `67/236`; no closure from that flag.
