# Shared resource workspace adoption

## Current route disposition — October 13

This disposition extends primary OTV `55314ae` with cancellable DLS parsing and default-bank publication and
retains exact Shared `d7080cceff754bc0c04a9a83447a235b52aa6022`.
It records implementation and remaining work, not application or program completion. The canonical `routes-otv.md/json` inventory remains the
historical OTV `27b1e64e` / Shared `2d498be3` census; its counts, registration hashes
and acceptance evidence are not a fresh survey of this source. Earlier sections
below retain their own source and receipt attribution.

| Routes | Common implementation and adoption | Remaining implementation |
| --- | --- | --- |
| Data, Assets, Settings; source open-file/open-folder/refresh | Persistent Shared shell, source toolbar, window services and one browser session. Maps is explicitly hidden. | No new destination is implied; unsupported actor, 3D, video, semantic-script and map capabilities remain out of OTV scope. |
| Data browsing and inspection; CLI scan/inspect | Shared table search, sorting, sizing and copying; exact catalog metadata in `StructuredDetailsView`; original text/hex in `AssetContentView`. | Native interaction acceptance remains separate from implemented controls. |
| Data original extraction; CLI extract | Registered `otv.extract`, Shared export presentation and retained source ownership. GUI offers focused or checked original extraction and overwrite. Shared checks remain independent of preview focus and Assets conversion intent; visible header checks preserve hidden entries. CLI retains repeated exact IDs and independent results. | All 21 focused extraction/selection/CLI cases pass. Full portable6/0 and Windows21/0 pass; native checkbox/extraction interaction remains pending. |
| Assets categories/checks/search/List-Thumbnail/sort | Shared checks, visibility-only filtering, gallery, cache and workspace; category checkboxes still express conversion intent. The existing native hierarchy now borrows Shared table headers, resizing/autofit, indentation-aware sizing and cell copying. | Sibling comparison remains the original portable application policy; the native tree retains wrappers, expansion, focus and checks. Nine focused cases pass. Native alignment, recycling, copying and accessibility remain pending. |
| Assets convert/cancel; CLI convert | Registered `otv.convert`, captured selection/options, Shared job ownership and existing grouped outputs. | GUI captures an explicit overwrite option before its picker and presents copied completed results through Shared table sorting, sizing and copying, with original source/output roots. Current portable and Windows Full builds pass (6/21 existing warnings, no errors); all 20 conversion/results/CLI cases pass without skips. Native completed/partial-result interaction remains unverified. |
| Image, WAVE/MIDI and document previews; theme/language; CLI help/capabilities/preferences | Existing shared viewers, playback/session controls, documents and settings remain mounted with application format adapters. | Native acceptance, fidelity and performance limits below remain; this disposition does not repeat earlier component testing. |

The retained-result implementation reports immutable confirmed outcome groups at the
existing final output installation boundary. After Shared drains the job, the
GUI presents the returned full result list or the confirmed partial list before
its canceled/faulted status. Staged and unattempted items are never successful
rows. Grouped CSV output, manifests, public overloads and CLI cancellation/exit
behavior stay unchanged. All 20 focused cases pass, including six new retained
result cases; native cancellation/close acceptance remains open. Staging cleanup
keeps its prior behavior, including the possibility of replacing an execution
exception when cleanup itself fails.


### Cancellable DLS parsing and default-bank publication - October 13

Existing DLS readers now accept cancellation through chunk searches, samples,
instruments, regions, loops, articulation connections and result publication.
Old overloads, borrowed sample slices, ordering, permissive tails and malformed
input errors remain. The default Windows cache also forwards cancellation and
streams SF2 through Shared's existing staged writer. A failed replacement keeps
the prior bank and metadata; a retry can finish. Paths, source fingerprints,
cache-hit behavior and missing-bank messages are unchanged.

All 55 affected cases pass without skips, including ten new parser/cache cases.
Full portable and Windows builds pass with 6 and 21 warnings respectively and
zero errors. Initial test-token diagnostics have corrected successors; no
changed-file findings remain. Four existing test files only forward test tokens;
their inputs, assertions and fixture gates are unchanged. Narrow documented
exceptions retain explicit legacy-overload checks. Native acceptance is still
pending. The existing cache lock, complete DLS bytes/decoded model allocations,
synchronous public Load file read and separate bank/metadata publication remain
limits. Evidence: canonical `docs/validation/otv-dls-cancellation-20261013.json`.

### Streamed sound-bank generation - October 13

