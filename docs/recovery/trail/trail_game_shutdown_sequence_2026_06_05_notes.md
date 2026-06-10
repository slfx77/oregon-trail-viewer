# Trail Game Shutdown Sequence WIP Notes - 2026-06-05

Target row:

- Original: `Oregon32.exe` `FUN_00430350_00030350`, RVA `0x00030350`, size `0x000001e9` (489 bytes).
- Accepted WIP symbol in the manifest: `_OtTrailGameShutdownSequence_00030350_Wip`.
- Isolated semantic source used here: `src/otwin/_recovery/trail/trail_game_shutdown_sequence_20260605_wip.cpp`, default-disabled behind `OTWIN_ENABLE_TRAIL_GAME_SHUTDOWN_SEQUENCE_20260605_WIP`.
- Enabled candidate symbol: `_OtTrailGameShutdownSequence_00030350_20260605_Wip@16`.

## Dossier

Ghidra decompile source checked:

- `artifacts/recovery/reccmp_session_20260605/compact_wip_decompile_ghidra12_1.c`
- `artifacts/recovery/reccmp_session_20260605/fresh_small_batch_ghidra12_1.c`

The function is a dialog proc:

- `WM_INITDIALOG` (`0x110`) calls `FUN_00430180(dialog)` and returns `1`.
- `WM_DRAWITEM` (`0x2b`) calls `FUN_00430000(dialog, lparam)` and returns `1`.
- `WM_COMMAND` (`0x111`) gets dialog user data with `GetWindowLongA(dialog, 8)` and switches on the low word command id.
- Command `300` saves a leaderboard profile, calls `FUN_00430730(state)`, posts `0x47f` to the parent, ends the dialog with result `1`, and returns `1`.
- Command `301` calls `FUN_00430730(state)`, ends the dialog with result `1`, and returns `1`.
- Command `303` formats the overlay caption/list state, resets listbox `500`, and adds one list item per `state->count`.
- Command `304` collects up to 10 selected listbox items, deletes each selected entry, removes the matching river/table record, and decrements later selected indexes.
- `WM_CTLCOLORLISTBOX` (`0x136`) returns `GetStockObject(0)`.

## Source Shaping

Edits kept to the isolated WIP source:

- Rewrote the low-message dispatch as `message <= 0x110`, then `message != 0x110`, then `message != 0x2b`, which made VC4 emit the original branch polarity (`ja high`, `je init`, `cmp 0x2b`, `je draw`, `return 0`).
- Removed the command-path `window` local and used `dialog` directly. This changed the command dispatcher to keep `dialog` in `esi` and `state` in `edi`, matching the original through the command cases.
- Narrowed the state local to `int*` so count checks compile as direct `*state` loads.
- Reworked command `304` to increment `index` before removing `selected_items[index - 1]`, matching the original schedule where `esi` is incremented before the `LB_DELETESTRING` call returns.
- Reordered listbox/index declarations so command `303` uses `ebx` for the listbox and `esi` for the item index.

## Focused Verification

Focused LegacyMsvc build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40-shutdown-sequence-20260605-codex -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_GAME_SHUTDOWN_SEQUENCE_20260605_WIP=1
```

Artifacts:

- Candidate DLL: `artifacts/otmatch/vc40-shutdown-sequence-20260605-codex/otwin-match-candidates.dll`
- Candidate map: `artifacts/otmatch/vc40-shutdown-sequence-20260605-codex/otwin-match-candidates.map`
- Candidate object: `artifacts/otmatch/vc40-shutdown-sequence-20260605-codex/src_otwin__recovery_trail_trail_game_shutdown_sequence_20260605_wip.obj`

Focused byte diffs against `Oregon32.exe` RVA `0x30350`, size `0x1e9`:

- `_OtTrailGameShutdownSequence_00030350_20260605_Wip@16`, candidate RVA `0x0006c1d0`: raw residual `435/489`.
- `_OtTrailGameShutdownSequence_00030350_Wip`, candidate RVA `0x00050563`: raw residual `474/489`.

The shaped semantic candidate is therefore better than the accepted drain stub for this row, but is not byte-identical and not legal-mask-only.

## Mask Audit

No mask candidate is valid yet. The remaining residual includes legal relocation/IAT/call operand bytes, but the hard blockers are non-maskable instruction-shape diffs:

- Stack frame is still `sub esp, 0x2c` instead of original `sub esp, 0x28`, so parameter/local references use `[esp+0x40]`, `[esp+0x4c]`, and `[esp+0x14]` where the original uses `[esp+0x3c]`, `[esp+0x48]`, and `[esp+0x10]`.
- Branch distances and block offsets still differ after the low-message dispatch because the candidate body remains longer.
- Command `303` zeroes `esi` before the `GetDlgItem` call; original zeroes `esi` after `GetDlgItem` returns and before the first `SendMessageA`.
- Command `304` still spills the listbox handle to `[esp+0x10]`, keeps selected count in `ebx`, and uses `ebp` as the item pointer. The original keeps listbox in `ebx`, selected count in `ebp`, and uses volatile `ecx/eax` for the decrement walk.
- The final `WM_CTLCOLORLISTBOX`/default return block is shifted beyond the original offsets because of the longer command `304` body.

Verdict: blocked on source-shaping register/frame schedule, not on maskable relocation bytes.
