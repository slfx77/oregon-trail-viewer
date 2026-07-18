# 55% frozen-WIP revalidation

Date: 2026-07-18

## Scope

The semantic-readiness preparation at commit
`09b2a6b34445bdd41a0908cdad78c92ff3cbe87b` consolidated application-module,
resource-module, CD-media, Sound, and Music globals and standardized one dialog
callback return type. Those policy-clean changes altered eleven source hashes in
`tools/otmatch/frozen-wip.csv`, so the fail-closed WIP scanner correctly refused
to reuse their historical freeze bindings.

This review binds the affected rows to the clean `55pct-v14/baseline` VC4
candidate. The candidate SHA-256 is
`1e7a628d881d4aa42a36f82431df757e5f32f82f11a67b3554cf780ac66cff47`.
The full matcher reported 732 passes, 124 allowed WIP rows, one
promotion-ready WIP row, zero regressions, and zero errors. The Product source
audit and strict EXE/DLL Product links also passed.

An independent v13-to-v14 COFF comparison found eleven changed source hashes.
Ten changed whole-object hashes; the `long`-to-`int` Willamette callback
source change produced the identical object. Nine of the ten changed objects
retain every raw section byte and relocation offset/type and differ only in
relocation symbol identity. The remaining InitWillamette object removes only a
redundant four-byte `.otdat` section. Its retained sections reproduce exactly:
the 94-byte `.otsem` section hashes to
`01bb35644af469c5f64d2606229e9b3e3a389839d7982c4eef306bfec07c7c2a`,
the 3,786-byte `.otsem` section to
`fde25a42ef237fe03a44e9875dcb1e709545c41a9aacd57a0bd293af1d2811f4`,
and the 64-byte `.xdata$x` section to
`7ba00a4ad55e950db95e3c3577f21085f21422b278b3108f13408a8b7f12318e`.

## Decision

All eleven rows remain frozen. The source changes correct canonical global
identity, remove an explicit zero initializer from zero-filled storage, or
standardize a 32-bit callback return spelling. They do not introduce the new
type, ownership, lifetime, or allocator evidence required by the rows' existing
revisit conditions, and they do not invalidate the documented variant sweeps.
No row became a strict match or promotion-ready.

The current strict-linked residuals were reproduced with a diagnostic scan that
disabled freeze filtering only long enough to measure the changed rows. The
normal scanner must continue to use the refreshed frozen ledger without that
diagnostic switch.

| RVA | Function | Source change reviewed | Prior residual | Current residual | Decision |
|---:|---|---|---:|---:|---|
| `0x253a0` | `OtInitWillametteValleySummaryDialog_000253a0` | Removed an explicit zero initializer from canonical zero-filled leaderboard storage. | 645/3763 | 617/3763 | Retain freeze; food-display allocation plateau is unchanged. |
| `0x24f50` | `OtWillametteValleySummaryDialogProc_00024f50` | Standardized the DLGPROC return spelling from `long` to `int`; both are 32-bit under VC4. | 584/1089 | 567/1089 | Retain freeze; ESI/EDI plateau is unchanged. |
| `0x229e0` | `OtRiverCrossingChoiceDialogProc_000229e0` | Replaced the legacy application-module alias with its canonical owner. | 2828/3658 | 2814/3658 | Retain freeze; no type or observable-use evidence for the zero-only local region was added. |
| `0x96b0` | `OtStoreExDialogProc_000096b0` | Replaced legacy audio aliases with the canonical Sound flag. | 471/1942 | 453/1942 | Retain freeze; the GetWindowRect register-coloring plateau is unchanged. |
| `0x15380` | `OtSetupInitHuntDialog_00015380` | Replaced the legacy application-module alias with its canonical owner. | 21/400 | 21/400 | Retain freeze; candidate function bytes and Hunt-state ownership remain unchanged. |
| `0x1c980` | `OtTrailDivideDialogProc_0001c980` | Replaced the legacy application-module alias with its canonical owner. | 389/1714 | 366/1714 | Retain freeze; no callback, payload, or owner-state type evidence was added. |
| `0x2d5d0` | `OtRefreshTrailStatusPanel_0002d5d0` | Replaced the legacy application-module alias with its canonical owner. | 384/1604 | 382/1604 | Retain freeze; the final-buffer and owner/GetDlgItem allocation blockers remain. |
| `0x21020` | `OtTalkDialogProc_00021020` | Replaced a legacy audio alias with the canonical Sound flag. | 1453/2620 | 1439/2620 | Retain freeze; neither the shared-buffer frame nor EH ownership changed. |
| `0x23880` | `OtRiverCrossingHelpDialogProc_00023880` | Completed the prerequisite application-module consolidation. | 908/1304 | 898/1304 | Retain freeze; the revisit condition also requires lifetime, type, or EH-owner evidence, which is still absent. |
| `0xad80` | `FUN_0040ad80_0000ad80` | Its shared TU adopted canonical module and audio identities. | 70/196 | 70/196 | Retain freeze; the helper has no material semantic or type change. |
| `0x285a0` | `OtCreateRiverCrossingState_000285a0` | Replaced legacy module/audio aliases with canonical application, Sound, and CD-media globals. | 661/1477 | 661/1477 | Retain freeze; allocation-temporary reuse remains unresolved. |