SF2 serialization now supports a borrowed, forward-only destination with writes
bounded to 64 KiB and cancellation between writes. The byte-array API remains
available and allocates one final encoded bank. Four predecessor fixtures retain
their exact serialized hashes, including the original odd-byte sample behavior.
DLS playback generates into the existing Shared seekable snapshot, reuses its
content hash, and retires the generated input after parsing. It no longer builds
an intermediate complete SF2 array or separately hashes that array. The original
input admission limit remains independent of the generated bank size.

All 41 affected tests pass without skips, including 12 new cases, available
Windows gm.dls integration, stream ownership, cancellation, PCM endpoints and
retained synthesis after deleting the source. Full portable and actual Windows
consumer builds pass with 6 and 21 warnings respectively, zero errors and no
diagnostics in the seven changed source/test files. Existing diagnostic debt
remains. For the same 132,264-byte bank, calling-thread writer allocation fell
from 929,384 to 138,320 bytes with the byte-array API; streaming to Stream.Null
allocated 5,968 bytes. These are writer allocations, not peak playback memory.

The DLS parser, sample-model copies, parsed MeltySynth bank and small metadata
builders still allocate. Metadata-builder cancellation remains coarse. Native
playback and shutdown acceptance remain queued under Bethesda's desktop
ownership. No Shared runtime, pin, dependency, GUI or CLI contract changed.
Evidence: canonical `docs/validation/otv-sf2-streaming-20261013.json`.

### Keyboard table copying - October 13

The existing Data, results and hierarchical Assets tables now receive keyboard
column-copy menus through the pinned Shared implementation. Shift+F10/Menu
requests offer named nonempty text columns, with live localized captions and
captured displayed values. Checkbox-only columns are omitted. Pointer cell
copying remains available; text editors retain their own native context menus.
Current native row and source identity are checked again before copying, so a
removed or recycled row cannot supply a newer selection's text. Gallery item
commands and copying share one popup; handler-driven source replacement opens
no stale menu. No application source, source/selection owner or CLI changes.

The Shared ControlGallery Full build passes with 952 warnings/0 errors; the
actual OTV Full Windows build against the settled exact pin passes with 558
warnings/0 errors. No new changed-line diagnostic was reported. Existing warning
debt remains. The extended native probes were compiled, not run: keyboard origin,
unselected-row behavior, live labels, native editor menus, source replacement,
clipboard activation, gallery composition and disposal still need the reserved
native acceptance session. Portable processing is unchanged and was not retested.
Evidence: canonical `docs/validation/otv-keyboard-copy-20261013.json`.

### Hierarchical Assets table — October 13

The existing TreeView now uses Shared `FileTableBehavior` with explicit hierarchy
composition. The behavior cannot install a flat source or filter into the native
tree. Header requests delegate sibling ordering to the application; rejected
requests retain the previous indicator. The extracted comparer keeps nonempty
branches first in both directions, numeric sizes, case-insensitive names/details
and stable ties. Original source order and recursive conversion checks remain
unchanged; thumbnail order still follows the displayed hierarchy.

Shared owns localized headers, resize handles, realized-row autofit and cell
copying. It accounts for native indentation in the leading column, releases
unloaded row subscriptions and preserves column widths during navigation.
The first composite cell copies its filename rather than its checkbox state.
The application uses the platform TreeViewItem template with stretch alignment;
no new source, selection, navigation or processing owner is introduced.

All nine focused portable sibling-order/topology/check cases pass. The Full
portable build passes 6 warnings/0 errors; the final settled-pin Windows build
passes 558 warnings/0 errors after rebuilding dependencies, with no diagnostics
in the changed source. Scoped post-build review found no remaining code issue.
This does not clear preexisting dependency or repository diagnostic debt. Windows
qualification is recorded in canonical
`docs/validation/otv-hierarchical-table-20261013.json`; compilation is separate
from the deferred native probe and actual application interaction. Native checks
must include deeply indented rows at narrow widths, removing the deepest/final
row, expand/collapse, column autofit/resize, cell copy, live labels, recycled
checks, List/Thumbnail focus/scroll continuity and remount. The existing tree
horizontal-scrolling policy remains; narrow/deep layout is not yet accepted.

### Checked originals and interrupted conversion results — October 13

The native Data catalog now uses Shared `AssetCheckSelection` over exact original
entries. Row checks, visible-only header checks and clear-all remain independent
of preview focus and Assets conversion checks. The extraction action captures
membership and overwrite before the picker, retains its original source through
Shared job drain, preserves successful files and reports individual ordinary
failures. Unknown/nonconvertible originals remain extractable. Captured source
and output roots label the result even after source navigation.

The same registered grouped conversion operation now supplies immutable result
chunks after final output installation or ordinary terminal failure. Interrupted
jobs preserve those confirmed rows without reporting staged or unattempted files
as successes. Complete returned lists remain authoritative. This changes neither
CLI output nor cancellation/exit behavior; grouped CSVs and manifests stay intact.

