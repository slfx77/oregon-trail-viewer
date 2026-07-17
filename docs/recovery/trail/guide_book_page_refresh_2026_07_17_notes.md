# FUN_0040ad80 Guide Book page refresh frozen lane

Target: `Oregon32.exe` RVA `0x0000ad80`, size `0xc4` (196 bytes,
69 instructions).

The Product implementation is readable pure C++ with the recovered two-argument
cdecl caller boundary. It loads the selected Guide Book page resource, builds
the title, updates the text control, and releases the resource through genuine
Win32 imports and canonical Product globals. It contains no ASM, `_emit`, naked
function, volatile shaping, fake dependency, dead work, or embedded original
data.

The current linked comparison is 68 hard differences across 196 maskless
bytes. This is not a structural improvement over the earlier 70-byte result:
the helper's 196-byte VC4 COMDAT and all twelve COFF relocations are byte-for-
byte identical. Adjacent Guide Book edits and relinks merely changed incidental
equality inside linked address operands.

Nine-plus meaningful policy-clean variants exhausted declaration, reload,
suffix, identifier, resource-base, direct-import, function-pointer,
inline-helper, and member-helper source shapes. The two stable blockers are the
resource-module load order around `FindResourceA` and the page/module reload
schedule around `LoadStringA`. The row remains maskless because three authentic
address operands move with those structural schedules.

The lane is frozen. Reopen only for authentic source/debug evidence, a changed
reviewed VC4 flag or toolchain binding, a minimized policy-clean compiler result
that predicts one exact schedule, or a material semantic/type change in this
helper. Do not repeat declaration-order, explicit-reload, register-hint,
function-pointer, volatile, or translation-unit-context probes.

Bound hashes:

- source: `2fc01d4477c903b9bb40c34eb996f3c7fc2b937085c58cf4986e85c2d0759a26`
- linked candidate PE: `cd618227a7b757051455063969a47937262c8a8b375fe2d8389b4d33aa0f940c`
- linked candidate function: `340fbf3547bc6a480b5a60859856da10995d71e98374a7da997d3a5e7940026c`
- original PE: `c81585430a7918f64e4f1af13177c4b533a42179b508c43bb2ab5bcced24c35f`

Detailed ignored audit evidence lives under
`artifacts/otmatch/sessions/55pct-v2/dossiers/fun-40ad80-current`.
