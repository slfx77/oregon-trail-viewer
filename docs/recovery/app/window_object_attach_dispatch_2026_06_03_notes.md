# FUN_00405a40 / Window Object Attach Dispatch

Date: 2026-06-03

## Scope

- Manifest row: `FUN_00405a40_00005a40`, `Oregon32.exe`, VA `0x00405a40`,
  RVA `0x00005a40`, size `0x00000179`.
- Current manifest candidate:
  `_OtWindowObjectAttachDispatch_00005a40_Wip`.
- Current manifest source:
  `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`, where the row is
  still the drain stub `flags[4] = hwnd; return hwnd != 0;`.
- Exact scaffold source:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`,
  `FUN_00405a40_00005a40_Exact_RealCpp`.
- Write scope observed: only this notes file and
  `src/otwin/_recovery/app/window_object_attach_dispatch_20260603_wip.cpp`.
  No manifest, backlog, generated exact, product source, or shared recovery
  file edits.

## Dossier

- Existing backlog/manifest note records a `367/377` residual from the
  drain-to-zero WIP placeholder.
- Related product source:
  `src/otwin/app/window_object_dispatch.cpp` closes nearby
  `OtDispatchStoredWindowObject_00405980_RealCpp`.
- Targeted Ghidra decompile to `%TEMP%` covered:
  - `FUN_00405000`, the nearby main-window menu-state router.
  - `FUN_00405980`, stored window-object dispatch.
  - `FUN_00405a40`, this attach/startup helper.
  - `FUN_00405bb9`, the EH cleanup thunk that tail-calls the
    `0x00404730` runtime-object destructor.
- Related recovery probe:
  `src/otwin/_recovery/root/main_window_owned_resource_eh_probe.cpp` documents
  the `[ebp-0xd0]` cleanup-object shape used by the `0x405bb9` thunk.

## Recovered Behavior

The function is a `__stdcall` WinMain-style attach helper:

1. If `previous_instance != 0`, install and pass the `0x00405a00`
   enumeration callback to `EnumWindows`.
2. If the enumeration found a previous window, replace it with
   `GetLastActivePopup(window)`, then `ShowWindow(window, 1)` and
   `SetActiveWindow(window)`.
3. Return `0` for the secondary-instance path.
4. For the first instance, save the module handle, previous-instance value,
   and initial show command in globals.
5. Load the executable path into the 0x50-byte global directory buffer.
6. Walk backward to the last backslash and null-terminate after it, preserving
   the trailing slash.
7. Allocate `strlen(directory) + 10`, copy the directory, append
   `"oregon.hlp"`, and store the help-file path global.
8. Construct the stack main-window/runtime object at `[ebp-0xd0]`, run the
   application message pump at `0x00402ed0`, destroy the runtime object through
   the `0x00405bb9` cleanup thunk, and return the pump result.

## Original Byte Shape

Key original disassembly constraints:

- `/GX` EH prologue:
  `mov eax, fs:[0]`, `push -1`, push handler `0x00405bc4`, install
  `fs:[0]`, then `sub esp, 0xc4`.
- The `previous_instance` parameter is loaded before stack allocation and
  branches first to the secondary-instance path.
- Secondary-instance path stores the callback pointer in `DAT_0043b520`, calls
  `EnumWindows(FUN_00405a00, previous_instance)`, and uses globals around
  `DAT_0043b4b4`.
- First-instance path schedules the first `GetModuleFileNameA` arguments before
  all global stores complete:
  `push 0x50`, `push DAT_0043b528`, store module, push module, seed `edi`
  with the directory buffer, store previous/show globals, then call the import.
- The path trimming and help-path copy are VC4 intrinsic string loops:
  `repne scasb` for `strlen`, a backward scan for `'\\'`, `operator new`,
  inline `strcpy`, then inline `strcat`.
- The runtime object is constructed with `lea ecx, [ebp-0xd0]; call 0x004044f0`,
  EH state `[ebp-4] = 0`, message pump call `0x00402ed0`, state reset to `-1`,
  result stored at `[ebp-0x10]`, cleanup thunk call `0x00405bb9`, and common
  EH epilogue return.

## WIP Source

WIP source:
`src/otwin/_recovery/app/window_object_attach_dispatch_20260603_wip.cpp`.

The file is default-disabled with
`OTWIN_ENABLE_WINDOW_OBJECT_ATTACH_DISPATCH_20260603_WIP`; normal match builds
leave the active manifest symbol untouched. Focused probes should compile with
`/DOTWIN_ENABLE_WINDOW_OBJECT_ATTACH_DISPATCH_20260603_WIP=1 /GX`.

Candidate symbol:

```text
_OtWindowObjectAttachDispatch_00005a40_20260603_Wip@16
```

Current manifest symbol:

```text
_OtWindowObjectAttachDispatch_00005a40_Wip
```

Exact scaffold symbol:

```text
_FUN_00405a40_00005a40_Exact_RealCpp
```

## Focused Closure

Artifact directory:

```text
a/wagx2
```

Focused build command:

```text
& .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wagx2 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_WINDOW_OBJECT_ATTACH_DISPATCH_20260603_WIP=1','/GX')
```

Build result:

```text
Exit code 0. Candidate DLL and map produced at a\wagx2\otwin-match-candidates.dll
and a\wagx2\otwin-match-candidates.map.
```

Default-disabled build command:

```text
& .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wadis -DefaultOptimization /Od -SemanticOptimization /O1
```

Default-disabled build result:

```text
Exit code 0. Candidate DLL and map produced at a\wadis\otwin-match-candidates.dll
and a\wadis\otwin-match-candidates.map. `rg` confirmed
`OtWindowObjectAttachDispatch_00005a40_20260603` is absent from the map when
the WIP macro is not enabled.
```

The first attempted focused build to
`artifacts\otmatch\window_object_attach_dispatch_20260603` compiled but failed
at link with `The filename or extension is too long` because the current
checkout has many WIP source objects and the longer output directory pushed the
link command over the Windows command-line limit. Rebuilding to `a\wagx2`
avoided that path-length issue.

Raw diff before masks:

```text
Differences: 103 / 377
All diff offsets: 0xc, 0xd, 0xe, 0xf, 0x2a, 0x2b, 0x2c, 0x2d,
0x2e, 0x2f, 0x30, 0x31, 0x34, 0x35, 0x36, 0x37, 0x3a, 0x3b,
0x3c, 0x3d, 0x3f, 0x40, 0x41, 0x42, 0x5f, 0x60, 0x61, 0x62,
0x66, 0x67, 0x68, 0x69, 0x6d, 0x6e, 0x6f, 0x70, 0x73, 0x74,
0x75, 0x76, 0x7a, 0x7b, 0x7c, 0x7d, 0x86, 0x87, 0x88, 0x89,
0x8c, 0x8d, 0x8e, 0x8f, 0x92, 0x93, 0x94, 0x95, 0x97, 0x98,
0x99, 0x9a, 0x9f, 0xa0, 0xa1, 0xa2, 0xa5, 0xa6, 0xa7, 0xa8,
0xc0, 0xc1, 0xc2, 0xc3, 0xcf, 0xd0, 0xd1, 0xd2, 0xd5, 0xd6,
0xd7, 0xd8, 0xe8, 0xe9, 0xea, 0xeb, 0xee, 0xef, 0xf0, 0xf3,
0xf4, 0xf5, 0xf6, 0x11c, 0x11d, 0x11e, 0x11f, 0x152, 0x153,
0x154, 0x155, 0x15e, 0x15f, 0x160, 0x161
```

Temporary one-row manifest verification with the masks below passed:

```text
All function ranges matched: 1/1
  match: 1
