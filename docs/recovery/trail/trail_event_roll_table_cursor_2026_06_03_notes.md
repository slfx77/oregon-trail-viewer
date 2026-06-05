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

## 2026-06-04 continuation

Fresh baseline from the short `O:\` checkout path:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rcb `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Building from the longer `C:\Users\mmc99\source\repos\OTWINRe` path reached
link but failed with path/export-file issues. The same default-disabled build
succeeded from `O:\a\rcb`.

Default manifest summary against `O:\a\rcb`: `155 / 856` failures in the
current checkout. `FUN_0041896d_0001896d` remains one of the deliberate WIP
failures. The active manifest symbol still measured `268 / 274` raw byte
differences:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0001896d -Size 0x112 `
  -CandidatePath a\rcb\otwin-match-candidates.dll `
  -CandidateMapPath a\rcb\otwin-match-candidates.map `
  -CandidateSymbol _OtTrailEventRollTableCursor_0001896d_Wip -DumpHex
```

The generated exact scaffold symbol is still a byte target, not a semantic
candidate, and measured `0 / 274` raw differences:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0001896d -Size 0x112 `
  -CandidatePath a\rcb\otwin-match-candidates.dll `
  -CandidateMapPath a\rcb\otwin-match-candidates.map `
  -CandidateSymbol _FUN_0041896d_0001896d_Exact_RealCpp -DumpHex
```

