# Shared resource workspace adoption

## Current SF2 metadata cancellation checkpoint — October 23

Runtime `85dace722452c5a4d8ebc273fa3a1ea8a9960529` threads the existing token
through INFO/PDTA model entries, serialized records and bounded encoded-string
scratch writes. Existing buffered builders use the internal serializers; all
metadata still completes before the first public destination write. Public APIs,
PCM/model ownership, sample arithmetic, field order and ASCII fallback/padding/
NUL/truncation remain. Whole-string `Encoding.ASCII.GetBytes` and metadata
`ToArray` remain synchronous complete allocations, without a latency or total
metadata-memory bound. Exact recorded and clean working Shared remain
`22a374b7c464490f2f3b8395f37a1b083f869485`.

All 15 cases / six methods pass in R1, including eight new cases / two methods
and the four actual predecessor length/SHA-256 goldens. New deterministic cases
observe actual internal INFO/PDTA scratch cancellation only. Public mid-preparation
cancellation rests on reviewed token wiring, not an injected public test. R1 Full
portable/Tests/Windows builds report 6/6/21 warnings and zero errors. An introduced
S4136 at old line 123 held the checkpoint despite R1's raw passed=true. A private
helper identifier was renamed; reversing that rename reconstructs the complete
R1 writer, preserving its bodies, parameters and public/internal API. The original
diagnostic rows and raw receipts remain.

R2 portable and Windows Full builds report 5/20 warnings, zero errors and no
writer diagnostics. The R2 Tests target completes incrementally in 1.28 seconds
with five reported warnings and an unchanged PE/PDB. Its retained actual compiled
Tests Full has six warnings, including inherited xUnit1051; R2 establishes no new
Tests analyzer pass or debt clearance. No tests rerun: all 15 executions remain
R1 evidence carried through the reviewed private-identifier-only repair. Three
current PDB bindings verify 329 physical source occurrences and 35 normal deployment
pairs, including the current copied portable dependency. All ten R2 children,
readers, leases and the matching scheduling marker return normally at 21:49:59 UTC,
without force or cleanup failures. Raw consumerQualified=false remains in both
batches; root accepts scoped managed component integration.

The original 179 outside entries, README and index are preserved. This qualifies
the preserved working-tree component, not clean-whole-HEAD application or Tests.
Whole metadata/sample allocations remain; no measured performance, peak-memory
reduction or cancellation-latency claim follows. Public mid-preparation empirical
injection, GUI, native, listening, platform fidelity and release remain separate.
The [validation and cost record](validation/sf2-metadata-cancellation-20261023.json)
retains exact source epochs, warning history and evidence. All older dated sections
below remain unchanged.

## Current default-bank cache admission checkpoint — October 23

Runtime `a3a8021533cda1a23cc4452cd71c9f9752184997` makes the existing
per-instance SoundFont cache monitor wait cancellation-aware. Requests check
cancellation between bounded acquisition attempts and immediately after entering;
a canceled waiter leaves the active owner, its token and cache files intact.
The monitor remains synchronous and reentrant. The requested wait interval does
not establish a wall-clock cancellation-latency or fairness guarantee.

The conversion body, source fingerprint, public entry points, staged SF2
replacement and postpublication metadata completion are preserved. Exact Shared
`22a374b7c464490f2f3b8395f37a1b083f869485` is unchanged. SF2 and its metadata
remain separate publications; this adds no whole-cache transaction.

All eight focused cases across six methods pass, including four new cases for
contended hits/misses and failed-input retry on another thread. Three app-only
Full portable, Tests and Windows builds pass with 5/6/20 warnings, zero errors
and no affected-file or changed-hunk findings. Current PE/PDB bindings cover
329 source-document occurrences; 30 normal deployment pairs match. Every owned
process, reader, lease and matching scheduling marker returned normally.

This qualifies the preserved working-tree component: the 179 outside dirty
entries, unstaged README and original outside index entries were retained. It
is not a clean-whole-HEAD application or Tests qualification. Whole-bank/sample
allocations, coarse conversion cancellation, public byte-backed DLS Load,
separate metadata publication, installed-bank/GUI/platform fidelity and wider
quality, licensing and release acceptance remain open.

