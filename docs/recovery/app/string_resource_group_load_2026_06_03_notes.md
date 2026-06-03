# FUN_004038d0 / String Resource Group Load

Date: 2026-06-03

## Scope

- Manifest row: `FUN_004038d0_000038d0`, `Oregon32.exe`, VA `0x004038d0`, RVA `0x000038d0`, size `0x000000e2`.
- Pre-promotion accepted candidate: `_OtStringResourceGroupLoad_000038d0_Wip`.
- Pre-promotion accepted source was `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`, where the row was still the drain stub `Drain0ResourcePass_00400000(first_id, 4)`.
- Exact scaffold source: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, `FUN_004038d0_000038d0_Exact_RealCpp`.
- Write scope observed: no manifest, backlog, product source, or generated exact source edits.

## Dossier

- Baseline row note in `tools/otmatch/functions.vc40-real-cpp.csv`: WIP semantic conversion replacing the `_emit` scaffold, prior `221/226` residual.
- Ghidra saved output already had metrics and neighborhood only:
  - `function_metrics_oregon32_exe.csv`: 69 instructions, 226 bytes.
  - `function_match_manifest_all.csv`: `FUN_004038d0,0x4038d0,0x38d0,0xe2`.
  - `onehundredfiftieth_resource_primitives_neighborhood.txt`: caller into `OtInitAndLoadPositionedBitmap` at `00403929`.
- Targeted Ghidra decompile run to `%TEMP%` identified `void __fastcall FUN_004038d0(int this)`.
- Nearby semantic helper: `src/otwin/app/load_four_string_resources.cpp` models the adjacent `0x00403830` resource-loader owner and confirms the local `GetClientRect` / `g_resourceModule` style in this app cluster.

## Recovered Behavior

The function is a `thiscall` owner method:

1. Calls `GetClientRect(owner->window, &client_rect)`, with `window` at owner offset `+0x04`.
2. Allocates a `0x28` `PositionedBitmap` and constructs/loads descriptor `0x0bbc` from the resource module global.
3. Stores the new bitmap pointer at owner offset `+0xb4`.
4. If `(client_rect.bottom - client_rect.top - 20)` is less than bitmap height at `+0x16`, stores the 16-bit clipped height and recomputes bitmap bottom at `+0x24` as `height + top`.
5. If `(client_rect.right - client_rect.left - 20)` is less than bitmap width at `+0x14`, stores the 16-bit clipped width and recomputes bitmap right at `+0x20` as `width + left`.

## Isolated Closure

WIP source: `src/otwin/_recovery/app/string_resource_group_load_20260603_wip.cpp`.

The file is default-disabled with `OTWIN_ENABLE_STRING_RESOURCE_GROUP_LOAD_20260603_WIP`; normal match builds now use the promoted product source instead. For focused validation it was compiled with `/O1 /GX /DOTWIN_ENABLE_STRING_RESOURCE_GROUP_LOAD_20260603_WIP=1`.

Closed symbol:

```text
?OtStringResourceGroupLoad_000038d0_Wip@StringResourceGroupOwner_004038d0@@QAEXXZ
```

Artifact directory:

```text
artifacts/otmatch/string_resource_group_load_20260603
```

Raw diff before masks:

```text
Differences: 20 / 226
All diff offsets: 0xc, 0xd, 0xe, 0xf, 0x29, 0x2a, 0x2b, 0x2c,
0x30, 0x31, 0x32, 0x33, 0x52, 0x53, 0x54, 0x55, 0x5a, 0x5b,
0x5c, 0x5d
```

Temporary one-row manifest verification with the masks below passed:

```text
All function ranges matched: 1/1
```

## Legal Masks

Use manifest decimal ranges:

```text
12-15 41-44 48-51 82-85 90-93
```

Rationale:

- `12-15` (`0x0c-0x0f`): VC4 EH handler immediate pushed by the function prologue.
- `41-44` (`0x29-0x2c`): absolute operand for the `GetClientRect` call target / function pointer slot.
- `48-51` (`0x30-0x33`): direct call displacement for the allocation/operator-new wrapper.
- `82-85` (`0x52-0x55`): absolute operand for the resource-module global load.
- `90-93` (`0x5a-0x5d`): direct call displacement for the `PositionedBitmap` constructor / `OtInitAndLoadPositionedBitmap` call.

All remaining bytes match instruction-for-instruction.

## Verification Notes

- Promoted to product source in `src/otwin/app/string_resource_group_load_20260603.cpp` during the main integration pass.
- Manifest row now points at `?OtStringResourceGroupLoad_004038d0_RealCpp@StringResourceGroupOwner_004038d0@@QAEXXZ` with the legal mask ranges above.
- Normal repo build now succeeds from the shared checkout after default-disabling unrelated WIP sources that were briefly contributing to the long link command.
- Full manifest verification against `a\final165` reports `691/856`, with the remaining `165` failures all still marked as WIP semantic conversions.