The two affected test sets pass 21 and 20 cases, including 17 new cases and four
CLI cases shared between the runs. Full portable builds pass with six existing
warnings; the final combined Windows build passes with 21 existing warnings and
zero errors. Initial CA1068, missing accessibility namespace and nested-ternary
findings have passing successors. Two XAML input handlers retain a narrow S2325
exception because generated code explicitly wires them through `this`. Scoped
post-build WinUI review passes. No native GUI acceptance is claimed. Evidence:
canonical `docs/validation/otv-originals-retained-results-20261013.json`.

### Deferred native acceptance

Bethesda's reserved desktop must remain undisturbed. Run one later OTV native
acceptance batch when the desktop is available, binding evidence to the actual
tested source and payload. Cover source replacement and retirement; Data search,
sorting, hidden focused-entry extraction, table alignment/scrolling and metadata/
JSON copying; Data row/header checks, hidden checked entries, checkbox focus and
recycling, checked extraction options and partial failures; Assets category
checks versus visibility filters, mode-specific
focus/scroll state and hierarchy; image and playback/waveform interaction;
keyboard access, collapse/expand, resize/DPI, themes, unopened flyouts and live
language. Include overwrite and completed/partial-result copy/localization.
Exercise job cancellation/close, source replacement and retained output results. No GUI acceptance is
asserted by this update.

### Performance, fidelity and release boundaries

Whole parsed-bank/DLS allocations, synchronous decoder work, the public DLS Load
file-read boundary, cache-lock waiting and lazy source path opening remain explicit limits. Thumbnail inputs
are prepared once before cache lookup; cache hits avoid rendering. MIDI capture begins at execution after the
output picker. Wider resource/palette/image fidelity, stress and performance
acceptance remain distinct from route availability and bounded prior measurements.

Full application/program acceptance, applicable M1–M6 and TB1–TB6 requirements,
licensing/notices, quality/analyzer/callable/benchmark work and final platform
restore/build/publish validation remain open. Public publication is separate.

## Historical workspace checkpoint — October 12

The primary `OTWINRe` checkout preserves its earlier migration source in
`7aa4b487c8e7aa234cb64e3c6b9f695b7bfb467a`. This captures 76 source, test and
build paths with exact Shared `2d498be3`; it is a preservation checkpoint, not
fresh acceptance of every inherited workflow.

This increment adopts exact Shared `82f2fa0a4fe42b67d060a2c30e52be33ac8afd8f`.
`BatchConverterPage` now instantiates `BrowserWorkspace` instead of owning
columns, card wrappers, a splitter and a discarded width clamp. Shared owns
panel widths, collapse state, keyboard focus restoration and layout cleanup.
The resource tree, category export checks, resource-language identities, image
controls, audio owners and conversion inputs remain the same application adapters.
Language refresh retains the workspace; panel state remains session-only.

The tracked build entry point delegates to the pinned maintained coordinator.
Dependency locks include the new referenced projects and the installed .NET 10
linker revision; ImageSharp remains 3.1.12. Locked solution restore passes.
Release portable/test and Windows
builds pass with 189 and 358 warnings respectively, zero errors. Existing
diagnostic debt and the initial unavailable vulnerability feed remain open;
there are no findings in the edited page lines.

All 28 existing focused workspace, recursive-selection, resource, CLI,
localization and settings tests pass. Actual portable help and capability
commands pass. The canonical Shared receipt records source and payload hashes.

Native startup, resizing/DPI, collapse/expand keyboard focus, open flyouts and
live-language interaction await GUI acceptance. List/thumbnail/search adoption,
waveforms, remaining processing and domain presentation, licensing, analyzer
remediation and platform/release validation remain unfinished. The deleted
legacy tri-state API tests are preserved in history; explicit all-true and
multilevel ancestor assertions still need replacement coverage.

## Window-owned services — October 13

This follow-up retains exact Shared `15601f48`. The original window composes
Shared `WindowWorkflowServices` once and injects its existing `BrowserSession`,
service interface and closing predicate into the retained Assets pane. Source
opening, Data extraction, batch output and MIDI-bank selection use the shared
native pickers. The duplicate `FolderPickerHelper` and `MainWindow.Instance` are
removed. Wildcard filters, native default locations, source/check selection,
independent jobs, live keyed status and the existing localization owner remain.

A pane cannot be reassigned to another window. Admission and late picker/preview
results check the original window's closing state; existing source and job leases
still drain through their established owners. This adds no second workspace,
navigation owner, operation implementation or localization controller.