[Qualification and cost review](validation/soundfont-cache-admission-20261023.json)
records the exact source, executed evidence and limits. Earlier checkpoints
below retain their recorded source and acceptance scope.

## Current loose-bitmap thumbnail checkpoint — October 17

Loose BMP gallery requests now use bounded content hashing for persistent cache
lookup. A hit reads through a pooled 64 KiB buffer without retaining the encoded
image, rewinding or creating temporary storage. A miss uses the existing Shared
seekable snapshot and stream decoder; the snapshot digest identifies the pixels
actually decoded, including a source change between lookup and capture. The
snapshot closes with the request. Cold misses reread the input and use up to
64 MiB of temporary disk; decoded pixels and synchronous decoder work remain.

The previous cache recipe and keys, 64 MiB input and decoded-image limits,
512 MiB cache budget, original resource/palette preparation, resource languages,
checked selection and existing source leases are preserved. Exact Shared
`5fe04772fa18a6a6456fd4b0d5e114654bf9fdef` is unchanged.

All 20 affected cases pass, including 12 new cases for cache compatibility,
fragmented reads, changed-content identity, cancellation, failures and limits.
The fresh 32 MiB warm request allocates 116,184 managed bytes on the executing
thread, with no rewind. This is a measured after-change result, not a measured
before/after benchmark. Full normal-reference Windows and portable application/
test builds pass with 21/6 warnings, zero errors and no changed-source findings.
Four PE/PDB source occurrences and actual test deployment match.

[Receipt](../../Multitool.Shared/docs/validation/otv-loose-thumbnail-streaming-20261017.json)
records the scoped result. Native GUI interaction, private-corpus/platform
coverage, licensing, complete quality work and release acceptance remain open.

## Previous optional-codec checkpoint — October 15

Source `6bacdccc8685ddbf554cd9046eba0891188c3403` records exact Shared
`b8f7a5a0f072ff29696b7bb492ec488582b8c850`. Ordinary audio retains Windows-first
playback and can use optional installed FFmpeg after clean unsupported admission.
Default MIDI can then use the existing application codec. Explicit SF2/DLS inputs
stay application-decoded. Shared also provides independent waveform PCM fallback;
the native player, transport and active clock retain ownership.

All24focused codec/bank cases pass,10new. Recursive portable application and
Windows builds pass with437/125warnings; final test build has6warnings, all with
zero errors and no introduced scoped findings. The new test file initially missed
its Xunit import; its compile failure is retained. Only tests were rebuilt for
that import correction. Ten dependency DLL/PDB files match26actual deployments.

[Codec receipt](../../Multitool.Shared/docs/validation/otv-media-codec-composition-20261015.json)
binds exact source/pin, actual payload and15callable reviews plus5state declarations.
Native GUI, installed-codec, real-bank, source replacement, seek and shutdown
acceptance remain open, along with the wider quality/licensing/platform/release
program. Existing staging, bounded decoding and resource-language identities stay.

## Previous MIDI publication checkpoint — October 15

Source `402a84b482bf87d55fe5f27039bbde3db3de8cdb` retains exact Shared
`43fcf43e16a4e659da802e3398f8077d9366edec`. MIDI-to-WAV conversion now uses
Shared generated-stream staging with explicit Move overwrite. MIDI parsing,
fixed-block synthesis, RIFF bounds, PCM quantization and public entry points are
unchanged. Ordinary item errors retain their existing results. Cancellation keeps
the synchronous caller's exception type; independent temporary-cleanup failure
retains both causes instead of discarding the original.

All 23 affected cases pass, including 9 new cases, with no skips. Windows,
portable application and test builds pass with 20/5/6 warnings, zero errors and
no introduced scoped findings. Existing exact-pin dependency outputs and locked
assets were reused. One premature launcher stopped before any build or test;
the actual qualification needed no source correction or repeated build.

