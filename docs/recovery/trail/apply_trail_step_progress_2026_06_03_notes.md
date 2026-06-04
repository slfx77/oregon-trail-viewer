# OtApplyTrailStepProgress_00019bd0 2026-06-03 WIP Notes

## Target

- Function: `OtApplyTrailStepProgress_00019bd0`
- Original: `Oregon32.exe` VA `0x00419bd0`, RVA `0x00019bd0`
- Size: `0x16d` bytes
- Prior best: `31/365` raw residual in `docs/recovery/trail/apply_trail_step_progress_2026_06_02_notes.md`
- New isolated WIP source: `src/otwin/_recovery/trail/apply_trail_step_progress_20260603_wip.cpp`
- Enable macro: `/DOTWIN_ENABLE_APPLY_TRAIL_STEP_PROGRESS_20260603_WIP`

## Best 2026-06-03 Candidate

- Decorated symbol:
  `?OtApplyTrailStepProgress_20260603@JourneyState_00019bd0_20260603_Wip@@QAEXH@Z`
- Focused candidate RVA: `0x00001000`
- Artifact directory: `artifacts/otmatch/ats3best`
- Diff artifact: `artifacts/otmatch/ats3best/diff.txt`
- Disabled compile artifact:
  `artifacts/otmatch/ats3off/apply_trail_step_progress_20260603_wip_disabled.obj`

Focused mini-build result:

```text
Differences: 31 / 365
All diff offsets:
0xe3, 0xe4, 0xe5, 0xe6,
0x104, 0x10a,
0x10f, 0x110, 0x111, 0x112, 0x113, 0x114, 0x115, 0x116,
0x117, 0x118, 0x119, 0x11a, 0x11b, 0x11c, 0x11d, 0x11e,
0x11f, 0x120, 0x121, 0x122, 0x123, 0x124, 0x125, 0x126,
0x127
```

The new WIP keeps the prior `31/365` byte shape, but uses the same short
temporary for oxen allowance and terrain factor to mirror Ghidra's `sVar4`
reuse. VC4 still allocates the terrain factor into `CX` and still reorders the
commutative product.

Full default-disabled build:

- Output directory: `artifacts/otmatch/v3`
- Build result: succeeded with the new WIP file default-disabled.
- Summary match result: `170/856` failures, i.e. `686/856` matched. This is the
  expected dirty WIP baseline described for this wave; `OtApplyTrailStepProgress`
  remains one of the WIP failures.

## Mask Assessment

Potentially legal only if all other residuals are closed:

- `0xe3-0xe6`: direct-call `rel32` operand for the health-score call. In the
  focused mini build this targets the local probe
  `@OtApplyTrailStepProgressHealthScoreProbe_20260603@4`; in a promotion build
  the call should target the accepted party-health-score body. The instruction
  shape is the same `call rel32` after `ECX = ESI`.

Not maskable:

- `0x104` and `0x10a`: register-selection bytes for terrain constants. Original
  emits `mov ax,0x0c` / `mov ax,0x14`; VC4 emits `mov cx,0x0c` /
  `mov cx,0x14`.
- `0x10f-0x127`: real instruction-order/register-allocation differences in the
  travel-capacity product. Original schedule is terrain -> pace -> weather ->
  effective oxen -> party factor. VC4 schedules pace -> effective oxen ->
  weather -> terrain -> party factor.

Conclusion: not promotable. Only the direct-call range is legally maskable; the
remaining bytes are opcode/register/scheduling differences.

## 2026-06-04 Checkpoint

Default isolated WIP variant changed from `0` to `5` in
`src/otwin/_recovery/trail/apply_trail_step_progress_20260603_wip.cpp`.
This makes the no-override focused build use the best shape found in the
existing variant harness.

Best 2026-06-04 candidate:

- Decorated symbol:
  `?OtApplyTrailStepProgress_20260603@JourneyState_00019bd0_20260603_Wip@@QAEXH@Z`
- Mini-build artifact:
  `a/apply_step_20260604_default_v5_final`
- Diff artifacts:
  `a/apply_step_20260604_default_v5_final/diff.txt`
  and `a/apply_step_20260604_default_v5_final/diff_disasm.txt`
