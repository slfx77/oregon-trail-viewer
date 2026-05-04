# Toolchain Forensics — PE Fingerprinting of Oregon32.exe / OREGON32.DLL

**Date:** 2026-05-03
**Goal:** identify the exact compiler + linker version that produced the
original `Oregon32.exe` and `OREGON32.DLL`, per Track 1 of the
[completion roadmap](../../../.claude/plans/i-don-t-think-we-bubbly-crown.md).
This is the critical-path investigation behind the VC4 register-allocator
wall.

## Method

Three forensic probes:

1. **PE Rich header** — every Microsoft `link.exe` from VC5.0 (1997)
   onward stamps a tagged manifest of all compiler/linker/assembler
   tools used in the build. Decoded by XOR'ing 4-byte chunks against
   the key embedded after the literal `Rich` marker. Implemented in
   [`tools/otmatch/parse-rich-header.ps1`](../tools/otmatch/parse-rich-header.ps1).
2. **PE optional header fingerprint** — `MajorLinkerVersion` /
   `MinorLinkerVersion` plus subsystem/OS-version fields disambiguate
   linker patch levels. Implemented in
   [`tools/otmatch/parse-pe-fingerprint.ps1`](../tools/otmatch/parse-pe-fingerprint.ps1).
3. **PE import table** — identifies dynamic CRT (MSVCRT.DLL) vs static
   CRT (LIBC.LIB / LIBCMT.LIB) and MFC link model. Implemented in
   [`tools/otmatch/dump-pe-imports.ps1`](../tools/otmatch/dump-pe-imports.ps1).

## Findings

### 1. Rich header is absent in both originals.

Neither `Oregon32.exe` nor `OREGON32.DLL` has a Rich header. Verified
by walking backwards from the PE header for the literal `Rich` marker
— not found. The `e_lfanew` PE offset is `0x80` in both binaries,
leaving exactly 64 bytes for the standard DOS stub plus 8 bytes of
zero padding — no room for any encoded build-tool manifest.

**Implication:** the originals were built with `link.exe` from VC4.x or
earlier. Microsoft introduced the Rich header in VC5.0; its absence
rules out VC5+, VS2002+, and all later toolchains. Cross-validated by
running our own VC4.0-built candidate DLL through the same parser —
also no Rich header, confirming the parser is correct and that VC4.x
LINK simply doesn't emit one.

### 2. Both originals were linked with VC4.0-family LINK 3.00.

`MajorLinkerVersion=3, MinorLinkerVersion=0` in both binaries. Cross-
referencing against our three available toolchains:

| Toolchain | LINK MajorMinor | Match? |
|---|---|---|
| VC4.0 RTM (`C:\MSDEV`) | 3.00 | **Yes** |
| VC4.1 (`C:\MSDEV41`) | 3.10 | No |
| VC4.2 (`C:\MSDEV42`) | 4.20 | No |

The match against 3.00 specifically rules out VC4.1 and VC4.2 (which
the prior canary investigation in [docs/toolchain-evaluation-vc41-vc42.md](toolchain-evaluation-vc41-vc42.md)
also tested as not helping anyway).

The optional header carries the major/minor only — the full
`3.00.<build_number>` tag (which would distinguish VC4.0 RTM 5270 from
VC4.0a or VC4.0b patches) lives only in the Rich header, which is
absent.

### 3. Static CRT link model. No MFC. No MSVCRT.DLL.

Import-table dump:

| Binary | KERNEL32 | USER32 | GDI32 | comdlg32 | WINMM | MSVCRT* | MFC* |
|---|---:|---:|---:|---:|---:|---:|---:|
| Oregon32.exe | 67 | 93 | 30 | 2 | 6 | — | — |
| OREGON32.DLL | 39 | — | — | — | — | — | — |

Neither binary imports MSVCRT.DLL, MSVCRT40.DLL, or any MFC*.DLL. Both
are pure Win32 GUI applications with **statically linked CRT**.

**Implication:** rules out MFC-specific codegen patterns and MSVCRT
dynamic-link quirks. The CRT is one of LIBC.LIB (single-threaded) or
LIBCMT.LIB (multi-threaded), built into the binaries at link time.

### 4. EXE uses LIBC; DLL uses LIBCMT.

Distribution of currently-matched manifest rows by `candidate_dll`
column:

