# OtLoadIndexedBitmapFromResource 2026-06-03 Notes

Target row:

- Manifest name: `OtLoadIndexedBitmapFromResource_0000b870`
- Program: `Oregon32.exe`
- Original VA/RVA: `0x0040b870` / `0x0000b870`
- Size: `0x1c7` bytes
- Current accepted symbol: `_OtLoadIndexedBitmapFromResource_0000b870_Wip`
- Current baseline residual: `447/455` raw byte differences against the root drain WIP in this checkout.

Behavior summary:

- Optional geometry refresh when both width and height are nonzero.
- Releases the previous BITMAPINFO handle with `GlobalUnlock` + `GlobalFree`.
- Releases the previous indexed-pixel handle with `FreeResource`.
- Allocates `0x228` bytes for a `BITMAPINFOHEADER` plus 256 WORD palette indexes.
- Initializes an 8-bit `DIB_PAL_COLORS` header and palette index table.
- Loads an RT_RCDATA resource (`type 0x000a`), locks it, allocates an owned byte buffer, copies the resource bytes, frees the resource handle, and stores the owned handle/pointer.

Exact disassembly shape to preserve:

- Real ABI is a C++ `thiscall`; `this` is in `ecx`, and the callee returns with `ret 18h`.
- The original reserves one 4-byte stack local and saves `ebx`, `esi`, `edi`, and `ebp`.
- `GlobalAlloc` is cached in `esi` and reused for both allocations.
- `FindResourceA` is called through `ebp`; most other imports are direct IAT calls.
- The byte copy is compiler-shaped `rep movsd` followed by `rep movsb`.

Initial isolated candidate:

- Source file: `src/otwin/_recovery/graphics/load_indexed_bitmap_from_resource_20260603_wip.cpp`
- Guard macro: `OTWIN_ENABLE_LOAD_INDEXED_BITMAP_FROM_RESOURCE_20260603_WIP`
- Default state: disabled, so the shared build remains unchanged.

Focused comparison results:

- Build command used for the candidate:
  `tools/otmatch/build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_B870_WIP`
- Candidate decorated symbol:
  `?OtLoadIndexedBitmapFromResource_20260603_Wip@PositionedBitmap_0040b870_20260603@@QAEHPAXGFFFF@Z`
- Candidate RVA from the opt-in build:
  `0x0003e6e0`
- Best raw diff observed:
  `376/455` bytes by `tools/otmatch/diff-symbol-disasm.ps1`.
- Candidate text size at that point:
  `0x1c3`, four bytes shorter than the original `0x1c7`.

What matches:

- The BITMAPINFO initialization from the `GlobalLock` result through the palette loop is largely instruction-shaped like the original.
- The compiler emits the important copy tail as `rep movsd` followed by `rep movsb` when `memcpy` is forced intrinsic.
- The resource-copy tail keeps the original broad register roles for resource size in `ebp`, copy destination in `edi`, and source bytes in `esi`.

Hard blockers:

- Prologue and geometry setup remain scheduler/register drift, not address drift. The original begins with `mov dx,[esp+14h]`, then reserves the stack local, tests `dx`, and later keeps height in `si`; the candidate starts with stack reservation/pushes and keeps width/height in `di`/`cx`.
- Geometry arithmetic uses different registers (`edx`/`esi` in the candidate versus `ecx`/`edi` in the original). These are opcode/register-byte differences and cannot be masked.
- Single-use function-pointer locals for `GlobalFree` and `FindResourceA` collapse to direct `call dword ptr [mem]`. The original loads the target into `ebp` and calls `ff d5`. This is instruction-shape drift, not a legal IAT/global-address mask.
- `GlobalAlloc` is cached in `esi`, but VC4 schedules the load before pushing the `0x228` argument. The original pushes `0x228`, then loads `esi`, then pushes zero.
- Reshaping the resource-load failure path into nested success blocks made the branch orientation closer but worsened raw residual to `382/455` and shortened the text to `0x1b7`; the source file was returned to the better `376/455` variant.

Mask status:

- No mask ranges are proposed. There are legal relocation/IAT/global address operands in the candidate, but the function is not close enough to mask because opcode, register, scheduler, branch-layout, and size differences remain.
