# OtRiverCrossingHelpDialogProc frozen semantic-recovery lane

Target: `Oregon32.exe` RVA `0x00023880`, size `0x518` (1,304 bytes,
383 instructions).

The Product callback is readable VC4-compatible C++ with the original stdcall
ABI, a `0x50` bitmap-owner state, natural `/GX` cleanup, and the recovered
command, draw, paint, cursor, palette, font, placement, and destruction
topology. It contains no ASM, `_emit`, naked function, volatile shaping, fake
dependency, dead work, or embedded original data.

The current maskless schema-4 boundary has 908 hard differences across all
1,304 bytes. Eight official meaningful variants were measured in two passes
(`5 + 3`) with exact non-trusting restoration. The final pass scored 908, 908,
and 911 hard differences, establishing a non-improving source-shape plateau.

The dependency graph also remains incomplete: this callback and its Product
caller use a disconnected zero-only `g_appInstance` symbol for the original
application module, while the canonical runtime owner is
`g_applicationModule_00405a40_20260603`. That ownership issue spans other
Product sources and must be consolidated deliberately rather than patched with
another private alias.

The lane is frozen. Reopen only after canonical application-module
consolidation and new authentic lifetime, type, or EH-owner evidence that
changes the cross-arm DC/wParam or draw-item/state register roles. A relink-only
count change, declaration spelling, or layout perturbation is not a revisit
condition.

Bound hashes:

- source: `6d0f38cf94fd4579d603f51d85f7aaa6a4fa09fa9f6c78c650dcba61875f72c1`
- linked candidate PE: `cd618227a7b757051455063969a47937262c8a8b375fe2d8389b4d33aa0f940c`
- linked candidate function: `725584143e1a6a07ae34c0c89d5884b7021e3c73b6946cb4c5d316947ccfac16`
- original PE: `c81585430a7918f64e4f1af13177c4b533a42179b508c43bb2ab5bcced24c35f`

Detailed ignored dossier and runner evidence live under
`artifacts/otmatch/sessions/55pct-v2/implementation-plans/river-choice-help-dialog`.

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`6e35e0b8e6a4155344aca0cab52e26f05c1aca4590be8fc925f12dd18f9d981c`).
The hard-offset set remains 908/1304; only linked operand values changed. The
refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`1590a3c96cffcb5906a091008b92ecf06c1b40f3de9810461c8e1a4ee0bfae0d`.
This is provenance-only rebinding; the freeze disposition is unchanged.
