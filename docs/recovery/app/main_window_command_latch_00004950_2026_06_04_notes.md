# Main Window Product Ident Paint WIP - 0x00404950

Assigned target: `FUN_00404950_00004950`, `Oregon32.exe` RVA `0x00004950`, size `0x111`.
Current manifest row points at `_OtMainWindowCommandLatch_00004950_Wip`, the root drain placeholder.

Ghidra/decompile read:
- Opens `product.pf` in `rb` mode with share flag `0x20`.
- Reads a `0x15e` byte product record, tests the word at offset `4`, and uses the string at record offset `0xba` as the licensed-name text.
- On open/read/empty-name failure, calls `FatalAppExitA(0, ...)`.
- When licensed text is present, draws black centered text at `(0x140,0x13b)` and `(0x140,0x154)`: `"Licensed to:"` and the product name.

Initial recovery source:
- `src/otwin/_recovery/app/main_window_command_latch_20260604_wip.cpp`
- Symbol: `_OtMainWindowCommandLatch_00004950_ProductPf_20260604_Wip`
- Default-disabled behind `OTWIN_ENABLE_MAIN_WINDOW_COMMAND_LATCH_20260604`.
- No naked asm, `_emit`, or byte copying.

Byte-shape expectations to verify:
- `strlen` is forced intrinsic to reproduce the two `repne scasb` scans.
- `FatalAppExitA`, `SetBkMode`, and `TextOutA` are staged through local function pointers because the original caches them in registers before indirect calls.
- Direct string and import operands are mask candidates only after opcode/register/stack shape is otherwise aligned.

Focused build/diff result:
- Built from `O:\a\cl4950_f0\repo` with only this WIP TU and `tools/otmatch` anchors active.
- Artifact dir: `O:\a\cl4950_f0\repo\artifacts\otmatch\f3confirm`.
- Command flag: `/DOTWIN_ENABLE_MAIN_WINDOW_COMMAND_LATCH_20260604`.
- Best raw byte diff: `70/273` against `Oregon32.exe` RVA `0x00004950`.
- `/O2` probe produced the same `70/273`; the remaining drift is not optimization-level selection.

Mask assessment:
- Not mask-valid. Most remaining bytes are legal relocation/call/string/import operands, but three opcode-order blocks are hard mismatches.
- Hard block `0x23-0x2d`: original open-failure path is `push open_error; mov ebx,[FatalAppExitA]; push 0; call ebx`; candidate still emits `mov ebx,[PTR_FatalAppExitA_Open]; push open_error; push 0; call ebx`.
- Hard block `0xb1-0xb8`: original first `SetBkMode` call is `push 1; mov edi,[SetBkMode]; push esi; call edi`; candidate emits `mov edi,[PTR_SetBkMode]; push 1; push esi; call edi`.
- Hard block `0xc4-0xd0`: original first `TextOutA` call is `push 0x0c; mov ebx,[TextOutA]; push "Licensed to:"; ...`; candidate emits `mov ebx,[PTR_TextOutA]; push 0x0c; push "Licensed to:"; ...`.

Source-shape probes tried:
- Direct semantic imports for `FatalAppExitA`, `SetBkMode`, and `TextOutA`: preserved the frame and most tail shape but hoisted pointer loads, `233/273`.
- Distinct pointer slots for branch-local `FatalAppExitA` loads and direct pointer-slot GDI calls: improved to `100/273`, but regressed cached `SetBkMode`/`TextOutA` calls to direct memory calls and grew to `0x115`.
- Comma-expression argument placement with cached GDI locals: best result, length-identical `0x111`, raw `70/273`.
- Direct open-failure pointer call plus alternate comma placement: regressed stack frame to `0x164` and raw `234/273`; rejected.