[MIDI receipt](../../Multitool.Shared/docs/validation/otv-midi-publication-20261015.json)
binds the source, actual output and 16 scoped callable reviews. Parsed MIDI,
bank and synthesizer allocations and the unchanged writer's internal exception
precedence remain explicit. Native playback, real-bank fidelity, broader quality,
licensing and platform/release checks remain open. The following checkpoints
retain their recorded source and acceptance scope.

## Previous original-extraction checkpoint — October 15

Source `2ed36f0f6c4b8bd89fecae5dbdfdc7e891d971dd` records exact Shared
`43fcf43e16a4e659da802e3398f8077d9366edec`. Original extraction now uses
Shared generated-stream staging and explicit Move publication. It retains
resource-language identity, EOF copying, output layout and overwrite behavior.
Input cursors close before publication; unfinished input cleanup remains ahead
of the captured source lease. GUI and CLI execute the same registered operation.
Ordinary item failures remain independent, and terminal reporting retains both
original and cleanup failures.

The recursive Windows and portable builds passed, with all 21 affected cases
passing, including 5 new cases. One introduced reporter style warning was repaired;
only the affected application targets were rebuilt afterward. Final Windows and
portable builds have 20/5 warnings, zero errors and no introduced scoped findings.
The original test result remains bound to its executed payload; unchanged
operation and test bodies were not rerun for the equivalent reporting-loop edit.

[Extraction receipt](../../Multitool.Shared/docs/validation/otv-extraction-staging-20261015.json)
binds the final source, dependency outputs and 43 scoped callable reviews. GUI
picker, canceled-job presentation, source-replacement and hosted cleanup-fault
acceptance remain open. This is a component checkpoint, not application or
release completion. Its formerly local MIDI publication is replaced by the
current checkpoint above.

## Previous DLS processing checkpoint — October 15

Source `f0af9d8abe80dbc1902d059191507884ffe3317c` retains exact Shared
`3a5056bf9583f2ce8ebd8ba2775c006e94edc102`. Both MIDI-bank preparation and
the default SoundFont cache parse borrowed seekable DLS inputs through the same
RIFF/model readers. Ignored payloads and LIST containers are not materialized;
required sample leaves are owned before the input closes. Existing memory APIs,
ordering, padding, malformed-input rules and SF2 output remain compatible.

Portable application/test and Windows application builds pass. All 33 affected
cases pass, including 8 new cases for output parity, bounded/fragmented reads,
source closure, cancellation and original failures. Existing locked assets and
five exact-pin Release DLL/PDB dependency pairs were reused unchanged; no
additional restore or recursive dependency build was needed.

[Source-bound receipt](../../Multitool.Shared/docs/validation/otv-dls-input-stream-20261015.json)
records 26 scoped callable reviews and existing diagnostic debt. This removes full
encoded-bank arrays from those two callers, not required samples, converted PCM,
generated SF2 disk or MeltySynth model allocations. Public path Load remains
byte-backed. Actual GUI/default-bank interaction, real-bank/platform qualification
and complete application/release acceptance remain open. The native lifecycle
checkpoint below remains integrated.

## Current lifecycle checkpoint — October 15

Source `59d458a4c98ea185353021c12746e0458bf7e17f` records Shared
`3a5056bf9583f2ce8ebd8ba2775c006e94edc102`. Assets and Data previews use
Shared retained preparation captured before control callbacks. Lazy readers and
native playback keep independent source leases. Window cleanup retries existing
input owners without replaying decoding, exports or initial teardown.

The actual consumer now invokes Shared's native input cleanup retry. Eligible
ordinary-native prerequisites retry only after native/dependent retirement
succeeds. A previously skipped native control is disposed once; any partial
control-disposal failure remains blocking. Original initial-disposal diagnostics
are preserved. Unretryable native/decoded/analysis/preparation or other unmapped
teardown failures still defer closure.

Current locked restores, recursive Windows and portable builds pass, with all
95 affected compatibility cases passing. Five own-pinned Release DLL/PDB pairs
match deployment. Shared's separate20case helper run includes6new cases; it does
not establish actual player or GUI failure acceptance. Broad diagnostics,
SharpGLTF historical attribution, native interaction/races, format allocations,
quality/licensing and platform/release gates remain open.