The refreshed CSV rows bind the exact current source SHA-256, candidate object
SHA-256, per-function candidate SHA-256, compared-byte coverage, and residual.
Their prior detailed notes remain the authoritative record of attempted source
shapes and stop conditions; this note records only the checkpoint transition.
The evidence chain retained by this transition is:

| RVA | Prior detailed evidence | Prior SHA-256 |
|---:|---|---|
| `0x253a0` | `docs/recovery/river/init_willamette_valley_summary_dialog_2026_07_18_notes.md` | `fd3c8c1c2a3fe9945d2a08f7dd5d86cbac1b657909c64ee5f800058fec03e502` |
| `0x24f50` | `docs/recovery/trail/willamette_summary_dialog_proc_2026_07_18_notes.md` | `ab2db6cf1d8a24c32d6115e8b8299646cd8cda4da1b6d0e9a9c3ffe972cbef9f` |
| `0x229e0` | `docs/recovery/river/river_crossing_choice_dialog_proc_2026_07_18_notes.md` | `fdf60156a9ee7a9cd9f41eb295b63dbfc5329330eafd380b48a7131e561c80a7` |
| `0x96b0` | `docs/recovery/trade/store_ex_dialog_proc_2026_07_18_notes.md` | `034ef143e1c09bca2ac95e452ed84f84338d6412632a392c90b8ec9126043ffd` |
| `0x15380` | `docs/recovery/hunt/setup_init_hunt_dialog_2026_07_16_notes.md` | `996cc5582eda8e0fa5db0e6443117d15a57e01ca5d74a421034dfe69d8c8f1f0` |
| `0x1c980` | `docs/recovery/trail/trail_divide_dialog_proc_2026_07_16_final3_notes.md` | `94e43078835f62fd613dccc25b36cca858b9d051c6583448feef65ff1c9e01ae` |
| `0x2d5d0` | `docs/recovery/trail/refresh_trail_status_panel_2026_07_16_notes.md` | `501c441b452e502d98b94b81bb69732ac26f888f23ea4347e9e05779402d5457` |
| `0x21020` | `docs/recovery/trail/talk_dialog_proc_2026_07_17_notes.md` | `83062bd0d815bcbcd5101c17e964c16a8b0be8ac45bef400b3bc87255dda1653` |
| `0x23880` | `docs/recovery/river/river_crossing_help_dialog_proc_2026_07_17_notes.md` | `5122f3cf223dba51cfbc85f7b4c8ceff89b43e416ef3ee8eb1b7db81183fb815` |
| `0xad80` | `docs/recovery/trail/guide_book_page_refresh_2026_07_17_notes.md` | `3f5b83e142108c6a96e877202bdcc410a784be1c1fd06723dab1ea9e814df15a` |
| `0x285a0` | `docs/recovery/river/create_river_crossing_state_2026_07_18_notes.md` | `ae1b1205cf36784b5431ef24e3e2b6bc0f10fcdeacc4bc0e5d1db745590473e3` |