```

## Legal Masks

Use manifest decimal ranges:

```text
12-15 42-49 52-55 58-61 63-66 95-98 102-105 109-112 115-118 122-125 134-137 140-143 146-149 151-154 159-162 165-168 192-195 207-210 213-216 232-235 238-241 243-246 284-287 338-341 350-353
```

Rationale:

- `12-15`: VC4 EH handler immediate pushed by the `/GX` prologue.
- `42-49`: previous-instance callback global absolute operand and callback
  immediate.
- `52-55`: callback immediate passed to `EnumWindows`.
- `58-61`: `EnumWindows` IAT operand.
- `63-66`: previous-instance window global load.
- `95-98`: `GetLastActivePopup` IAT operand.
- `102-105`: previous-instance window global store.
- `109-112`: `ShowWindow` IAT operand.
- `115-118`: previous-instance window global reload.
- `122-125`: `SetActiveWindow` IAT operand.
- `134-137`, `146-149`, `192-195`, `207-210`, `213-216`,
  `232-235`: application-directory global operands.
- `140-143`: application-module global store.
- `151-154`: previous-instance global store.
- `159-162`: initial-show-command global store.
- `165-168`: `GetModuleFileNameA` IAT operand.
- `238-241`: direct `operator new` call displacement.
- `243-246`: help-file path global store.
- `284-287`: help-file name string operand.
- `338-341`: direct runtime-object constructor call displacement.
- `350-353`: direct message-pump call displacement.

All other bytes, including the EH stack shape, branch layout, string loops,
object stack address, local EH state writes, cleanup-thunk call, and epilogue,
match instruction-for-instruction.