A new default-disabled constructor-shaped probe was added:
`_OtTrailEventRollTableCursor_0001896d_CtorShapeWip`. It models the tail as
VC4 `new DerivedTrailEvent` expansion with a base constructor call, because the
original bytes have the compiler's allocation/local/EH-state/vtable pattern.
Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { `
  .\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rcc6 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags @('/DOTWIN_ENABLE_TRAIL_EVENT_ROLL_TABLE_CURSOR_20260603_WIP=1','/GX') }"
```

Best raw result:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0001896d -Size 0x112 `
  -CandidatePath a\rcc6\otwin-match-candidates.dll `
  -CandidateMapPath a\rcc6\otwin-match-candidates.map `
  -CandidateSymbol _OtTrailEventRollTableCursor_0001896d_CtorShapeWip -DumpHex
```

Result: `261 / 274` raw byte differences. No legal mask is defensible. With
`/GX`, the probe emits a normal EH function prologue and then the expected VC4
constructor expansion. The useful matching shape begins only after the public
symbol entry:

```asm
; candidate _CtorShapeWip
mov eax,fs:[0]
push ebp
mov ebp,esp
push 0ffh
push <handler>
push eax
mov fs:[0],esp
mov eax,[ebp+8]
sub esp,8
mov dword ptr [eax],<vtable>
mov [g_trailEventTable+0x74],eax
push esi
push edi
push 2ah
call <operator new>
mov [ebp-10h],eax
add esp,4
mov [ebp-4],0
...
```

The corresponding original row begins inside the already-established
`OtInitTrailEventTable` frame:

```asm
; original before and at the row boundary
test esi,esi
je 00418973
push 1eh
mov ecx,esi
call 00416320
mov eax,esi
0041896d: mov dword ptr [esi],437080h
00418973: mov dword ptr [ebp-4],0ffffffffh
push 2ah
mov [0043b638],eax
call 00430a40
mov [ebp-10h],eax
add esp,4
mov [ebp-4],1eh
```

The constructor-shaped probe confirms the probable source pattern, but also
confirms this manifest row is structurally not a standalone C++ function:

- Public-symbol entry mismatch: candidate must begin with EH prologue setup;
  original starts at `mov [esi],437080h`, after a preceding non-null branch.
- Register provenance mismatch: original consumes inherited `ESI` and `EAX`
  from the previous basic block; a source-level standalone function reloads a
  parameter from `[ebp+8]` or `[esp+4]`.
- EH-state ordinal mismatch: the source probe's local new-expressions get
  states `0..3`; original uses containing-function states `0x1e..0x21`.
- Epilogue ownership mismatch: original restores `fs:[0]`, pops `edi`, `esi`,
  and `ebx`, then returns from `OtInitTrailEventTable`; the standalone probe
  can only restore its own frame and saved registers.
- Maskable operands exist (vtable globals, table globals, direct call targets),
  but they are surrounded by non-maskable opcode, register, frame-layout, and
  state-value differences.

Post-edit default-disabled verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rcd `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The default-disabled build succeeded. The manifest summary against `a\rcd`
remained `155 / 856` failures, including this row, so the opt-in probe did not
change accepted build behavior.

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

## 2026-06-04 whole-initializer probe

Added a new default-disabled source-shape probe in
`src/otwin/_recovery/trail/trail_event_roll_table_cursor_20260603_wip.cpp`:
`_OtInitTrailEventTable_00018230_FullCtorProbe`.

The probe models the whole trail-event-table constructor sequence with
`new DerivedTrailEvent` expressions so VC4 naturally numbers the late EH states
as `0x1d..0x21`. Build used the scratch repo view
`U:\r => O:\a\trail_event_roll_cursor_20260604_worker\r`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& {
  U:\r\tools\otmatch\build-match-candidates.ps1
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory f1
  -DefaultOptimization /Od -SemanticOptimization /O1
  -ExtraCompileFlags @('/DOTWIN_ENABLE_TRAIL_EVENT_ROLL_TABLE_CURSOR_20260603_WIP=1','/GX')
}"
```

Artifacts (`U:\r` maps to
`O:\a\trail_event_roll_cursor_20260604_worker\r`):

- DLL: `O:\a\trail_event_roll_cursor_20260604_worker\r\f1\otwin-match-candidates.dll`
- map: `O:\a\trail_event_roll_cursor_20260604_worker\r\f1\otwin-match-candidates.map`
- object: `O:\a\trail_event_roll_cursor_20260604_worker\r\f1\src_otwin__recovery_trail_trail_event_roll_table_cursor_20260603_wip.obj`

Full-symbol comparison against `OtInitTrailEventTable_00018230` is still not
close: `1751 / 1853` raw differences. The full function probe uses shorter
large-object zeroing (`mov [reg+disp],reg`) where the original uses
`lea reg,[obj+0x2a]` followed by `[reg+disp]` stores, so the target tail begins
at candidate `symbol + 0x739`, four bytes before the original split boundary
`0x73d`.

Internal target-window comparison:

- Original: `Oregon32.exe` RVA `0x0001896d`, size `0x112`.
- Candidate: `_OtInitTrailEventTable_00018230_FullCtorProbe + 0x739`,
  candidate RVA `0x00062269`.
- Raw diff: `64 / 274`.

All remaining internal-window differences are full operands for absolute
vtable/table stores or direct calls. No instruction-shape byte differs after
masking these full operand ranges. Legal mask ranges, decimal offsets within
the `0x112` target row:

`2-5 16-19 21-24 54-57 62-65 76-79 81-84 114-117 122-125 136-139 141-144 174-177 182-185 196-199 201-204 234-237 242-245 255-258`

Promotion caveat: this is not yet a manifest-ready replacement for
`FUN_0041896d_0001896d`, because the mask-valid bytes are an internal window of
the whole-initializer probe rather than a public symbol entry. Promoting it
would require manifest/tool support for anchoring the row at
`_OtInitTrailEventTable_00018230_FullCtorProbe + 0x739`, plus product-source
versions of the dummy vtable globals and descriptor-load calls. The current
manifest row should stay on `_OtTrailEventRollTableCursor_0001896d_Wip` until
that subrange-anchoring problem is solved.

Post-edit default-disabled verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File U:\r\tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory d1 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The default-disabled build succeeded. The active manifest symbol still measured
`267 / 274` raw differences against `U:\r\d1\otwin-match-candidates.dll` and
`U:\r\d1\otwin-match-candidates.map`. The shared dirty checkout's full summary
at that point reported `397 / 856` failures, so this run should not be treated
as a clean manifest-progress measurement.
