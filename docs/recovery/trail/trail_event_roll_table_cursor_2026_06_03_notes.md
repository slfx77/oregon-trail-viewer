# Trail Event Roll Table Cursor WIP

Target: `FUN_0041896d_0001896d`, `Oregon32.exe` RVA `0x0001896d`, size
`0x112`.

Candidate symbol: `_OtTrailEventRollTableCursor_0001896d_TrailWip` in
`src/otwin/_recovery/trail/trail_event_roll_table_cursor_20260603_wip.cpp`.
The existing manifest row remains pointed at
`_OtTrailEventRollTableCursor_0001896d_Wip` in
`src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`.

## Semantics

`0x0041896d` is not a normal function entry. Ghidra places it inside
`OtInitTrailEventTable @ 0x00418230`. The slice starts in the tail of the
event-table initializer, after the event `0x1d` descriptor was already
allocated and loaded. It installs that object's vtable, then allocates and
loads the final four compact trail-event descriptor objects:

- event table slot `0x1d`: vtable `0x00437080`, object already in `ESI`.
- slot `0x1e`: allocate `0x2a`, load descriptor `0x1f`, vtable `0x00437020`.
- slot `0x21`: allocate `0x2a`, load descriptor `0x22`, vtable `0x004370f8`.
- slot `0x20`: allocate `0x2a`, load descriptor `0x21`, vtable `0x004370b0`.
- slot `0x1f`: allocate `0x2a`, load descriptor `0x20`, vtable `0x00437050`.

The original slice also includes the containing function's VC4 EH-state writes
through `[ebp-4]` and the final `fs:[0]` epilogue restore. Those are inherited
from `OtInitTrailEventTable`, not from a callable function beginning at
`0x0041896d`.

## Measurements

Baseline active manifest symbol, built to `a\erc3` with the trial file
default-disabled:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0001896d -Size 0x112 `
  -CandidatePath a\erc3\otwin-match-candidates.dll `
  -CandidateMapPath a\erc3\otwin-match-candidates.map `
  -CandidateSymbol _OtTrailEventRollTableCursor_0001896d_Wip -DumpHex
```

Result observed before adding this note: `268 / 274` raw byte differences.

Enabled semantic trial:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\ercrtc `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_EVENT_ROLL_TABLE_CURSOR_20260603_WIP=1
```

The full enabled link failed with `LINK : fatal error LNK1141: failure during
build of exports file`. The trial object compiled, so a small forced link was
used only to measure the candidate symbol:

```powershell
link /nologo /DLL /NOENTRY /INCREMENTAL:NO /FORCE:UNRESOLVED /DEBUG `
  /MAP:a\ercrtcone\candidate.map /OUT:a\ercrtcone\candidate.dll `
  a\ercrtc\src_otwin__recovery_trail_trail_event_roll_table_cursor_20260603_wip.obj `
  a\ercrtc\src_otwin_app_utility_stubs.obj
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0001896d -Size 0x112 `
  -CandidatePath a\ercrtcone\candidate.dll `
  -CandidateMapPath a\ercrtcone\candidate.map `
  -CandidateSymbol _OtTrailEventRollTableCursor_0001896d_TrailWip -DumpHex
```

Result: `266 / 274` raw byte differences.

The semantic trial does recover the visible allocation/load/vtable/store
schedule, but as a standalone function it starts:

```asm
mov eax,dword ptr [esp+4]
push esi
push 2Ah
mov dword ptr [eax],10003000h
mov [100030D8],eax
call 10001000
```

The original starts inside the existing `OtInitTrailEventTable` frame:

```asm
mov dword ptr [esi],437080h
mov dword ptr [ebp-4],0FFFFFFFFh
push 2Ah
mov [0043B638],eax
call 00430A40
```

## Masks

No promotion mask is defensible for this trial. The remaining differences are
not limited to relocation operands. They include function-entry shape,
`ESI`/`EDI` allocation roles, `[ebp-4]` EH state writes, stack-frame locals,
and the containing function epilogue.

If a future containing-function candidate structurally aligns, the legal mask
set should only cover vtable/global absolute operands and direct call
displacements for `OtAllocateNewBlock` and `OtLoadTrailEventDescriptor`.

## Blocker

This row is an internal tail slice of `OtInitTrailEventTable`, not a standalone
source-level routine. A readable no-ASM isolated function can express the
semantics, but VC4 cannot emit the inherited `ESI`/`EDI`/`EBP`/`FS` state at
the public symbol boundary. Closing this without naked/raw-byte assembly likely
requires compiling a larger `OtInitTrailEventTable` context and anchoring a
subrange, or keeping the current manifest row on the broad WIP/exact scaffold.
