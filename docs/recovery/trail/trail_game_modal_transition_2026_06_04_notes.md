# Trail Game Modal Transition WIP - 2026-06-04

Target: `FUN_00430180_00030180`, `Oregon32.exe` RVA `0x00030180`,
VA `0x00430180`, size `0x000001ac` (428 bytes).

Manifest row: `tools/otmatch/functions.vc40-real-cpp.csv` still points at
`_OtTrailGameModalTransition_00030180_Wip` with no masks. That symbol remains
the existing drain-to-0 scaffold and was not promoted or edited in this pass.

## Dossier

Ghidra names this as `FUN_00430180(HWND)`, called by the trail-game dialog proc
for `WM_INITDIALOG`.

Behavior recovered:

- Center the dialog over its parent using `GetWindowRect`, `GetParent`,
  `GetClientRect`, `ClientToScreen`, and `SetWindowPos(..., 4)`.
- Allocate `0x13a` bytes through the VC4 operator-new wrapper and construct a
  `TrailGameScoreList_0042fc30`.
- On successful construction, call
  `TrailGameScoreList_0042fc30::LoadScoreListTrailMicro6()`.
- On allocation/construct failure, show `"Can't allocate memory for the list box."`
  with an empty caption.
- Store the list pointer in dialog extra offset `8`.
- Measure text height and create a `LISTBOX` child at `(10, 10)`, width
  `((-10 - GetSystemMetrics(SM_CXVSCROLL)) * 2 - window.left) + window.right`,
  height `tmHeight * 10`.
- Add one `LB_ADDSTRING` message per score entry.

Important byte-shape fact: the original has VC4 `/GX` new-cleanup EH surface.
The raw allocation pointer is kept in `[ebp-28h]`; EH state `[ebp-4]` is set
around the constructor call and reset after construction.

## Retained WIP

Source: `src/otwin/_recovery/trail/trail_game_modal_transition_20260604_wip.cpp`.

The file is default-disabled:
`OTWIN_ENABLE_TRAIL_GAME_MODAL_TRANSITION_20260604_WIP` defaults to `0`.

Best retained candidate:
`_OtTrailGameModalTransition_00030180_20260604_Wip`.

The candidate uses readable C++ with a class-local `operator new` forwarding to
`OtAllocateNewBlock_RealCpp`, a constructor clearing the score-entry storage,
and the recovered dialog/listbox initialization logic. It deliberately uses a
suffixed symbol so the manifest-owned scaffold symbol is not duplicated during
normal builds.

## Validation

The workspace was dirty before this pass, including manifest/tool/build-script
work and many unrelated WIP files. Those were treated as baseline.

First full build to the long path failed at link:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\modal_transition_20260604_baseline -DefaultOptimization /Od -SemanticOptimization /O1
LINK : fatal error LNK1141: failure during build of exports file
```

The same directory has short alias `O:\a\MODAL_~1`; using that alias allowed the
full candidate image to link.

Dirty baseline full build:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\MODAL_~1\b -DefaultOptimization /Od -SemanticOptimization /O1
```

Dirty baseline manifest summary:

```text
match: 459
mismatch: 397
```

Baseline one-symbol diffs from `a\MODAL_~1\b`:

- Manifest scaffold `_OtTrailGameModalTransition_00030180_Wip`: `425 / 428`.
- Prior semantic cluster candidate `_OtTrailGameModalTransitionCandidate_00030180`:
  `415 / 428`.

Default-disabled verification after adding the assigned file:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\MODAL_~1\d0 -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: linked successfully. The new TU is inert by default.

Final enabled build:

```text
powershell -NoProfile -ExecutionPolicy Bypass -Command "& tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\MODAL_~1\e4 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_TRAIL_GAME_MODAL_TRANSITION_20260604_WIP=1','/GX')"
```

Final diff:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00030180 -Size 0x000001ac -CandidatePath a\MODAL_~1\e4\otwin-match-candidates.dll -CandidateMapPath a\MODAL_~1\e4\otwin-match-candidates.map -CandidateSymbol _OtTrailGameModalTransition_00030180_20260604_Wip -DumpHex
Differences: 140 / 428
Candidate RVA: 0x00063180
```

Final byte/disassembly artifacts:

- `a\modal_transition_20260604_final_bytes.txt`
- `a\modal_transition_20260604_final_disasm.txt`
- `a\MODAL_~1\e4\otwin-match-candidates.dll`
- `a\MODAL_~1\e4\otwin-match-candidates.map`

Regressed probes:

- Explicit width lifetime / precomputed height: `184 / 428`.
- Predeclared index plus register listbox: `198 / 428`.

## Mask Review

No byte-identical or legal-mask-only candidate was found.

The retained best matches the prologue, centering path, allocation/EH skeleton,
message-box branch shape, `SetWindowLongA`/DC/text-metric path, and epilogue
shape apart from address operands until the listbox sizing tail.

Address/direct-call operand ranges that are legal in the aligned matching
prefix:

- `0x0c-0x0f`: VC4 EH handler address operand.
- `0x28-0x2b`: `GetWindowRect` IAT operand.
- `0x33-0x36`: first `GetParent` IAT operand.
- `0x3a-0x3d`: `GetClientRect` IAT operand.
- `0x6d-0x70`: second `GetParent` IAT operand.
- `0x74-0x77`: `ClientToScreen` IAT operand.
- `0xb1-0xb4`: `SetWindowPos` IAT operand.
- `0xbb-0xbe`: direct allocation call displacement.
- `0xda-0xdd`: direct constructor call displacement.
- `0xee-0xf1`: direct `LoadScoreListTrailMicro6` call displacement.
- `0xf7-0xfa`: empty caption/string address operand.
- `0xfc-0xff`: allocation-failure string address operand.
- `0x103-0x106`: failure-path `GetParent` IAT operand.
- `0x10a-0x10d`: `MessageBoxA` IAT operand.
- `0x114-0x117`: `SetWindowLongA` IAT operand.
- `0x11b-0x11e`: `GetDC` IAT operand.
- `0x128-0x12b`: `GetTextMetricsA` IAT operand.

Hard blocker starts at the listbox sizing/creation tail:

- Original pushes `ReleaseDC` args, then seeds `EBX` with `-10` before the
  `ReleaseDC` call returns; candidate delays width setup until after
  `GetSystemMetrics`.
- Original keeps width in `EBX`, computes height in `EAX`, then pushes
  `CreateWindowExA` args in the `param, instance, menu, parent, height, width`
  schedule. Candidate pushes `param`/`instance` earlier and computes height and
  width through `EDX`/`ECX`.
- Original zeroes `ESI` for the listbox population counter before
  `CreateWindowExA`, moves the created listbox HWND into `EBX`, and sends
  messages through `EBX`. Candidate keeps the listbox in `ESI` and the counter
  in `EBX`.

Because those are instruction schedule/register-role differences, the current
candidate is not mask-valid and must not be promoted.
