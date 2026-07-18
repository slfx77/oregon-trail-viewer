# FUN_0040ad80 Guide Book page refresh frozen lane

Target: `Oregon32.exe` RVA `0x0000ad80`, size `0xc4` (196 bytes,
69 instructions).

The Product implementation is readable pure C++ with the recovered two-argument
cdecl caller boundary. It loads the selected Guide Book page resource, builds
the title, updates the text control, and releases the resource through genuine
Win32 imports and canonical Product globals. It contains no ASM, `_emit`, naked
function, volatile shaping, fake dependency, dead work, or embedded original
data.

The current linked comparison is 70 hard differences across 196 maskless
bytes. The earlier 68-byte result was not a structural improvement:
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
- linked candidate PE: `2e1f25963d750e1670a71edb7f7e7eb04718b48d81a47e643d108ff8fc8e148c`
- linked candidate function: `278d3e25db7c1a6fcb72db570ec29209c8ffb9d93cedb818222b26739a017563`
- original PE: `c81585430a7918f64e4f1af13177c4b533a42179b508c43bb2ab5bcced24c35f`

The `55pct-v3` refresh restored the 70/196 count because the linked DIR32
values for the Guide Book title prefix and resource module each lost one
incidental matching byte. The helper COMDAT and Product source are unchanged.

Detailed ignored audit evidence lives under
`artifacts/otmatch/sessions/55pct-v2/dossiers/fun-40ad80-current`.

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`c06a122dec98b9a2a2daf059ad1b090a43ea0ad26717683b232b37fed455594f`).
The hard-offset set remains 70/196; only linked operand values changed. The
refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`f3172b011830da72a83ee0f6389a28f174eb3a5a415f3743348e994d28dd46c3`.
This is provenance-only rebinding; the freeze disposition is unchanged.

## `55pct-v9` shared-TU provenance refresh

The retained Guide Book dialog workspace recovery changed another function in
the same Product translation unit. That legitimately changed the whole source
and object hashes, so the frozen-WIP scanner rejected the old binding before
ranking any new work. The page-refresh identity remains maskless at 70/196 hard
differences, and its linked function SHA-256 returned to the previously
observed `278d3e25db7c1a6fcb72db570ec29209c8ffb9d93cedb818222b26739a017563`.
No page-refresh source-shape hypothesis or freeze rationale changed.

The freeze is rebound to accepted checkpoint
`wave-remove-hunt-slot-indexed`, run
`20260718T105025722Z-f72b9bc7`:

- Product source:
  `3efded89b437e2df8e670cfd782d8c4412cb6a2ccbca26ffbf68f5e84cae5edc`
- Product object:
  `aa4f8ba9a8ef20c61fb5f11658e2b3c4c8d9a0bceba314221ba98829a7ad2449`
- linked candidate PE:
  `d4e2539d6ad6de807c852166b5a17627af6882884b2a140ea78a543d883f8be4`
- linked candidate function:
  `278d3e25db7c1a6fcb72db570ec29209c8ffb9d93cedb818222b26739a017563`
