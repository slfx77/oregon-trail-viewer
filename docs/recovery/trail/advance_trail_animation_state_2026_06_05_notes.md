# OtAdvanceTrailAnimationState_0002d490 2026-06-05 Notes

Target:

- Manifest row: `OtAdvanceTrailAnimationState_0002d490`
- Original: `Oregon32.exe`, VA `0x0042d490`, RVA `0x0002d490`, size `0x140`
- Current manifest symbol: `_OtAdvanceTrailAnimationState_0002d490_Wip`
- New isolated WIP TU: `src/otwin/_recovery/trail/advance_trail_animation_state_20260605_wip.cpp`
- Enable macro: `OTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260605_WIP`

Scope:

- No manifest, backlog, generated exact scaffold, or product TU edits.
- The new TU is default-disabled. A default scratch build in
  `a\advance_trail_animation_state_20260605_default` still selects
  `_OtAdvanceTrailAnimationState_0002d490_Wip` at candidate RVA `0x000514c0`
  and measures `309 / 320` raw residual.
- Full default scratch summary stayed at the current WIP baseline:
  `133 / 856` failures.

## Result

Found a legal-mask-only source candidate:

- Symbol:
  `?OtAdvanceTrailAnimationStateWip17_20260605_RealCpp@TrailAnimationState_0002d490_20260605@@QAEXPAX@Z`
- Artifact dir: `a\advance_trail_animation_state_20260605_p1`
- Candidate RVA: `0x00056e10`
- Raw diff: `57 / 320`
- Masked scratch manifest result:
  `All function ranges matched: 1/1`
- Scratch mask manifest:
  `a\advance_trail_animation_state_20260605_probe\wip17-mask-manifest.csv`

The old blocker was the route flag low-byte test. Prior variants either folded
the readable word load into `test byte ptr [eax+5Ah],30h` or expanded into
word-mask/compare drift. A scratch VC4 probe showed that spelling the low-byte
test as two independent bit checks:

```cpp
if (((unsigned char)route_flags & 0x10) == 0 &&
    ((unsigned char)route_flags & 0x20) == 0) {
```

forces the desired full-function instruction shape:

```text
66 8b 40 5a    mov ax,word ptr [eax+5Ah]
a8 30          test al,30h
```

`diff-symbol-disasm.ps1` confirms the full `Wip17` instruction stream is
aligned with the original. The remaining bytes are only rel32 direct-call
displacements and absolute global/data operands.

## Legal Mask Ranges

Proposed decimal mask ranges:

```text
8-11 25-28 31-34 81-84 93-96 117-120 143-146 157-160
176-179 183-186 208-211 215-218 225-228 232-235 265-268
278-281 308-311
```

Hex mapping and justification:

- `0x08-0x0b`: direct call displacement to recompute trail travel metrics.
- `0x19-0x1c`: direct call displacement to compute progress range.
- `0x1f-0x22`: absolute operand for `g_trailProgressStopPending`.
- `0x51-0x54`: direct call displacement to check stop transition.
- `0x5d-0x60`: absolute operand for `g_trailProgressStopPending`.
- `0x75-0x78`: absolute operand for `g_journeyState`.
- `0x8f-0x92`: absolute operand for `g_activeRouteDescriptor`.
- `0x9d-0xa0`: direct call displacement to handle trail scene stop.
- `0xb0-0xb3`: direct call displacement to advance river crossing state.
- `0xb7-0xba`: absolute operand for `g_journeyState`.
- `0xd0-0xd3`: direct call displacement to overlay start phase.
- `0xd7-0xda`: direct call displacement to overlay completion phase.
- `0xe1-0xe4`: direct call displacement to flagged transition phase.
- `0xe8-0xeb`: direct call displacement to can-advance predicate.
- `0x109-0x10c`: direct call displacement to refresh status panel.
- `0x116-0x119`: direct call displacement to can-advance predicate.
- `0x134-0x137`: direct call displacement to advance the progress meter.

These are legal because the opcode/register/branch/stack shape is already
byte-identical outside address-bearing operands.

## Commands And Artifacts

Focused build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\advance_trail_animation_state_20260605_p1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags @('/DOTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260605_WIP=1')
```

Raw/disasm diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002d490 -Size 0x140 `
  -CandidatePath a\advance_trail_animation_state_20260605_p1\otwin-match-candidates.dll `
  -CandidateMapPath a\advance_trail_animation_state_20260605_p1\otwin-match-candidates.map `
  -CandidateSymbol "?OtAdvanceTrailAnimationStateWip17_20260605_RealCpp@TrailAnimationState_0002d490_20260605@@QAEXPAX@Z"
```

Scratch probe source:

- `a\advance_trail_animation_state_20260605_probe\route_flag_codegen.cpp`
- `a\advance_trail_animation_state_20260605_probe\route_flag_codegen.obj`

Verifier output artifacts:

- `a\advance_trail_animation_state_20260605_probe\wip17-diff-bytes.txt`
- `a\advance_trail_animation_state_20260605_probe\wip17-diff-disasm.txt`
- `a\advance_trail_animation_state_20260605_probe\wip17-mask-match.txt`

Reccmp:

- Current supplied reccmp report still ranks the manifest WIP symbol at
  `matching = 0.06896551724137931`, recomp `0x100514c0`, in
  `artifacts\otmatch\vc40\reccmp-wip-current-20260605-welcome-loss\otmatch-reccmp-report.json`.
- A one-row scratch reccmp selection was generated for `Wip17` at
  `a\advance_trail_animation_state_20260605_probe\reccmp-wip17\otmatch-reccmp-selection.csv`.
- Fresh reccmp execution did not run because `reccmp-reccmp` is not on PATH and
  the Python module probe did not find `reccmp`. The adapter did generate the
  annotation and selection files before failing at executable discovery.

Promotion status:

- Not promoted in this pass because the requested scope forbids manifest,
  backlog, generated scaffold, or product TU edits.
- Candidate is ready for main-agent promotion serialization: use the `Wip17`
  symbol, the legal mask ranges above, and rerun full verification after the
  manifest row is updated.
