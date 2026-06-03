# OtRunIllnessEvent_00017b90 WIP Notes

## Target

- Function: `OtRunIllnessEvent_00017b90`
- Original: `Oregon32.exe` VA `0x00417b90`, RVA `0x00017b90`
- Size: `0x24c` bytes
- Current manifest symbol: `_OtRunIllnessEvent_00017b90_Wip`
- Isolated WIP source:
  `src/otwin/_recovery/trail/run_illness_event_20260603_wip.cpp`

## Current Status

The WIP TU was added default-disabled behind:

```text
/DOTWIN_ENABLE_RUN_ILLNESS_EVENT_20260603_WIP=1
```

Candidate symbols present in the source:

```text
?OtRunIllnessEvent_20260603_Wip@TrailEventRunner_00417b90_20260603@@QAEXXZ
?OtRunIllnessEventAlt2_20260603_Wip@TrailEventRunner_00417b90_20260603@@QAEXXZ
```

`Alt2` is the intended first candidate because it keeps the prime-context
member call at the original first-call position after `this` is copied to the
event local.

No enabled candidate was compiled or linked before the probe was stopped, so
there is no candidate RVA, raw residual, or legal mask set yet. Mask-closed:
no.

## Validation Context

The pre-edit/default baseline build was attempted with:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-run-illness-baseline-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

It compiled the current source set, then failed at the final link step with:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

That failure was present before this WIP TU existed and appears to be shared
worktree state, not an illness-WIP result.

Useful focused validation command once probing resumes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -Command "& tools\otmatch\build-match-candidates.ps1 `
    -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
    -OutputDirectory artifacts\otmatch\vc40-run-illness-enabled-20260603 `
    -DefaultOptimization /Od -SemanticOptimization /O1 `
    -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_ILLNESS_EVENT_20260603_WIP=1')"
```

If the shared full link still fails, compile the TU to an object and use a
focused `/FORCE:UNRESOLVED` link before running `diff-symbol-bytes.ps1` against
the `Alt2` symbol.

## Blocker

Stopped before candidate validation at user request. Current concrete blocker
is lack of an enabled candidate diff; the only verified toolchain issue so far
is the preexisting full-link `LNK1141` baseline failure.
