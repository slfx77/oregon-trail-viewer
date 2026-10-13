# Shared Data byte inspection - October 13, 2026

This increment follows `330bf0e` and retains exact clean Shared submodule
`bb4f49dd6c0ca9631eba6629595fa6deda9e51f4`.

Data now instantiates Shared `AssetContentView` and `AssetContentReader` for the
original catalog's loose files and PE/NE resources, including unrecognized
resources. Shared supplies bounded text/hex pages, encoding selection, offsets,
search, native controls and cancellation. The original metadata JSON remains in
an expandable panel below the catalog. The shared two-pane layout provides
rounded cards, a splitter and session-only browser collapse/width state.

The application adapter validates exact catalog-object membership, retains its
own source lease and opens through the original source on a worker. Named/numeric
identities, language, original bytes and NE allocation padding remain unchanged.
Selection and source replacement invalidate old preparation; Shared immediately
cancels prior reads and retains their owners until drain. Stale unsubmitted owners
remain available for cleanup retry. Window retirement drains factories and reads
before its source/localization cleanup. Language and navigation retain the reader,
page, search and panel state; hidden content stops its current read/search work.
Conversion checks, decoded previews, CLI and output behavior are unchanged.

All 11 focused cases pass: eight new adapter cases and three existing workspace
cases. Release/Full portable and Windows builds pass with 6 and 21 warnings,
zero errors and no findings in changed files. Two initial Windows findings
(an empty cancellation catch and synchronous cancellation during async disposal)
have a passing successor. The final GUI is in the application's usual Release
Windows output, with x64 selected by its existing project settings. Scoped
post-build review is complete. Canonical Shared records source/payload evidence
in `docs/validation/otv-content-20261013.json`.

Native layout/DPI, keyboard, screen-reader access, selection races, navigation,
theme/language and close-during-read acceptance remain queued. Shared bounds its
page/search buffers; original embedded extraction still buffers the whole module
and resource. Files are opened lazily using the existing source behavior, not
captured as immutable file handles during catalog scan. Membership and original
source lookup are linear in catalog size. Remaining conversion-job adoption,
resource buffering and complete quality/platform/release gates remain open.
