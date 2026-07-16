# OtRecordHuntOutcomeMessage_00002fc0 Recovery Notes

## Result

- Original RVA / size: `0x00002fc0` / `0x352`.
- Recovered symbol: `_OtRecordHuntOutcomeMessage_00002fc0_Product@4`.
- Product source: `src/otwin/hunt/record_hunt_outcome_message.cpp`.
- VC4 optimization: `/O1` with the repository's semantic candidate flags.
- Verification: all 730 compared bytes match; the 120 masked bytes are complete validated global-address, IAT-address, or `rel32` call operands.
- Coverage credit: 253 instructions.

## Recovered Behavior

The routine formats the hunt outcome message selected from the primary,
kept, and secondary meat-pound totals. It converts numeric values into two
stack buffers, appends the singular or plural pounds resource string, binds
those buffers to the trail-event text runtime, and selects singular/plural
party messages through `OtCountLivingPartyMembers_RealCpp`.

## VC4 Source-Shaping Findings

- The original routine is `__stdcall` and returns with `ret 4`.
- Returning after each formatter call lets VC4 merge the leaves into the
  original shared formatter call and epilogue.
- Writing party-count decisions as `> 1` produces the original
  `cmp ax,1` / `jle` layout.
- The singular/plural selector must be declared after `_itoa` in the equal
  branch, but before `_itoa` in the final two-buffer branch. These are genuine
  value lifetimes and reproduce the original ESI/EBX schedules.
- Declaring `secondary_pounds` with the other locals, then assigning it at the
  decision point, produces the original `cmp edx,esi`. Declaring and
  initializing it at that point reverses the operands while preserving
  semantics, leaving one non-maskable byte.

No ASM, embedded bytes, `register`, `volatile`, dead code, or synthetic
dependencies are used.