- Result: `16/365` raw residual.
- Residual offsets:

```text
0xe3, 0xe4, 0xe5, 0xe6,
0x11c, 0x11d, 0x11e, 0x11f, 0x120, 0x121, 0x122, 0x123,
0x124, 0x125, 0x126, 0x127
```

The variant sweep found the same `16/365` residual for variants `5`, `7`, `8`,
`9`, and `10`. Variants `0`, `1`, and `6` stayed at `31/365`; variants `2`,
`3`, and `4` regressed to about `100/365`. The sweep artifacts are under
`a/apply_step_20260604_variant_sweep`.

Mask assessment after the improvement:

- `0xe3-0xe6` is still the legal direct-call `rel32` operand for the local
  health-score probe.
- `0x11c-0x127` is not maskable. The original loads `weather_factor` from `BX`
  before the second multiply, then loads stack-local `effective_oxen`. Variant
  `5` loads stack-local `effective_oxen` first, multiplies by it, then reloads
  `weather_factor` from `BX`. This is real instruction-order/register drift in
  the product schedule, not a relocation or call-target byte range.

Verification in this dirty WIP tree:

- Full default-disabled build:
  `a/as4fd`, succeeded. Longer final artifact paths hit VC4's command-line
  length limit during link, so this short path is the final full-build
  verification artifact.
- Full manifest match on `a/as4fd`:
  `156/856` failures; this assigned row still fails through the manifest
  symbol `_OtApplyTrailStepProgress_00019bd0_Wip`.
- Manifest WIP symbol diff on `a/as4fd`:
  `_OtApplyTrailStepProgress_00019bd0_Wip` remains `340/365`.
- No-override focused mini build with
  `/DOTWIN_ENABLE_APPLY_TRAIL_STEP_PROGRESS_20260603_WIP`:
  `a/apply_step_20260604_default_v5_final`, `16/365`.

No promotion attempted.

## 2026-06-04 Variant 29 Update

Default isolated WIP variant changed from `5` to `29` in
`src/otwin/_recovery/trail/apply_trail_step_progress_20260603_wip.cpp`.
The WIP TU remains default-disabled behind
`OTWIN_ENABLE_APPLY_TRAIL_STEP_PROGRESS_20260603_WIP`.

Best candidate after this pass:

- Decorated symbol:
  `?OtApplyTrailStepProgress_20260603@JourneyState_00019bd0_20260603_Wip@@QAEXH@Z`
- Full WIP-enabled no-override build artifact:
  `a/atp29final`
- Explicit variant-flag verification artifact:
  `a/atp29flag`
- Build flags:
  `/DOTWIN_ENABLE_APPLY_TRAIL_STEP_PROGRESS_20260603_WIP=1`
  and, for the explicit verification build,
  `/DOTWIN_APPLY_TRAIL_STEP_PROGRESS_20260603_VARIANT=29`
- Result: `4/365` raw residual.
- Residual offsets:

```text
0xe3, 0xe4, 0xe5, 0xe6
```

The useful source lever was declaration order only: variant `29` declares
`effective_oxen` before `weather_factor`, while keeping the variant `5`
travel-capacity expression shape. This makes VC4 keep the prior matched prefix
and emit the original product schedule:

```text
movsx ecx, word ptr [esi+92h]
add   ecx, 2
movsx edx, bx
imul  eax, ecx
imul  eax, edx
movsx ecx, word ptr [esp+12h]
imul  eax, ecx
movsx edx, di
imul  eax, edx
```

Mask assessment after variant `29`:

- `0xe3-0xe6` is the direct-call `rel32` operand for the health-score call.
  The instruction shape matches; the focused WIP build calls the local
  `OtApplyTrailStepProgressHealthScoreProbe_20260603` stub, while a promotion
  build must call the accepted party-health-score body.
- No remaining product-order, register-selection, branch, stack-layout, or
  opcode residual remains.

Promotability: source shape is now mask/promote-ready, subject to replacing the
local health-score probe with the real accepted callee in the promotion lane and
using only the `0xe3-0xe6` call-target mask if the linked displacement still
differs. No manifest/backlog/product promotion was attempted in this WIP-only
pass.

Additional temporary probes tried in this pass and not retained:

