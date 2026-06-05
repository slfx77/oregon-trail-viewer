# OtInitTrailJournalWindow_0000fc00 WIP Notes

## Scope

- Target: `OtInitTrailJournalWindow_0000fc00`
- Program/RVA/size: `Oregon32.exe`, `0x0000fc00`, `0x1ad` bytes
- Current manifest symbol: `_OtInitTrailJournalWindow_0000fc00_Wip`
- Exact byte anchor: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`
- Isolated semantic candidate: `src/otwin/_recovery/trail/init_trail_journal_window_20260603_wip.cpp`

## Source Evidence

- `tools/ghidra/otwin32/output/fifth_graphics_decompile.c` contains the target body as `FUN_0040fc00`.
- `tools/ghidra/otwin32/output/function_neighborhood_2.txt` lists the imports and direct helper call at `0x0040fd98 -> 0x0040feb0`.
- Later graphics decompile outputs around the user-provided anchors show the caller allocating the state and passing descriptor resource `0xfa1`.
- `docs/recovery/trail/trail_map_display_notes.md` gives related trail display/window loading context.

## Behavior

The function is a `thiscall` initializer for a trail journal edit window state:

- Finds and loads a resource of type `0x7d5`.
- On load failure, shows `"Couldn't load the trail journal resource"` with caption `"LogClass constructor"` and returns `this`.
- Locks the descriptor and stores descriptor bounds into object fields `+0x10..+0x1c`.
- Clears the clipboard if it can open the parent window clipboard.
- Creates an `"EDIT"` child window inset by three pixels with width/height reduced by six.
- Stores the edit HWND in both a global and object slot `+0x00`.
- On create failure, shows `"Couldn't create trail journal window"`, frees the descriptor resource, and returns `this`.
- Applies the global font with `WM_SETFONT`, fills the edit control from a global locked text handle, records `EM_GETLINECOUNT`, applies `EM_LIMITTEXT 0x7cff`, subclasses the edit control to `0x0040f870`, calls the caret/scroll restore helper at `0x0040feb0`, frees the descriptor resource, and returns `this`.

## Initial Byte Target

Fresh build on 2026-06-03 kept the expected WIP baseline:

- Full manifest summary: `175/856` failures, matching the deliberate WIP count supplied by the main agent.
- Exact scaffold comparison for `_OtInitTrailJournalWindow_0000fc00_Exact_RealCpp`: `0 / 429` raw differences.

## Candidate Status

The candidate is guarded by `OTWIN_ENABLE_INIT_TRAIL_JOURNAL_WINDOW_20260603_WIP` and is default-disabled. Enable only for focused comparisons with:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_INIT_TRAIL_JOURNAL_WINDOW_20260603_WIP=1
```

Diff symbol to use when enabled:

- `?OtInitTrailJournalWindow_20260603_Wip@TrailJournalWindow_0040fc00_20260603@@QAEPAU1@PAX0PBD@Z`

Use an isolated output directory while other workers are active; the shared
`artifacts\otmatch\vc40` map was overwritten during this attempt:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-initjournal `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags "/DOTWIN_ENABLE_INIT_TRAIL_JOURNAL_WINDOW_20260603_WIP=1"
```

Focused diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0000fc00 -Size 0x1ad `
  -CandidatePath artifacts\otmatch\vc40-initjournal\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40-initjournal\otwin-match-candidates.map `
  -CandidateSymbol '?OtInitTrailJournalWindow_20260603_Wip@TrailJournalWindow_0040fc00_20260603@@QAEPAU1@PAX0PBD@Z'
