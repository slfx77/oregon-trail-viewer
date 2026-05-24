// Notes-only semantic recovery pass for OtRollHuntTargetSpawnChance @ 0x004128c0.
// This file is intentionally excluded from match builds by the *_notes.cpp rule.
//
// Best current candidate from the 80pct hunt lane:
// - _OtRollHuntTargetSpawnChanceAlt16_004128c0_80pct@4
// - Raw residual: 60/258 bytes.
// - Maskable-looking bytes are only globals and OtRandomBelow call operands:
//   0x43-0x46, 0x6d-0x70, 0x7b-0x7e, 0xab-0xae, 0xcc-0xcf, 0xde-0xe1.
// - Hard residuals remain at 0x48, 0x51, 0x60, 0x6a-0x6b, 0x72-0x73,
//   0x78, 0x81, 0x85, 0x8b, 0x8d, 0x99, 0xc0, 0xd7, and 0xe7-0x101.
//
// Source-shaping notes:
// - The no-barrier control candidate preserved the original target-index /
//   route-segment register roles in the remap arithmetic, but VC4 hoisted the
//   next g_journeyState load before the table-value load.
// - Adding an empty asm barrier forced the table-value load before the next
//   journey-state load, matching the original order, but it swapped the ECX/EDX
//   roles in the remap/distance setup and left a different table-value-5 tail.
// - Both forms are readable behavioral references, but neither is safe for
//   manifest promotion because the residual is real instruction-shape drift.
