# Asset Audit - 2026-04-27

Scope: Win32 `OTWIN32/Oregon32.exe`, Win32 `OTWIN32/OREGON32.DLL`,
Win16 `OTWIN/OREGON.EXE`, and Win16 `OTWIN/OREGONSP.DLL`.

Generated review output lives under:

- `artifacts/asset-audit-2026-04-27/full/binary_sections.csv`
- `artifacts/asset-audit-2026-04-27/full/resources_*.csv`
- `artifacts/asset-audit-2026-04-27/full/strings_*.csv`
- `artifacts/asset-audit-2026-04-27/full/manifest_*.csv`
- `artifacts/asset-audit-2026-04-27/full/unreferenced_assets.csv`
- `artifacts/asset-audit-2026-04-27/full/extracted_for_review/`
- `artifacts/asset-audit-2026-04-27/full/named_assets_for_review.csv`
- `artifacts/asset-audit-2026-04-27/full/named_assets_for_review/`
- `tools/ghidra/otwin32/output/resource_reference_audit_oregon32_exe.csv`
- `tools/ghidra/otwin32/output/resource_reference_audit_oregon32_dll.csv`
- `tools/ghidra/otwin/output/resource_reference_audit_oregon_exe.csv`
- `tools/ghidra/otwin/output/resource_reference_audit_oregonsp_dll.csv`

Terminology note: the CSV filename `unreferenced_assets.csv` is a review-bucket
name, not a final reachability conclusion. The rows are assets that are present
and renderable but are not referenced by the recovered descriptor/table paths
that currently seed the registry.

## Code, Resources, And Strings

The PE binaries have a clean section split:

- `.text`: executable code.
- `.rdata`: read-only data, imports, and literal code-side strings.
- `.data`: mutable globals.
- `.idata`: import tables.
- `.rsrc`: resource tree. Game assets and `RT_STRING` blocks are here.
- `.reloc`: relocation records.

The NE binaries are segmented. Segment flags identify code/data segments; the
resource table is separate and is listed in the per-binary resource CSVs.

String resources are not code locations. They are `RT_STRING` entries in the
resource tree:

- `Oregon32.exe`: 308 decoded strings.
- `OREGON32.DLL`: 316 decoded strings.
- `OREGON.EXE`: 308 decoded strings.
- `OREGONSP.DLL`: 316 decoded strings.

The decoded string CSVs are in `strings_*.csv`. Code-side C strings remain in
the PE data sections and are not treated as extractable assets.

## Extraction Coverage

The current extraction stack can read the main numeric resource assets:

- `otassetdump`: recovered family-oriented PE extractor for hunt, location,
  event, trail UI, shop, trail map, travel, rafting, hunt targets, hunt
  sounds, hunt tables, and strings.
- `otnedump`: NE companion for hunt target sprites only.
- `OregonTrailViewer.Core`: generic PE/NE resource enumeration plus converters
  for numeric descriptors, raw indexed bitmaps, WAVE payloads, string tables,
  cursors/icons, and text RCDATA.
- `otassetaudit`: added in this pass to write section/resource/string CSVs and
  extract numeric review-candidate assets plus named raw-bitmap RCDATA that the
  normal manifest skips.

`otassetdump hunt` previously defaulted to `0x4B00..0x4B5D`, missing two real
terrain-9 background payloads at `0x4B5E` and `0x4B5F`. Its default now covers
`0x4B00..0x4B5F`.

## Evidence Levels

Use these levels before calling a resource unused:

- `descriptor/table referenced`: parsed descriptor records or recovered tables
  name the resource id.
- `code/decompile referenced`: Ghidra finds exact scalar/name references in
  code and the matched function decompiles to a plausible resource-loading path.
- `review candidate`: the asset is present and extractable, but the current
  descriptor/table pass, reconstructed-source grep, and direct Ghidra reference
  scan do not explain a load path.
- `weak review candidate`: same as above, but dynamic id arithmetic or resource
  name composition could plausibly evade a direct scan.

The Ghidra script for the direct-reference step is
`tools/ghidra/otwin32/scripts/OtwinDumpResourceReferences.java`; wrappers live
at `tools/ghidra/otwin32/run_resource_reference_audit.ps1` and
`tools/ghidra/otwin/run_resource_reference_audit.ps1`.

The first direct-reference run changed the classification:

- Win32 `0x3CD6` is referenced by `OtDeathDialogProc @ 0x00410da0`; the
  decompile shows `OtLoadIndexedBitmapFromResource(..., 0x3cd6, ...)`.
