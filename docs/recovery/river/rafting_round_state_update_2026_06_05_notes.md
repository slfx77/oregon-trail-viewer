# Rafting Round State Update 0x00426c20 Notes

## Probe Summary

Added a default-disabled WIP source probe in
`src/otwin/_recovery/river/rafting_round_state_update_20260605_wip.cpp`.

The useful source-shape observations:

- The original calls `timeGetTime` before populating the 24-entry local
  coordinate table. Declaring the initializer after that call makes VC4 emit the
  table stores in the correct phase.
- The sprite pointer array starts at state offset `+0x7c`; the first active
  obstacle update loop starts from `&sprites[1]` at `+0x80`.

## Measurements

- Initial initializer-before-tick shape: `641 / 673`.
- Tick-before-initializer shape: `485 / 673`.
- Corrected sprite-array offset and `slot <= 3` loop shape: `274 / 673`.

The remaining drift is real instruction/register scheduling in the course
arithmetic and redraw/removal tail. This is not a mask candidate.
