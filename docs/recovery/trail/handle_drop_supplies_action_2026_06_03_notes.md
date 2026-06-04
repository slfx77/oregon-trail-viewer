# OtHandleDropSuppliesAction_0002b0b0 WIP Notes

## Target

- Function: `OtHandleDropSuppliesAction_0002b0b0`
- Original: `Oregon32.exe` VA `0x0042b0b0`, RVA `0x0002b0b0`, size `0x2b6`
- Current manifest symbol:
  `?OtHandleDropSuppliesAction_20260603@TrailDialogState_0042b0b0_20260603@@QAEXPAX@Z`
- Primary decompile: `tools/ghidra/otwin32/output/fortysecond_graphics_decompile.c`
- WIP source: `src/otwin/_recovery/trail/handle_drop_supplies_action_20260603_wip.cpp`

## Recovery Notes

- The default-disabled TU uses `OTWIN_ENABLE_HANDLE_DROP_SUPPLIES_ACTION_20260603_WIP`.
- The best measured source shape passes a packed two-short dialog result object to `OtRunModalDialogAndRefreshParent_RealCpp`.
- 2026-06-04 follow-up: adding `strlen` to the VC4 intrinsic pragma made the
  truncation and bounded-append length scans inline as `repne scas`, matching
  the original instruction shape.
- Relevant trail dialog offsets follow the neighboring action notes: post-action object at `+0x788`, diary at `+0xa0c`, pending post-action gate at `+0xa1c`.
- `JourneyState +0x5a` is the route-stop flag checked by the shared final post-action gate.
- Original string literals recovered for the diary path: `"I decided to drop "`, `"We decided to drop "`, `" "`, `"."`, `"pound of food"`, `"set of clothes"`, and `"box of bullets (20/box)"`.

## Verification

- Long output path baseline `artifacts\otmatch\vc40-drop-supplies-baseline-20260603` compiled but failed link with `LINK : fatal error LNK1141: failure during build of exports file`.
- Short-path baseline `artifacts\otmatch\dsbase` built successfully; full manifest summary with `-AllowMismatches`: `match: 683`, `mismatch: 173`.
- Default-disabled build `artifacts\otmatch\dsdis0` built successfully; full manifest summary remained `match: 683`, `mismatch: 173`.
- Enabled first candidate `artifacts\otmatch\ds1` built successfully; candidate symbol `?OtHandleDropSuppliesAction_20260603@TrailDialogState_0042b0b0_20260603@@QAEXPAX@Z`, candidate RVA `0x0005a650`, raw residual `659/694`.
- Enabled struct-result candidate `artifacts\otmatch\ds2` built successfully; same candidate symbol and RVA, raw residual `615/694`. This was the best measured candidate.
- Enabled alias-form candidate `artifacts\otmatch\ds3` built successfully; same candidate symbol and RVA, raw residual `656/694`. It regressed, and the WIP source was restored to the measured `ds2` shape after the stop request.
- 2026-06-04 fresh enabled baseline `artifacts\otmatch\ds0404_base`
  reproduced the prior best: candidate symbol
  `?OtHandleDropSuppliesAction_20260603@TrailDialogState_0042b0b0_20260603@@QAEXPAX@Z`,
  candidate RVA `0x0005b0e0`, raw residual `615/694`.
- 2026-06-04 `strlen` intrinsic probe `artifacts\otmatch\ds0404_p1_strlen`
  built successfully; same candidate symbol and RVA, raw residual `85/694`.
  Paired disassembly shows instruction-for-instruction alignment with the
  original; remaining bytes are relocation, IAT, direct-call, or string/global
  address operands.
- One-row scratch manifest
  `a\drop_supplies_20260604_worker\p1-mask-manifest.csv` with the legal mask
  below passed:
  `All function ranges matched: 1/1`.

## Mask Assessment

The 2026-06-04 `strlen` intrinsic candidate is mask-valid. No non-maskable
opcode/register/schedule differences remain in the paired disassembly.

