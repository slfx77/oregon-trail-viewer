# OtRunOxDeathEvent reccmp/source-shape notes, 2026-06-05

Target:

- Row: `OtRunOxDeathEvent_000164f0`, `Oregon32.exe` RVA `0x000164f0`,
  size `0xca` / 202.
- Active manifest symbol:
  `?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ`.
- Current candidate artifact supplied for comparison:
  `a\menu_command_range_product_promote_probe2`.
- Current reccmp report:
  `artifacts\otmatch\vc40\reccmp-wip-current-20260605-menu-command-range\otmatch-reccmp-report.json`,
  similarity `0.5178571428571429` for `0x4164f0`.

Ghidra decompile:

- Generated scratch decompile:
  `a\oxdeath_20260605_reccmp\decompile_004164f0.c`.
- Ghidra preserves the known high-level behavior: prime event context, format
  message `0x2e5`, clear `ox_sick`, decrement `oxen_count`, clear the route
  no-oxen flag when appropriate, mark no-oxen when exhausted, then post message
  `0x477`.

Checkpoint:

- Added default-disabled probe TU:
  `src/otwin/_recovery/trail/ox_death_event_20260605_reccmp_wip.cpp`.
- It compiles to an empty object by default. Final default-disabled build:
  `a\oxd25r\final`; object size
  `a\oxd25r\final\src_otwin__recovery_trail_ox_death_event_20260605_reccmp_wip.obj`
  is 150 bytes, and no `Reccmp` probe symbols are present in the map.
- The probe method declarations are conditional. A first multi-declaration
  shape changed VC4 allocation for the active clone (`144/202`), so the final
  checkpoint declares only the selected probe per macro.

Validation:

- Final default-disabled active diff:
  `a\oxd25r\final\final_active_diff_bytes.txt` and
  `a\oxd25r\final\final_active_diff_disasm.txt`.
- Active candidate RVA in the final artifact: `0x00064170`.
- Active raw diff remains `79/202`.
- Full manifest summary against `a\oxd25r\final`: `130/856` failures, matching
  the current WIP baseline.

Active raw diff offsets:

`0x7 0x8 0x11 0x12 0x13 0x14 0x16 0x17 0x18 0x19 0x1b 0x1c 0x1d 0x1e 0x2a 0x2b 0x2c 0x2d 0x2e 0x2f 0x30 0x31 0x32 0x34 0x35 0x36 0x3b 0x3c 0x3d 0x3e 0x3f 0x40 0x41 0x42 0x43 0x44 0x45 0x46 0x47 0x48 0x4a 0x4c 0x4d 0x4e 0x4f 0x50 0x51 0x56 0x5b 0x5f 0x63 0x66 0x70 0x78 0x7b 0x7e 0x7f 0x80 0x81 0x92 0x93 0x94 0x95 0x97 0x98 0x99 0x9a 0xa8 0xa9 0xaa 0xab 0xb4 0xb5 0xb6 0xb7 0xc1 0xc2 0xc3 0xc4`

Legal mask assessment for active shape:

- Legal operand-only mask ranges remain:
  `0x07-0x0a`, `0x11-0x14`, `0x16-0x19`, `0x1b-0x1e`,
  `0x2a-0x2d`, `0x7e-0x81`, `0x92-0x95`, `0x97-0x9a`,
  `0xa8-0xab`, `0xb4-0xb7`, `0xc1-0xc4`.
- These are direct-call, data/global, or IAT operands only.
- Remaining central-block drift is not maskable. Original uses
  `ebp` count pointer, `edi` second journey reload, `dx` count accumulator,
  `ebx` route-stop pointer, `cx` route flags, and `ax` mask. The active
  candidate uses `ebp`, `eax`, `bx`, `ecx`, `dx`, and `di` respectively.

Probe results:

| Macro | Symbol suffix | Artifact | Raw diff | Central result |
|---|---:|---|---:|---|
| `OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ACTIVE_CLONE` | `ReccmpActiveClone` | `a\oxd25r\p1b` | `79/202` | Reproduces active `80pct` shape exactly. |
| `OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ACTIVE_REGISTER_REMAINING` | `ReccmpActiveRegisterRemaining` | `a\oxd25r\p6` | `159/202` | Gets `ebp` count pointer and `dx` count, but uses `eax/ecx/di/bx` for state/flag pointer/flags/mask and shortens body to `0xc8`. |
| `OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_FLAG_SPLIT` | `ReccmpRegisterFlagSplit` | `a\oxd25r\p10` | `159/202` | Same central shape as `ActiveRegisterRemaining`; split mask expression does not recover `ax`. |
| `OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_UNSIGNED_FLAGS` | `ReccmpRegisterUnsignedFlags` | `a\oxd25r\p11` | `159/202` | Same central shape as `ActiveRegisterRemaining`; unsigned route flags do not recover `cx/ax`. |
| `OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_COUNT_PTR_STOP_FIRST` | `ReccmpCountPtrStopFirst` | `a\oxd25r\p7` | `159/202` | Same central shape as `ActiveRegisterRemaining`; pointer order after count pointer is not enough. |
| `OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_COUNT_PTR_INT_STATE` | `ReccmpCountPtrIntState` | `a\oxd25r\p8` | `159/202` | Keeps `ebp` pointer but moves accumulator to `cx`; worse than the `dx` shape. |
| `OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_STATE_PAIR_COUNT` | `ReccmpStatePairCount` | `a\oxd25r\p2b` | `164/202` | Moves count into `ax`, with state bases in `ebx`/`ebp`; loses active count-pointer/count pairing. |
| `OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_REGISTER_COUNT` | `ReccmpRegisterCount` | `a\oxd25r\p3b` | `164/202` | Same as `StatePairCount`; `register` does not improve this state-pair form. |
| `OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_STATE_PAIR_PTR_FIRST` | `ReccmpStatePairPtrFirst` | `a\oxd25r\p9` | `166/202` | Two state handles lose the active `ebp/dx` count shape. |
| `OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_ORIGINAL_COUNT` | `ReccmpOriginalCount` | `a\oxd25r\p4b` | `185/202` | Spills/grows body with `sub esp,4` and `lea` recomputes. |
| `OTWIN_ENABLE_OX_DEATH_20260605_RECCMP_SEEDED_MASK` | `ReccmpSeededMask` | `a\oxd25r\p5b` | `185/202` | Seeded mask spills through the stack and grows the body. |

Endpoint:

- No byte-identical or legal-mask-only candidate was found.
- Best retained checkpoint is the default-disabled WIP TU plus the active clone
  probe proving the new TU can reproduce the current `79/202` shape when a
  single probe is declared.
- Closest new source-shape evidence is `ActiveRegisterRemaining` at `159/202`:
  it recovers the original `ebp` count pointer and `dx` count accumulator, but
  the remaining `eax/ecx/di/bx` versus `edi/ebx/cx/ax` central schedule is real
  opcode/register drift and cannot be masked.
