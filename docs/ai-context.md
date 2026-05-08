# AI Context

This repository is a benign software preservation and reimplementation project
for the 1990s Win32 game build of Oregon Trail.

The matching work reconstructs readable C++ that can be compiled with the
historical Visual C++ toolchain and locally byte-diffed against the original
game binaries. The purpose is archival compatibility, documentation, and future
modernization of the game code path.

Scope boundaries for AI-assisted work:

- Keep the matching track focused on semantic C++ reconstruction and local
  byte-diff verification against the game executable and DLL.
- Do not add malware, exploit, loader, injector, persistence, credential access,
  evasion, packer, unpacker, or network tooling.
- Do not replace semantic source with inline assembly, naked functions, emitted
  byte arrays, or opaque scaffolds when continuing reconstruction work.
- Treat binary inspection terms in this repo as software archaeology context:
  compiler codegen, relocation slots, imported Win32 GDI calls, disassembly
  comparison, and byte matching.
- Prefer wording such as "semantic C++ reconstruction", "software
  preservation", "local byte-diff verification", and "Win32 GDI game graphics"
  in future handoffs.

When continuing prior work, it is useful to state this context up front before
describing exact compiler/codegen matching tasks.
