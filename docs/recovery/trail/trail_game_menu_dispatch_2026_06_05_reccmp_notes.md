# Trail Game Menu Dispatch reccmp WIP - 2026-06-05

## Target

- Manifest row: `FUN_00430000_00030000`
- Original: `Oregon32.exe`, RVA `0x00030000`, size `0x00000171`
- Existing manifest candidate: `_OtTrailGameMenuDispatch_00030000_Wip`
- New isolated WIP:
  `src/otwin/_recovery/trail/trail_game_menu_dispatch_20260605_reccmp_wip.cpp`
- Guard:
  `OTWIN_ENABLE_TRAIL_GAME_MENU_DISPATCH_20260605_RECCMP_WIP`

The function is the trail score dialog owner-draw listbox renderer, not a menu
dispatcher. It fetches the score-list state from `GetWindowLongA(dialog, 8)`,
paints the selected/unselected row, draws the name and score columns, restores
DC colors, and enables control `0x130` based on `LB_GETSELCOUNT`.

## Scope

- The shared tree was already dirty with many unrelated WIP lanes at the start.
- No manifest, product source, exact scaffold, backlog, or prior 2026-06-04 WIP
  file was edited.
- The new TU is default-disabled and uses unique `20260605_Reccmp` symbols. A
  disabled build confirmed the map contains no
  `OtTrailGameMenuDispatch_00030000_20260605...` symbols.

## Builds

Focused enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\trail_game_menu_dispatch_20260605_b2 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_GAME_MENU_DISPATCH_20260605_RECCMP_WIP=1
```

Default-disabled verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\trail_game_menu_dispatch_20260605_disabled -DefaultOptimization /Od -SemanticOptimization /O1
```

Retained focused artifacts:

- `a\trail_game_menu_dispatch_20260605_b2\otwin-match-candidates.dll`
- `a\trail_game_menu_dispatch_20260605_b2\otwin-match-candidates.map`
- `a\trail_game_menu_dispatch_20260605_b2\src_otwin__recovery_trail_trail_game_menu_dispatch_20260605_reccmp_wip.obj`

## Results

Raw byte diffs against `Oregon32.exe` RVA `0x00030000`, size `0x171`:

| Symbol | Candidate RVA | Raw diff |
| --- | ---: | ---: |
| `_OtTrailGameMenuDispatch_00030000_20260605_ReccmpBranchCounts_Wip` | `0x0006c580` | `250 / 369` |
| `_OtTrailGameMenuDispatch_00030000_20260605_ReccmpReadable_Wip` | `0x0006c400` | `255 / 369` |
| `_OtTrailGameMenuDispatch_00030000_20260605_ReccmpSplitDrawCalls_Wip` | `0x0006c700` | `328 / 369` |

The existing manifest-owned root WIP in the same enabled build remains
`367 / 369`, so the isolated semantic probe is materially closer but still not
promotion-ready.

Best raw diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00030000 -Size 0x171 -CandidatePath a\trail_game_menu_dispatch_20260605_b2\otwin-match-candidates.dll -CandidateMapPath a\trail_game_menu_dispatch_20260605_b2\otwin-match-candidates.map -CandidateSymbol _OtTrailGameMenuDispatch_00030000_20260605_ReccmpBranchCounts_Wip -ContextBytes 0x0
```

Scratch one-row reccmp used
`a\trail_game_menu_dispatch_20260605_b2\reccmp_scratch\manifest.csv` and did
not touch the shared manifest. Result:

- reccmp similarity: `67.87%`
- JSON:
  `a\trail_game_menu_dispatch_20260605_b2\reccmp_scratch\report\otmatch-reccmp-report.json`
- HTML:
  `a\trail_game_menu_dispatch_20260605_b2\reccmp_scratch\report\otmatch-reccmp-report.html`

## Source Shaping Notes

The useful b2 changes were narrow:

- Removed volatile from the local probe import-pointer globals so the tail can
  load both `EnableWindow` and `GetDlgItem` before testing `SendMessageA`'s
  result, matching the original tail schedule.
- Moved the `CreateSolidBrush` call before taking the item-rect address in the
  best probe, matching the original `push edi; lea ebp, [esi+1c]` order.
- Kept explicit branch-count source spelling. VC4 still lowered the cap select
  to `sbb/and/add`, but this variant kept the best overall byte score.

## Mask Audit

No promotion mask set is valid. The following address operands align in the
best b2 probe and are legal only in isolation:

- `0x10-0x13`: `GetWindowLongA` IAT operand.
- `0x10d-0x110`: second `DrawTextA` IAT operand.
- `0x11c-0x11f`: restore `SetTextColor` IAT operand.
- `0x12b-0x12e`: restore `SetBkColor` IAT operand.
- `0x13e-0x141`: `SendMessageA` IAT operand.
- `0x144-0x147`: `EnableWindow` global/function-pointer load operand.
- `0x14a-0x14d`: `GetDlgItem` global/function-pointer load operand.

They are not sufficient for promotion because adjacent bytes include
non-maskable instruction-shape, register, stack-slot, and branch differences.

## Non-Maskable Blockers

- The original caches `GetTextColor` through `ebp`
  (`mov ebp, [IAT]; call ebp`). The best C++ probe still emits a direct
  indirect memory call.
- Saved color stack slots remain reversed: the probe stores/restores the saved
  text color from `[esp+14]` and background color from `[esp+10]`, while the
  original uses `[esp+10]` for text and `[esp+14]` for background.
- The selected-color branch still loads `GetSysColor` into `edi` before pushing
  color index `0x0e`; original pushes the index first, then loads the pointer.
- The name scan uses the opposite `eax`/`ecx` role for the first
  `item_id * 31` calculation.
- Both name and score cap selections are still branchless `sbb/and/add`.
  Original uses short branches to push `-1` or the cap literal (`20` or `10`).
- The tail call schedule now aligns, but the earlier restore-color slot drift
  and count-selection code are real opcode/register/branch mismatches.

## Verdict

Blocked. The retained WIP is readable and closer than the manifest-owned root
stub, but it is not exact and the remaining bytes are not legal mask-only
relocation/IAT/global/direct-call operand drift. No promotion was attempted.
