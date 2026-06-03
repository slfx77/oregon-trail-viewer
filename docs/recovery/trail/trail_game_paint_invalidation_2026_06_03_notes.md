# Trail Game Paint Invalidation 0x2ff00 Notes - 2026-06-03

## Target

- Manifest row: `FUN_0042ff00_0002ff00`
- Binary/RVA/size: `Oregon32.exe` / `0x0002ff00` / `0x100`
- Current manifest candidate: `_OtTrailGamePaintInvalidation_0002ff00_Wip`
- Current manifest note: drain-to-0 WIP, previously measured as near-total residual.
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, symbol `FUN_0042ff00_0002ff00_Exact_RealCpp`.

## Dossier

Ghidra source: `tools/ghidra/otwin32/output/wip_cluster_decompile.c`.

Ghidra signature:

```c
void __fastcall FUN_0042ff00(int *param_1)
```

The current semantic name is misleading. This routine is not a paint invalidation helper. It saves the trail game leaderboard to `oregon.ini`:

- Treats `param_1` as a score-list object with `count` at offset `0` and `0x1f`-byte entries beginning at offset `4`.
- Initializes stack strings for section `"List of Legends"`, key prefix `"legend"`, scratch text `"name score"`, and key `"number"`.
- Writes `number=<count>` with `WritePrivateProfileStringA`.
- For each score entry, formats key `legend<index>`, clears a 30-byte scratch buffer, copies 20 bytes of name with `strncpy`, appends 10 bytes of score with `strncat`, and writes the combined entry to the same INI section.

Relevant original calls/data:

- `_itoa` direct call at original `0x00435fa0`.
- `strncpy` direct call at original `0x00430c50`.
- `strncat` direct call at original `0x00431070`.
- `WritePrivateProfileStringA` through IAT operand at original `0x0043d474`.
- INI path pointer loaded from original data `0x004390dc`.

Nearby source patterns:

- `src/otwin/_recovery/trail/trail_game_command_timer_cluster_wip.cpp` already contains `TrailGameScoreList_0042fc30::SaveScoreListTrailMicro1/2`.
- `SaveScoreListTrailMicro2` has the same setup-copy shape but keeps the loop index in `esi` and the entry pointer in `ebp`, opposite the original.

## Verification

Initial root build from `c:\Users\mmc99\source\repos\OTWINRe` failed at `link.exe` with `The filename or extension is too long` because the checkout contains many active WIP TUs. Re-running from the existing short drive alias `O:\` succeeded:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1
```

Baseline full manifest summary before this lane's WIP TU was added:

```text
Function match failures: 169/856
```

Final full manifest summary after this lane's WIP TU was added:

```text
Function match failures: 168/856
```

The final failure list still includes `FUN_0042ff00_0002ff00`; the count movement is from unrelated shared-checkout work, not this row closing.

Current manifest WIP residual:

```text
_OtTrailGamePaintInvalidation_0002ff00_Wip: 250 / 256
```

Existing cluster residuals:

```text
?SaveScoreListTrailMicro1@TrailGameScoreList_0042fc30@@QAEXXZ: 246 / 256
?SaveScoreListTrailMicro2@TrailGameScoreList_0042fc30@@QAEXXZ: 161 / 256
```

Isolated WIP added:

```text
src/otwin/_recovery/trail/trail_game_paint_invalidation_20260603_wip.cpp
artifacts/otmatch/vc40
```

Symbols tested:

```text
?SaveLeaderboardProfileBaseline@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 136 / 256
?SaveLeaderboardProfilePreZeroIndex@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 108 / 256
?SaveLeaderboardProfilePreZeroNextIndex@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 108 / 256
?SaveLeaderboardProfileLateRegisterIndex@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 108 / 256
?SaveLeaderboardProfilePlainEntryPointer@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 108 / 256
?SaveLeaderboardProfileScopedRegisterIndex@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 108 / 256
?SaveLeaderboardProfilePreZeroPostIncrement@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 174 / 256
?SaveLeaderboardProfileLateRegisterPostIncrement@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 174 / 256
?SaveLeaderboardProfileScopedRegisterPostIncrement@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 174 / 256
?SaveLeaderboardProfilePostIncrement@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 253 / 256
?SaveLeaderboardProfileRegisterOrder@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 253 / 256
```

Best residual:

```text
?SaveLeaderboardProfilePreZeroIndex@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ: 108 / 256
```

## Residual

Not byte-closed.

The setup-copy block can be made structurally close: stack size, saved registers, local layout, section/key/scratch copies, and the first `_itoa` argument setup match except for relocatable data operands and direct-call displacement bytes.

The blocker is real code shape, not maskable:

- Best candidates keep the loop index in `esi` and the entry pointer in `ebp`; original uses `ebp` for the index and `esi` for the entry pointer.
- Variants that make `ebp` the index disrupt the early section/key/scratch initialization schedule and regress heavily.
- `index = 0` is scheduled before the first `_itoa` call in the best pre-zero forms; original zeroes `ebp` after the first `_itoa` cleanup and before the first `WritePrivateProfileStringA`.
- The loop body consequently differs in the `_itoa` index push, entry pointer push/increment, `strncat` source LEA, and final compare registers.

