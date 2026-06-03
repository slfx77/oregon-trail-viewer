# FUN_00411fd0 / Grave Epitaph INI Cache Refresh Notes

- Target: `FUN_00411fd0_00011fd0`, Oregon32.exe VA `0x00411fd0`, RVA
  `0x00011fd0`, size `0xd3`.
- Current manifest symbol: `_OtEpitaphTextBufferReset_00011fd0_Wip`.
- Exact scaffold symbol: `_FUN_00411fd0_00011fd0_Exact_RealCpp`.
- Candidate symbol:
  `@OtRefreshGraveEpitaphIniCache_00411fd0_20260603@4`.
- Candidate source:
  `src/otwin/_recovery/trail/epitaph_text_buffer_reset_20260603_wip.cpp`,
  default-disabled behind
  `OTWIN_ENABLE_EPITAPH_TEXT_BUFFER_RESET_20260603_WIP`.

## Semantic Role

Ghidra and the neighboring grave/epitaph sources show that this is not a text
buffer reset. It is a `__fastcall` grave-site runtime method that refreshes a
packed grave/epitaph record from `oregon.ini` when the cached route zone differs
from `DAT_0043a094->zone`.

The record layout used by the candidate is:

- `+0x00` cached zone
- `+0x02` `GraveLastLandmark`
- `+0x04` `GraveNextLandmark`
- `+0x06` `GraveMilesToNext`
- `+0x08` grave name buffer, 15 bytes
- `+0x17` epitaph buffer, 45 bytes
- `+0x44` dword cleared after both string loads

## Closure

Byte-closed as an isolated WIP candidate. The focused diff is `68 / 211` raw
bytes, and every residual byte is a relocated global/string/IAT operand. No
instruction-shape, register-allocation, branch, or stack-layout bytes remain.

Manifest mask ranges that would close the row:

`4-7 37-40 44-47 57-60 63-66 71-74 88-91 96-99 113-116 121-124 137-140 148-151 156-159 161-164 170-173 186-189 191-194`

Hex offset equivalents:

`0x04-0x07 0x25-0x28 0x2c-0x2f 0x39-0x3c 0x3f-0x42 0x47-0x4a 0x58-0x5b 0x60-0x63 0x71-0x74 0x79-0x7c 0x89-0x8c 0x94-0x97 0x9c-0x9f 0xa1-0xa4 0xaa-0xad 0xba-0xbd 0xbf-0xc2`

Mask meaning:

- `4-7`: `DAT_0043a094`
- `37-40`: `"Zone %d"` format string
- `44-47`: `wsprintfA` IAT operand
- `57-60`, `88-91`, `113-116`, `137-140`, `170-173`: `PTR_s_oregon_ini_004390dc`
- `63-66`: `GetPrivateProfileIntA` IAT operand
- `71-74`, `96-99`, `121-124`: grave integer key strings
- `148-151`: `GetPrivateProfileStringA` IAT operand
- `156-159`, `186-189`: empty-string default
- `161-164`, `191-194`: grave name and epitaph key strings

## Verification

Baseline/current-manifest row before this attempt:

- `_OtEpitaphTextBufferReset_00011fd0_Wip` against `artifacts\prdef`:
  `209 / 211` raw bytes.
- Prior 2026-05-25 semantic body
  `@OtRefreshGraveEpitaphIniCache_00411fd0_20260525@4` against
  `artifacts\prdef`: `111 / 211` raw bytes. The first hard drift was the early
  `GetPrivateProfileIntA` import-cache load before `wsprintfA`.

Build and focused verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\epitaph2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_EPITAPH_TEXT_BUFFER_RESET_20260603_WIP=1

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00011fd0 -Size 0x000000d3 `
  -CandidatePath a\epitaph2\otwin-match-candidates.dll `
  -CandidateMapPath a\epitaph2\otwin-match-candidates.map `
  -CandidateSymbol "@OtRefreshGraveEpitaphIniCache_00411fd0_20260603@4" `
  -DumpHex
```

Result: build succeeded; focused byte diff reported `68 / 211`, with only the
mask ranges listed above.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00011fd0 -Size 0x000000d3 `
  -CandidatePath a\epitaph2\otwin-match-candidates.dll `
  -CandidateMapPath a\epitaph2\otwin-match-candidates.map `
  -CandidateSymbol "@OtRefreshGraveEpitaphIniCache_00411fd0_20260603@4"
```

Result: candidate object disassembly matches the original instruction sequence;
all displayed `00000000` operand placeholders correspond to the legal
relocated operands listed above.

Disabled-file compile check:

```powershell
C:\msdev\bin\cl.exe /nologo /c /TP /Gd /Zl /O1 `
  /Foa\epitaph_filecheck\epitaph_text_buffer_reset_20260603_wip.obj `
  src\otwin\_recovery\trail\epitaph_text_buffer_reset_20260603_wip.cpp
```

Result: compiled successfully with VC4 warning `D4002` for `/TP`.

Full/default verification caveat:

- A default unflagged `build-match-candidates.ps1` attempt to
  `a\epitaph_default` failed at link time with `LNK1141` after unrelated shared
  WIP files appeared in the dirty tree. I did not inspect or edit those files.
- A manifest summary against the successful flagged artifact still uses the
  current manifest symbol, not this candidate. In the shared dirty tree it
  reported `445 match / 411 mismatch`, dominated by unrelated layout-sensitive
  rows and existing WIP rows. It is not evidence against this function's focused
  byte closure.

No manifest, backlog, generated scaffold, product-tree, or shared recovery file
was edited in this attempt.