- Variants `11`-`16`: register/int weather temporaries and argument/local reuse;
  tied variant `5` at `16/365`.
- Variants `17`-`21`: volatile effective-oxen product reads; regressed to
  `26/365`.
- Variants `22`-`26`: empty `__asm {}` ordering barriers; best was `19/365`
  for variants `22` and `25`.
- Variants `27` and `28`: nearby declaration-order probes; `14/365`.
- Variants `30`-`32`: register-pressure declaration probes; tied variant `5`
  at `16/365`.
- Variant `33`: diagnostic inline-asm tail; regressed badly and was removed.

## Failed Probes

- Renamed prior best into the `20260603` isolated WIP: `31/365`.
- Reused the oxen allowance short as the terrain factor: still `31/365`.
- Collapsed product back to a decompile-like single expression: still `31/365`.
- Direct first multiply assignment:
  `travel_capacity = (int)oxen_allowance * (pace + 2);`: still `31/365`.
- Optimization flag sweep:
  `/O1`, `/O2`, `/Ox` were `31/365`; `/Ot`, `/Os`, and `/Od` regressed to
  `349/365`.
- Targeted `/d2` sweep:
  `/d2noimmreg`, `/d2noforder`, `/d2nocombine`, `/d2nofpeep`, `/d2sched0`,
  `/d2cost0`, and `/d2cost1` stayed at `31/365`;
  `/d2norecy`, `/d2norisc`, and combinations using them regressed to `128/365`;
  `/d2sched1` regressed to `85/365`.
- `volatile short effective_oxen`: regressed to `163/365`.
- `register short oxen_allowance`: no movement, `31/365`.
- Reversed terrain branch shape (`if (terrain_type > 5) ... else ...`): no
  movement, `31/365`.
- Explicit `short pace_factor`: regressed to `99/365`.

## Current WIP Body

```cpp
void JourneyState_00019bd0_20260603_Wip::
    OtApplyTrailStepProgress_20260603(int progress_percent)
{
    register short remaining_step = miles_remaining_in_step;
    short weather_factor;
    short effective_oxen;
    register short party_factor = 10;
    short member_index;
    short oxen_allowance;
    int travel_capacity;
    int next_allowance;

    if (daily_miles_available > remaining_step) {
        daily_miles_available = remaining_step;
    }

    progress_percent = daily_miles_available * progress_percent;
    miles_traveled = (short)(miles_traveled + (short)(progress_percent / 100));
    miles_remaining_in_step =
        (short)(remaining_step + (short)(progress_percent / -100));

    weather_factor = (short)(4000 - miles_to_destination);
    if (weather_factor < 0) {
        weather_factor = 0;
    }

    member_index = 0;
    do {
        short party_health_state = party_health[member_index];
        if (party_health_state != 0 && party_health_state != 0x0f) {
            --party_factor;
        }
        ++member_index;
    } while (member_index < 5);

    effective_oxen = oxen_count;
    if (oxen_sick != 0) {
        --effective_oxen;
    }
    if (effective_oxen > 4) {
        effective_oxen = 4;
    }
    if (effective_oxen <= 0) {
        route_stop_flags = (unsigned short)(route_stop_flags | 1);
        return;
    }

    if (oxen_count > 8) {
        oxen_allowance = 2400;
    } else {
        oxen_allowance = (short)(oxen_count * 250);
    }

    next_allowance =
        (oxen_allowance * 100) /
        OtApplyTrailStepProgressHealthScoreProbe_20260603(this);
    if (next_allowance > 125) {
        next_allowance = 125;
    }

    oxen_allowance = 12;
    if (terrain_type <= 5) {
        oxen_allowance = 20;
    }

    travel_capacity = (int)oxen_allowance * (pace + 2);
    travel_capacity *= weather_factor;
    travel_capacity *= effective_oxen;
    travel_capacity *= party_factor;
    next_allowance = ((travel_capacity / 320000) * next_allowance) / 100;
    if (next_allowance < 1 && weather_factor != 0) {
        next_allowance = 1;
    }
    if (route_stop_flags != 0) {
        next_allowance = 0;
    }

    daily_miles_available = (short)next_allowance;
}
```