```

Best result:

- Raw residual: `139 / 429` bytes.
- Candidate RVA in isolated build: `0x0005a580`.
- The direct-import form was materially better than recovery pointer globals (`147/429`, then `139/429` after the create-HWND assignment shape). Pointer globals stayed around `302/429`.
- Most remaining raw differences are address operands for IAT imports, globals, string literals, direct helper calls, or the subclass-proc immediate and would be legal only after instruction order matches.
- Not byte-closed: do not add masks yet.

Hard blocker:

The remaining non-maskable drift is the subclass install schedule near target
offsets `0x184..0x18e`.

Original:

```asm
push        0FCh
mov         ecx,dword ptr [esi]
mov         dword ptr [esi+8],40F870h
push        ecx
call        dword ptr ds:[0043D5B8h]
```

Best candidate:

```asm
mov         dword ptr [esi+8],<OtTrailJournalEditWndProc_0040f870>
push        0FCh
mov         ecx,dword ptr [esi]
push        ecx
call        dword ptr ds:[SetWindowLongA]
```

That is opcode/scheduler drift, not a legal relocation/IAT/global/member-call
address mask. The readable source uses the expected semantic order, but VC4
keeps hoisting the member store ahead of the `SetWindowLongA` index/HWND
argument setup. The exact scaffold should remain the accepted row until this
ordering is solved.

## 2026-06-04 Continuation

Build context:

- Worktree already had unrelated dirty recovery/manifest/build-script edits;
  treated as baseline and did not touch them.
- Focused build from `O:\` with
  `-OutputDirectory a\init_journal_20260604_worker\b1` and
  `-ExtraCompileFlags /DOTWIN_ENABLE_INIT_TRAIL_JOURNAL_WINDOW_20260603_WIP=1`.
- Candidate symbol:
  `?OtInitTrailJournalWindow_20260603_Wip@TrailJournalWindow_0040fc00_20260603@@QAEPAU1@PAX0PBD@Z`.
- Candidate artifact:
  `O:\a\init_journal_20260604_worker\b1\otwin-match-candidates.dll`.
- Candidate map:
  `O:\a\init_journal_20260604_worker\b1\otwin-match-candidates.map`.
- Diff log:
  `O:\a\init_journal_20260604_worker\b1\diff-disasm.log`.

Source changes kept:

- `g_trailJournalPreviousWndProc_0040fc00` is now declared, not defined, in the
  isolated WIP TU. `src\otwin\trail\trail_journal_edit_wndproc_20260603.cpp`
  now owns that global, and defining it again caused a focused WIP build
  `LNK2005`.
- The subclass install now uses a scoped `subclass_window` local in the
  first `SetWindowLongA` argument. VC4 emits no extra stack local, aligns the
  `this->edit_window_proc` store at the original offset `0x188`, and improves
  the raw residual.

Probe results:

| Probe | Tail result | Raw diff |
| --- | --- | --- |
| This-turn baseline after global declaration fix | Store still at candidate offset `0x184`, before `push -4` | `137 / 429` |
| Existing/local `subclass_window` comma expression | `mov ecx,[esi]`; `push -4`; store; `push ecx`; call | `134 / 429` |
| Arithmetic dependency expression | Optimized back to baseline | not full-built |
| Side effect in second argument | Optimized back to baseline | not full-built |
| Volatile member-store expression | Optimized back to baseline | not full-built |
| Assignment as third argument | Optimized back to baseline | not full-built |
| Store after `SetWindowLongA` source order | Store stayed after the call | not full-built |
| Plain separate store before call | Optimized back to baseline | not full-built |

Current blocker:

The remaining non-maskable tail drift is smaller but still real instruction
schedule drift:

```asm
; original at target offsets 0x184..0x187
push        0FCh
mov         ecx,dword ptr [esi]

; current candidate at offsets 0x184..0x187
mov         ecx,dword ptr [esi]
push        0FCh
```

The following member store, `push ecx`, and `SetWindowLongA` call are aligned
again:

```asm
mov         dword ptr [esi+8],<OtTrailJournalEditWndProc_0040f870>
push        ecx
call        dword ptr ds:[SetWindowLongA]
```

Do not mask the `0x184..0x187` drift; it is instruction order, not an
address/relocation operand. The remaining address-like differences include
IAT/global/string/direct-call operands and the subclass-proc immediate, but no
mask set is legal until this push/load swap is solved.

No byte-identical or mask-valid semantic candidate was found on 2026-06-04.
The WIP guard remains default-disabled and the manifest row was not changed.
