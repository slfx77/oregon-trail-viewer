# Main Window Message Router 2026-06-05 Notes

Target: `FUN_00405000_00005000` / `_OtMainWindowMessageRouter_00005000_Wip`

- Module: `Oregon32.exe`
- Original RVA: `0x00005000`
- Size: `0x000002e1` / `737` bytes
- Current baseline context from handoff: `724/856`, `132` WIP mismatches
- Current report: `artifacts/otmatch/vc40/reccmp-wip-current-20260605-advance-trail-animation/otmatch-reccmp-report.html`
- Residual dashboard: `artifacts/otmatch/vc40/wip-residuals-current-20260605-advance-trail-animation/wip-residual-dashboard.csv`
- Existing active scaffold symbol: `_OtMainWindowMessageRouter_00005000_Wip` from `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`

## Checkpoint

Created a default-disabled focused WIP TU:

- `src/otwin/_recovery/app/main_window_message_router_20260605_wip.cpp`
- Enable macro for focused builds only: `OTWIN_ENABLE_MAIN_WINDOW_MESSAGE_ROUTER_20260605`
- Focused candidate symbol:
  `?OtMainWindowMessageRouter_00005000_20260605_Wip@MainWindowMessageRouterState_00405000_20260605@@QAEXPAX@Z`

The source uses a member `__thiscall` shape so `ecx` is the main-window state object and the stack parameter is the menu handle. It intentionally does not publish a plain `_OtMainWindowMessageRouter_00005000_Wip` replacement.

## Imports

Decoded original IAT slots used by the function:

- `0x0043d624`: `IsMenu`
- `0x0043d628`: `EnableMenuItem`
- `0x0043d5cc`: `IsWindow`
- `0x0043d5a4`: `SendMessageA`
- `0x0043d620`: `IsClipboardFormatAvailable`

## Original Shape

The original prologue is:

```asm
push ebx
push esi
mov  esi,[esp+0Ch]
push edi
push ebp
mov  edi,ecx
push esi
call dword ptr ds:[0043D624h]
```

and the function returns with `ret 4`.

Recovered object fields:

- `[this + 0x08]`: screen/menu state selector
- `[this + 0x10]`: active child window handle

Primary switch table:

- Table RVA `0x000052e4`
- State index table RVA `0x00005304`
- Index bytes for states `0..11`: `0,0,1,2,2,2,3,3,4,4,5,6`

Primary `EnableMenuItem` flags for menu items `0x64..0x69`:

- default/out of range: `0,0,1,0,1,0`
- states `0,1`: `1,1,1,1,1,1`
- state `2`: `0,0,1,1,1,0`
- states `3,4,5`: `1,0,1,1,0,0`
- states `6,7`: `1,1,0,0,0,0`
- state `10`: `1,1,0,0,0,1`
- states `8,9,11`: `1,1,0,0,1,1`

Secondary switch:

- Table RVA `0x00005310`
- States `0,1`: enable `0x78,0x79,0x7a,0x7b,0x7c,0x7d,0x82,0x83,0x84,0x85`
- States `2,3`: disable the same set
- Default: enable `0x78`; disable the rest of that set

Final dynamic group:

- Unless screen state is `10`, disable `0x6e..0x72` and return.
- If state is `10` but `[this + 0x10]` is not a valid window, disable `0x6e..0x72` and return.
- `SendMessageA(child, 0xc6, 0, 0)` controls `0x6e`: nonzero enables, zero disables.
- `SendMessageA(child, 0xb0, 0, 0)` controls `0x6f`, `0x70`, and `0x72`: positive enables, non-positive disables.
- `IsClipboardFormatAvailable(1)` controls `0x71`: nonzero enables, zero disables.

## Verification

Focused enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\main_window_message_router_20260605_final `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags @('/DOTWIN_ENABLE_MAIN_WINDOW_MESSAGE_ROUTER_20260605')
```

Focused diff commands:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath a\inspect\Oregon32.exe -OriginalRva 0x5000 -Size 0x2e1 `
  -CandidatePath a\main_window_message_router_20260605_final\otwin-match-candidates.dll `
  -CandidateMapPath a\main_window_message_router_20260605_final\otwin-match-candidates.map `
  -CandidateSymbol '?OtMainWindowMessageRouter_00005000_20260605_Wip@MainWindowMessageRouterState_00405000_20260605@@QAEXPAX@Z'
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath a\inspect\Oregon32.exe -OriginalRva 0x5000 -Size 0x2e1 `
  -CandidatePath a\main_window_message_router_20260605_final\otwin-match-candidates.dll `
  -CandidateMapPath a\main_window_message_router_20260605_final\otwin-match-candidates.map `
  -CandidateSymbol '?OtMainWindowMessageRouter_00005000_20260605_Wip@MainWindowMessageRouterState_00405000_20260605@@QAEXPAX@Z' `
  -CandidateObjectDirectory a\main_window_message_router_20260605_final
```

Results:

- Candidate RVA: `0x00038640`
- Raw differences: `430 / 737`
- Byte diff: `a/main_window_message_router_20260605_final/diff-bytes.txt`
- Disasm diff: `a/main_window_message_router_20260605_final/diff-disasm.txt`
- Build log: `a/main_window_message_router_20260605_final/build.log`
- Enabled symbol check: `a/main_window_message_router_20260605_final/enabled-symbol-check.txt`

Disabled sanity build:

- Output: `a/main_window_message_router_20260605_disabled`
- Build log: `a/main_window_message_router_20260605_disabled/build.log`
- Exact focused symbol check records no match: `a/main_window_message_router_20260605_disabled/disabled-symbol-check.txt`
- The pre-existing root scaffold `_OtMainWindowMessageRouter_00005000_Wip` remains present from `scaffold_drain_to_0_wip.cpp`.

## Attempt History

- `p1`: fastcall/free-function shape, `546 / 737`
- `p2`: member shape with cached `this` state pointer, `546 / 737`
- `p3`: member shape using direct member field references, `430 / 737`
- `p4`: comma-assignment and inverted dynamic tail, `441 / 737`
- `p5`: p3 primary/secondary with inverted dynamic tail, `441 / 737`
- `final`: restored p3 source shape, `430 / 737`

## Mask Status

No legal-mask-only candidate was found.

Legal mask ranges proposed: none. The remaining differences are not limited to expected relocation/import-address bytes or harmless padding. They are instruction layout and control-flow scheduling differences inside the function body.

## Non-Maskable Blocker

The readable C++ shape recovers the behavior and the entry register contract, but VC4 does not emit the same tail-shared menu-call layout from this source:

- The original primary switch shares call suffixes by pushing the next flag then jumping into later labels that finish the `EnableMenuItem(menu,item,flag)` call.
- The focused C++ candidate duplicates several complete calls instead of reusing those suffixes.
- In the primary cases, the original commonly emits `push flag; mov ebx,[EnableMenuItem]; push item; push menu; call ebx`, while the candidate tends to load the function pointer before the first flag push in each duplicated case.
- The final state-10 dynamic block remains differently scheduled. The original keeps `edi` as `this`, reloads `[edi+0x10]` for probes, emits the valid path before the shared disabled tail, and places the disabled `0x6e..0x72` block at the end. C++ variants that inverted the source branch moved closer in intent but worsened the raw byte count.

The checkpoint should stay disabled until a lower-level source pattern, helper factoring, or controlled handwritten exact island can reproduce the original tail-sharing layout.
