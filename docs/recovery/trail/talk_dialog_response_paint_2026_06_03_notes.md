# Talk Dialog Response Paint / String Builder WIP, 2026-06-03

Target:

- Manifest row: `FUN_0041f8f0_0001f8f0`
- Original RVA/size: `0x0001f8f0`, `0x000000c6`
- Exact scaffold symbol: `_FUN_0041f8f0_0001f8f0_Exact_RealCpp`
- Current manifest WIP symbol: `_OtTalkDialogResponsePaint_0001f8f0_Wip`
- Closed candidate symbol: `_OtTalkDialogResponsePaint_0001f8f0_TrailWip`

The legacy WIP name says "Paint", but the bytes are a talk-dialog response
message builder. The original copies the fixed string at `0x00439fb0` into a
100-byte local buffer, appends `LoadStringA(g_appInstance, response_id + 0x1f4,
cursor, remaining)`, calls the single-argument string-length/function-pointer
slot at `0x0043d558`, appends the fixed suffix at `0x0043919c`, and dispatches
the final text through `OtRunSharedMessageDialog` with caption `0x00439f98`.

The closing source shape in
`src/otwin/_recovery/trail/talk_dialog_response_paint_20260603_wip.cpp` uses:

- `char text[100]`
- VC4 intrinsic `strcpy`, `strlen`, and `strcat` expansions
- parameter order `(response_id, parent_window)`
- a hoisted suffix pointer so VC4 keeps it in `EDI` across `LoadStringA`
- a `__stdcall` function-pointer call for the observed `call dword ptr [...]`
  with no caller cleanup

Verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: all source files compiled through this WIP, then the full link failed
with `Program 'link.exe' failed to run: The filename or extension is too long`.
The current tree has many unrelated untracked/dirty WIP files, so the ordinary
link command line is too long. I did not edit the build script.

Focused compile:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Foartifacts\otmatch\vc40\src_otwin__recovery_trail_talk_dialog_response_paint_20260603_wip.obj src\otwin\_recovery\trail\talk_dialog_response_paint_20260603_wip.cpp
```

Result: object disassembly matches the original instruction shape exactly, with
only relocation operands zero in the object.

Response-file link for verification:

```powershell
C:\msdev\bin\link.exe @C:\otwiptalk\talk.rsp
```

Result: linked `C:\otwiptalk\talk.dll` and `C:\otwiptalk\talk.map`.

Raw byte diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001f8f0 -Size 0x000000c6 -CandidatePath C:\otwiptalk\talk.dll -CandidateMapPath C:\otwiptalk\talk.map -CandidateSymbol _OtTalkDialogResponsePaint_0001f8f0_TrailWip -DumpHex
```

Result: `27 / 198` raw residual. Diff offsets:
`0x0d-0x10`, `0x61-0x64`, `0x67-0x6a`, `0x6f-0x72`,
`0x76-0x79`, `0xa8-0xab`, `0xb9-0xbb`.

Legal mask ranges:

- `13-16`: prefix string operand, original `0x00439fb0`
- `97-100`: resource module/global operand, original `0x004390a8`
- `103-106`: suffix string operand, original `0x0043919c`
- `111-114`: `LoadStringA` IAT operand
- `118-121`: single-argument string-length/function-pointer operand
- `168-171`: shared-message caption string operand, original `0x00439f98`
- `185-188`: direct call displacement to `OtRunSharedMessageDialog_00401e70_RealCpp`

One-row masked manifest verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath C:\otwiptalk\talk-one-row.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath C:\otwiptalk\talk.dll -CandidateMapPath C:\otwiptalk\talk.map -CandidateLcmtPath C:\otwiptalk\talk.dll -CandidateLcmtMapPath C:\otwiptalk\talk.map -CandidateDllcrtPath C:\otwiptalk\talk.dll -CandidateDllcrtMapPath C:\otwiptalk\talk.map -SummaryOnly
```

Result: `All function ranges matched: 1/1`.

No manifest or product-tree promotion was performed because this task only
owned the isolated WIP source and this notes file.
