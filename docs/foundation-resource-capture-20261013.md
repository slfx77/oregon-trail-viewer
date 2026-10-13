# Oregon Trail compact resource capture

October 13, 2026; candidate based on `2bfdea6`, exact Shared
`bb4f49dd6c0ca9631eba6629595fa6deda9e51f4` unchanged.

PE and NE loading now reads executable metadata through Shared borrowed bounded
readers. Only accessible resource payload ranges are captured, merging overlap
and duplicates and excluding executable code and unused overlays. Captures up to
one MiB use an array; larger captures use Shared `SeekableInputSnapshot` with a
64 KiB copy buffer and delete-on-close storage. Metadata memory scales with the
number of resources and names. Closing the module retires its private backing.

The original file closes before `Load` returns. Retained readers therefore keep
the original resource bytes after path deletion or in-place overwrite. PE32/PE32+
languages, default-language resolution and malformed-directory rejection remain.
NE keeps original enumeration, last duplicate lookup, named-resource limitations,
sector padding, permissive table tails and deferred resource-overrun errors.
Borrowed stream parsing leaves the input open and its cursor unchanged.

This removes whole-module arrays, not every allocation. Full-resource APIs still
return arrays and the existing renderers/decoders can allocate further. Resource
capture is synchronous; public cancellation and stream-returning resource APIs
are not added here. Large captures need temporary disk space bounded by the
union of readable referenced payloads, not the complete executable size. Reads
of code or unused overlays no longer occur; failures solely in those omitted
regions are consequently outside the loader's reads.

Implementation files: `Core/PeResources.cs`, `Core/NeResources.cs`,
`Core/ResourcePayloadStore.cs`; `ResourceContainer.cs` documentation updated.
The shared runtime, dependency versions, resource identities and CLI routes stay
unchanged. Release/Full isolated Windows build passed with 21 existing warnings
and zero errors. The final portable test build passed with six existing warnings
and zero errors. All 45 affected cases passed, including six new cases and the
unchanged palette, resource, content-preparation, conversion and extraction tests.
The initial build exposed four test-only diagnostics, repaired before the final
build/test run; production source was unchanged after the Windows build.

Sparse PE32/PE32+ fixtures declare an 8 GiB image with the resource section at
1 GiB, enforcing at most 64 KiB of reads. The sparse NE test enforces at most
4 KiB. These are bounded-read proofs, not real-game performance benchmarks.
Source review found no introduced lifetime, layering or GUI-call-site defect.
Existing module callers dispose their owners, including scanner error paths;
public byte-returning methods still copy the selected bytes.

No GUI was launched or controlled. Native acceptance, original-byte streaming
APIs, wider allocation/performance work, quality and platform/release checks
remain open. See canonical `docs/validation/otv-resource-capture-20261013.json`
for source/payload hashes and the exact test receipt.

## Cancellable resource streams

The follow-up adopts Shared `15601f485f127168fd977e191800b4b88430a880`.
PE/NE modules now expose independent read-only resource cursors over their compact
capture. `ResourceContainer.OpenRead` transfers the module with its cursor to
Shared `OwnedReadStream`; the cursor retires before the captured storage. Failed
retirement retains the unfinished owner for retry. Borrowed module cursors require
their module to remain alive; per-read cancellation does not cancel sibling cursors.

Original-byte Data inspection and extraction use these streams instead of making
another resource-sized array. Extraction retains its existing temporary output,
relative resource paths, overwrite policy and 80 KiB copy buffer. Resource capture
and metadata loading observe the existing scan/request token, including format
probes and string-table document preparation. Existing public overloads and
byte-returning APIs remain available, with original language and NE padding rules.

The new stream tests cover captured bytes after source replacement, actual catalog
and extraction calls, independent offsets, header/table/payload cancellation and
bounded allocation when opening memory-backed and file-backed cursors. The
allocation bound excludes initial capture and decoding. Five existing test files
only forward the test token to new overloads; their original assertions remain.

Capture is still synchronous and retains all indexed resource payloads. Individual
decoders and byte APIs can still allocate arrays; legacy conversion helpers do not
all propagate cancellation yet. A catalog still opens paths lazily: a stream retains
the bytes captured when it opens, not a snapshot of the earlier folder scan. Native
interaction, broader real-game performance and platform/release acceptance remain
open. The follow-up qualification is recorded separately in canonical
`docs/validation/otv-resource-streams-20261013.json`.

Qualification: Shared's 26 affected cases pass. OTV's 58 focused cases and two
affected real-game NE checks pass without skips. Release/Full isolated portable
and Windows builds pass with six and 125 warnings respectively, zero errors and
no diagnostics in changed files. The larger Windows count includes recompiled
Shared code; it does not clear existing analyzer debt. The first consumer build
started before its local pin update finished and could not resolve the two new
APIs; the correctly pinned successor passes. Initial token-forwarding diagnostics
and Shared disposal diagnostics were repaired before the final builds.

## Converter cancellation and embedded WAVE adoption

The next increment retains exact Shared `15601f48`. Embedded WAVE playback
staging, gallery header inspection and conversion now consume the owning resource
cursor instead of allocating another complete payload array. Shared retains the
existing bounded staging and ordered retirement. PE names/languages and NE sector
padding remain byte-exact. The compatibility byte-returning API remains available.

Image, palette, text/CSV, manifest and loose-file converter overloads receive the
existing request token. Batch conversion, structured documents, thumbnails and
native image-preview delegates forward it. Resource capture and palette rows can
stop cooperatively; image-library, icon-mask and native loose-WAVE copy calls are
checked at their synchronous boundaries. Loose WAVE keeps native `File.Copy` and
its original metadata, alias and overwrite behavior. Decoders can still allocate
resource-sized arrays; this does not establish a total-memory bound.

The unchanged batch staging preserves earlier installed outputs when a later
source is canceled. Direct converter APIs retain their prior nontransactional
output behavior. Output names, CSV encoding/grouping, palettes, frames, resource
languages and CLI contracts remain. Nine existing test files only add cancellation
tokens (48 calls); their assertions, inputs and fixture gating are unchanged.

All 76 affected cases and four real-game NE conversion cases pass without skips,
including ten new stream/cancellation cases. Release/Full Windows and final
portable builds pass with 21 and six existing warnings respectively, zero errors
and no introduced diagnostics. The initial 48 test-token findings have a passing
successor. Scoped post-build WinUI review passes; no GUI was launched. Shared
runtime/dependencies and the exact consumer pin are unchanged. Native interaction,
quality, performance and platform/release acceptance remain open. The receipt is
canonical `docs/validation/otv-converter-cancellation-20261013.json`.
