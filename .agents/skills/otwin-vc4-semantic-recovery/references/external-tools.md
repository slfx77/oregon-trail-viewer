# External Tool Spike

Repo-native Ghidra output plus `tools/otmatch` remains authoritative. These tools are possible sidecars only.

## First-Pass Findings

- `reccmp`: best aligned external candidate. It is a decompilation toolchain for recompilation comparison, supports old 32-bit x86 MSVC such as 4.20, and provides compare, stack, data, vtable, export, and roadmap tools. Local spike: `pip install reccmp` succeeded in a temp venv; `reccmp-project create` generated project metadata for both OTWIN32 binaries. Practical blocker: direct comparison expects a recompiled binary plus PDB, while the current OTWINRe match pipeline emits PE/map outputs.
- `objdiff`: useful object-level diff UI/CLI with x86/x86_64 and MSVC demangling support. It may help after object-level target/reference extraction exists, but does not replace the manifest/RVA PE matcher.
  - Current upstream release checked: `v3.7.1`, published 2026-03-22.
  - Local spike: downloaded `objdiff-cli-windows-x86_64.exe` to `%TEMP%`; no repo install. The CLI successfully parsed VC4 COFF `.obj` files from `artifacts/otmatch/vc40`.
  - Positive case: comparing duplicate/legacy exact objects such as `src_otwin__exact_graphics_labeled_bitmap_display.obj` vs `src_otwin_graphics_labeled_bitmap_display.obj` produced structured JSON, MSVC-demangled symbols, x86 disassembly, relocation-aware operands, and 100% matches.
  - Limitation: OTWINRe's authoritative target is the original PE range, not a target `.obj`. Comparing accepted exact-promotion objects to semantic trial objects is noisy because target/base symbols often differ and object contents include many unrelated functions.
  - CLI caveat: project `symbol_mappings` exist in the config schema and GUI code, but the observed `objdiff-cli diff` one-shot path did not apply mappings from the project unit when producing JSON, so mapped exact-symbol-to-semantic-symbol CLI comparisons were not useful in this pass.
  - Practical use: optional GUI sidecar for manually inspecting two candidate `.obj` files when both sides are already isolated and mapped; not a first-line automation tool for exact-to-semantic promotion.
  - Integration recommendation: do not add `objdiff.json` or repo dependencies yet. Reconsider only after adding an object-slice generator that emits one target object and one candidate object per function, or after confirming the GUI workflow materially improves a hard residual.
- `objdump` / `dumpbin` alongside `objdiff`: useful as a bridge, but not enough by itself.
  - Local availability: GNU/LLVM `objdump` was not on PATH; VC4 `dumpbin.exe` is available at `C:\msdev\bin\DUMPBIN.EXE`.
  - `dumpbin /DISASM` successfully disassembles VC4 `.obj` files and the original PE. It shows the same byte+instruction layout used by `diff-symbol-bytes.ps1`, including useful old-MSVC formatting.
  - Path caveat: this old `dumpbin` did not handle the repository sample path with spaces reliably; copying the original PE to a temporary no-space path made PE disassembly work.
  - Practical role: use `dumpbin` or `objdump` text as a human-readable normalization layer beside `objdiff`, especially for PE target ranges versus candidate object symbols.
  - Limitation: objdiff does not ingest `objdump`/`dumpbin` text as a target object. A real integration would need an adapter that extracts PE bytes for one RVA, disassembles both sides, normalizes relocations, and then either presents text diffs or constructs object-like slices for objdiff.
  - Integrated helper: `tools/otmatch/diff-symbol-disasm.ps1` wraps `diff-symbol-bytes.ps1` and prints `dumpbin /DISASM` snippets for the original RVA and candidate object symbol. Use it while shaping semantic C++; keep objdiff optional until object slices exist.
- `asm-differ`: useful conceptually for assembly diffing, but less aligned than the repo's PE-aware scripts for this VC4 Win32 workflow.
- `decomp-permuter`: designed to randomly permute C files to improve target matches; not first-pass because OTWINRe's main blockers are VC4 x86 C++ source-shape and TU-level codegen effects.
- `m2c`: not applicable for this target because it focuses on MIPS, PowerPC, and ARM.
- RetDec and Reko: possible alternate pseudocode/decompiler references when Ghidra is unclear, not byte-matching tools.

## Sources

- `reccmp`: https://github.com/isledecomp/reccmp
- `objdiff`: https://github.com/encounter/objdiff
- `asm-differ`: https://github.com/simonlindholm/asm-differ
- `decomp-permuter`: https://github.com/simonlindholm/decomp-permuter
- `m2c`: https://github.com/matt-kempster/m2c
- RetDec: https://github.com/avast/retdec
- Reko: https://github.com/uxmal/reko
