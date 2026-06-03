# OtProcessRiverCrossingChoice 0x0040ec30 Notes

## Dossier

- Manifest row: `OtProcessRiverCrossingChoice_0000ec30`, `Oregon32.exe`, VA/RVA `0x0040ec30` / `0x0000ec30`, size `0x000003b1` / 945 bytes.
- Current accepted candidate: `_OtProcessRiverCrossingChoice_0000ec30_Wip`.
- Current row note: WIP semantic conversion replacing the `_emit` scaffold, measured `903/945` residual on 2026-05-21 in `scaffold_drain_to_100`.
- Current WIP location: `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`, a placeholder that dispatches only small numeric choices and does not model the original `100..104` route-choice IDs.
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, symbol `OtProcessRiverCrossingChoice_0000ec30_Exact_RealCpp`, `ret 8`.
- Ghidra source: `tools/ghidra/otwin32/output/fortysecond_graphics_decompile.c`, lines around the requested `0x40ec30` function.

## Recovered Behavior

- Stores selected choice in `g_riverCrossingChoice` / original `DAT_0043b5ac`.
- Sets original `DAT_0043b5a8` to `1` at entry and to `5` after successful guide payment.
- Clears `g_riverCrossingDialogResult` / original `DAT_0043b5b0`.
- Loads the selected crossing caption from `choice + 0x385` into a 60-byte local.
- Returns `0` immediately when route descriptor `+2` is not river-stop kind `1`.
- Dispatch choices:
  - `100`: ford, returns `0`.
  - `101`: float/caulk, succeeds only when computed risk is greater than `14`; otherwise shows message `0x40a` and returns `0xffff`.
  - `102`: ferry, requires risk at least `25`, rolls `1..6` delay days, prompts with `0x419`, charges 500 cash cents if not canceled, otherwise warns `0x41a`.
  - `103`: guide, rolls `2..3` clothing cost, formats the cost text through the shared `%d %s` format, prompts with `0x428`, subtracts clothing, then maps to ford or float via messages `0x42a` / `0x42b`.
  - `104`: wait, shows `0x430` and returns `1`.

Risk expression from Ghidra:

```cpp
static_cast<short>(
    static_cast<short>((g_journeyState->river_condition * 2) / 10) +
    DAT_0043a094->river_difficulty * 10)
```

## WIP Artifact

- Added isolated source: `src/otwin/_recovery/river/process_river_crossing_choice_20260603_wip.cpp`.
- Candidate symbol: `_OtProcessRiverCrossingChoice_0000ec30_20260603_Wip@8`.
- Manual compile command:

```powershell
C:\msdev\bin\cl.exe /nologo /c /O1 /Foartifacts\otmatch\vc40\process_river_crossing_choice_20260603_wip.obj src\otwin\_recovery\river\process_river_crossing_choice_20260603_wip.cpp
```

- Manual compile result: success.
- Object text section: `0x3e8` bytes, 44 relocations. Original function is `0x3b1`, so this WIP is not byte-closed.
- Object-level disassembly preserves the useful opening shape: `mov ax,[esp+8]`, `sub esp,16c`, stores selected choice, pushes `esi/edi`, loads caption with `LoadStringA`, checks route kind at `DAT_0043a094 + 2`, uses jump-table dispatch, and emits `ret 8` epilogues.

## Verification

- Baseline/shared build command was run before and after adding the WIP TU:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1
```

- Both attempts failed outside this row at link time:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

- The full manifest command cannot run because the failed build leaves no base `artifacts\otmatch\vc40\otwin-match-candidates.dll`:

```text
Resolve-Path : Cannot find path '...\artifacts\otmatch\vc40\otwin-match-candidates.dll' because it does not exist.
```

## Residual / Blockers

- No legal masks proposed. The row is not byte-closed and no linked one-symbol diff is available.
- Best measured residual for this pass is structural rather than byte-counted: object `.text` is `0x3e8`, 55 bytes larger than the original `0x3b1`.
- The shared build/link failure blocks `diff-symbol-bytes.ps1` and full-manifest verification for this row.
- `0041ac80` is semantically a formatter returning the text object pointer in Ghidra, while the repo's named `OtSetTrailEventTextDependency_RealCpp` method is currently declared `void`; the WIP helper returns the object pointer after the call, which is readable but not yet call-schedule exact.
- `DAT_0043b5a8` still lacks a repo-wide semantic symbol. This pass used local WIP data symbol `g_riverCrossingPromptMode_0000ec30` only to keep the source readable.
- Next byte-shaping likely needs reducing repeated formatter/message-dialog helper expansion, matching the original case ordering and shared epilogues, and comparing a linked candidate once the base build produces `otwin-match-candidates.dll` again.
