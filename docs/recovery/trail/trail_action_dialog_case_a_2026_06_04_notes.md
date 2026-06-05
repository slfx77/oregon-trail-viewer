# Trail Action Dialog Case A 2026-06-04 Notes

Target: `FUN_0042bb00_0002bb00`, `Oregon32.exe`, original VA/RVA/size
`0x0042bb00` / `0x0002bb00` / `0x00000186`.

Allowed WIP source:
`src/otwin/_recovery/trail/trail_action_dialog_case_a_20260604_wip.cpp`.
The retained candidate is default-disabled behind
`OTWIN_ENABLE_TRAIL_ACTION_DIALOG_CASE_A_20260604_WIP`.

## Dossier

- Current manifest row still points at `_OtTrailActionDialogCaseA_0002bb00_Wip`
  in `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`.
- Existing WIP placeholder calls
  `Drain0DialogPump_00400000(0x2bb00, 0x111, command, 0)`.
- Exact scaffold:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, symbol
  `FUN_0042bb00_0002bb00_Exact_RealCpp`.
- Original body is a raw `thiscall` dispatch: `ECX` is the trail action dialog
  owner, `[esp+4]` is the device context/window draw argument, and `[esp+8]`
  is a command/control id. The function pops both stack arguments with
  `ret 8`.
- The command range is `0x0fd2..0x0fe1`. The original subtracts `0x0fd2`,
  bounds-checks `0x0f`, then jumps through a 16-entry table. Each case calls
  `OtBlitWrappedPositionedBitmap` at `0x0040b7b0` with `(dc, 0, 0)`.
- Sibling exact bodies show the action-control bitmap layout: case C uses each
  0x78-byte control group at `+0x00`, case B at `+0x28`, and this case A at
  `+0x50`.

## Retained Candidate

Best focused symbol:

```text
?OtTrailActionDialogCaseA_20260604_RawThiscallWip@TrailActionDialog_0042bb00_20260604@@QAEXPAXI@Z
```

The source models the owner as repeated `TrailActionControlBitmapSet`
structures, each containing three `PositionedBitmap_0040b7b0_Semantic`
members. The retained method is `void __thiscall` so VC4 emits the original
fall-through default path and duplicated `ret 8` case tails.

This is a mask-valid C++ candidate in the focused one-symbol harness: all raw
differences are legal jump-table/direct-call relocation bytes. It is not
full-manifest promotion evidence because the full candidate link is currently
blocked.

## Validation

Full build command from `O:\`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\case_a_20260604_final `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_ACTION_DIALOG_CASE_A_20260604_WIP=1
```

Result: the final source compiled, but full link failed with:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

Focused harness artifacts:

```text
artifacts/otmatch/case_a_20260604_focused/case_a_focused.dll
artifacts/otmatch/case_a_20260604_focused/case_a_focused.map
artifacts/otmatch/case_a_20260604_focused/trail_action_dialog_case_a.obj
a/case_a_20260604_scratch/focused_blitter_stub.cpp
```

Focused diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002bb00 -Size 390 `
  -CandidatePath artifacts\otmatch\case_a_20260604_focused\case_a_focused.dll `
  -CandidateMapPath artifacts\otmatch\case_a_20260604_focused\case_a_focused.map `
  -CandidateSymbol "?OtTrailActionDialogCaseA_20260604_RawThiscallWip@TrailActionDialog_0042bb00_20260604@@QAEXPAXI@Z" `
  -DumpHex
```

Focused result:

```text
Original RVA:  0x0002bb00
Candidate RVA: 0x00001000
Size:          390 bytes
Differences:   67 / 390
```

Raw diff offsets:

```text
0x16, 0x17, 0x18, 0x29, 0x2a, 0x2b, 0x2c, 0x40,
0x41, 0x42, 0x43, 0x54, 0x55, 0x56, 0x57, 0x6b,
0x6c, 0x6d, 0x6e, 0x82, 0x83, 0x84, 0x85, 0x99,
0x9a, 0x9b, 0x9c, 0xb0, 0xb1, 0xb2, 0xb3, 0xc7,
0xc8, 0xc9, 0xca, 0xde, 0xdf, 0xe0, 0xe1, 0xf5,
0xf6, 0xf7, 0xf8, 0x10c, 0x10d, 0x10e, 0x10f,
0x123, 0x124, 0x125, 0x126, 0x13a, 0x13b, 0x13c,
0x13d, 0x151, 0x152, 0x153, 0x154, 0x168, 0x169,
0x16a, 0x16b, 0x17f, 0x180, 0x181, 0x182
```

## Mask-Eligible Ranges

These ranges are legal only if this candidate is revisited with a successful
full-manifest build:

```text
21-24     jump-table absolute address operand
41-44     direct call to OtBlitWrappedPositionedBitmap
64-67     direct call to OtBlitWrappedPositionedBitmap
84-87     direct call to OtBlitWrappedPositionedBitmap
107-110   direct call to OtBlitWrappedPositionedBitmap
130-133   direct call to OtBlitWrappedPositionedBitmap
153-156   direct call to OtBlitWrappedPositionedBitmap
176-179   direct call to OtBlitWrappedPositionedBitmap
199-202   direct call to OtBlitWrappedPositionedBitmap
222-225   direct call to OtBlitWrappedPositionedBitmap
245-248   direct call to OtBlitWrappedPositionedBitmap
268-271   direct call to OtBlitWrappedPositionedBitmap
291-294   direct call to OtBlitWrappedPositionedBitmap
314-317   direct call to OtBlitWrappedPositionedBitmap
337-340   direct call to OtBlitWrappedPositionedBitmap
360-363   direct call to OtBlitWrappedPositionedBitmap
383-386   direct call to OtBlitWrappedPositionedBitmap
```

No instruction/register/branch/schedule bytes remain after these legal masks
in the focused harness.

## Blockers

- Full match-candidate link is blocked by `LNK1141`; no full-manifest
  verification or promotion was attempted.
- The current manifest row still names the older cdecl drain placeholder. A
  promotion would need a manifest symbol change to the raw `thiscall` method
  above, plus the mask ranges, after full-link verification is available.

No manifest, backlog, product-tree, exact scaffold, or build-script edits were
made for this pass.
