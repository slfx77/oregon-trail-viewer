# OtCreateInitHuntDialogState 0x004122b0 reccmp notes

Target:

- Manifest row: `OtCreateInitHuntDialogState_000122b0`
- Original: `Oregon32.exe` VA `0x004122b0`, RVA `0x000122b0`,
  size `0x428`
- Current manifest candidate: `_OtCreateInitHuntDialogState_000122b0_Wip`
- Owned WIP TU:
  `src/otwin/_recovery/hunt/create_init_hunt_dialog_state_20260605_reccmp_wip.cpp`
- Retained opt-in constructor symbol:
  `??0OtCreateInitHuntDialogState_004122b0_20260605_ReccmpP1@@QAE@XZ`
- Enable macro:
  `OTWIN_ENABLE_CREATE_INIT_HUNT_DIALOG_STATE_20260605_RECCMP_WIP=1`

## Dossier

Relevant context:

- `tools/ghidra/otwin32/output/onehundredfiftysecond_hunt_dialog_decompile.c`
- `tools/ghidra/otwin32/output/onehundredfiftyfirst_hunt_sprite_lifecycle_decompile.c`
- Hunt dialog and sprite lifecycle notes.

The function is constructor-shaped. `OtSetupInitHuntDialog` allocates `0x1cc`
bytes and calls this initializer with the state pointer in `ecx`. The original
constructor has VC4 EH state around four positioned-bitmap subobjects at
`+0xbc`, `+0xe4`, `+0x10c`, and `+0x134`, then initializes:

- sprite slot pointers at `+0x17c`
- hunt totals, shots fired, and bullet cap
- scene resource id and scene frame
- hunt/default cursors
- sprite backing buffer via `GlobalAlloc`/`GlobalLock`
- sound/projectile RCDATA resources
- four selected hunt target resource pairs and target ids
- 20 sprite blitter objects

## Builds

The first valid opt-in build used an explicit PowerShell array for extra flags;
passing comma-joined flags to VC4 produced an early `D2030` command-line error.

Baseline structural probe:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\create_init_hunt_dialog_state_20260605_p1_enabled -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_CREATE_INIT_HUNT_DIALOG_STATE_20260605_RECCMP_WIP=1') }"
```

Focused diff:

```text
Artifact: a\create_init_hunt_dialog_state_20260605_p1_enabled
Symbol: ??0OtCreateInitHuntDialogState_004122b0_20260605_ReccmpP1@@QAE@XZ
Candidate RVA: 0x00043f40
Raw diff: 804 / 1064
```

Shaped probe:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\create_init_hunt_dialog_state_20260605_p2 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_CREATE_INIT_HUNT_DIALOG_STATE_20260605_RECCMP_WIP=1') }"
```

Focused diff:

```text
Artifact: a\create_init_hunt_dialog_state_20260605_p2
Symbol: ??0OtCreateInitHuntDialogState_004122b0_20260605_ReccmpP1@@QAE@XZ
Candidate RVA: 0x00043f40
Raw diff: 799 / 1064
```

Current manifest scaffold comparison in the same p2 artifact:

```text
Symbol: _OtCreateInitHuntDialogState_000122b0_Wip
Candidate RVA: 0x000511b0
Raw diff: 1040 / 1064
```

## Source Shaping

Retained in the WIP:

- Modeled the function as a VC4 constructor with four non-trivial
  positioned-bitmap subobjects. This reproduces the original EH prologue,
  saved `this`, subobject offsets, EH state stores, and final EH epilogue.
- Used the exact `0x1cc` state layout observed from the setup/destroy/dialog
  decompiles.
- Cached the cursor loader through a function pointer local to recover the
  original `ebx`/`call ebx` shape for the two `LoadCursorA` calls.
- Used function-pointer globals for `GlobalAlloc`, `GlobalLock`,
  `FindResourceA`, `LoadResource`, and `LockResource` so IAT-like call forms
  stay visible without colliding with shared imports.
- Shaped the bullet cap as `>= 20` and the scene-resource exclusion tests as
  unsigned comparisons. This closed the branch orientation and `jb`/`jae`
  opcode class in the middle target-selection loop.

## Residual

Mask-like categories only after instruction structure closes:

- EH handler operand at the prologue.
- Direct call operands for the four positioned-bitmap constructors, scene id
  helper, random helper, operator new, and sprite constructor.
- Global/IAT/function-pointer operands for journey state, application module,
  spawn table, cursor loader, allocation, and resource APIs.

Non-maskable blockers:

- Cursor setup schedule still differs around `0xc7-0xef`. The original stores
  `last_shot_tick`, pushes the hunt cursor id, stores `last_spawn_tick`, then
  loads the module. The candidate still moves the first cursor call setup ahead
  of the second zero store.
- Projectile resource tail and target-table setup differ around
  `0x255-0x2c5`. The original stores `projectile_pixels` before loading
  journey/spawn-table globals and interleaves table stores with selected-array
  initialization. VC4 schedules this source as several early selected-array
  stores followed by the remaining table stores.
- Target-selection table initialization uses the right stack frame and loop
  shape, but selected-array initialization order does not match the original
  `edi = selected_targets; selected[0] = -1; ... selected[1..3] = -1`
  sequence.
- The target resource-pair loading loop is structurally close, but the remaining
  raw differences include real scheduling and local-slot differences mixed with
  mask-like global operands. These cannot be promoted as masks while the table
  setup above is still shifted.

## reccmp

Not measured for the retained probe. `tools/otmatch/run-reccmp-report.ps1` is
manifest-driven, and this lane deliberately did not edit
`tools/otmatch/functions.vc40-real-cpp.csv`; the manifest still points at
`_OtCreateInitHuntDialogState_000122b0_Wip`, not the unique constructor probe.
Running it would report the shared root scaffold rather than this WIP.

## Status

Blocked for promotion. The best retained readable WIP is
`a\create_init_hunt_dialog_state_20260605_p2` at `799 / 1064` raw byte diff,
improving over the manifest scaffold's `1040 / 1064`, but the remaining bytes
are not legal-mask-only. No manifest, product source, exact scaffold, or backlog
edits were made.
