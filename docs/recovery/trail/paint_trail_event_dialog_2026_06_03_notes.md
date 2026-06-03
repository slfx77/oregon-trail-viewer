# OtPaintTrailEventDialog_000227f0 WIP Notes

- Target: Oregon32.exe VA `0x004227f0`, RVA `0x000227f0`, size `0x000001e5`.
- Current manifest symbol: `_OtPaintTrailEventDialog_000227f0_Wip`.
- Current accepted WIP body in `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp` only delegates to `OtFormatGameMessageText_0001ac80_Wip`, so it is not semantically useful.
- Ghidra source: `tools/ghidra/otwin32/output/onehundredthirtyninth_graphics_decompile.c`.

## Original Shape

- Opens a paint DC with `BeginPaint(dialog, &paint)`.
- Selects the global palette, calls `UnrealizeObject` on the palette, then realizes it on the DC.
- Reads dialog window-long slot `8`, adds `0x140`, and calls `OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0)`.
- If the active trail event id is `12`, clears a 100-byte local text buffer and builds the grave text as:
  - `"Here lies "`
  - grave record name at global pointer `+8`
  - `", "`
  - grave record epitaph at global pointer `+0x17`
- Draws the text centered in rect `{ left=0x55, top=0x28, right=0xd2, bottom=0xaa }` with transparent background, the trail event font, green shadow color `0x8080`, then decrements left/top and redraws black foreground.
- Ends the paint with `EndPaint(dialog, &paint)`.

## Candidate

- Added default-disabled source probe:
  - `src/otwin/_recovery/trail/paint_trail_event_dialog_20260603_wip.cpp`
  - enable with `/DOTWIN_ENABLE_PAINT_TRAIL_EVENT_DIALOG_20260603_WIP`
- The first source shape uses direct imports for User/GDI paint and text APIs, and `strcpy`/`strcat` intrinsics to encourage VC4's `repne scas`/`rep movs` string-copy schedule.

## Status

- Focused build 1:
  - Build: `tools/otmatch/build-match-candidates.ps1 ... -OutputDirectory a\pted1 -ExtraCompileFlags /DOTWIN_ENABLE_PAINT_TRAIL_EVENT_DIALOG_20260603_WIP`
  - Candidate symbol: `_OtPaintTrailEventDialog_000227f0_20260603_Wip`
  - Candidate RVA: `0x0005aff0`
  - Raw diff: `450 / 485`
  - Shape: direct imports and `strcpy`/`strcat`. VC4 emitted the expected `repne scas`/`rep movs` string-copy clusters, but kept the dialog handle in `ebx`, the paint DC in `ebp`, inserted a 4-byte local temp, and reordered the bitmap-call argument setup.
- Focused build 2:
  - Build: `tools/otmatch/build-match-candidates.ps1 ... -OutputDirectory a\pted2 -ExtraCompileFlags /DOTWIN_ENABLE_PAINT_TRAIL_EVENT_DIALOG_20260603_WIP`
  - Candidate symbol: `_OtPaintTrailEventDialog_000227f0_20260603_Wip`
  - Candidate RVA: `0x0005aff0`
  - Raw diff: `420 / 485`
  - Shape: explicit function-pointer globals for the mixed call schedule, explicit bitmap local before the member call, and `strcpy(grave_text + strlen(grave_text), ...)` for grave name/epitaph appends.
  - Best WIP preserved in `src/otwin/_recovery/trail/paint_trail_event_dialog_20260603_wip.cpp`.
- Focused build 3:
  - Build: `a\pted3` with extra register hints.
  - Raw diff: `437 / 485`.
  - Rejected; it regressed from build 2.

## Non-Maskable Blockers

- Stack frame size and local layout differ: original allocates `0xb4`, with grave text at `[esp+0x20]`, rect at `[esp+0x10]`, and paint at `[esp+0x84]` after callee-save pushes. Best WIP allocates `0xb8`, moves the text buffer to `[esp+0x24]`, and uses `[esp+0x10]` as a compiler-generated string-length temp.
- Register roles differ before any maskable operand addresses are considered: original keeps the paint DC in `ebx`; best WIP keeps the dialog in `ebx` and the DC in `ebp`.
- Bitmap call schedule still differs. Original loads `GetWindowLongA(dialog, 8)`, computes `this + 0x140`, then pushes `0`, `0`, and `dc` for the direct member call. The best WIP is closer than the first attempt, but the surrounding register choices and operand order still do not align.
- The grave-name and epitaph append clusters still store the source length through a stack temp, while the original keeps the relevant length in registers (`ecx`/`edx`) and uses `ebp` for the grave-record pointer.
- Text drawing call setup differs: original loads `SetBkMode` into `ebp`, `SetTextColor` into `esi`, and `DrawTextA` into `edi` after the rect stores; best WIP loads/caches a different set of pointers and uses shifted rect/string stack offsets.

No legal mask set is proposed. The residual includes opcode/register/stack-layout and scheduling drift, not only address/import/direct-call operands.
