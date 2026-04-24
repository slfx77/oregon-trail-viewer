# otnedump

Companion to `tools/otassetdump` for the 16-bit NE binaries
(`OREGON.EXE`, `OREGONSP.DLL`). Re-uses `OregonTrailViewer.Core.NeResources`
to read the resource table directly from file bytes — `LoadLibraryExW`
on 64-bit Windows can't load NE modules.

## Usage

```
dotnet run --project tools/otnedump -- \
  --binary "Sample/Oregon Trail CD/OTWIN/OREGONSP.DLL" \
  --output tools/ghidra/otwin/output \
  --category hunttarget
```

Writes:

- `<output>/hunttarget_asset_dump_dll/hunt_target_sprites.csv`
- `<output>/hunttarget_asset_dump_dll/bitmaps/hunt_target_*.bmp`

The CSV mirrors the 32-bit twin's schema (with extra
`allocated_bytes`/`trimmed_bytes` verification columns). BMPs use a
greyscale identity palette — sufficient for sanity-checking the strip
shape; for true colour use the viewer's PalettedImageRenderer.

## Categories

- `hunttarget` — hunt target sprites (resource ids 0x07D0–0x07D9 primary,
  0x0834–0x083D mirror).

Other categories (location backgrounds, event images, etc.) will be
added as their NE-side dimensions are recovered.
