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

The denominator is based on Ghidra function discovery in `.text`. The accepted
manifest currently targets `Oregon32.exe`; DLL rows can be added once matching
work starts against `OREGON32.DLL`. Exact staging rows are included in byte-match
coverage but remain tracked separately in `docs/exact-to-semantic-backlog.md`
until they are replaced by meaningful subsystem rewrites.
