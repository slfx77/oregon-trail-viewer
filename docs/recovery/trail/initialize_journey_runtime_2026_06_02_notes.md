# OtInitializeJourneyRuntime 2026-06-02 WIP Dossier

Target: `OtInitializeJourneyRuntime_0001a120`, `Oregon32.exe` RVA `0x0001a120`, VA `0x0041a120`, manifest size `0x12e` / 302 bytes. Current manifest candidate symbol is `_OtInitializeJourneyRuntime_0001a120_Wip`.

Current manifest row: `tools/otmatch/functions.vc40-real-cpp.csv` row 777 maps the function to `_OtInitializeJourneyRuntime_0001a120_Wip` and records a 2026-05-21 residual of `296/302` while replacing the emit scaffold.

Accepted scaffold evidence: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp` contains `OtInitializeJourneyRuntime_0001a120_Exact_RealCpp`, described as non-contiguous with 78 instructions. The byte stream has an FS:[0] EH prologue, two constructor cleanup states, a route-descriptor raw allocation, an inline delete cleanup funclet for the grave-site constructor, then weather-resource loading and post-init calls.

Ghidra evidence:
- `tools/ghidra/otwin32/output/onehundrednineteenth_graphics_decompile.c` labels the target and summarizes it as allocating the journey-state, route-descriptor, and grave-site runtime blocks, loading the shared weather resource, initializing the trail-event table, and loading the starting route descriptor.
- `tools/ghidra/otwin32/output/onehundredeighteenth_graphics_decompile.c` and `onehundredthirteenth_graphics_decompile.c` show the same body before/after naming.
- `tools/ghidra/otwin32/output/function_metrics_oregon32_exe.csv` reports `OtInitializeJourneyRuntime`, RVA `0x1a120`, size `0x12e`, 78 instructions, non-contiguous body count 289.

Semantic read:
- If `g_journeyState` (`DAT_00439d58`) is null, allocate `0x158` bytes through the C++ new path and run the journey/calendar constructor at `0x00419430`; store the returned pointer.
- If `g_activeRouteDescriptor` (`DAT_0043a094`) is null, allocate `0x13c` bytes.
- If `g_graveSiteRuntime` (`DAT_00439bd4`) is null, allocate `0x48` bytes, run the grave-site constructor at `0x00411ee0`, or store null on allocation failure.
- Load resource name `"WEATHER"` from `g_resourceModule` (`DAT_004390a8`) with resource type `0x4b0`, store the resource handle at `DAT_0043b698`, and lock it into `DAT_0043b69c`.
- Call `OtInitTrailEventTable` at `0x00418230`.
- If the journey block exists, call its default-state initializer at `0x0041a000`.
- If the route descriptor exists, call `OtLoadRouteDescriptor(0)` at `0x00424dd0` (`__stdcall` cleanup).
- If the grave-site runtime exists, call the epitaph/grave cache refresh at `0x00411fd0`.

Existing source mapping:
- `src/otwin/trail/copy_trail_date_names.cpp` promotes `0x00419430` as the constructor-like copy of day/month/year names.
- `src/otwin/_exact/strings/string_conversion.cpp` has semantic `GraveSiteRuntime_00411ee0::OtInitGraveSiteRuntime_RealCpp`, which sets the active grave index to `-1`.
- `src/otwin/_recovery/trail/trail_small_wip_byteclosed_candidates_20260525.cpp` contains prior shapes for `OtJourneyInitStateDefaults_0041a000` and `OtRefreshGraveEpitaphIniCache_00411fd0_20260525`.
- `src/otwin/trail/event_handlers.cpp` owns `g_resourceModule`, `g_activeRouteDescriptor`, `g_graveSiteRuntime`, and `g_cachedTrailResourceHandle`; `src/otwin/app/utility_stubs.cpp` owns `g_journeyState`.

WIP artifact: `src/otwin/_recovery/trail/initialize_journey_runtime_20260602_wip.cpp`. It is default-disabled behind `OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260602_WIP` and exposes `_OtInitializeJourneyRuntime_0001a120_20260602_Candidate` when enabled. The first candidate uses real C++ `new` expressions plus nontrivial constructors so VC4 can emit the same EH state/delete-funclet family as the original.

Focused validation:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-initjourney-20260602 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260602_WIP=1
```

The focused whole-candidate build without `/GX` succeeds, but the target emits no C++ EH frame and diffs at `297 / 302`. Applying `/GX` globally through `-ExtraCompileFlags` trips VC4 with `D2030 : INTERNAL COMPILER ERROR` before the first object is produced, so the useful validation path is a target-object-only `/GX` compile followed by relinking the focused object set:

```powershell
$out = Resolve-Path artifacts\otmatch\vc40-initjourney-20260602
$env:PATH = "C:\msdev\bin;$env:PATH"
$env:INCLUDE = "C:\msdev\include;C:\msdev\mfc\include"
$env:LIB = "C:\msdev\lib;C:\msdev\mfc\lib"
& C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX `
  /DOTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260602_WIP=1 `
  /Fo$out\src_otwin__recovery_trail_initialize_journey_runtime_20260602_wip.obj `
  src\otwin\_recovery\trail\initialize_journey_runtime_20260602_wip.cpp
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0001a120 -Size 0x12e `
  -CandidatePath artifacts\otmatch\vc40-initjourney-20260602\otwin-match-candidates-gx.dll `
  -CandidateMapPath artifacts\otmatch\vc40-initjourney-20260602\otwin-match-candidates-gx.map `
  -CandidateSymbol _OtInitializeJourneyRuntime_0001a120_20260602_Candidate `
  -DumpHex
```

Best result: `_OtInitializeJourneyRuntime_0001a120_20260602_Candidate` in `artifacts\otmatch\vc40-initjourney-20260602\otwin-match-candidates-gx.dll` diffs at `96 / 302` raw bytes. The EH prologue, local EH state stores, constructor delete funclet, allocation branches, post-init global tests, and route/grave/journey call shapes match. Removing the `register` hint from the weather module local did not change codegen. A target-object `/d2nosched` probe regressed to `152 / 302`, so this is not a useful close path.

Legal mask ranges for the best raw diff, once the instruction schedule is fixed:
- EH handler address: `0x0c-0x0f`.
- Direct call displacements: `0x2b-0x2e`, `0x4a-0x4d`, `0x69-0x6c`, `0x81-0x84`, `0x9b-0x9e`, `0xa6-0xa9`, `0xed-0xf0`, `0xfc-0xff`, `0x10d-0x110`, `0x11c-0x11f`.
- Global/data/IAT operands: `0x1d-0x20`, `0x56-0x59`, `0x5c-0x5f`, `0x71-0x74`, `0x77-0x7a`, `0xb8-0xbb`, `0xc3-0xc6` after weather schedule closure, `0xc8-0xcb`, `0xcf-0xd2`, `0xd7-0xda`, `0xdd-0xe0`, `0xe3-0xe6`, `0xe8-0xeb`, `0xf3-0xf6`, `0x102-0x105`, `0x113-0x116`.

Hard blocker bytes: the weather-resource setup has the right registers, immediates, and calls, but VC4 schedules the module load before the resource-type push. Original offsets `0x0bc-0x0c6` are `68 b0 04 00 00 8b 35 a8 90 43 00` (`push 0x4b0; mov esi,[g_resourceModule]`). The WIP emits `8b 35 <module> 68 b0 04 00 00` (`mov esi,[g_resourceModule]; push 0x4b0`). Diff offsets `0x0bc-0x0c5` are therefore non-maskable opcode/schedule drift, not relocation bytes.
