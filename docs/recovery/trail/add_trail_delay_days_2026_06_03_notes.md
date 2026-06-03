# OtAddTrailDelayDays 2026-06-03 WIP Notes

Target: `OtAddTrailDelayDays`, original RVA `0x00016380`, size `0x3d`.

Assigned probe source:

```text
src/otwin/_recovery/trail/add_trail_delay_days_20260603_wip.cpp
```

The probes are disabled by default behind:

```text
OTWIN_ENABLE_ADD_TRAIL_DELAY_DAYS_20260603_WIP=0
```

## Result

Found a mask-only-valid readable VC4 C++ source shape:

```text
_OtAddTrailDelayDaysC10_00416380_Probe@4
Candidate RVA: 0x0004fa90
Raw residual: 16/61
Post-mask hard residual: 0/61
```

Build artifact:

```text
artifacts/otmatch/agent-add-delay-20260603
```

Build command used for the successful probe artifact:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-add-delay-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_ADD_TRAIL_DELAY_DAYS_20260603_WIP=1
```

Diff command used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00016380 -Size 0x3d `
  -CandidatePath artifacts\otmatch\agent-add-delay-20260603\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\agent-add-delay-20260603\otwin-match-candidates.map `
  -CandidateSymbol _OtAddTrailDelayDaysC10_00416380_Probe@4 `
  -DumpHex
```

Raw diff offsets:

```text
0x08, 0x09, 0x0a, 0x0b,
0x23, 0x24, 0x25, 0x26,
0x30, 0x31, 0x32, 0x33,
0x35, 0x36, 0x37, 0x38
```

Legal masks:

```text
8-11      g_journeyState absolute address operand
35-38     g_journeyState absolute address operand
48-51     g_trailEventRuntimeState immediate operand
53-56     helper-call rel32 operand
```

Do not carry forward the older coarse `48-56` mask if this row is promoted:
offset `0x34` is the unchanged `call` opcode and does not need a mask.

## Why C10 Closed

`C10` keeps the B19-style `register short updated_delay` temporary that makes
VC4 keep the requested delay in `CX` and current/updated delay in `AX`, but it
declares the journey pointer before the requested-delay local:

```cpp
register JourneyState_00416380_20260603* journey = g_journeyState;
register short requested_delay = days;
short current_delay = journey->delay_days;
register short updated_delay = current_delay;
```

That declaration order combines the previously split near misses:

- `Extra75` had the original `ESI`/`EDX` pointer ownership but AX/CX drift.
- `B19` had the original AX/CX 16-bit flow but swapped `EDX`/`ESI` pointer
  ownership.
- `C10` has both the original AX/CX flow and the original `ESI`/`EDX` pointer
  ownership.

Verified disassembly for `C10`:

```text
mov cx,word ptr [esp+4]
push esi
mov esi,dword ptr ds:[g_journeyState]
mov ax,word ptr [esi+94h]
add esi,94h
cmp cx,ax
jle +10h
add ax,cx
mov edx,dword ptr ds:[g_journeyState]
mov word ptr [esi],ax
or byte ptr [edx+5Ah],20h
push ecx
mov ecx,offset g_trailEventRuntimeState
call TrailCalendarState_00416380::OtAdvanceTrailCalendarDependency_RealCpp
pop esi
ret 4
```

## Probe Sweep

Temporary enabled-build raw residuals:

```text
C1   24/61
C2   27/61
C3   40/61
C4   27/61
C5   39/61
C6   22/61
C7   23/61
C8   24/61
C9   27/61
C10  16/61
C11  26/61
C12  40/61
C13  27/61
C14  40/61
C15  22/61
```

The manifest still points at `Extra75`; no manifest, backlog, scaffold, or
shared product TU was edited in this pass. `C10` is promotable once the owning
agent is allowed to update the manifest and move or enable the selected source
shape.

## Validation Notes

- Baseline build before adding the 2026-06-03 probe file succeeded in
  `artifacts/otmatch/agent-add-delay-20260603`.
- The successful final probe build used the same artifact path with
  `OTWIN_ENABLE_ADD_TRAIL_DELAY_DAYS_20260603_WIP=1`.
- `diff-symbol-disasm.ps1` confirmed instruction identity; only relocation,
  global-immediate, and direct-call operand bytes differ.
- A later no-macro build into
  `artifacts/otmatch/agent-add-delay-20260603-default` failed with
  `LINK : fatal error LNK1141` after unrelated dirty WIP files appeared in the
  tree. The successful C10 artifact above was not overwritten.
