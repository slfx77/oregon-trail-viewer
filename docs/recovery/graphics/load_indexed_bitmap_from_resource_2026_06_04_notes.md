# OtLoadIndexedBitmapFromResource 2026-06-04 Notes

Target row:

- Manifest name: `OtLoadIndexedBitmapFromResource_0000b870`
- Program: `Oregon32.exe`
- Original VA/RVA: `0x0040b870` / `0x0000b870`
- Size: `0x1c7` bytes (`455`)
- Current accepted manifest symbol: `_OtLoadIndexedBitmapFromResource_0000b870_Wip`
- Prior focused source WIP: `src/otwin/_recovery/graphics/load_indexed_bitmap_from_resource_20260603b_wip.cpp`
- Guard macro: `OTWIN_ENABLE_LOAD_INDEXED_BITMAP_FROM_RESOURCE_20260603B_WIP`

Lane status:

- Existing worktree dirt outside this lane was treated as baseline and was not modified.
- The assigned WIP source files were left unchanged by this pass.
- No product file, manifest, backlog, build script, or unrelated graphics WIP was edited.
- No naked asm, `_emit`, or oracle-byte copy probe was used.

Toolchain and build status:

- `O:\` was checked for VC4 tools, but no usable `cl.exe`, `link.exe`, or `dumpbin.exe` was found there in this environment.
- `cl.exe` resolved to `C:\msdev\bin\CL.EXE`, so focused probes used the local `C:\MSDEV` VC4 toolchain.
- A full candidate build was attempted in `artifacts\otmatch\b870-20260604-full`, but final link failed with `Program 'link.exe' failed to run: The filename or extension is too long` from `tools\otmatch\build-match-candidates.ps1`.
- Because the full build did not complete, this pass only has focused one-symbol measurements.

Best focused result:

- Candidate symbol:
  `?OtLoadIndexedBitmapFromResource_20260603b_Wip@PositionedBitmap_0040b870b_20260603@@QAEHPAXGFFFF@Z`
- Focused artifact dir: `artifacts\otmatch\b870-20260604-focus-base`
- Candidate binary: `artifacts\otmatch\b870-20260604-focus-base\b870b.dll`
- Candidate map: `artifacts\otmatch\b870-20260604-focus-base\b870b.map`
- Candidate RVA: `0x00001000`
- Raw byte diff: `374/455`
- Candidate text size: `0x1c3`, four bytes shorter than the original.

Probe results:

- Removed `register` hints from width and height locals: `374/455`.
- Compile flags:
  - `/Od`: `444/455`
  - `/O1 /Oy-`: `440/455`
  - `/O2`: `374/455`
  - `/O1 /Ob0`: `374/455`
  - `/O1 /d2nojmp`: `374/455`
- Tail-goto spelling for `LoadResource` and `LockResource` failure paths: `374/455`.
- Volatile pointer globals for only `GlobalFree` and `FindResourceA`: `374/455`.
- Volatile value-read call form for `GlobalFree` and `FindResourceA`: `374/455`.
- Integer address local call form for `FindResourceA`: `374/455`.
- Direct imported `FindResourceA` and `GlobalFree` assigned to locals: `375/455`.
- Separate default-disabled `__fastcall` dummy-EDX probe:
  - Symbol: `@OtLoadIndexedBitmapFromResource_20260604_FastcallProbe@32`
  - Artifact dir: `artifacts\otmatch\b870-20260604-focus-fastcall`
  - Raw byte diff: `402/455`

Useful observations:

- The volatile value-read and integer address call forms improved some local register roles around `FindResourceA`, including keeping the module handle in `edi` and the resource handle in `ebp` after the call.
- Those forms still compiled to direct memory calls instead of the original `mov ebp,[ptr]; call ebp` shape, so the raw count did not improve.
- The tail-goto spelling could be made legal C++ by hoisting locals, but VC4 still emitted the early-return epilogue layout instead of the original forward branches to shared cleanup tails.

Hard blockers:

- Prologue and width load remain non-maskable. The original begins with `mov dx,[esp+14h]`, then reserves four stack bytes, tests `dx`, and only later saves the remaining registers. The candidate reserves stack, saves registers, then loads width into `di`.
- Geometry register allocation remains different. The original uses `ecx` for mirrored X, `edi` for mirrored Y, `dx` for width, and `si` for height; the best candidate uses `edx`/`esi`/`di`/`cx` roles.
- `GlobalFree` and `FindResourceA` still use direct memory-call shapes in source-only candidates instead of the original register-call shape through `ebp`.
- The first `GlobalAlloc` schedule is still different. The original pushes `0x228`, loads the callee pointer into `esi`, pushes zero, then calls `esi`; the candidate loads `esi` before pushing `0x228`.
- Resource-load and lock failure branches still compile as inline early-return epilogues instead of the original forward `je` branches to tail epilogues.
- The best candidate text remains `0x1c3`, not `0x1c7`, so the final four bytes differ by length even before considering instruction drift.

Mask status:

- No decimal mask ranges are proposed.
- Legal relocation/IAT/global-address operands are present, but the residual is not mask-valid because the remaining differences include opcodes, ModRM register fields, stack schedule, branch layout, and text length.

Conclusion:

- No product-friendly mask-valid semantic candidate was found on 2026-06-04.
- Best residual remains the existing default-disabled 2026-06-03b source WIP at `374/455`.
- Keep this function on the current manifest placeholder/exact path until the prologue, register allocation, call shapes, and failure-tail layout can be materially improved.