[Native retry adoption](../../Multitool.Shared/docs/validation/otv-native-cleanup-retry-20261015.json),
[Shared API](../../Multitool.Shared/docs/validation/native-media-cleanup-retry-20261015.json),
[Data](../../Multitool.Shared/docs/validation/otv-retained-data-20261015.json) and
[selected preview](../../Multitool.Shared/docs/validation/otv-retained-preview-20261015.json)
retain their exact source/build scope. The DLS checkpoint above removes encoded-bank copies from the two production
callers; remaining sample/PCM/synth allocations are explicit.
No unsupported map/3D/video/actor capability is added. The route table below
retains its October13scope; it is not current GUI acceptance.

## Route disposition — October 13


This common-workflow handoff includes retained loose inputs and aggregate resource limits over primary OTV
`63da126`, retaining exact Shared `d7080cceff754bc0c04a9a83447a235b52aa6022`.
The listed common controls and operations
are adopted; source/format adapters and native acceptance retain the boundaries
below. This is not completion of the application, all migration work or the
program. The canonical `routes-otv.md/json` inventory remains the
historical OTV `27b1e64e` / Shared `2d498be3` census; its counts, registration hashes
and acceptance evidence are not a fresh survey of this source. Earlier sections
below retain their own source and receipt attribution. Component test/build counts
apply to those recorded components, not a new combined acceptance run.

| Routes | Common implementation and adoption | Remaining source/adapter work or limits | Deferred native acceptance |
| --- | --- | --- | --- |
| Data, Assets, Settings; source open-file/open-folder/refresh | Persistent Shared shell, source toolbar, window services and one browser session. | Completed source scans retain embedded module captures and loose-file handles for their leases. Discovery is non-atomic; external Unix in-place writes are outside the retained-handle guarantee. | Picker/refresh/replacement, source retirement, navigation and window isolation. |
| Data browsing and inspection; CLI scan/inspect | Shared table search, sorting, sizing and pointer/keyboard copying; exact catalog metadata in `StructuredDetailsView`; original text/hex in `AssetContentView`. | Resource interpretation and wider format fidelity remain application adapters; no further common presentation gap is identified by this handoff. | Search/sort, metadata and JSON copying, stale rows, native editor menus and table layout. |
| Data original extraction; CLI extract | Registered `otv.extract`, Shared export presentation, focused or checked originals and overwrite. Checks are independent of preview focus and Assets conversion intent; visible header checks preserve hidden entries. CLI retains repeated exact IDs and independent results. | Embedded and loose originals use the same retained source as the catalog. Selection and extraction adoption are implemented. | Hidden checks/focus, checkbox recycling, overwrite, ordinary failures and source replacement during jobs. |
| Assets categories/checks/search/List-Thumbnail/sort | Shared checks, visibility-only filtering, gallery, cache and workspace. The native hierarchy borrows Shared headers, resizing/autofit, indentation-aware sizing and cell copying. | Original sibling ordering, hierarchy and conversion intent remain application policy. Thumbnail inputs are prepared before cache lookup; hits avoid rendering but still incur preparation. | Deep/narrow/RTL alignment, expansion, recycling, accessibility, mode-specific focus/scroll and remount. |
| Assets convert/cancel; CLI convert | Registered `otv.convert`, captured selection/options, Shared job ownership and original grouped outputs. GUI overwrite and completed/confirmed partial results use Shared tables with captured source/output roots. | MIDI bank capture starts at execution after the picker. Staging retirement preserves primary failures and retains explicit cleanup ownership through cancellation; focused qualification is recorded below. CLI JSON/default/exit behavior is unchanged. | Overwrite, grouped output, completed/partial result copying and cancellation/close after installed outputs. |
| Image and document previews | Shared image/document controls with application format adapters. | Synchronous decoder work, internal allocations and resource/palette/image fidelity remain. | Preview replacement, fitting, keyboard use and disposal. |
| WAVE/MIDI preview, waveform and SF2/DLS selection | Shared transport, session and waveform controls; independent synthesis cursors; one captured bank per job; streamed SF2, cancellable DLS parsing and staged default-bank generation. | Whole DLS/sample-model/parsed-bank allocations, coarse metadata-builder cancellation, replay-based MIDI seek, public DLS Load reads, cache-lock waiting and separate bank/metadata publication remain. | Playback/seek/waveform, SF2 and DLS selection, cold/warm default cache, cancel/retry and shutdown. |
| Theme/language; CLI help/capabilities/preferences | Shared settings and live localization remain mounted with existing CLI contracts. | Quality, licensing, platform and release gates below remain distinct from route adoption. | Light/Dark/High Contrast, live labels/flyouts, collapse/DPI and keyboard focus. |