Exact candidate symbol:

```text
?OtHandleDropSuppliesAction_20260603@TrailDialogState_0042b0b0_20260603@@QAEXPAX@Z
```

Raw diff offsets from `p1-bytes.txt` are all covered by operand masks. Legal
decimal manifest mask ranges:

```text
45-48 50-53 57-60 95-98 119-122 130-133 137-140 188-191
245-248 302-305 321-324 331-334 359-362 407-410 455-458
547-550 554-557 618-621 626-629 632-635 650-653 658-661
677-680
```

Equivalent hex operand ranges:

```text
0x2d-0x30 0x32-0x35 0x39-0x3c 0x5f-0x62 0x77-0x7a
0x82-0x85 0x89-0x8c 0xbc-0xbf 0xf5-0xf8 0x12e-0x131
0x141-0x144 0x14b-0x14e 0x167-0x16a 0x197-0x19a
0x1c7-0x1ca 0x223-0x226 0x22a-0x22d 0x26a-0x26d
0x272-0x275 0x278-0x27b 0x28a-0x28d 0x292-0x295
0x2a5-0x2a8
```

Mask audit:

```text
Unmasked diff offsets: <none>
Mask-only matching bytes inside full operands: 60, 191, 334, 557, 628, 629, 633
Raw diff count: 85
Mask byte count: 92
```

The masks cover only: resource/journey/audio/post-action globals; diary, status
refresh, modal wrapper, party-count, `_itoa`, `_strlwr`, `strncat`, and
post-action direct-call displacements; `LoadStringA` IAT operand; dialog-proc
and recovered string/global address operands.

Commands/artifacts from the 2026-06-04 pass:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\ds0404_base -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_HANDLE_DROP_SUPPLIES_ACTION_20260603_WIP=1

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0002b0b0 -Size 0x000002b6 -CandidatePath artifacts\otmatch\ds0404_base\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\ds0404_base\otwin-match-candidates.map -CandidateSymbol "?OtHandleDropSuppliesAction_20260603@TrailDialogState_0042b0b0_20260603@@QAEXPAX@Z" -DumpHex

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\ds0404_p1_strlen -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_HANDLE_DROP_SUPPLIES_ACTION_20260603_WIP=1

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0002b0b0 -Size 0x000002b6 -CandidatePath artifacts\otmatch\ds0404_p1_strlen\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\ds0404_p1_strlen\otwin-match-candidates.map -CandidateSymbol "?OtHandleDropSuppliesAction_20260603@TrailDialogState_0042b0b0_20260603@@QAEXPAX@Z" -DumpHex

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0002b0b0 -Size 0x000002b6 -CandidatePath artifacts\otmatch\ds0404_p1_strlen\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\ds0404_p1_strlen\otwin-match-candidates.map -CandidateSymbol "?OtHandleDropSuppliesAction_20260603@TrailDialogState_0042b0b0_20260603@@QAEXPAX@Z"

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath a\drop_supplies_20260604_worker\p1-mask-manifest.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath artifacts\otmatch\ds0404_p1_strlen\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\ds0404_p1_strlen\otwin-match-candidates.map -SummaryOnly
```

Scratch outputs: `a\drop_supplies_20260604_worker\base-build.log`,
`base-bytes.txt`, `base-disasm.txt`, `p1-build.log`, `p1-bytes.txt`,
`p1-disasm.txt`, and `p1-mask-match.txt`.

## Product Promotion

Main-agent promotion on 2026-06-04 moved the mask-valid source shape into
`src/otwin/trail/handle_drop_supplies_action_20260604.cpp` and redirected the
manifest row to the product-tree symbol above.

Verification:

- Full product build artifact: `a\drop_promote_probe1`.
- Product symbol raw diff: `85/694`, with only the legal operand ranges listed
  above.
- Full manifest summary after reanchoring `write_char` and
  `OtMfcSehUnwindFunclet_00422080`: `704/856`, leaving `152` deliberate WIP
  rows.
