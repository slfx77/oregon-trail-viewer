# Resource browser search and visibility filters

The existing resource tree now uses Shared's `BrowserFilterToolbar`,
`BrowserTypeFilterControl`, `BrowserTypeFilterSelection` and hierarchical
`BrowserFilterController`. This adoption uses the unchanged submodule commit
`82f2fa0a4fe42b67d060a2c30e52be33ac8afd8f`.

Search matches original names, details and resource identities, including language
IDs. Ancestors provide context for nested matches. Visibility checkboxes list
the asset types present in the source. The original category menu remains an
export-selection action: hiding an item does not uncheck it or exclude it from
the captured conversion input.

The page retains native node wrappers, expansion state and logical preview focus
while filtering or sorting. Hiding the focused row keeps its preview active;
showing it again restores selection without reopening the source. Source
replacement clears old node references and focus while retaining the query and
surviving type choices. Language changes retain the same controls and state.

Implementation and consumer wiring are complete for this slice. The portable
Release build with Full analyzers and locked dependencies passes. All 15 focused
tests pass, including eight new projection cases and seven existing recursive
selection cases. These cover nested context, empty structural rows, duplicate
language-specific resources, exact source membership and checked export capture.
The Windows Release build with Full analyzers also passes. The portable build
reports one existing vulnerability-feed warning; Windows reports 113 warnings.
Neither build reports an error or a finding in the changed files. Existing
diagnostic debt is not cleared by this component check.

Native interaction acceptance remains pending: verify narrow/DPI layouts, typing
and keyboard access, unopened filter-menu localization, hidden playing previews,
expansion retention and selection-event timing. No GUI was launched for this
change while the Bethesda session held the interaction window.

This closes the shared search/type-filter implementation slice of M3. Thumbnail
modes and their scrolling/cache integration, waveforms, remaining processing and
domain presentation, quality/licensing and platform/release acceptance remain
open. Historical workspace evidence remains in
[the layout adoption record](foundation-workspace-adoption-20261012.md).