The Release/Full Windows consumer build passes with 21 existing warnings and
zero errors. One initial private-field CA1859 finding has a passing successor;
no introduced findings remain. Scoped post-build WinUI review passes. The six
GUI implementation paths are excluded from the portable target, so unchanged
portable tests were not repeated. Native picker, closing, live-language and
multi-window isolation checks remain pending; no GUI was launched. Source and
payload evidence: canonical `docs/validation/otv-window-context-20261013.json`.

## Prepared thumbnail inputs — October 13

With exact Shared `15601f48` unchanged, resource thumbnails now consult the
persistent cache before rendering or PNG encoding. The five original image
converters expose one preparation step, retaining selected bytes, resolved
palette colors and decoder parameters. Hashing and cache-miss rendering use
those same inputs after the resource container closes. Ordinary conversion
keeps its original decoders and PNG output without computing cache digests.
The versioned key retains source, occurrence, language, kind and fitting extent;
palette changes still invalidate it. The 512 MiB cache and bounded workers stay.

All 41 affected cases pass, including 14 new cases and original game images.
The first run passed 38 cases; one benchmark fixture exceeded its small PE
builder. Reusing the existing NE builder fixes that fixture, and its successor
plus two real-game NE conversions pass. Original assertions are unchanged.
Release/Full portable and Windows builds pass with 6 and 21 existing warnings,
zero errors. Two initial hash-loop analyzer findings have a passing successor.

Five measured 1024x768 requests fitted to 128 pixels took 539.693 ms on cache
misses and 131.178 ms on hits; calling-thread managed allocations were
29,729,768 and 8,664,784 bytes respectively. These are a bounded cold/warm
comparison on one synthetic resource, not a previous-version benchmark or a
total-memory bound. Resource preparation still reads and captures inputs;
synchronous decoders and their internal allocations remain explicit limits.
Native interaction, wider performance, global quality and release acceptance
remain open. The canonical receipt is
`docs/validation/otv-prepared-thumbnails-20261013.json`.

## Data catalog presentation — October 13

The Data pane now uses Shared search, sorting, column sizing and table copying
through an application row template for identity, kind and exact byte count.
Filtering preserves preview focus and its extraction target when a row is hidden;
source replacement retains only original entry references that actually survive.
Late native selection events cannot select entries from a retired source.

Shared `StructuredDetailsView` replaces the local metadata textbox. It presents
localized property labels and retains the original indented JSON as copyable text.
Numeric and named resource identities, absent versus neutral language, invariant
values and the existing text/hex reader and extraction operation remain distinct.
The same window/source/localization owners remain; Shared stays pinned at `15601f48`.

All 25 affected metadata, reader, extraction and localization cases pass, including
four new cases. Final Release/Full portable and Windows builds pass with 6 and 21
existing warnings and zero errors. Initial test allocations, two code findings and
three immutable-row binding warnings have passing successors. Scoped post-build
review found no actionable defect. These checks do not establish native acceptance.

The pending GUI batch must cover search and sorting without reopening previews,
hidden-selection extraction, source replacement, recycled rows, header/row alignment
and horizontal scrolling, keyboard access, metadata/JSON copying, themes and live
language changes. Bethesda currently owns the desktop; no GUI was launched here.
The canonical receipt is `docs/validation/otv-catalog-presentation-20261013.json`.

## MIDI bank retention — October 13

Batch conversion now captures and parses its selected bank once before reporting
the first item. Every MIDI uses that private bank with a fresh synthesizer; later
replacement or deletion of the original bank cannot change the job. Ordinary bank
failures remain per-MIDI results, leaving other formats and completed outputs intact.
The existing GUI/CLI options, grouping, overwrite policy and WAV quantization remain.

Playback and conversion reuse one bank preparation adapter backed by Shared's
`SeekableInputSnapshot`. Original files close before parsing; encoded snapshots
retire before returning parsed data. SF2 parses directly from a cancellation-aware
stream, removing playback's extra whole encoded-bank array. DLS keeps its existing
memory parser and converter. Preview retains its 16 MiB MIDI/512 MiB bank limits;
conversion gains no new size restriction. Waveform identity still includes the
original and converted bank content. Capture occurs when execution begins, after
the GUI output picker; it does not freeze bank bytes while that picker is open.

All 34 affected cases pass, including ten new bank-retention, partial-failure,
cancellation and option-compatibility cases using portable SF2/DLS fixtures.
Final Release/Full portable and Windows builds pass with 6 and 21 existing warnings,
zero errors and no introduced findings. Scoped review found no actionable defect.
Full parsed-bank/DLS allocations and synchronous parser cancellation boundaries
remain limits. Native acceptance and the wider program remain open. Shared is still
pinned at `15601f48`; no GUI was launched. Canonical evidence:
`docs/validation/otv-midi-bank-20261013.json`.
