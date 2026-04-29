# Decompilation + Matching Handoff

State as of commit `9979634` (reorganization landed). This doc explains how to
keep advancing the byte-matching decompilation of `Oregon32.exe` /
`OREGON32.DLL` within the new tree structure.

## Where things stand

- Source tree is flat per subsystem under `src/otwin/<sub>/`. Match candidates
  and `_notes.cpp` documentation files live side by side.
- Byte-matched-but-ugly scaffolds live under `src/otwin/_exact/<sub>/`.
- The otmatch pipeline (`tools/otmatch/`) is the authoritative compile for
  recovered code. CMake only builds the host-side tools.
- Latest verified score: **391/394** functions byte-match the original. Three
  known stragglers (`OtCaptureMatchingWindowOwner`, `write_char`,
  `OtChooseRandomTradeItemStringId`) need mask updates for relocation shifts;
  see [Open follow-ups](#open-follow-ups).
- Resources are extracted via `tools/otresdump/dump-otwin32.ps1` into
  `resources/otwin32/` (gitignored). Round-trip via `--emit-res` + `link.exe`
  is byte-identical for all 421 + 521 PE resource entries.

## Layout reference

```
src/otwin/
├── <subsystem>/
│   ├── <name>.cpp          match candidate (32-bit MSVC; #if _M_IX86 guard)
│   ├── <name>_notes.cpp    javadoc-style documentation, modern-portable C++
│   └── *.h                 only when sharing primitives across the subsystem
└── _exact/<subsystem>/
    ├── <name>.cpp          byte-matched VC4 scaffold; readable rewrite
    │                       hasn't byte-matched yet
    └── generated/          auto-generated _emit byte scaffolds — built /Od

tools/
├── otprobe/                file-format inspection CLI + probe library
├── otresdump/              PE resource extractor + .res re-embed
├── otmatch/
│   ├── build-match-candidates.ps1    builds the otmatch DLL
│   ├── match-functions.ps1           verifies bytes vs. manifest
│   ├── functions.vc40-real-cpp.csv   accepted-row manifest (load-bearing)
│   ├── match_dll_anchors.cpp         VC4 link anchors (LIBC.LIB pulls)
│   └── ...
└── ghidra/otwin32/         Ghidra dump scripts

resources/otwin32/          gitignored; regenerate via dump-otwin32.ps1
```

## The two work streams

Per [reverse-engineering-plan.md](reverse-engineering-plan.md), keep matching
and modernization separate. This handoff is about the matching track.

- **Matching track** — every change must compile under VC4 32-bit and byte-match
  the original. Ugly is OK if it's correct. No API substitutions, no quality-
  of-life fixes.
- **Modernization track** — not started. Layer on top once the matching baseline
  is broader.

## Workflows

### Adding a new match-candidate function

1. **Find the function.** Pull RVA + decompile from Ghidra:
   `tools/ghidra/otwin32/output/` is the dump destination. Cross-reference
   with [docs/binary-inventory.md](binary-inventory.md) for known subsystems.

2. **Pick a destination.** Subsystem first, readable-or-not second:
   - Real C++ that VC4 compiles byte-identical → `src/otwin/<sub>/<name>.cpp`
   - Naked-asm scaffold or VC4-blocked codegen →
     `src/otwin/_exact/<sub>/exact_promotions.cpp` (append) or new file

3. **Write the .cpp** with the standard header guard:
   ```cpp
   #if !defined(_MSC_VER) || !defined(_M_IX86)
   #error "This match-candidate file must be compiled with 32-bit MSVC."
   #endif
   ```
   Declare globals as `extern "C" <type> NAME = 0;` (definitions, not
   declarations) for at least one TU per symbol.

4. **Optionally add a `_notes.cpp` companion** documenting intent in
   javadoc-style comments. Include the original RVA, a short purpose summary,
   and any notable globals/dependencies.

5. **Add a manifest row** to
   [tools/otmatch/functions.vc40-real-cpp.csv](../tools/otmatch/functions.vc40-real-cpp.csv):
   ```
   "OtFooBar","0xVA","0xRVA","0xSIZE","","","_OtFooBar_RealCpp","mask-ranges","notes"
   ```
   The `mask-ranges` column lists byte offsets to ignore in the comparison
   (typically relocation displacements: IAT pointers, internal call rel32s,
   data global addresses).

6. **Build + verify** (see [Build cheat sheet](#build-cheat-sheet)).

### Promoting a function out of `_exact/`

The end goal is to drain `_exact/<sub>/` into the readable subsystem dirs.

1. Pick a function from `src/otwin/_exact/<sub>/`. Read its body to identify
   what the original was doing.
2. Write a readable C++ rewrite at `src/otwin/<sub>/<descriptive>.cpp` under
   the SAME exported `extern "C"` symbol name. Use the
   `tools/otmatch/diff-symbol-bytes.ps1` script to compare iteratively.
3. If the new bytes match the original (modulo the manifest mask), delete the
   function body from `_exact/<sub>/` and keep only the readable form. Update
   the manifest row's `candidate_symbol` if needed.
4. If the new bytes don't match because of VC4 codegen choices the modern
   toolchain can't reproduce (register allocator, instruction scheduling,
   peephole branch shape), document the blocker in
   [docs/exact-to-semantic-backlog.md](exact-to-semantic-backlog.md) and
   leave the readable rewrite as a `_notes.cpp` companion. The ugly form
   stays in `_exact/`.

### Investigating a mismatch

```powershell
# Dump candidate vs. original bytes for one symbol
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x<rva> -Size <size> `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol _OtFooBar_RealCpp -DumpHex
```

Common diff signatures:
- **Short vs long jump** (`74 0f` vs `0f 84 ...`): wrong optimization level. Files
  outside `_exact/generated/` should compile at `/O1` (short jumps); only
  `_exact/generated/` gets `/Od`. Verify
  [tools/otmatch/build-match-candidates.ps1](../tools/otmatch/build-match-candidates.ps1)
  classification.
- **Register choice** (`mov eax, ...` vs `mov ecx, ...`): VC4 register allocator
  differs from modern. Often unfixable without source nudges; may need to
  stay in `_exact/` per [feedback memory](../.claude/projects/c--Users-mmc99-source-repos-OTWINRe/memory/feedback_vc4_register_allocator_blocker.md).
- **Single-byte rel32 displacement diff at a `call` site**: callee moved in the
  candidate DLL. Update the manifest mask to cover those 4 bytes.
- **IAT pointer diffs**: not a real mismatch — add the IAT bytes to the mask.

## Build cheat sheet

```powershell
# Always start in a VS dev shell
& 'C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\Launch-VsDevShell.ps1' `
  -Arch amd64 -HostArch amd64 -SkipAutomaticLocation

# Host-side tools (otprobe, otresdump, etc.)
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure

# Match-candidate DLL via VC4
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1

# Verify all manifest rows
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -SummaryOnly -AllowMismatches

# Re-extract resources (rarely needed; output gitignored)
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otresdump\dump-otwin32.ps1
```

## Open follow-ups

Three known mismatches inherited from the reorganization (none structural):

| Function | Likely cause | Fix |
|---|---|---|
| `OtChooseRandomTradeItemStringId` | Mask doesn't cover new call rel32 to `OtRandomBelow_RealCpp` | Update mask in `functions.vc40-real-cpp.csv` |
| `OtCaptureMatchingWindowOwner` | Same family — rel32 displacements shifted post-split | Diff bytes, extend mask |
| `write_char` | Standard CRT helper; investigate via `diff-symbol-bytes.ps1` | TBD |

Other follow-ups that surfaced during the reorg:

- **`tools/otresdump/raw_resource_dump.cpp` is 692 lines** (over the soft 500-
  line target). If it grows further with new modes, split into
  `pe_resource_walker.{h,cpp}` (shared infra) + per-mode files.
- **The `#LINE` phantom resource entry** in `Oregon32.exe` fails enumeration via
  `EnumResourceLanguagesW`; `dump-all-raw` skips it gracefully but it's worth a
  closer look — possibly a linker-injected debug marker.
- **Doc consolidation**: [docs/asset-audit-2026-04-27.md](asset-audit-2026-04-27.md),
  [asset-classification-review.md](asset-classification-review.md), and the asset
  notes inside [binary-inventory.md](binary-inventory.md) overlap. Merge into
  one current snapshot + dated audit archive when convenient.

## Constraints to remember

- **VC4 only.** The matching pipeline targets MSVC 4.0 (`CL` 10.00.5270 at
  `C:\MSDEV`). Modern MSVC produces non-matching bytes for most functions —
  only use it for the host-side tools.
- **`/O1` for readable C++, `/Od` for `_exact/generated/` only.** The build
  script enforces this; don't regress it. /O1 enables the short-jump peephole
  encoding the original VC4 release used.
- **Globals must be defined exactly once across all TUs.** Use
  `extern "C" <type> NAME = 0;` (definition) in one file; `extern "C" <type> NAME;`
  (declaration) in others. Linker errors LNK2001 (unresolved) and LNK2005
  (duplicate) are how this surfaces.
- **`__declspec(naked)` + `__asm` functions are forced bytes.** Optimization
  doesn't affect them. They live in `_exact/<sub>/exact_promotions.cpp`
  alongside their readable VC4-friendly siblings; both compile at `/O1` per
  the script.
- **`_notes.cpp` files are NOT compiled by the matching pipeline.** They're
  documentation. The build script excludes them via `-notlike '*_notes.cpp'`.
- **Don't put readable code in `_exact/`.** That's the point of the split.
  Promote out of `_exact/` once a readable rewrite byte-matches.

## Where to look

- Per-subsystem layout reasoning: [src/otwin/README.md](../src/otwin/README.md)
- `_exact/` policy: [src/otwin/_exact/README.md](../src/otwin/_exact/README.md)
- Resource extraction: [resources/otwin32/README.md](../resources/otwin32/README.md)
- Original phased plan: [reverse-engineering-plan.md](reverse-engineering-plan.md)
- Inventory of binaries + resources: [binary-inventory.md](binary-inventory.md)
- Promotion backlog: [exact-to-semantic-backlog.md](exact-to-semantic-backlog.md)
- Small-functions narrative: [small-functions-pass.md](small-functions-pass.md)
- Match manifest: [tools/otmatch/functions.vc40-real-cpp.csv](../tools/otmatch/functions.vc40-real-cpp.csv)
- Build pipeline: [tools/otmatch/build-match-candidates.ps1](../tools/otmatch/build-match-candidates.ps1)
