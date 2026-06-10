# Rafting Round State Update reccmp pass - 2026-06-05

Target: `FUN_00426c20_00026c20` / `OtRaftingRoundStateUpdate`, `Oregon32.exe` RVA `0x00026c20`, size `0x2a1`.

Readable WIP symbol:

`?OtRaftingRoundStateUpdate_00426c20_Wip@RaftingRoundState_00426c20@@QAEXPAX@Z`

Starting report `artifacts\otmatch\vc40\reccmp-wip-current-20260605-run-theft` identified the scaffold-style row for this RVA. The focused byte/disasm comparisons below use the readable default-disabled WIP method symbol above.

Focused build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RAFTING_ROUND_STATE_UPDATE_20260605_WIP=1
```

## Current result

The WIP in `src/otwin/_recovery/river/rafting_round_state_update_20260605_wip.cpp` remains default-disabled. Final focused candidate:

- Build directory: `a\rafting_round_state_update_20260605_reccmp_final`
- Byte artifact: `artifacts\otmatch\rafting_round_state_update_20260605_reccmp_final_bytes.txt`
- Disasm artifact: `artifacts\otmatch\rafting_round_state_update_20260605_reccmp_final_disasm.txt`
- Result: `258 / 673` differing bytes.

This is not byte-identical and not legal-mask-only.

## Attempts

- `reccmp_base`: enabled the existing readable WIP against the current tree. Result was `274 / 673`.
- `reccmp_reg_roles`: changed declarations so VC4 keeps slot in `ebx` and sprite-slot pointer in `edi`, matching the original outer loop role split. Result improved to `262 / 673`.
- `reccmp_branch_tail`: rewrote the removal predicate as `y > 0x113`, giving the original `cmp [sprite+0x2a], 0x113; jle live` tail layout. Result improved to `258 / 673`.
- `reccmp_loop_receiver`: corrected the removal scan loop so the active scan sprite is the `this` receiver for composite, while the removed sprite is the source argument. This fixed the semantic receiver/register role in the call site but stayed at `258 / 673`.
- `reccmp_scan_goto`: tried a label/goto scan-loop spelling to force a top-tested loop. VC4 still emitted the rotated bottom-tested loop. No improvement.
- `reccmp_scan_before_extract`: tried moving the scan-slot initializer before the extract call. VC4 hoisted the zeroing before `timeGetTime`; score remained `258 / 673`, so this was not kept.
- `reccmp_course_offset`: tried an explicit course byte-offset local to match the original `lea ecx,[eax*4]` schedule. It disturbed register allocation in the movement/tail region and regressed to `367 / 673`; reverted.
- `reccmp_course_reuse`: tried reusing the byte offset for both course table reads. Score stayed `258 / 673` with no useful byte-shape improvement; reverted to the simpler course expression.

## Residual blockers

- Course arithmetic at candidate offset `0x19e` still schedules differently. Original loads `course_index` into `eax`, uses `ebp = course_x[course + 12]`, materializes `ecx = course * 4`, then subtracts `course_x[course]`. The WIP keeps equivalent arithmetic but emits `mov eax,-0x6b6c` before `movsx ecx,[sprite+0x34]`, uses scaled `ecx` addressing directly, and skips the original `lea`.
- Removal scan loop still differs structurally. Original has a top test immediately after extract (`cmp ebp,4; jae blit`) and loops back with `jmp` to that test. VC4 keeps rotating the readable `while` form into a bottom-tested `inc; cmp; jb body` loop.
- Branch displacements at `0xde`, `0xed`, and the tail are consequences of the shorter/different course and scan-loop bodies, so they are not maskable by themselves.
- The `timeGetTime` IAT operand bytes and helper direct-call rel32 operands are legal mask candidates only after surrounding instruction structure closes. The current residual contains real instruction-order and loop-shape differences, so no mask set is justified yet.