Maps remains explicitly hidden. Unsupported actor, 3D, video, semantic-script and
map capabilities are outside OTV's supported routes; this handoff adds no such
destination. Native checks below remain unrun; compilation and portable checks
do not establish native acceptance.

The retained-result implementation reports immutable confirmed outcome groups at the
existing final output installation boundary. After Shared drains the job, the
GUI presents the returned full result list or the confirmed partial list before
its canceled/faulted status. Staged and unattempted items are never successful
rows. Grouped CSV output, manifests, public overloads and CLI cancellation/exit
behavior stay unchanged. The extraction/results receipt below records 20 focused
conversion/result cases, including six retained-result cases; native
cancellation/close acceptance remains open.

### Retained loose inputs and aggregate capture limits - October 13

[Source input limits](source-input-limits-20261013.md) connects loose metadata,
previews, thumbnails, playback preparation, extraction and conversion to the same
retained file handles. Embedded captures share a 16 MiB payload-array allowance
with the existing per-module threshold and spill storage. The component's
qualification, Windows/Unix identity boundary and excluded memory costs are
recorded there. Native acceptance and platform/release gates remain open.

### Retained embedded resource inputs - October 13

[Retained resource inputs](retained-resource-inputs-20261013.md) reuse the scan's
compact module captures across catalog reads, Data extraction, embedded previews,
conversion, thumbnails and sibling palettes. Existing BrowserSession leases own
this lifetime; sealed inputs cannot reopen replacement modules. Source retirement
cancels and drains scanning before ordered module cleanup. Public path APIs and
CLI behavior remain unchanged; unsupported separate occurrence tokens now fail
explicitly. Loose files and mutations during discovery remain separate limits.

All 180 affected cases pass, eight new. Full portable/Windows builds pass with
6/21 existing warnings, zero errors and no introduced warning identities or
changed-file findings. The three initial diagnostics have passing successors.
Source, locks and inherited staging remain intact. Builds use existing restored
assets; native interaction, aggregate session memory limits, atomic discovery
and release acceptance remain open. Evidence:
canonical `docs/validation/otv-retained-resources-20261013.json`.

### Selected resource capture - October 13

[Selected resource capture](selected-resource-capture-20261013.md) removes copying
of unrelated payloads when a preview or extraction opens one resource. Complete
metadata validation, PE language resolution, NE padding/duplicate behavior and
immutable returned bytes remain. In this historical component, capture starts at open time. The later retained
source integration above closes listing-to-open mutation for admitted embedded
resources. Standalone path APIs retain open-time capture, and whole-module APIs
continue to capture all indexed payloads.

All 54 focused tests pass, including 22 new. Full portable/Windows builds pass
with 6/21 existing warnings, zero errors and no introduced warning identities or
changed-file findings. These use existing restored assets, not a fresh locked
restore. The exact pin and inherited source/staging remain intact. Native
acceptance remains open. Evidence:
canonical `docs/validation/otv-selected-resource-20261013.json`.

### Conversion staging retirement - October 13

The component over OTV `045c251c` keeps the original execution or
cancellation exception when deleting a private conversion stage also fails.
The secondary failure and the same Shared retry owner are attached under
`BatchConverter.StagingCleanupFailureDataKey` and `StagingRetirementDataKey`.
A cleanup-only error still fails execution. Installed files and confirmed result
groups remain intact; public reusable requests, CLI fields and exit policy do
not change.

