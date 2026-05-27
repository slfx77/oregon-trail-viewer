# OtAdvanceRiverCrashVariantB mask-closed WIP

Target row: 819, `OtAdvanceRiverCrashVariantB_000281c0`.

- Original: `Oregon32.exe`, original RVA `0x000281c0`, size `0x0000011d`.
- Candidate:
  `?OtAdvanceRiverCrashVariantB_000281c0_RawThiscallWip@RiverCrashState_00428020_Wip@@QAEXI@Z`.
- Object: `src_otwin__recovery_river_river_crash_variants_wip.obj`.
- Source: `src/otwin/_recovery/river/river_crash_variants_wip.cpp`.
- Manifest status: not promoted; the manifest row still points at the older
  extern-C WIP symbol.

Verification command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x281c0 -Size 0x11d `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol '?OtAdvanceRiverCrashVariantB_000281c0_RawThiscallWip@RiverCrashState_00428020_Wip@@QAEXI@Z' `
  -DumpHex
```

Result:

- Raw diff: `8 / 285`.
- Diff offsets: `0x8b-0x8e`, `0x97-0x9a`.
- Legal masks:
  - `0x8b-0x8e`: absolute data operand in
    `cmp dword ptr ds:[g_waveAudioAvailable], 0`.
  - `0x97-0x9a`: direct `call rel32` operand for the embedded raft crash
    sound helper.

The disassembly shape matches outside those relocation operands: same thiscall
entry, saved-register set, primary-sprite midpoint tests, aftermath clear, and
debris spawn tail.
