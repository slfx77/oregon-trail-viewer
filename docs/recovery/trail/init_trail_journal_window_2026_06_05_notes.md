# OtInitTrailJournalWindow_0000fc00 WIP Notes

## Scope

- Target: `OtInitTrailJournalWindow_0000fc00`
- Program/RVA/size: `Oregon32.exe`, `0x0000fc00`, `0x1ad` bytes
- Manifest candidate: `_OtInitTrailJournalWindow_0000fc00_Wip`
- This-turn isolated TU: `src/otwin/_recovery/trail/init_trail_journal_window_20260605_wip.cpp`
- Guard: `OTWIN_ENABLE_INIT_TRAIL_JOURNAL_WINDOW_20260605_WIP`, default-disabled
- Focused candidate symbol:
  `?OtInitTrailJournalWindow_20260605_Wip@TrailJournalWindow_0040fc00_20260605@@QAEPAU1@PAX0PBD@Z`

## Baseline Evidence

- Current verified baseline supplied by the main thread: `723/856`, `133` WIP mismatches, candidate artifact `a/welcome_loss_promote_probe1`.
- Reccmp report entry in
  `artifacts/otmatch/vc40/reccmp-wip-current-20260605-welcome-loss/otmatch-reccmp-report.json`:
  `_OtInitTrailJournalWindow_0000fc00_Wip` at original `0x40fc00`,
  recomp `0x10050730`, matching `0.1`.
- Residual dashboard entry in
  `artifacts/otmatch/vc40/wip-residuals-current-20260605-welcome-loss/wip-residual-dashboard.csv`:
  `418/429` residual bytes, broad bucket.
- Exact scaffold comparison against `a/welcome_loss_promote_probe1`:
  `_OtInitTrailJournalWindow_0000fc00_Exact_RealCpp` at candidate RVA
  `0x00015851` is `0/429` raw diffs.

## Final Focused Candidate

Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\init_trail_journal_window_20260605_final `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_INIT_TRAIL_JOURNAL_WINDOW_20260605_WIP=1
```

Diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0000fc00 -Size 0x1ad `
  -CandidatePath a\init_trail_journal_window_20260605_final\otwin-match-candidates.dll `
  -CandidateMapPath a\init_trail_journal_window_20260605_final\otwin-match-candidates.map `
  -CandidateSymbol '?OtInitTrailJournalWindow_20260605_Wip@TrailJournalWindow_0040fc00_20260605@@QAEPAU1@PAX0PBD@Z' `
  -DumpHex
```

Result:

- Candidate RVA: `0x00063a00`
- Raw diff: `134 / 429`
- Byte diff log: `a/init_trail_journal_window_20260605_final_diff.txt`
- Disasm log: `a/init_trail_journal_window_20260605_final_disasm.txt`
- Object-probe disassemblies: `a/init_trail_journal_window_20260605_objprobe/`

Most raw differences are address operands for imports, globals, strings,
the subclass-proc immediate, and the direct helper call. No mask set is
proposed because the tail still has non-maskable instruction-order drift.

## Non-Maskable Blocker

Original tail at target offsets `0x184..0x187`:

```asm
push        0FCh
mov         ecx,dword ptr [esi]
```

Final candidate tail at the same offsets:

```asm
mov         ecx,dword ptr [esi]
push        0FCh
```

The following member store, HWND push, and `SetWindowLongA` call are aligned:

```asm
mov         dword ptr [esi+8],<OtTrailJournalEditWndProc_0040f870>
push        ecx
call        dword ptr ds:[SetWindowLongA]
```

Do not mask offsets `0x184..0x187`; this is real scheduler/order drift, not
an address, relocation, IAT, or direct-call operand difference.

## Probes

Best retained source shape:

- Scoped `subclass_window` in the first `SetWindowLongA` argument:
  `subclass_window = journal->edit_control`, store subclass proc into
  `this+8`, then return `subclass_window`.
- Produces `134/429` raw diffs and preserves all instruction shape except the
  `mov ecx,[esi]` / `push -4` swap.

Discarded probes:

- Volatile read of `journal->edit_control`: no codegen change from best.
- Plain separate store before `SetWindowLongA`: gets `push -4; mov ecx,[esi]`
  but moves the `this+8` store too early.
- Store in first, second, or third argument variants: store stays too early.
- Split local assignment and local `const int wndproc_index = -4`: collapse
  back to the best schedule.
- Volatile local and volatile member variants: introduce stack/offset drift
  and still do not fix the order.
- Size-optimized pragma variant: changes broad function shape and encodes the
  subclass proc through `eax`; not viable.
- Arithmetic dependency and reload-return variants: either collapse back to
  best or move the member store too early.

No byte-identical or legal-mask-only semantic candidate was found on
2026-06-05. The isolated WIP TU is a default-disabled checkpoint only; the
manifest row and exact scaffold remain untouched.
