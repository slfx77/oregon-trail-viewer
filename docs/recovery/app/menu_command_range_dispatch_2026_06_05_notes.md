# Menu Command Range Dispatch 0x00404b30 Notes

Target:

- Original: `FUN_00404b30_00004b30`, Oregon32.exe RVA `0x00004b30`, size `0x285`.
- WIP source: `src/otwin/_recovery/app/menu_command_range_dispatch_20260605_wip.cpp`.
- Candidate symbol: `?OtMenuCommandRangeDispatch_00004b30_20260605_Wip@MenuCommandRangeDispatch_00404b30_20260605@@QAEHIJ@Z`.

Baseline context:

- Provided verified baseline: `724/856`, with `132` WIP mismatches.
- Provided current reccmp report:
  `artifacts/otmatch/vc40/reccmp-wip-current-20260605-advance-trail-animation/otmatch-reccmp-report.json`.
- Provided residual dashboard:
  `artifacts/otmatch/vc40/wip-residuals-current-20260605-advance-trail-animation/wip-residual-dashboard.csv`.
- Existing manifest WIP row mapped `_OtMenuCommandRangeDispatch_00004b30_Wip` to a scaffold-like helper with broad residual.

Recovered behavior:

- Dispatches command IDs `0x64` through `0x69` after masking the command to 16 bits.
- `0x64`: posts `0x046e`, or `0x047c` if the close-confirmation state is active.
- `0x65`: confirms pending close transitions when needed, ensures the scratch buffer, runs the load-saved-game dialog, posts `0x0472` on success, and releases the cached global handle on cancel/failure.
- `0x66`: notifies the active screen dialog with `0x0465`, runs the save-game-path helper, clears the save refresh flag, and posts `0x0467`.
- `0x67`: same active-dialog notification shape, runs the saved-game text export helper, clears the text refresh flag, and posts `0x0467`.
- `0x68`: blocks on close-confirmation state, otherwise confirms the state transition, destroys the active screen dialog, and posts `0x046d`.
- `0x69`: blocks on close-confirmation state, confirms state transition, optionally confirms close transition, and destroys the main window; if transition confirmation is rejected, it still confirms close transition for states `0x0d`, `0x0b`, or `0x0c`.

Final probe:

```text
Output directory: a/menu_command_range_dispatch_20260605_probe9
Candidate DLL:    a/menu_command_range_dispatch_20260605_probe9/otwin-match-candidates.dll
Candidate MAP:    a/menu_command_range_dispatch_20260605_probe9/otwin-match-candidates.map
Candidate RVA:    0x000387c0
Candidate VA:     0x100387c0
Raw residual:     146 / 645
```

Artifacts:

- `a/menu_command_range_dispatch_20260605_probe9/build.log`
- `a/menu_command_range_dispatch_20260605_probe9/probe9-byte-diff.txt`
- `a/menu_command_range_dispatch_20260605_probe9/probe9-disasm-diff.txt`
- `a/menu_command_range_dispatch_20260605_probe9/probe9-mask-ranges-decimal.txt`

Key byte-shape fix:

- Early probes emitted `mov edi,[IsWindow]` before `mov eax,[g_activeScreenDialogWindow]` in cases `0x66` and `0x67`.
- The original loads the active-dialog global first, then caches `IsWindow` in `edi`.
- Calling `IsWindow(g_activeScreenDialogWindow)` directly, rather than assigning the import to a local function pointer, made VC4 cache the repeated imported call in `edi` while preserving the original load order:
  - Original `00404C0F`: `A1 ...`; `00404C14`: `8B 3D ...`; `push eax`; `call edi`.
  - Original `00404C7C`: `A1 ...`; `00404C81`: `8B 3D ...`; `push eax`; `call edi`.

Legal mask ranges:

```text
28-31 35-38 58-61 80-83 94-97 117-120 149-151 154-156
174-176 200-203 212-215 224-227 230-233 244-247 258-261
267-268 280-283 289-292 307-310 321-324 333-336 339-342
353-356 367-370 376-377 389-392 398-401 416-419 430-433
444-447 467-470 481-482 496-498 515-518 529-532 552-555
566-567 595-597 605-608 634-636
```

Mask justification:

- Jump table operand: `28-31`.
- Direct helper `E8 rel32` operands: `35-38`, `94-97`, `149-151`, `154-156`, `174-176`, `212-215`, `267-268`, `376-377`, `444-447`, `481-482`, `496-498`, `529-532`, `566-567`, `595-597`, `634-636`.
- USER32 IAT operands for `PostMessageA`, `SendMessageA`, `IsWindow`, and `DestroyWindow`: `58-61`, `80-83`, `117-120`, `200-203`, `230-233`, `258-261`, `321-324`, `339-342`, `367-370`, `430-433`, `467-470`, `515-518`, `552-555`, `605-608`.
- Absolute data/global operands for active-dialog and refresh flags: `224-227`, `244-247`, `280-283`, `289-292`, `307-310`, `333-336`, `353-356`, `389-392`, `398-401`, `416-419`.

Status:

- `probe9` is legal-mask-only; no non-maskable byte blocker remains in the candidate stream.
- The WIP TU remains default-disabled behind `OTWIN_ENABLE_MENU_COMMAND_RANGE_DISPATCH_20260605_WIP`.
- Per task constraint, no manifest, backlog, product TU, or generated exact scaffold was edited.
