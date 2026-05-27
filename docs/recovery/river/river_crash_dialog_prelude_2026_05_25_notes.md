# FUN_00427f40_00027f40 River Crash Dialog Prelude Closure

Target row: `FUN_00427f40_00027f40`.

- Original: `Oregon32.exe`, original RVA `0x00027f40`, size `0x000000db`.
- Candidate: `?OtRiverCrashDialogPrelude_00427f40_RealCpp@RiverCrashPreludeState_00427f40_Wip@@QAEXH@Z`.
- Object: `src_otwin__recovery_river_river_crash_variants_wip.obj`.
- Source: `src/otwin/_recovery/river/river_crash_variants_wip.cpp`.

Verification command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x27f40 -Size 0xdb `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol '?OtRiverCrashDialogPrelude_00427f40_RealCpp@RiverCrashPreludeState_00427f40_Wip@@QAEXH@Z'
```

Result:

- Raw diff: `0 / 219`.
- Legal mask: none needed. The candidate is byte-identical without relocation,
  IAT, direct-call, or data masks.

Semantic summary: the helper skips odd ticks, nudges the lead crash sprite left,
initializes wake/foam/splash sprites from the source sprite, and advances wake,
foam, or splash coordinates on later even ticks.