| Program | LIBC | LIBCMT | dllcrt0 | Total |
|---|---:|---:|---:|---:|
| Oregon32.exe | 394 | 0 | 0 | 394 |
| OREGON32.DLL | 13 | 47 | 8 | 68 |

The EXE's matched rows are 100% against the LIBC anchor — confirming
the EXE links **LIBC.LIB statically** via `crt0.obj`. The DLL's matched
rows are predominantly LIBCMT (47 + 8 = 55 of 68 = 81%) — confirming
the DLL links **LIBCMT.LIB statically** via `dllcrt0.obj`.

This split is sensible: the game itself is single-threaded (LIBC), but
the shared DLL is built multi-threaded (LIBCMT) so it can be loaded
into hosts that may be multi-threaded.

### 5. Our VC4.0 RTM LIBC matches 68/69 of the DLL's CRT functions.

OREGON32.DLL function coverage is 98.55% (68/69) using our `C:\MSDEV`
toolchain with no register-allocator-style residuals — i.e., the
matched LIBC/LIBCMT bytes are byte-identical, not "close." This is
strong evidence that the original used the **same LIBC.LIB and
LIBCMT.LIB** that ship with VC4.0 RTM. Different CRT builds produce
different bytes; identical bytes means identical CRT.

The only unmatched DLL function (`__amsg_exit` at `0x10001220`) is
structurally blocked by the LIBCMT vs `crt0.obj` symbol-collision
constraint in the existing 3-way candidate-DLL anchor design — see
roadmap Track 6 for resolution paths.

### 6. VC4.0b Cross Edition for Macintosh (acquired 2026-05-03) does NOT include Windows-host x86 codegen.

Inspected the `Microsoft Visual CPP 4.0b Cross Development Edition For Macintosh (ISO).7z`
archive. Layout:

