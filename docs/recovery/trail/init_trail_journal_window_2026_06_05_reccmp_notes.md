# OtInitTrailJournalWindow_0000fc00 reccmp/disasm notes, 2026-06-05

## Scope

- Target: `Oregon32.exe` RVA `0x0000fc00`, size `0x1ad`.
- WIP TU: `src/otwin/_recovery/trail/init_trail_journal_window_20260605_wip.cpp`.
- Focused symbol:
  `?OtInitTrailJournalWindow_20260605_Wip@TrailJournalWindow_0040fc00_20260605@@QAEPAU1@PAX0PBD@Z`.
- The WIP guard remains default-disabled:
  `OTWIN_ENABLE_INIT_TRAIL_JOURNAL_WINDOW_20260605_WIP`.

## Final Restored Checkpoint

Built with:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\init_trail_journal_window_20260605_reccmp_restored `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_INIT_TRAIL_JOURNAL_WINDOW_20260605_WIP=1
```

Diffed with `diff-symbol-bytes.ps1` and `diff-symbol-disasm.ps1` against the
symbol above.

- Candidate artifact:
  `a\init_trail_journal_window_20260605_reccmp_restored\otwin-match-candidates.dll`.
- Candidate map:
  `a\init_trail_journal_window_20260605_reccmp_restored\otwin-match-candidates.map`.
- Candidate RVA: `0x00063a00`.
- Raw diff: `134 / 429`.
- Byte log:
  `a\init_trail_journal_window_20260605_reccmp_restored_diff.txt`.
- Disasm log:
  `a\init_trail_journal_window_20260605_reccmp_restored_disasm.txt`.
- Object probes:
  `a\init_trail_journal_window_20260605_reccmp_objprobe\`.

`reccmp-reccmp` was not on PATH and `RECCMP_RECCMP` was not set. A one-row
annotation/selection sidecar was generated with `run-reccmp-report.ps1 -SkipRun`
at `a\init_trail_journal_window_20260605_reccmp_restored_reccmp_skip\`.
The existing current-WIP reccmp report still has the manifest WIP row at
`0x40fc00` with matching `0.1`.

## Tail Residual

Original tail at target offsets `0x184..0x187` / VA `0x0040fd84`:

```asm
push        0FCh
mov         ecx,dword ptr [esi]
```

Restored candidate object at offsets `0x184..0x187`:

```asm
mov         ecx,dword ptr [esi]
push        0FCh
```

The following member store, HWND push, `SetWindowLongA` import call, `this`
reload, and direct caret-restore helper call remain structurally aligned:

```asm
mov         dword ptr [esi+8],<OtTrailJournalEditWndProc_0040f870>
push        ecx
call        dword ptr ds:[SetWindowLongA]
mov         ecx,esi
call        <OtRestoreTrailJournalCaretDependency>
```

Do not mask offsets `0x184..0x187`. This is instruction-order drift, not an
IAT, relocation, global, string, subclass-proc immediate, or direct-call
address operand. No mask set is proposed while this inversion remains.

## New Source-Only Probes

All probes preserved the prior function body and changed only the final
`GetWindowLongA`/`SetWindowLongA` subclass tail. Object-only probes used
`C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1` with
`/DOTWIN_ENABLE_INIT_TRAIL_JOURNAL_WINDOW_20260605_WIP=1`.

| Probe | Source shape | Tail result |
| --- | --- | --- |
| `probe_fnptr` | local `__stdcall` function pointer alias for `SetWindowLongA` | collapsed to restored best |
| `probe_v0` | restored best comma/local `subclass_window` | `mov ecx,[esi]; push -4`; best |
| `probe_v1` | initialize `subclass_window` before call | collapsed to restored best |
| `probe_v2` | assign `subclass_index = -4` in second argument | collapsed to restored best |
| `probe_v3` | store through `LONG* subclass_proc_slot` | collapsed to restored best |
| `probe_v4` | local `subclass_proc` value | worse: proc register setup/call-tail drift |
| `probe_v5` | explicit HWND/LONG casts and `(short)-4` index | collapsed to restored best |
| `probe_v6` | store through casted member pointer | collapsed to restored best |
| `probe_v7` | temporary class with inline HWND conversion operator | collapsed to restored best |
| `probe_v8` | named conversion-arg object | collapsed to restored best |
| `probe_v9` | address-taken `subclass_window` stack local | worse: stack spill and length drift |
| `probe_v10` | read edit HWND through local pointer | collapsed to restored best |
| `probe_v11` | extra register/local HWND handoff | collapsed to restored best |

No byte-identical or legal-mask-only source variant was found in this pass.
The retained WIP source is the same disabled best checkpoint as the prior body.
