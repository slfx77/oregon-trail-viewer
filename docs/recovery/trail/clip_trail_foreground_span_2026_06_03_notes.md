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

## Continuation Pass - 2026-06-03 Evening

Scope:
- Added more default-disabled probes `Alt39`-`Alt54` in
  `src/otwin/_recovery/trail/clip_trail_foreground_span_20260603_wip.cpp`.
- Built and measured from `O:\` in dedicated artifact directories:
  `O:\a\clipfg-20260603-codex1`, `O:\a\clipfg-20260603-codex2`,
  `O:\a\clipfg-20260603-codex3`, and `O:\a\clipfg-20260603-codex4`.
- Build command shape:
  `tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\<dir> -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_CLIP_TRAIL_FOREGROUND_SPAN_20260603_PROBES`.
- Diffs used `tools\otmatch\diff-symbol-bytes.ps1` and selected
  `tools\otmatch\diff-symbol-disasm.ps1` runs against original RVA `0x65d0`,
  size `0xec`.

New probe outcomes:
- `Alt39`: `31/236`. Source-x local did not force the original `EAX`
  accumulator schedule; VC4 still emitted `mov ecx,edi`, `movsx eax,bx`,
  `sub ecx,eax`.
- `Alt40`: `31/236`. Reversing the second-bound expression to
  `clipped_width + foreground_probe` did not fix the LEA byte.
- `Alt41`: `30/236`. The negated first predicate
  `!(route_probe >= foreground_probe)` fixed the second predicate LEA to
  `lea edx,[ecx+edi]`, removing hard offset `0xa9`, but the first compare
  remained `cmp ecx,eax; jle` and the source-x accumulator stayed in `ECX`.
- `Alt42`: `28/236`. The logically equivalent
  `!(foreground_probe <= route_probe)` collapsed back to the `Alt35` shape.
- `Alt43`: `31/236`. `foreground_probe > route_probe` regressed to the
  `Alt39`/`Alt40` shape.
- `Alt44`: `190/236`; `Alt45`: `189/236`. Empty first-branch skip blocks
  caused VC4 to lay out the second clipping block before the fill block.
- `Alt46`: `31/236`; `Alt47`: `28/236`. Register hints on the source-x
  temporaries did not improve the hard source-x schedule.
- `Alt48`: `190/236`; `Alt49`: `190/236`. Structured `do { break; } while`
  skip predicates also caused the bad second-block-first layout.
- `Alt50`: `29/236`. A `while (route_probe < foreground_probe)` fill block
  produced a distinct compare shape: `cmp eax,ecx`, but with route and
  foreground loaded into the opposite registers and branch `jle`.
- `Alt51`: `31/236`; `Alt52`: `31/236`. Equivalent while predicate spellings
  returned to the non-improving `Alt39`-style shape.
- `Alt53`: `29/236`; `Alt54`: `29/236`. Declaring `foreground_probe` before
  `route_probe` produced `jge`, but again with the route/foreground values
  swapped: `cmp ecx,eax; jge`.

Best raw candidate after this pass:
- Still `Alt35`/`Alt42`/`Alt47` at `28/236`.
- `Alt42` symbol:
  `?OtClipTrailForegroundSpanAlt42_004065d0_RealCpp@TrailForegroundSpan_20260603_065d0@@QAEXPAXII@Z`
  in `O:\a\clipfg-20260603-codex1`, candidate RVA `0x00057010`.
- Raw diff offsets:
  `0x13 0x14 0x24 0x25 0x3f 0x46 0x89 0x8a 0x8b 0x8c 0x90 0x91 0x92 0x93 0xa9 0xb6 0xb7 0xb8 0xb9 0xba 0xbb 0xbc 0xbd 0xbe 0xc1 0xca 0xcf 0xd9`.

Best hard-residual candidate after legal operand masks:
- `Alt50`/`Alt53`/`Alt54` have `29/236` raw but only 13 non-maskable bytes
  after the same legal call/IAT operand masks.
- `Alt50` symbol:
  `?OtClipTrailForegroundSpanAlt50_004065d0_RealCpp@TrailForegroundSpan_20260603_065d0@@QAEXPAXII@Z`
  in `O:\a\clipfg-20260603-codex2`, candidate RVA `0x00057790`.
- `Alt50` raw diff offsets:
  `0x13 0x14 0x18 0x1e 0x25 0x29 0x3e 0x3f 0x46 0x47 0x89 0x8a 0x8b 0x8c 0x90 0x91 0x92 0x93 0xa9 0xab 0xb0 0xb5 0xb8 0xbe 0xc1 0xca 0xcf 0xd8 0xd9`.
- `Alt50` non-maskable offsets after legal operand masks:
  `0x18 0x1e 0x25 0x29 0xa9 0xab 0xb0 0xb5 0xb8 0xbe 0xc1 0xca 0xcf`.
- `Alt53`/`Alt54` raw diff offsets:
  `0x13 0x14 0x19 0x1f 0x24 0x29 0x3e 0x3f 0x46 0x47 0x89 0x8a 0x8b 0x8c 0x90 0x91 0x92 0x93 0xa9 0xab 0xb0 0xb5 0xb8 0xbe 0xc1 0xca 0xcf 0xd8 0xd9`.
- `Alt53`/`Alt54` non-maskable offsets after legal operand masks:
  `0x19 0x1f 0x24 0x29 0xa9 0xab 0xb0 0xb5 0xb8 0xbe 0xc1 0xca 0xcf`.

Legal mask ranges remain unchanged:
- Decimal `19-22` (`0x13-0x16`): direct call operand for
  `OtAdvanceTrailViewportStripScrollDependency`.
- Decimal `62-65` (`0x3e-0x41`): direct call operand for first
  `OtBlitWrappedPositionedBitmapDependency`.
- Decimal `70-73` (`0x46-0x49`): direct call operand for
  `OtCreateTrailGroundBrushDependency`.
- Decimal `137-140` (`0x89-0x8c`): IAT/global pointer operand for `FillRect`.
- Decimal `144-147` (`0x90-0x93`): IAT/global pointer operand for
  `DeleteObject`.
- Decimal `216-219` (`0xd8-0xdb`): direct call operand for second
  `OtBlitWrappedPositionedBitmapDependency`.

Remaining blockers:
- No candidate is promotable. The remaining bytes are compare orientation,
  member displacement/register role, LEA/register encoding, branch condition,
  and source-x scheduling drift.
- `Alt41` proves the LEA blocker can be moved from `[edi+ecx]` to
  `[ecx+edi]` with a source-only predicate spelling, but that shape still
  leaves `cmp ecx,eax; jle` and an `ECX` source-x accumulator.
- `Alt50` proves VC4 can emit the `cmp eax,ecx` opcode in this layout, but
  only after swapping route/foreground register roles and changing the branch
  to `jle`.
- `Alt53`/`Alt54` prove VC4 can emit `jge` in this layout, but only with
  `foreground_clip_x` loaded into `EAX`, `route_strip_clip_x` loaded into
  `ECX`, and `cmp ecx,eax`.
- The source-x schedule remains coupled to fill-first layout. The old
  second-block-first shapes can emit the original `EAX` accumulator sequence,
  but all fill-first shapes in this pass either keep `ECX` as source-x or swap
  route/foreground roles earlier. These are opcode/register/schedule bytes and
  cannot be legally masked.
