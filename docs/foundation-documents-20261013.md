# Shared resource document presentation - October 13, 2026

This increment follows primary `dfdea4e9` and retains exact Shared submodule
`82f2fa0a4fe42b67d060a2c30e52be33ac8afd8f`.

The Assets preview instantiates Shared `StructuredDetailsView` for string-table
blocks and decoded RCDATA prose. The local list/template, text scroll surface and
display-row type are removed. Shared owns native recycled rows, selectable text,
theme styling, accessibility and live caption localization. The document supplies
its title, so the page hides its duplicate title while showing that document.

The application adapter retains original PE/NE resource-language selection,
string-block layouts and parser ordering, numeric string IDs, and prose decoding
including whitespace and trailing padding behavior. Source text remains invariant
under language changes. Resource reading occurs on a worker while the existing
preview operation retains the source lease. Cancellation and exact source/selection
checks reject late results and errors. Prepared documents retain copied values
and source-generation/occurrence markers, with no independent navigation or source
owner. Existing converter, export-selection and CLI behavior are unchanged.

All 15 focused cases pass, including six new document-adapter cases. Release/Full
portable and Windows builds pass with 6 and 21 warnings respectively, zero errors
and no introduced findings. Scoped post-build WinUI review is complete. The
source-bound results are recorded in canonical Shared's
`docs/validation/otv-documents-20261013.json`. Native selection/copy, resizing,
accessibility, language/theme, navigation and replacement interaction remain pending.
This increment does not implement raw text/hex paging or search. Legacy resource
extraction still reads the module and full resource; bounded embedded extraction,
MIDI, remaining processing and the complete quality/release gates remain open.
