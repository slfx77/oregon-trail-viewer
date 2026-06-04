# FUN_0040ad80_0000ad80 guidebook resource text follow-up

Target: `FUN_0040ad80_0000ad80`, Oregon32.exe RVA `0x0000ad80`,
size `0x000000c4`.

Current manifest symbol: `_OtBitmapDescriptorRead_0000ad80_Wip`.

## Baseline

The provided verified artifact remains the authoritative baseline for this
turn:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath a\overlay-promote1\otwin-match-candidates.dll `
  -CandidateMapPath a\overlay-promote1\otwin-match-candidates.map `
  -CandidateLcmtPath a\overlay-promote1\otwin-match-candidates-lcmt.dll `
  -CandidateLcmtMapPath a\overlay-promote1\otwin-match-candidates-lcmt.map `
  -CandidateDllcrtPath a\overlay-promote1\otwin-match-candidates-dllcrt.dll `
  -CandidateDllcrtMapPath a\overlay-promote1\otwin-match-candidates-dllcrt.map `
  -SummaryOnly -AllowMismatches
```

Result: `match: 698`, `mismatch: 158`.

## Classification

`_OtGuidebookDialogResourceText_0040ad80_Hybrid` is a mask-only-valid oracle.
Against `a\overlay-promote1`, it scores `48 / 196`, and
`diff-symbol-disasm.ps1` shows identical opcode order and register schedule.
Every differing byte is a 4-byte data/import operand:

| Hex offsets | Decimal mask range | Operand |
| --- | --- | --- |
| `0x04-0x07` | `4-7` | guidebook page/resource base global load |
| `0x14-0x17` | `20-23` | app instance global load |
| `0x1c-0x1f` | `28-31` | `FindResourceA` pointer/IAT operand |
| `0x24-0x27` | `36-39` | `LoadResource` pointer/IAT operand |
| `0x3a-0x3d` | `58-61` | `"Guide book: "` prefix address |
| `0x6f-0x72` | `111-114` | guidebook page/resource base reload |
| `0x75-0x78` | `117-120` | app instance reload |
| `0x89-0x8c` | `137-140` | `LoadStringA` pointer/IAT operand |
| `0x98-0x9b` | `152-155` | `SetWindowTextA` pointer/IAT operand |
| `0xa2-0xa5` | `162-165` | `LockResource` pointer/IAT operand |
| `0xaf-0xb2` | `175-178` | `GetDlgItem` pointer/IAT operand |
| `0xb9-0xbc` | `185-188` | `FreeResource` pointer/IAT operand |

Mask string:

```text
4-7 20-23 28-31 36-39 58-61 111-114 117-120 137-140 152-155 162-165 175-178 185-188
```

The readable C++ candidates are not mask-only. Best source candidates score
`70 / 196`, and the non-mask residual is real instruction-shape drift:

- Initial `FindResourceA` setup: original emits `push 0Ah` before
  `mov esi, [g_appInstance]`; VC4 emits the `esi` load before `push 0Ah`.
- `LoadStringA` setup: original reloads the page base into `eax` and app
  instance into `esi` before `not ecx`, then pushes suffix/id/module. VC4 source
  variants complete `not ecx` and use `ecx` for the module argument, shifting the
  argument schedule.

Those opcode/order differences cannot be masked.

## 2026-06-03 source probes

I added focused source-only probes in
`src/otwin/_recovery/app/guidebook_resource_text_wip.cpp`:

- `OtShowGuidebookResourceTextAlt4_0000ad80_Wip`: explicit app-instance reload
  before `LoadStringA`.
- `OtShowGuidebookResourceTextAlt5_0000ad80_Wip`: `register` app-instance
  variant.
- `OtShowGuidebookResourceTextAlt6_0000ad80_Wip`: volatile app-instance reload
  variant.
- `OtShowGuidebookResourceTextAlt7_0000ad80_Wip`: explicit resource-base local
  and reload variant.

The normal repo path hit the known VC4 `link.exe` command-length failure in the
current dirty shared worktree, so I built through a temporary `P:` repo alias:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\ad80-20260603-probe1 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Focused diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0000ad80 -Size 0x000000c4 `
  -CandidatePath a\ad80-20260603-probe1\otwin-match-candidates.dll `
  -CandidateMapPath a\ad80-20260603-probe1\otwin-match-candidates.map `
  -CandidateSymbol <symbol>
```

Results in `a\ad80-20260603-probe1`:

| Symbol | Raw residual |
| --- | ---: |
| `_OtGuidebookDialogResourceText_0040ad80_Hybrid` | `48 / 196` |
| `_OtShowGuidebookResourceText_0000ad80_Wip` | `70 / 196` |
| `_OtShowGuidebookResourceTextAlt4_0000ad80_Wip` | `70 / 196` |
| `_OtShowGuidebookResourceTextAlt5_0000ad80_Wip` | `70 / 196` |
| `_OtShowGuidebookResourceTextAlt6_0000ad80_Wip` | `70 / 196` |
| `_OtShowGuidebookResourceTextAlt7_0000ad80_Wip` | `123 / 196` |
| `_OtShowGuidebookResourceTextAlt3_0000ad80_Wip` | `126 / 196` |
| `_OtShowGuidebookResourceTextAlt2_0000ad80_Wip` | `181 / 196` |

Alt4, Alt5, and Alt6 reproduce the same diff offsets as the existing
`70 / 196` source candidate. Alt7 shifts more of the tail and is worse.

The fresh dirty-tree artifact was not a promotion baseline because the newly
added Alt4-Alt7 probes were initially active in the default WIP TU; its full
manifest summary was `match: 445`, `mismatch: 411`. Those probes are now guarded
behind default-disabled
`OTWIN_ENABLE_GUIDEBOOK_RESOURCE_TEXT_AD80_20260603_PROBES`, and the default
tree was reverified at `match: 698`, `mismatch: 158` with
`a\current158b`.

## Status

The low `48 / 196` residual is legal-mask-only for the hybrid oracle, but no
readable no-ASM source candidate is byte-closed or mask-only-valid. Promotion
would require either accepting the hybrid-with-mask form as a recovery oracle or
finding a new VC4 source lever that can reproduce the two argument-setup
schedules above.
