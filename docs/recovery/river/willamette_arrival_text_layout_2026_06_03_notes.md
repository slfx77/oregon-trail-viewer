# FUN_0040f870 / OtWillametteArrivalTextLayout Notes

## Dossier

- Manifest row: `FUN_0040f870_0000f870`, `Oregon32.exe`, VA/RVA `0x0040f870` / `0x0000f870`, size `0x000000d8` / 216 bytes.
- Pre-promotion accepted candidate: `_OtWillametteArrivalTextLayout_0000f870_Wip`.
- Pre-promotion WIP location: `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`; body was only `Drain0AdvanceText_00400000(line_count * 6)`.
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, symbol `_FUN_0040f870_0000f870_Exact_RealCpp`.
- Current residual note: `artifacts/otmatch/vc40/drain-to-0-wip-residuals.csv` records `209/216`; manifest says the 2026-05-21 drain-to-0 rewrite needs source-shape follow-up.
- Nearby source: `src/otwin/_recovery/trail/init_trail_journal_window_20260603_wip.cpp` installs `0x0040f870` as `OtTrailJournalEditWndProc_0040f870` via `SetWindowLongA(edit_control, -4, 0x40f870)`.
- Nearby Ghidra: `tools/ghidra/otwin32/output/fifth_graphics_decompile.c` shows `OtInitTrailJournalWindow` saving the prior edit wndproc in `DAT_0043b5b8` and installing `FUN_0040f870`; `tools/ghidra/otwin32/output/thirteenth_graphics_decompile.c` shows the later Willamette arrival dialog at `0x0040fee0`.

## Recovered Behavior

- The manifest name is misleading. This row is the trail-journal EDIT subclass proc, not Willamette arrival layout. It is only address-near the Willamette arrival paint/dialog functions.
- Signature/ABI is `__stdcall` window-proc style with four arguments and `ret 10h`.
- On `WM_KILLFOCUS` (`8`), calls `SendMessageA(edit, 0x00b8, 0, 0)` (`EM_GETSEL`).
- If `EM_GETSEL` returns nonzero, sets the two edit-selection globals at original `DAT_004390fc` and `DAT_004390f8` to `1`, posts `WM_COMMAND` (`0x0111`) to the parent with `(GetDlgCtrlID(edit) & 0xffff) | 0x04020000`, and uses the edit window as `lParam`.
- If `EM_GETSEL` returns zero, posts `WM_COMMAND` to the parent with `(scratch_local & 0xffff) | 0x02000000`; Ghidra reports this as `local_4`, and the exact disassembly confirms the source value is the 4-byte stack local allocated at entry.
- On `WM_VSCROLL` (`0x0115`), if `IsWindow(lParam)` is false and focus is not already the edit control, calls `SetFocus(edit)`.
- All paths tail through `CallWindowProcA(DAT_0043b5b8, edit, message, wParam, lParam)`.

## Exact Shape Notes

- Prologue: `sub esp,4; push esi; push edi`, with `message` cached in `esi`.
- Main branch order: `message == 8`, then `message == 0x115`, then default shared tail.
- The nonzero-selection path stores `1` to both globals before `GetDlgCtrlID`; original instruction order is `mov eax,1`, push edit for `GetDlgCtrlID`, store globals, call `GetDlgCtrlID`.
- The no-selection path uses `[esp+8]` after the prologue, i.e. the scratch local, not the incoming `wParam`.
- The only remaining byte differences in the isolated linked artifact are USER32 IAT operands, the two global-selection operands, and the saved previous-wndproc global operand.

## WIP Artifact

- Added disabled source: `src/otwin/_recovery/river/willamette_arrival_text_layout_20260603_wip.cpp`.
- Candidate symbol when enabled: `_OtTrailJournalEditWndProc_0040f870_20260603_Wip@16`.
- The file is default-disabled with `OTWIN_ENABLE_WILLAMETTE_ARRIVAL_TEXT_LAYOUT_20260603_WIP`; normal match builds now use the promoted product source instead.
- Isolated byte-closed artifact dir: `artifacts/otmatch/vc40/willamette_arrival_text_layout_20260603`.
- Isolated candidate DLL/map: `willamette_arrival_text_layout_20260603.dll` / `willamette_arrival_text_layout_20260603.map`.
- Exact scaffold symbol for reference: `_FUN_0040f870_0000f870_Exact_RealCpp`.