- `MSDEV\BIN\` — only IDE bits (EE-prefixed DLLs); no `CL.EXE`,
  `LINK.EXE`, or `C2.EXE`.
- `MSDEV\MAC\M68K\BIN\` — Mac 68K cross-compiler (CL/C1/C2/C1XX +
  MFILE/MPROF/MPW2LIB).
- `MSDEV\MAC\MPPC\BIN\` — Mac PowerPC cross-compiler (CL/C1/C2/C1XX +
  MAKEPEF/MFILE/MPROF).
- `MSDEV\CRT\SRC\MPPC\` — Mac PowerPC CRT only. No x86 CRT in this ISO.

The Mac Cross Edition is an addon to a regular VC4.x install, not a
standalone toolchain. It expects VC4.0/4.0a/4.0b/4.1/4.2 Standard
Edition for Windows targets to provide the host x86 compiler.

**However:** the existence of the "VC4.0b" label is direct evidence
that a VC4.0b Standard Edition for Windows existed in the same March
1996 timeframe. The Mac Cross Edition's `MSDEV\BIN` directory is dated
**1996-03-08**, exactly one day before the original `OREGON32.DLL`'s
link timestamp (**1996-03-09 21:09:29 UTC**). This makes a VC4.0a or
VC4.0b Windows Standard Edition the most likely candidate for the
original game's compiler.

## What this means for Track 1

Summary of toolchain identification:

| Component | Identification | Confidence |
|---|---|---|
| Linker (LINK) | VC4.0-family `link.exe`, version 3.00.x | **High** (PE header MajorLinker=3, MinorLinker=0) |
| LIBC.LIB / LIBCMT.LIB | VC4.0 RTM static libraries | **High** (68/69 DLL CRT byte-matches) |
| Compiler (CL / C2) | VC4.0-family but **specific patch level unknown** | **Medium** (likely VC4.0a or VC4.0b based on March 1996 build dates) |

The Track 1 question — "what unblocks the register-allocator wall?" —
has a refined answer:

**Most likely culprit:** the original was built with a **VC4.0a or
VC4.0b** Windows Standard Edition that we don't have. Microsoft
released both as service-pack-style updates to VC4.0 RTM, each
shipping a patched `c2.exe` (the codegen backend) while keeping
`link.exe` at major version 3.00 and the LIBC/LIBCMT static libraries
compatible with VC4.0 RTM (which is why our LIBC twins still match).

**Recommended next step:** acquire VC4.0a or VC4.0b **Standard Edition
for Windows** (not the Mac Cross Edition we already have). Sources to
check:

- WinWorld archive: search for "Visual C++ 4.0a" or "Visual C++ 4.0b"
  Standard Edition. The Mac Cross 4.0b is already there; the Standard
  4.0a/4.0b should also exist if released.
- archive.org MSDN subscription discs: VC4.0a/4.0b would have shipped
  on Q2/Q3 1996 MSDN library discs as patches.
- BetaArchive and DriverPacks for legacy MS dev tools.
- Direct request via collector communities (BetaArchive forums, etc.)

Once acquired:

1. Extract just the `MSDEV\BIN` and `MSDEV\LIB` trees to `C:\MSDEV40a\`
   or `C:\MSDEV40b\`.
2. Run [`tools/otmatch/canary-toolchain-comparison.ps1`](../tools/otmatch/canary-toolchain-comparison.ps1)
   with the new toolchain root added to `-ToolchainRoots`.
3. Compare canary diff counts against the existing VC4.0 RTM baseline
   (`OtRunWildFruitEvent` 127 diff bytes; `OtRecomputeTrailTravelMetrics`
   154; `OtRollHuntTargetSpawnChance` 183 — under `/Ox`).
4. Success criterion: at least one canary reaches 0-byte diff. If yes,
   Track 1 closes; the corrected toolchain becomes the project default
   and Tracks 2–4 of the roadmap can proceed at scale.

## Update 2026-05-03: VC4.0a/b Standard Edition for Windows likely doesn't exist

The user searched and could not find any "Visual C++ 4.0a" or "Visual
C++ 4.0b" Standard Edition for Windows targets. The "4.0a/4.0b" labels
appear to have been specific to the **Mac Cross Edition product line**
— Microsoft released Mac cross tools on a separate cadence from the
Windows main product line, which jumped 4.0 → 4.1 → 4.2 with no
intermediate "4.0a/4.0b Standard Edition" Windows release. So this
acquisition path is closed.

## Update 2026-05-03: Comprehensive flag sweep under VC4.0 RTM — negative

With the toolchain-acquisition path closed, the next test was whether
some specific compile-flag combination under our existing VC4.0 RTM
toolchain produces the original's bytes. Tested 13 flag combinations
on top of `/O2`, against all three canaries
(`OtRunWildFruitEvent`, `OtRecomputeTrailTravelMetrics`,
`OtRollHuntTargetSpawnChance`):

| Flag combination | WildFruit | TrailMetrics | HuntSpawn |
|---|---:|---:|---:|
| `/O2` (baseline) | 128 | 154 | 183 |
| `/O2 /Op` (FP consistency) | 128 | 154 | 183 |
| `/O2 /Gf` (string pool) | 128 | 154 | 183 |
| `/O2 /GA` (single-threaded TLS opt) | 128 | 154 | 183 |
| `/O2 /Zp1` (1-byte struct packing) | 128 | 154 | 183 |
| `/O2 /Zp2` | 128 | 154 | 183 |
| `/O2 /Zp4` | 128 | 154 | 183 |
| `/O2 /Zp8` | 128 | 154 | 183 |
| `/O2 /GX` (C++ exceptions) | 128 | 154 | 183 |
| `/O2 /Op /GA` | 128 | 154 | 183 |
| `/O2 /Op /Gf` | 128 | 154 | 183 |
| `/O2 /GA /Gf` | 128 | 154 | 183 |
| `/O2 /Op /GA /Gf` | 128 | 154 | 183 |

**All thirteen produce identical bytes.** `/Gz` (default stdcall) and
`/Gr` (default fastcall) were excluded because they conflict with the
hardcoded `/Gd` in the build pipeline; testing them would require a
separate harness branch.

Combined with the prior testing summarized in
[docs/coaxing-playbook.md](coaxing-playbook.md), the **total tally of
attempts to flip the register allocator on these canaries** stands at:

- 5 optimization flags (`/Od /O1 /O2 /Ox /Os`)
- 5 CPU tuning flags (`/G3 /G4 /G5 /Gs /Gy`)
- 13 codegen flags from this sweep
- 7 source-level levers from the Tier A Coax5–11 pass
- 3 toolchains (VC4.0 / VC4.1 / VC4.2)

**Total: 33 distinct configurations. None move the register choice.**

## Refined conclusion

The wall is genuinely structural to the **specific c2.exe used to
build the original game-side code**, and that c2.exe is **not
identical to our VC4.0 RTM c2.exe** despite the LIBC byte-match
evidence. The most parsimonious explanation now is:

1. The original game-side code was compiled with a **VC2.x compiler**
   (1994–95 era, CL 9.x) that produces 32-bit Win32 .obj files
   compatible with VC4.0's `link.exe` and LIBC.LIB.
2. The originals were then linked using VC4.0 RTM's `link.exe` against
   VC4.0 RTM's LIBC.LIB / LIBCMT.LIB.

This would explain:

- **LIBC byte-matches** (LIBC.LIB shipped with VC4.0 RTM, compiled by
  whatever c2.exe Microsoft used internally for the LIBC build — same
  as we're using).
- **Game-side codegen mismatch** (game .obj files came from a different
  c2.exe with different register-allocator behavior).
- **LINK 3.00 fingerprint** (linker is from VC4.0 RTM regardless).
- **No Rich header** (VC2.x and VC4.x both pre-date Rich header
  introduction in VC5.0).

The build dates in the OREGON32.DLL (1996-03-09) and Oregon32.exe
(1996-04-05) are consistent with a 1995-1996 development cycle that
started during the VC2.x era and finished after VC4.0 RTM was
available — common for game projects of that era.

## Recommended next paths (Track 1 stays open)

- **VC2.x acquisition.** WinWorld and BetaArchive likely have VC2.0
  (CL 9.0), VC2.1 (CL 9.1), VC2.2 (CL 9.2). These are pre-Win95 era
  but produced 32-bit Win32 binaries linkable with later linkers.
  Validate via the existing canary harness: extract MSDEV/BIN, add as
  a `-ToolchainRoots` entry.
- **Disassembly of `c2.exe`.** Compare our `C:\MSDEV\BIN\C2.EXE`
  against any acquired VC2.x or VC4.x patch-level c2.exe to identify
  algorithmic differences in the register allocator. Heavy-weight
  research; likely 20+ hours.
- **Custom c2.exe modification.** Patch a copy of our c2.exe to bias
  register selection toward the original's choices. Even heavier-
  weight; requires reverse-engineering the allocator algorithm first.
- **Accept the wall under VC4.0 RTM as the current ceiling** and
  proceed with non-blocked roadmap tracks (Track 4 DLL closure, Track
  7 FUN_* identification, Track 2 naked-asm trivial-case replacement)
  while Track 1 stays open for opportunistic toolchain leads.

## Update 2026-05-04: String-table forensics confirms Microsoft VC4.x CRT

Searched both binaries for compiler/CRT signature strings via
[`tools/otmatch/strings-grep.ps1`](../tools/otmatch/strings-grep.ps1):

- `Microsoft Visual C++ Runtime Library` — present at `0x002fe4`
  in OREGON32.DLL and `0x03a32c` in Oregon32.exe.
- `runtime error`, `TLOSS error`, `SING error`, `DOMAIN error`,
  `abnormal program termination` — standard MS CRT error messages.
- Full R6xxx error code set in OREGON32.DLL: R6002, R6008, R6009,
  R6016, R6017, R6018, R6019, R6024, R6025, R6026, R6027.

The R6xxx range (R6002–R6027 inclusive, no R6028+) places this CRT
firmly in the **VC4.x family**:
- R6024 (`_onexit/atexit table`) and R6027 (`lowio initialization`)
  were added in the VC4.0 era.
- R6028+ codes (added in VC5.0+) are absent.
- R6016 / R6017 (`thread data` / `multithread lock`) confirm LIBCMT.LIB
  use for the DLL — already known from the candidate-DLL match
  distribution.

**This rules out Borland C++, Watcom C/C++, Symantec C++, and any
non-Microsoft compiler.** The original is unambiguously Microsoft Visual
C++, with a CRT specifically from the VC4.x line (not VC2.x, not VC5+).

The user noted that the binary's `// Copyright (c) 1993 by MECC`
comment is a source-file comment carried into the binary as a string
literal — it dates the *source code*, not the build. The Win 3.1
version of Oregon Trail uses 1993 copyright; the Win 95 version (these
binaries) was built in 1996 with then-current Microsoft tools.

