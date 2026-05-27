# Asset Classification Review

Observed locally on 2026-04-27 from the sample disc currently in `Sample/`.

## Scope

This pass covers the four primary game resource containers:

- `Sample/Oregon Trail CD/OTWIN32/OREGON32.DLL`
- `Sample/Oregon Trail CD/OTWIN32/Oregon32.exe`
- `Sample/Oregon Trail CD/OTWIN/OREGONSP.DLL`
- `Sample/Oregon Trail CD/OTWIN/OREGON.EXE`

The scanner treats executable code as outside the resource tree, `RT_STRING`
blocks as strings, prose-like `RT_RCDATA` as text, and the remaining resources
as typed assets or non-asset control records. The "unreferenced" bucket below is
a review bucket: it means "not referenced by the recovered descriptor/table
paths yet," not "proven unreachable."

## Current RCDATA Classification

| Container | Registered assets | Descriptor-backed bitmaps | Review candidates | Text RCDATA | WAVE RCDATA | Control | Unknown |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `OREGON32.DLL` | 239 | 35 | 24 | 88 | 6 | 1 | 0 |
| `Oregon32.exe` | 40 | 116 | 1 | 18 | 12 | 0 | 0 |
| `OREGONSP.DLL` | 228 | 35 | 37 | 88 | 6 | 1 | 0 |
| `OREGON.EXE` | 39 | 116 | 2 | 18 | 12 | 0 | 0 |

`RT_RCDATA 0x00C8` in `OREGON32.DLL` and `OREGONSP.DLL` is now classified as
`control`, not an unknown asset. The startup decompilation loads it into the
wave-audio support flag.

Two additional named `RT_RCDATA` rows in `OREGON32.DLL` sit outside the numeric
manifest path:

- `BMP_SNAKE_RIVERSNOW`
- `BMP_SNAKE_RIVERCLDYSNOW`

Both are 300x177 raw indexed bitmap payloads, not `RT_BITMAP` resources and not
BMP files with `BM` headers. They are extracted by `otassetaudit` under
`artifacts/asset-audit-2026-04-27/full/named_assets_for_review/`.

## Extraction Check

The extraction tool can read all currently classified assets in the four
primary containers. A full primary-container batch conversion produced:

| Kind | Count |
| --- | ---: |
| Bitmap descriptors | 304 |
| Raw indexed bitmaps | 610 |
| Embedded WAVE resources | 36 |
| RCDATA text payloads | 212 |
| String table blocks | 144 |
| Standard DIB bitmaps | 4 |
| Icons | 4 |
| Cursors | 2 |

Conversion failures: `0`.

Latest generated review output:

- `artifacts/asset-audit-2026-04-27/full/manifest_*.csv`
- `artifacts/asset-audit-2026-04-27/full/unreferenced_assets.csv`
- `artifacts/asset-audit-2026-04-27/full/extracted_for_review/`
- `tools/ghidra/otwin32/output/resource_reference_audit_oregon32_exe.csv`
- `tools/ghidra/otwin32/output/resource_reference_audit_oregon32_dll.csv`
- `tools/ghidra/otwin/output/resource_reference_audit_oregon_exe.csv`
- `tools/ghidra/otwin/output/resource_reference_audit_oregonsp_dll.csv`

## Evidence Levels

Use the asset labels as triage, then reconcile them with Ghidra:

- `descriptor/table referenced`: parsed descriptor records or recovered tables
  name the resource id.
- `code/decompile referenced`: `OtwinDumpResourceReferences.java` finds exact
  scalar/name references and the matched function decompiles into a plausible
  loader path.
- `review candidate`: present and extractable, but not explained by current
  descriptor/table/reconstructed-source evidence.
- `weak review candidate`: possible dynamic id arithmetic or name composition
  could evade direct scans.

## Mislabeled Or Weakly Labeled Assets

The previous manifest output could collide `OREGON32.DLL` with `Oregon32.exe`
because both used the extensionless stem `Oregon32` on a case-insensitive
filesystem. Converter output keys now include the extension, for example
`OREGON32.DLL` and `Oregon32.exe`.