## Verification

- Baseline build command was run before creating the WIP:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1
```

- Baseline build result: object compilation progressed, but final link failed outside this row:

```text
Program 'link.exe' failed to run: The filename or extension is too long
```

- At the time of isolated worker validation, the linked candidate DLL could not be regenerated from the then-current dirty workspace, so linked `diff-symbol-bytes.ps1` and full-manifest verification were blocked for this row until main integration.
- Manual isolated compile/link was run with local dummy globals:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_WILLAMETTE_ARRIVAL_TEXT_LAYOUT_20260603_WIP=1 /DOTWIN_WILLAMETTE_ARRIVAL_TEXT_LAYOUT_DEFINE_GLOBALS=1 /Foartifacts\otmatch\vc40\willamette_arrival_text_layout_20260603\willamette_arrival_text_layout_20260603_wip.obj src\otwin\_recovery\river\willamette_arrival_text_layout_20260603_wip.cpp
C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /MAP:artifacts\otmatch\vc40\willamette_arrival_text_layout_20260603\willamette_arrival_text_layout_20260603.map /OUT:artifacts\otmatch\vc40\willamette_arrival_text_layout_20260603\willamette_arrival_text_layout_20260603.dll artifacts\otmatch\vc40\willamette_arrival_text_layout_20260603\willamette_arrival_text_layout_20260603_wip.obj user32.lib
```

- `cl.exe` emits the expected warning:

```text
warning C4700: local variable 'no_selection_notify_code' used without having been initialized
```

- One-symbol diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0000f870 -Size 0x000000d8 -CandidatePath artifacts\otmatch\vc40\willamette_arrival_text_layout_20260603\willamette_arrival_text_layout_20260603.dll -CandidateMapPath artifacts\otmatch\vc40\willamette_arrival_text_layout_20260603\willamette_arrival_text_layout_20260603.map -CandidateSymbol _OtTrailJournalEditWndProc_0040f870_20260603_Wip@16
```

- Isolated diff result: `52/216` bytes differ, all in 13 four-byte relocation/IAT/data operands. Candidate `.text` length is `0xd8`, and disassembly offsets/instructions match the original through `ret 10h`.
- One-row temp-manifest validation with the mask below passed:

```text
All function ranges matched: 1/1
  match: 1
```

## Legal Masks

Suggested mask string for a future manifest promotion:

```text
43-46 58-61 63-66 69-72 91-94 98-101 128-131 135-138 148-151 158-161 173-176 194-197 204-207
```

Rationale by range:

- `43-46`: USER32 `SendMessageA` IAT operand for `EM_GETSEL`.
- `58-61`: first edit-selection global store operand, original `DAT_004390fc`.
- `63-66`: second edit-selection global store operand, original `DAT_004390f8`.
- `69-72`: USER32 `GetDlgCtrlID` IAT operand.
- `91-94`, `128-131`: USER32 `GetParent` IAT operands for the two `WM_COMMAND` posts.
- `98-101`, `135-138`: USER32 `PostMessageA` IAT operands.
- `148-151`: USER32 `IsWindow` IAT operand.
- `158-161`: USER32 `GetFocus` IAT operand.
- `173-176`: USER32 `SetFocus` IAT operand.
- `194-197`: saved previous edit wndproc global operand, original `DAT_0043b5b8`.
- `204-207`: USER32 `CallWindowProcA` IAT operand.

## Residual / Blockers

- Promoted to product source in `src/otwin/trail/trail_journal_edit_wndproc_20260603.cpp` during the main integration pass.
- Manifest row now points at `_OtTrailJournalEditWndProc_0040f870_RealCpp@16` with the legal mask ranges above.
- Full shared candidate verification is no longer blocked. `match-functions.ps1 -SummaryOnly -AllowMismatches` against `a\final165` reports `691/856`, with the remaining `165` failures all still marked as WIP semantic conversions.
- The product compile intentionally emits C4700 for `no_selection_notify_code`; the original no-selection branch reads the scratch stack local.
