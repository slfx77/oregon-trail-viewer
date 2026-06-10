# Trail Divide Route Choice 0x1d400 WIP Notes

Target row:

- `FUN_0041d400_0001d400`
- Current manifest symbol: `_OtTrailDivideRouteChoice_0001d400_Wip`
- Original: `Oregon32.exe` RVA `0x0001d400`, size `0x00000237` (`567` bytes)
- Scoped WIP probe: `_OtTrailDivideRouteChoice_0001d400_20260605_Wip`
- Source: `src/otwin/_recovery/trail/trail_divide_route_choice_20260605_wip.cpp`

## Scope

The probe source is default-disabled behind
`OTWIN_ENABLE_TRAIL_DIVIDE_ROUTE_CHOICE_20260605_WIP`. Normal match-candidate
builds keep using the existing root drain-to-zero WIP row. I did not edit the
manifest, backlog, product translation units, or generated exact scaffolds.

## Recovered Semantics

The original routine is dialog initialization for the trail route choice UI.
The recovered shape is:

- Fetch `GetDialogBaseUnits` twice, using the low word as the horizontal dialog
  base unit and the high word as the vertical dialog base unit.
- Scale the dialog through the 0x401370 helper using its parent window.
- Read the current window rect, then query `"Status Dialog"` through the
  startup/profile helper at 0x401110.
- If no saved rect exists, center the dialog in its parent client rect after a
  `ClientToScreen` conversion. Otherwise use the saved rect position. Both
  paths call `SetWindowPos` with the current dialog width and height and flag
  `SWP_NOZORDER` (`4`).
- Scale child controls `0x10cc` through `0x10ee`, then scale control `300`.
- Allocate `0x50` bytes for two positioned-bitmap descriptors, initialize the
  first descriptor at offset `0` and the second at offset `0x28`.
- On allocation failure, show `"Can't allocate local memory"` with caption
  `"AboutDlgProc"`, call `PostQuitMessage(0)`, and return.
- On success, load bitmap descriptors `0x2826` and `0x2827`, store the state
  pointer with `SetWindowLongA(dialog, 8, state)`, resize control `300` from
  the first descriptor width/height, set focus to control `300`, and send
  message `0x0401` with `wParam == 300`.

## Measurements

Baseline active row:

- Build: `tools/otmatch/build-match-candidates.ps1 -Toolchain LegacyMsvc`
  succeeded with existing project warnings.
- Full manifest summary in the dirty WIP tree remained pre-existing red:
  `136/856` failures.
- Focused byte diff for the current active placeholder symbol
  `_OtTrailDivideRouteChoice_0001d400_Wip` was `551 / 567`.

Best default-disabled probe:

- Build command used:
  `tools/otmatch/build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40-trail-d400-wip -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags "/DOTWIN_ENABLE_TRAIL_DIVIDE_ROUTE_CHOICE_20260605_WIP=1"`
- Candidate artifact:
  `artifacts\otmatch\vc40-trail-d400-wip\otwin-match-candidates.dll`
- Candidate map:
  `artifacts\otmatch\vc40-trail-d400-wip\otwin-match-candidates.map`
- Candidate symbol:
  `_OtTrailDivideRouteChoice_0001d400_20260605_Wip`
- Candidate RVA: `0x00069980`
- Focused diff against `Oregon32.exe` RVA `0x0001d400`, size `0x237`:
  `544 / 567`

Probe history:

- The first semantic WIP body measured `546 / 567`.
- Reordering the success path to call `SetWindowLongA` before resizing the
  bitmap control improved the residual to `544 / 567`.
- A `/GX` probe did not introduce the original VC4 EH shape or improve the
  focused residual.
- A frame-pointer pragma probe changed the body to an EBP frame but worsened
  the residual to `550 / 567`; that source experiment was reverted.

## Residual Audit

This is not byte-identical and not legal-mask-only.

Legal-mask candidates, if the instruction structure were later aligned, would
include direct call displacements, IAT pointer operands, local string/data
addresses, and the local module-global operand used when loading descriptors.
Those do not explain the current residual because the hard differences are
structural:

- The original starts with a VC4 exception-registration prologue using
  `fs:[0]`, pushes handler `0x41d637`, uses an EBP frame, and restores
  `fs:[0]` in the common epilogue. The probe body is an ESP-framed function
  without the exception-registration frame.
- The original tracks constructor state at `[ebp-4]` and contains cleanup
  funclets for the two positioned-bitmap members. The probe emits direct
  constructor calls with no equivalent state writes or cleanup funclets.
- Register allocation differs in key regions: the original keeps the dialog in
  `esi`, dialog-unit height in `edi`, and the bitmap state in `ebx`; the probe
  uses a different live-register plan.
- Stack local layout differs throughout the rectangle and point calculations.
- The probe function ends at offset `0x204`; the requested 0x237-byte window
  therefore includes padding and following-object bytes in the candidate where
  the original still contains the EH tail/handler region.

Verdict: blocked at `544 / 567` raw residual. The semantic behavior is
captured closely enough for future shaping, but byte closure requires recreating
the original VC4 EH allocation/constructor cleanup shape, not just masking
relocations.