The generic `cut_event_v*` labels were also too weak. They now use visual and
event-table context, but should remain candidate labels until Ghidra reference
evidence closes the loop:

- `0x4EF1`: `cut_winter_hunter_event`
- `0x4EFE`: `cut_dead_ox_storm_event`
- `0x4F05..0x4F07`, `0x4F09`: likely `Help from an Indian` alternates

The two named `BMP_SNAKE_RIVER*` resources are weakly classified by their
resource names: they render as Snake River canyon-style snowy variants, but no
current decompile or reconstructed source path references those names. Dynamic
name construction remains an open possibility.

The Ghidra resource-reference pass promoted several Win32 rows out of the
review-candidate bucket:

- `0x3CD6`: directly loaded by `OtDeathDialogProc @ 0x00410da0`.
- `0x3F35`, `0x3F36`, `0x3F38`, `0x3F39`, `0x3F3F`, `0x3F41`, `0x3F42`,
  `0x3F43`, `0x3F49`: selected by `FUN_00427cf0 @ 0x00427cf0` and loaded as
  trade-dialog portraits.

## Review-Candidate Assets

There are 39 unique review-candidate bitmap ids, extracted 64 times across the
16-bit and 32-bit containers. The unique-id count stays at 39 because some IDs
are now Win32-referenced but still unproven in the 16-bit path:

| Category | Unique ids | Likely purpose |
| --- | ---: | --- |
| Splash illustrations | 4 | Painted title/about-card or attract-card scenes; present in `OREGONSP.DLL` only. |
| Guidebook/trade portraits | 23 | 196x250 speaker portraits. Nine Win32 ids are trade-dialog referenced; the remaining Win32 ids and NE copies remain review candidates. |
| Event images | 6 | Trail-event alternates, including winter hunter, dead-ox storm, and extra `Help from an Indian` panels. |
| Hunt backgrounds | 2 | Extra terrain 9 seasonal variants not referenced by the recovered hunt spawn table. |
| Location backgrounds | 2 | Extra Independence Rock location variants not referenced by the recovered route slot table. |
| Overland travel sprite | 1 | Extra 67x25 wagon/fire transition frame between the base and overlay frame ranges. |
| Trail incident illustration | 1 | Larger abandoned-wagon/bones scene adjacent to the burying/mourning event art. |

The review PNGs are under
`artifacts/asset-audit-2026-04-27/full/extracted_for_review/`.

Before any of these are promoted from "review candidate" to "unused," run the
resource-reference Ghidra script against the imported Win32 and Win16 targets
and inspect any decompiled matched functions.

## 2026-05-27 Audit Refresh

Re-ran `otassetaudit` against the same four primary containers. Output is at
`artifacts/asset-audit-2026-05-27/full/`. Findings are structurally identical
to the April baseline: 64 numeric review-candidate rows across 39 unique IDs,
and the same two named `RT_RCDATA` rows in `OREGON32.DLL`
(`BMP_SNAKE_RIVERSNOW`, `BMP_SNAKE_RIVERCLDYSNOW`). No new extractable assets
have emerged.

Recovery work since the April pass has documented load paths for several
resource IDs that were already in the registered-asset bucket, so they do not
shift the review-candidate counts but tighten the classification confidence:

- Audio control `0xc8`: confirmed as the mandatory wave-audio support flag
  loaded by the runtime startup path (`docs/recovery/app/runtime_audio_notes.md`).
- Hunt projectile sprite `0x898` and hunt sound RCDATA `0x9c4..0x9c8`:
  documented in the hunt sprite lifecycle reconstruction
  (`docs/recovery/hunt/hunt_sprites_notes.md`).
- Rafting crash audio `0x4e3e`: documented in the rafting audio
  reconstruction (`docs/recovery/river/rafting_audio_notes.md`).
- Hunt target sprite-sheet pairs at `2000+type` and `0x834+type` (dynamic IDs):
  documented in the same hunt sprite lifecycle notes.

The remaining coverage gap is unchanged from the original audit: the
`OregonTrailViewer` scanner only walks numeric resource names, so the two
named `BMP_SNAKE_*` rows still extract only via `otassetaudit`. Promoting
named-resource enumeration into the general viewer scanner closes the last
known asset gap.
