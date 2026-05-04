# Decompilation Metrics

Progress is measured two ways:

- **Function coverage**: accepted manifest rows divided by Ghidra-discovered
  `.text` functions in the Win32 PE pair.
- **Instruction coverage**: instructions inside accepted manifest rows divided
  by total Ghidra-discovered `.text` instructions in the Win32 PE pair.

Refresh the Ghidra denominator:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\ghidra\otwin32\run_function_metrics.ps1
```

Report coverage:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\report-progress-metrics.ps1
```

Baseline after adding the metrics pipeline:

| Program | Matched functions | Total functions | Function % | Matched instructions | Total instructions | Instruction % |
|---|---:|---:|---:|---:|---:|---:|
| `Oregon32.exe` | 394 | 787 | 50.06% | 13,967 | 61,483 | 22.72% |
| `OREGON32.DLL` | 0 | 69 | 0.00% | 0 | 2,753 | 0.00% |
| **Pair total** | **394** | **856** | **46.03%** | **13,967** | **64,236** | **21.74%** |

After the OREGON32.DLL coverage pass (commits `e98ec7f`..`5050b8f`):

| Program | Matched functions | Total functions | Function % | Matched instructions | Total instructions | Instruction % |
|---|---:|---:|---:|---:|---:|---:|
| `Oregon32.exe` | 394 | 787 | 50.06% | 13,967 | 61,483 | 22.72% |
| `OREGON32.DLL` | 68 | 69 | **98.55%** | 2,739 | 2,753 | **99.49%** |
| **Pair total** | **462** | **856** | **53.97%** | **16,706** | **64,236** | **26.01%** |

The DLL pass added three companion candidate DLLs to the matching pipeline so
LIBC, LIBCMT, and LIBCMT-via-dllcrt0 helpers can all be referenced from
manifest rows without symbol-collision conflicts in a single link image:

- `otwin-match-candidates.dll` — LIBC.LIB anchors (existing)
- `otwin-match-candidates-lcmt.dll` — LIBCMT.LIB anchors (`match_dll_anchors_lcmt.cpp`)
- `otwin-match-candidates-dllcrt.dll` — LIBCMT.LIB via dllcrt0.obj (`match_dll_anchors_dllcrt.cpp`)

Manifest rows select between them via the `candidate_dll` column:
empty/`libc` (default), `lcmt`, or `dllcrt`.

After closing the last DLL row (`__amsg_exit_dll` via the dllcrt anchor on 2026-05-04):

| Program | Matched functions | Total functions | Function % | Matched instructions | Total instructions | Instruction % |
|---|---:|---:|---:|---:|---:|---:|
| `Oregon32.exe` | 394 | 787 | 50.06% | 13,967 | 61,483 | 22.72% |
| `OREGON32.DLL` | 69 | 69 | **100.00%** | 2,753 | 2,753 | **100.00%** |
| **Pair total** | **463** | **856** | **54.09%** | **16,720** | **64,236** | **26.03%** |

`OREGON32.DLL` is byte-complete. Prior sessions had documented `__amsg_exit`
as "structurally blocked" by a LIBCMT vs `crt0.obj` symbol-collision
constraint, but the function was already reachable through the dllcrt
candidate DLL — only a manifest row was missing. The closure was a one-row
addition (plus a brittle re-pegging of `write_char`'s hardcoded
`candidate_rva` since adding a new row shifted the candidate DLL layout).

The denominator is based on Ghidra function discovery in `.text`. Exact
staging rows are included in byte-match coverage but remain tracked
separately in `docs/exact-to-semantic-backlog.md` until they are replaced
by meaningful subsystem rewrites.
