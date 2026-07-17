# OtSpawnRandomHuntTarget paused semantic-recovery lane

Target: `Oregon32.exe` RVA `0x000129d0`, size `0x3fb` (1,019 bytes,
218 instructions).

The retained Product implementation is readable VC4-compatible C++ with no
ASM, `_emit`, naked function, volatility, fake dependency, dead work, or
translation-unit entropy. Its schema-4 result is 898 hard differences across
1,019 maskless bytes, so the row remains WIP.

Two semantic improvements are retained:

- the selected sprite is represented by its authentic `HuntSprite**` slot
  cell, recovering EDI as the cell, EBP as `y`, and the original repeated
  pointer reloads;
- spawn chance is an authentic `HuntRuntimeState` member call, with ECX as the
  owner and the target type on the stack. The 258-byte helper remains an exact
  accepted dependency after six genuine address-operand masks.

Five unique policy-clean hypotheses are evidenced:

1. original/Ghidra table-write order: 899/1019, no structural recovery;
2. authentic sprite-slot cell: 893/1019, retained for semantic structure;
3. table order plus slot cell: 894/1019, with only the slot-cell part retained;
4. coordinated member/thiscall helper migration: 898/1019, retained for ABI
   and dependency identity;
5. Ghidra-shaped two-phase sprite initialization: 906/1019, rejected.

The last trial did recover four side-selection branches, but not the original
integer-width lowering. It used word table loads, did not reproduce the
full-dword height load followed by AX/BP arithmetic, failed to carry the final
height in DX with the original arm-local width stores, and returned at
candidate offset `+0x3f5`. The ordinary runner restored the exact source,
object, candidate, and map boundary; a later no-restore replay was used only
to inspect this rejected object and is not promotion evidence.

The lane is paused rather than frozen because five variants are below the
eight-variant policy threshold. Do not repeat table ordering without new
evidence. Revisit only with an authentic type, alias, caller, or decompiler
constraint explaining the dword-height/AX-BP/DX lifetime topology, post-join
store schedule, or owner/prologue allocation. Three additional meaningful
clean variants are required before `frozen=true` can be considered.

Bound hashes:

- source: `9bec073fe39d0229e3010f80e328cd90c54ae07906be12ea388c13f40e0998a2`
- retained object: `663f72cf962962169b878437d70ce138ae77b3bb9ff399730aeb9d147408015a`
- linked candidate PE: `cd618227a7b757051455063969a47937262c8a8b375fe2d8389b4d33aa0f940c`
- linked candidate function: `fdd7cc49fe7e209e879250476fad9236d06f225d8800740e9cdd696b40dc3fcf`
- schema-4 result CSV:
  `2f251edc2313890150506d72c00632dd4d08ad4f6341d66c72f468004cbc43a2`

Focused plans, results, restoration evidence, and the helper ABI dossier are
under `artifacts/otmatch/sessions/55pct-v2/lanes/spawn-random-hunt-target`
and `artifacts/otmatch/sessions/55pct-v2/dossiers`.