Legal mask candidates would only be valid after the register/schedule drift is fixed. Likely maskable ranges then include string/global/profile-path operands, direct helper-call displacements for `_itoa`/`strncpy`/`strncat`, and the `WritePrivateProfileStringA` IAT operand. The current `108 / 256` residual still includes opcode/register/order mismatches and cannot be promoted.

## Status

Preserved as an isolated WIP source attempt plus notes. No manifest, backlog, exact scaffold, generated source, or product source was edited.

## Follow-Up Closure Candidate

Additional isolated source-shaping on 2026-06-03 found a readable no-ASM C++
candidate that is byte-identical after legal operand masks:

```text
?SaveLeaderboardProfileEntryFirstPostWriteScheduledIncrement@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ
```

The decisive source shape is:

- declare the entry pointer before the loop index so VC4 keeps `entry` in `esi`
  and `index` in `ebp`;
- initialize `index = 0` after the first `WritePrivateProfileStringA` source
  statement, which VC4 schedules as the original `mov ecx,[profile]` /
  `xor ebp,ebp` / `push ecx` sequence before the call;
- use `_itoa(index, ...)` plus a separate `++index`, allowing VC4 to schedule
  the loop as original `push ebp; inc ebp; call _itoa`.

Raw symbol diff:

```text
Original RVA:  0x0002ff00
Candidate RVA: 0x000638a0
Size:          256 bytes
Differences:   56 / 256
```

Raw diff offsets:

```text
0xc, 0xd, 0xe, 0xf, 0x13, 0x14, 0x15, 0x16,
0x1a, 0x1b, 0x1c, 0x1d, 0x1f, 0x20, 0x21, 0x22,
0x2d, 0x2e, 0x2f, 0x30, 0x35, 0x36, 0x37, 0x38,
0x41, 0x42, 0x43, 0x44, 0x66, 0x67, 0x77, 0x78,
0x79, 0x7a, 0x80, 0x81, 0x82, 0x83, 0x87, 0x88,
0x89, 0x8a, 0x9c, 0x9d, 0xbe, 0xbf, 0xd1, 0xd2,
0xe2, 0xe3, 0xe4, 0xe5, 0xf0, 0xf1, 0xf2, 0xf3
```

Legal decimal mask ranges:

```text
12-15 19-22 26-29 31-34 45-48 53-56 65-68 102-105 119-122 128-131 135-138 156-159 190-193 209-212 226-229 240-243
```

The masks cover only stack-string source/global address operands, direct
`_itoa`/`strncpy`/`strncat` call displacements, the INI path global, the
`number` key address operand, and `WritePrivateProfileStringA` IAT operands.
The full 32-bit call operands are listed even where only the low two bytes
differed.

Mask audit:

```text
Unmasked diff offsets: <none>
Mask-only matching bytes inside full operands: 104, 105, 158, 159, 192, 193, 211, 212
```

Commands run from `O:\`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x2ff00 -Size 0x100 -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map -CandidateSymbol "?SaveLeaderboardProfileEntryFirstPostWriteScheduledIncrement@TrailGamePaintInvalidationList_0042ff00@@QAEXXZ" -DumpHex

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map -CandidateLcmtPath artifacts\otmatch\vc40\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath artifacts\otmatch\vc40\otwin-match-candidates-lcmt.map -CandidateDllcrtPath artifacts\otmatch\vc40\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath artifacts\otmatch\vc40\otwin-match-candidates-dllcrt.map -SummaryOnly
```

The full manifest summary was `Function match failures: 407/856` in this
shared dirty checkout. That summary still measures the existing manifest row,
which points at `_OtTrailGamePaintInvalidation_0002ff00_Wip` in the root drain
scaffold, not this newly mask-closed isolated symbol. No manifest, backlog,
exact scaffold, generated source, or product source was edited.

## Product Promotion

Main-agent integration promoted the closure as product-tree source:

- Source: `src/otwin/trail/save_leaderboard_profile_20260603.cpp`
- Manifest symbol:
  `?OtSaveLeaderboardProfile_0042ff00_RealCpp@TrailLeaderboardProfileList_0042ff00@@QAEXXZ`
- Manifest mask:
  `12-15 19-22 26-29 31-34 45-48 53-56 65-68 102-105 119-122 128-131 135-138 156-159 190-193 209-212 226-229 240-243`

Verification from `O:\`:

```text
diff-symbol-bytes FUN_0042ff00_0002ff00: 56 / 256 raw differences, all covered by legal operand masks.
match-functions.ps1 -SummaryOnly -AllowMismatches against a\final160: match 696, mismatch 160.
```

The recovery WIP TU is now default-disabled behind
`OTWIN_ENABLE_TRAIL_GAME_PAINT_INVALIDATION_20260603_WIP`.