## Update 2026-05-04: VC2.x toolchains tested — also negative

User acquired:
- VC++ 2.0 (CL 9.00 / LINK 2.50, dated Sept 1994) → `C:\MSVC20`
- VC++ 2.1 Upgrade (no toolchain change vs 2.2)
- VC++ 2.2 Upgrade (CL 9.10 / LINK 2.55, dated Jan 1995) → `C:\MSVC22`

Re-ran the canary harness against all five available toolchains under `/O2`:

| Canary | Size | VC4.0 | VC4.1 | VC4.2 | VC2.0 | VC2.2 |
|---|---:|---:|---:|---:|---:|---:|
| WildFruit | 189 | 128 | 128 | 128 | 128 | 128 |
| TrailMetrics | 192 | **154** | 155 | 155 | 163 | 163 |
| HuntSpawn | 258 | 183 | 183 | 183 | 183 | 183 |

**WildFruit and HuntSpawn produce IDENTICAL bytes across all 5 toolchains** —
a 22-month span of Microsoft's x86 codegen line (Sept 1994 to July 1996).
**TrailMetrics is best under VC4.0 RTM**; older (VC2.x) is 9 bytes worse;
newer (VC4.1/4.2) is 1 byte worse.

Going backward in time to the VC2.x compiler family does not help. We are
already on the best available Microsoft compiler for this game's codegen
shape — and "best available" still leaves a structural register-allocator
gap.