The GUI composes a single-execution staging bridge before its existing source
lease in Shared `MediaInputOwner`. Shared drains the job before retirement;
the bridge reports the first observed cleanup error without an implicit retry,
so `FailedInputOwner` retains the stage and source even when Shared classifies
cooperative cancellation without retaining its exception. Existing page retry
and shutdown paths then retry that owner explicitly. Directory deletion runs on
a worker, including retries, and never targets installed output. Direct callers
can retry the exception's retained stage owner independently.

All 35 focused cases pass without skips, including five new cases for direct
primary I/O/cancellation identity, cleanup-only failure while the stage remains,
and registered Shared jobs retaining source leases and installed results until
explicit cleanup succeeds. Full portable and Windows builds pass with 6 and
21 existing warnings respectively and zero errors. These are isolated,
one-node, no-restore builds with locked-mode properties; this component did not
perform a fresh locked restore. Initial throwing-from-finally diagnostics were
corrected by preserving the original exception with `ExceptionDispatchInfo` and
propagating cleanup outcomes outside `finally`, without suppressions. The initial
test console reports 35 passes, but its per-case report was accidentally
overwritten by runner step metadata; the authentic successor CTRF supplies the
qualified per-case evidence. Native cancellation, failure presentation and
close/retry acceptance remain pending. The Shared pin is unchanged. Evidence:
canonical `docs/validation/otv-staging-retirement-20261013.json`.


### Cancellable DLS parsing and default-bank publication - October 13

At OTV `026b58a`, existing DLS readers accept cancellation through chunk searches,
samples, instruments, regions, loops, articulation connections and result publication.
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

At OTV `55314ae`, SF2 serialization gained a borrowed, forward-only destination
with writes bounded to 64 KiB and cancellation between writes. The byte-array API remains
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
tested source, exact pin and payload. This queue does not authorize taking the
peer's desktop. No native acceptance is asserted by this update.

- Open/refresh/replace a source during preview and work; confirm old work drains,
  stale rows cannot act, and closing one window leaves another independent.
- Exercise Data row/header checks with hidden entries and focused preview;
  extract focused/checked originals with overwrite and an ordinary failure.
  Verify Assets category checks remain independent of visibility filters.
- Exercise hierarchical tables at deep/narrow/RTL layouts, sort, resize/autofit,
  expansion and recycled rows. Copy by pointer and Shift+F10/Menu; preserve native
  editor menus and reject a menu's retired source. Switch List/Thumbnail and
  remount, checking gallery popup ownership and focus/scroll continuity.
- Collapse/expand panes using the keyboard, then resize/change DPI. Check
  Light/Dark/High Contrast and live language, including unopened flyouts, headers,
  metadata, result labels and preserved preview position.
- Play WAVE and MIDI; seek and inspect progressive waveforms. Select explicit
  SF2 and DLS banks, exercise cold/warm Windows default cache and cancel/retry
  preparation. Leaving the pane must stop playback; returning must not auto-play.
- Convert grouped outputs with overwrite, cancel after an installed group and
  inspect/copy confirmed partial results. Close during playback/preparation and
  a job; verify drain, retained files/results and shutdown retirement.

### Performance, fidelity and release boundaries

Remaining source/adapter work is bounded by whole DLS/sample-model/parsed-bank
allocations, synchronous decoder work and public DLS Load reads, coarse SF2
metadata-builder cancellation, cache-lock waiting, separate bank/metadata
publication, replay-based MIDI seek and lazy source path opening. Thumbnail
inputs are prepared once before cache lookup; cache hits avoid rendering. MIDI
capture begins at execution after the output picker. These boundaries are not
resolved by the streamed writer or parser cancellation changes. Wider
resource/palette/image fidelity, stress and performance acceptance remain
distinct from route availability and the recorded allocation measurements.

All six milestones M1–M6 and TB1–TB6 retain their applicable requirements and
acceptance gates. Full application/program acceptance,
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
