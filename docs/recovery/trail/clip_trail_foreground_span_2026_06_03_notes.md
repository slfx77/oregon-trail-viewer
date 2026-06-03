# OtClipTrailForegroundSpan_000065d0 WIP Notes - 2026-06-03

Target:
- Original: `Oregon32.exe` RVA `0x000065d0`, VA `0x004065d0`, size `0xec` / 236 bytes.
- Current manifest symbol remains `?OtClipTrailForegroundSpanAlt4_004065d0_RealCpp@TrailForegroundSpan_000065d0@@QAEXPAXII@Z`.
- Prior notes: `docs/recovery/trail/clip_trail_foreground_span_2026_06_02_notes.md`.

Scope:
- Added default-disabled probes in `src/otwin/_recovery/trail/clip_trail_foreground_span_20260603_wip.cpp`.
- Enable with `-ExtraCompileFlags /DOTWIN_ENABLE_CLIP_TRAIL_FOREGROUND_SPAN_20260603_PROBES`.
- No manifest, backlog, generated exact, or product promotion files were edited.

Commands:
- Baseline default build: `tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\cfsd -DefaultOptimization /Od -SemanticOptimization /O1`.
- Baseline default match: `tools\otmatch\match-functions.ps1 ... -SummaryOnly` stayed at `170/856` failures, matching the current WIP baseline.
- Probe build: `tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\cfs23b -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_CLIP_TRAIL_FOREGROUND_SPAN_20260603_PROBES`.
- Final disasm artifact: `artifacts/otmatch/cfs23b/clip_alt35_disasm.txt`.

Best candidate:
- Symbol: `?OtClipTrailForegroundSpanAlt35_004065d0_RealCpp@TrailForegroundSpan_20260603_065d0@@QAEXPAXII@Z`.
- Candidate RVA: `0x000561b0`.
- Raw residual: `28/236`.
- Raw diff offsets:
  `0x13 0x14 0x24 0x25 0x3f 0x46 0x89 0x8a 0x8b 0x8c 0x90 0x91 0x92 0x93 0xa9 0xb6 0xb7 0xb8 0xb9 0xba 0xbb 0xbc 0xbd 0xbe 0xc1 0xca 0xcf 0xd9`.
- This is equivalent to the prior `Alt25` result from the 2026-06-02 probe file, measured here from a new default-disabled file.

Legal mask ranges if the hard drift closes:
- Decimal `19-22` (`0x13-0x16`): direct call operand for `OtAdvanceTrailViewportStripScrollDependency`.
- Decimal `62-65` (`0x3e-0x41`): direct call operand for first `OtBlitWrappedPositionedBitmapDependency`.
- Decimal `70-73` (`0x46-0x49`): direct call operand for `OtCreateTrailGroundBrushDependency`.
- Decimal `137-140` (`0x89-0x8c`): IAT/global pointer operand for `FillRect`.
- Decimal `144-147` (`0x90-0x93`): IAT/global pointer operand for `DeleteObject`.
- Decimal `216-219` (`0xd8-0xdb`): direct call operand for second `OtBlitWrappedPositionedBitmapDependency`.

Remaining non-maskable drift after those masks:
- Offsets: `0x24 0x25 0xa9 0xb6 0xb7 0xb8 0xb9 0xba 0xbb 0xbc 0xbd 0xbe 0xc1 0xca 0xcf`.
- `0x24-0x25`: original emits `cmp eax,ecx; jge`, while the best candidate emits `cmp ecx,eax; jle`. The branch is logically equivalent but opcode/register bytes are not a legal relocation/IAT/direct-call/global/member-call mask.
- `0xa9`: original encodes the second predicate address calculation as `lea edx,[ecx+edi]`; the candidate uses the equivalent `lea edx,[edi+ecx]`. This is an instruction-encoding difference, not an address relocation.
- `0xb6-0xbe`, `0xc1`, `0xca`, `0xcf`: original schedules the source-x calculation as `store start`, `mov eax,edi`, `movsx ecx,bx`, `store width`, `sub eax,ecx`, `push eax`. The candidate keeps the same values but uses `ecx` as the source-x accumulator and emits `mov ecx,edi` before the start store.

Probe outcomes:
- `Alt29`-`Alt34`: explicit skip-to-second-block or inverted-predicate attempts regressed to `189-209/236` because VC4 reordered the second clipping block ahead of the fill block.
- `Alt35`: best carried-forward shape, `28/236`.
- `Alt36`: mutating `route_probe` directly to `original_width - clipped_width` regressed to `64/236`.
- `Alt37` and `Alt38`: alternate route/foreground reuse schedules regressed to `31/236`.

Promotability:
- Not promotable. The legal mask ranges cover only call/IAT operands. The remaining 15 hard bytes are compare orientation, equivalent LEA encoding, and register/schedule differences.

Best source body to carry forward:

```cpp
void TrailForegroundSpan_20260603_065d0::
    OtClipTrailForegroundSpanAlt35_004065d0_RealCpp(
        void* dc,
        unsigned int clip_start,
        unsigned int clip_end)
{
    OtAdvanceTrailViewportStripScrollDependency_20260603_065d0(
        clip_start,
        clip_end);

    int route_probe = route_strip_clip_x;
    int foreground_probe = foreground_clip_x;
    if (route_probe < foreground_probe) {
        void* brush;
        Rect_20260603_065d0 fill_rect;
        int fill_right;

        clipped_span_start = static_cast<short>(foreground_probe);
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            0,
            0);
        brush = OtCreateTrailGroundBrushDependency_20260603_065d0(dc);
        fill_rect = foreground_fill_rect;
        fill_right = foreground_clip_x;
        fill_rect.left = route_strip_clip_x;
        fill_rect.right = fill_right;
        PTR_FillRect_20260603_065d0(dc, &fill_rect, brush);
        PTR_DeleteObject_20260603_065d0(brush);
        return;
    }

    short clipped_width = clipped_span_width;
    if (route_probe < foreground_probe + clipped_width) {
        int original_width = clipped_width;
        clipped_width =
            static_cast<short>(
                clipped_width -
                static_cast<short>(route_probe));
        clipped_width =
            static_cast<short>(
                clipped_width +
                static_cast<short>(foreground_probe));
        clipped_span_start = static_cast<short>(route_probe);
        route_probe = original_width;
        int clipped_width_int = clipped_width;
        clipped_span_width = clipped_width;
        route_probe -= clipped_width_int;
        foreground_strip.OtBlitWrappedPositionedBitmapDependency_20260603_065d0(
            dc,
            route_probe,
            0);
        clipped_span_width = static_cast<short>(original_width);
    }
}
```