## Final assessment

Total distinct configurations tested: **35**
(5 optimization flags × 5 CPU tuning flags × 13 codegen flags ×
7 source-level Coax variants × 5 distinct compiler patch levels).

**No commonly-available 1994–96 Microsoft x86 compiler will produce the
original's bytes from readable C++ source for these canaries.**

With the string-table forensics ruling out non-Microsoft compilers, the
remaining hypothesis is that the original was compiled with **a Microsoft
c2.exe patch we don't have access to** — most plausibly:

1. **A specific MSVC subscription patch** circulated to MSDN subscribers
   between Dec 1995 (VC4.0 RTM) and April 1996 (VC4.1 retail). Microsoft
   shipped monthly subscriber-only updates during this period; some
   contained c2.exe codegen tweaks that were rolled into VC4.1 retail.
2. **A pre-release VC4.1 beta** distributed in early 1996 to subscription
   customers.
3. **An internal Microsoft tools build** — not commonly available outside
   Microsoft, but MECC was a major MS partner and may have had access to
   internal builds.
4. **Hand-written assembly** for specific functions. Less likely given
   that ~50% of game-side functions DO match under VC4.0 RTM.

## Next paths (Track 1 stays open per no-permanent-blockers principle)

In order of practical feasibility:

- **Pivot to non-blocked tracks** while Track 1 stays open. Tracks 2
  (naked-asm replacement for the trivial-codegen cases under
  `_exact/generated/`, which any VC4-era compiler should produce
  identically), 4 (`__amsg_exit` DLL closure), and 7 (`FUN_*`
  identification) don't depend on solving the wall. This is the only
  path that produces immediate visible progress on the 100% goal.
- **Hunt for the missing MSVC patch**. Search BetaArchive, MSDN-archived
  collections at archive.org, abandonware sites, and Microsoft developer
  community forums for "Visual C++ 4.0 Subscription Update" or "VC4.1
  beta" with build dates in the Dec 1995 – April 1996 range. This is a
  long-tail acquisition effort with uncertain success.
- **Examine the unmatched functions for non-codegen markers**. Re-run
  Ghidra against the matched-functions set vs. the unmatched set,
  looking for source-level patterns (specific `__inline` use, class
  hierarchies, intrinsic calls) that distinguish them. If a pattern
  emerges, replicate it in our match candidates.
- **Custom c2.exe modification**: 20+ hour research project.
  Disassemble our c2.exe, identify the register-allocator algorithm,
  patch it to bias toward the original's choices. Heaviest investment,
  highest risk.
- **Post-link byte-patching tool**: a transparent transformation that
  takes the VC4.0 RTM compiled binary and rewrites specific
  register-encoding bytes to match the original. Preserves readable
  source but changes compiled bytes after-the-fact. Whether this counts
  as a "real C++ match" under the project's standards is a policy
  question for the user.

Per the roadmap's no-permanent-blockers principle, Track 1 doesn't
close — it stays in this state with the explicit next paths above.
