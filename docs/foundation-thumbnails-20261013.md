# Shared thumbnail adoption — October 13, 2026

This increment extends primary Oregon Trail's search checkpoint `b393ec74` and retains exact Shared submodule `82f2fa0a4fe42b67d060a2c30e52be33ac8afd8f`. It does not complete the application migration.

## Implemented and integrated

- The Assets toolbar switches between the original resource tree (List) and Shared's virtualized thumbnail gallery. Search/type visibility affects both. Original node identities and recursive export checks remain authoritative; preview focus stays separate. View mode persists through Shared workflow settings; each mode retains its own session scroll position.
- Image tiles use original Oregon bitmap, raw bitmap, cursor and icon renderers, then Shared decoding/fitting and the 512 MiB application cache. Cache identity includes source, catalog occurrence/language, fitting recipe/extent and actual resolved artwork bytes, including palette effects.
- Audio tiles use the music-note fallback and inspected WAVE/MIDI duration, or an explicit unknown duration. No tile starts playback or MIDI synthesis. Tooltips retain original list fields, paths and resource-language identity.
- Shared's bounded thumbnail worker retains the source lease. Replacement cancels old work and waits for its drain before starting another loader. Recycling cancels obsolete requests; page shutdown awaits retirement. Live localization updates existing tiles.
- Portable processing references the recorded Shared Media project. Only affected application/test lock graphs changed; package versions remain unchanged. The existing copied notices reach the portable output.

## Validation

The affected Release/Full portable build and 22 focused tests pass: seven new producer cases plus the existing eight projection and seven recursive-selection cases. The Windows build passes. Build details, exact source/payload hashes and final diagnostics are recorded in canonical Shared's `docs/validation/otv-thumbnails-20261013.json`. Introduced test-token and nested-expression findings were repaired, not suppressed.

Native interaction remains pending: keyboard and tooltip accessibility, list/gallery scroll and hidden-focus continuity, category checks, language/theme/DPI changes, recycling and replacement during resource rendering, and shutdown. No desktop was launched or controlled during this increment.

## Remaining boundaries

Original resource renderers remain synchronous and may allocate internally before the output guard. Resources are rendered before persistent-cache lookup to incorporate resolved companion/palette content safely; avoiding that repeated work requires extracting companion preparation. These limits are not full memory/performance qualification. Existing playback implementation, waveform adoption, text/property presentation, processing consolidation, diagnostic debt and platform/publish/license gates remain open.