- Win32 trade-dialog portraits `0x3F35`, `0x3F36`, `0x3F38`, `0x3F39`,
  `0x3F3F`, `0x3F41`, `0x3F42`, `0x3F43`, and `0x3F49` are returned by
  `FUN_00427cf0 @ 0x00427cf0`, then passed to the bitmap resource loader.
- The same IDs remain review candidates in the NE manifests until the 16-bit
  path is decompiled or otherwise accounted for.

## Mislabeled Or Missed Assets

- `0x4B5E` and `0x4B5F` are real 580x306 hunt backgrounds, but are outside the
  recovered selector/spawn-table range. They should stay in the review-candidate
  bucket until the Ghidra reference/decompile pass finds a load path.
- `BMP_SNAKE_RIVERSNOW` and `BMP_SNAKE_RIVERCLDYSNOW` are named `RT_RCDATA`
  resources in `OREGON32.DLL`. Despite the `BMP_` prefix, they are raw 8-bit
  indexed pixels, not `RT_BITMAP` resources and not BMP files with `BM` headers.
  Both render as 300x177 Snake River snowy/cloudy-snow location backgrounds.
- The numeric `RT_RCDATA` manifests have no remaining `unknown` rows after the
  current registry/text/WAVE/control classifications. That means every numeric
  row has a current heuristic classification; it does not prove every
  review-candidate row is unreachable.
- The named `BMP_SNAKE_*` resources were the coverage gap because the existing
  manifest only indexes numeric resource names. These are weak review
  candidates because a dynamic name-composition path could evade a string grep.

## Review Assets

Numeric review-candidate rows after the Ghidra reference pass: 64 rows across
39 unique IDs. Some IDs are Win32-referenced but still appear here because the
16-bit path has not been proven.

Unique numeric review-candidate asset IDs found:

| Resource(s) | Container(s) | Purpose guess |
| --- | --- | --- |
| `0x0001..0x0004` | `OREGONSP.DLL` | Splash/title-card style illustrations: settler scene variants, snowy forest, red-rock coast. |
| `0x3B11` | `Oregon32.exe`, `OREGON.EXE` | Extra overland travel wagon/ox transition frame. |
| `0x3CD6` | `OREGON.EXE` | Larger trail tragedy scene with abandoned wagon/bones. Win32 is referenced by `OtDeathDialogProc`; Win16 still needs follow-up. |
| `0x3C68`, `0x3C69` | `OREGON32.DLL`, `OREGONSP.DLL` | Extra Independence Rock location background variants. |
| `0x3F35..0x3F4B` | `OREGON32.DLL`, `OREGONSP.DLL` | Guidebook/trade portrait set, 23 entries. Nine Win32 IDs are referenced by the trade dialog; the remaining Win32 IDs and the NE copies remain review candidates. |
| `0x4B5E`, `0x4B5F` | `OREGON32.DLL`, `OREGONSP.DLL` | Extra terrain-9 hunt background variants. |
| `0x4EF1` | `OREGON32.DLL`, `OREGONSP.DLL` | Winter hunting/accident event panel candidate. |
| `0x4EFE` | `OREGON32.DLL`, `OREGONSP.DLL` | Dead-ox storm event panel candidate. |
| `0x4F05`, `0x4F06`, `0x4F07`, `0x4F09` | `OREGON32.DLL`, `OREGONSP.DLL` | Alternate help-from-Indian event portrait/background variants. |

Named raw-bitmap review assets found:

| Name | Container | Purpose guess |
| --- | --- | --- |
| `BMP_SNAKE_RIVERSNOW` | `OREGON32.DLL` | Named Snake River snowy location-background variant. |
| `BMP_SNAKE_RIVERCLDYSNOW` | `OREGON32.DLL` | Named Snake River cloudy-snow location-background variant. |

All numeric review-candidate assets extracted successfully to
`artifacts/asset-audit-2026-04-27/full/extracted_for_review/`.
The two named Snake River assets extracted successfully to
`artifacts/asset-audit-2026-04-27/full/named_assets_for_review/`.

## Open Checks

- Reconcile the remaining no-hit rows before promoting any review candidate to
  a stronger "unused" conclusion. The direct scan does not prove anything about
  computed low IDs (`0x0001..0x0004`) or dynamic table/name paths.
- No recovered source/decompile text currently references `BMP_SNAKE_RIVERSNOW`
  or `BMP_SNAKE_RIVERCLDYSNOW` by name. Their runtime path still needs targeted
  decompilation around location/background selection if we want to prove whether
  they are genuinely unused or loaded through a name-composition path.
- The viewer/batch converter still focuses on numeric resource names. Use
  `otassetaudit` for named raw-bitmap extraction until named resources are
  promoted into the general viewer scanner.
