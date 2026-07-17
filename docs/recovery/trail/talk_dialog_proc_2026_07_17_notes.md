# OtTalkDialogProc frozen semantic-recovery lane

Target: `Oregon32.exe` RVA `0x00021020`, comparison size `0x0a3c`
(2,620 bytes, 686 instructions).

The Product implementation is readable VC4-compatible C++ with the original
four-argument stdcall ABI and `/GX` cleanup. It implements saved placement,
palette and cursor handling, owner-drawn controls, eight owned positioned
bitmaps, optional spoken dialog, command handling, and all observed message
arms. Its 15 direct semantic helpers are accepted Product matches. The source
contains no ASM, `_emit`, naked function, volatile shaping, fake dependency,
dead work, or embedded original data.

The current maskless schema-4 boundary has 1,454 hard differences across all
2,620 compared bytes. Major branch entries remain aligned through dialog
initialization, so the residual does not indicate missing game behavior.

Twenty-two official meaningful runner variants were measured across three
passes (`8 + 7 + 7`). The last structural win occurred in the second pass;
eleven subsequent variants produced no further structural improvement. Two
historical register-hint experiments are excluded from current policy review,
leaving twenty policy-clean variants and ten policy-clean non-improving trials
after the last win. All three passes restored their baseline source/object.

The remaining blockers are structural:

- the candidate reserves a `0x430` frame while the original uses `0x27c` and a
  shared 500-byte buffer;
- three zeroing sites lower as external `memset` calls rather than the
  size-specific original forms; and
- both eight-member cleanup families target a positioned-bitmap destructor
  wrapper instead of the accepted destructor directly.

The lane is frozen. Reopen only when a sibling VC4 `/GX` dialog supplies an
authentic shared-buffer source pattern that produces the `0x27c` frame without
moving the aligned branches, or Product ownership is consolidated so all
callback cleanup relocations target the accepted positioned-bitmap destructor
directly. Do not revisit for another shared-local permutation, intrinsic
spelling, register hint, wrapper spelling, or translation-unit perturbation.

Bound hashes:

- source: `8886a49011e297464829fe69a4a199951fbff20372c6f52c72dc68d21ca78f2e`
- retained VC4 object: `8a8542ef92db3523cd714c517aa44dd3c659d44d6c623555fd93f1b2e95b3f61`
- linked candidate PE: `2e1f25963d750e1670a71edb7f7e7eb04718b48d81a47e643d108ff8fc8e148c`
- linked candidate function: `7fdcf3ce5c7229c903dab9834f0a8b80ba0d6af0dac428f348b80fe7b2ce08ca`
- original PE: `c81585430a7918f64e4f1af13177c4b533a42179b508c43bb2ab5bcced24c35f`

The `55pct-v3` refresh changed the strict count from 1,451 to 1,454 solely
through linked relocation values at `LoadSavedDialogPlacement`, `LoadStringA`,
and `GetDlgItem`. The Product source and retained VC4 object are byte-identical,
so the freeze and revisit condition remain unchanged.

Detailed ignored dossier and runner evidence live under
`artifacts/otmatch/sessions/55pct-v2/implementation-plans/talk-dialog`.

## `55pct-v4` linked-provenance refresh

The retained source and VC4 object
(`8a8542ef92db3523cd714c517aa44dd3c659d44d6c623555fd93f1b2e95b3f61`)
are byte-identical to `55pct-v3`. Relinking made byte `+0xb1` of the
`OtPersistDialogPlacement` REL32 operand match incidentally, moving the strict
result from 1454/2620 to 1453/2620 without structural change. The refreshed
candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`0cf40dca6bbfe29463dff519cd66311b3213f1198373e0baaf0b406053ed6614`.
This is provenance-only rebinding; the freeze disposition is unchanged.
