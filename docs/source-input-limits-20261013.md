# Retained loose inputs and resource capture limits

A completed Oregon source now retains opened loose files as well as its compact
PE/NE resource captures. Scan metadata, Data reads and extraction, image previews,
WAVE/MIDI preparation, thumbnails and conversion use those same admitted inputs.
A later replacement or deletion of a pathname therefore does not silently change
what that source presents or exports. Unattached public path APIs keep their
existing behavior and output conventions.

## Ownership and memory

`OregonResourceInputs` reuses Shared's `RetainedReadOnlySource`. Listing does not
copy loose payloads; independent bounded cursors share one retained handle per
admitted file. Existing BrowserSession and job leases own the source. Sealing
rejects new paths, and ordered retirement waits for admitted loose cursors before
closing the handle. Scanner header readers preserve borrowed stream positions
and check cancellation. WAVE metadata reads the fixed format fields and skips
extensions without allocating an array as large as the extension.

Compact embedded-resource payload arrays now share a 16 MiB allowance per source.
The existing 1 MiB per-module threshold remains. Reservations count the actual
merged resource union before allocation; larger unions or exhausted allowances
use the existing private snapshot storage and bounded copying. Failed captures
refund reservations; retired stores release their arrays and reservations.
This budget does not include metadata, file handles, worker buffers, returned
resource copies, decoded images or audio, or the operating-system file cache.

Windows read/delete sharing allows `File.Replace` and deletion while denying
in-place writes. The portable retained-handle contract preserves file identity,
not immutable bytes against external in-place writes on Unix. Discovery remains
non-atomic: a source can fail or omit paths changed while its directory walks run.
No whole-directory snapshot, corpus copy or backup is introduced.

## Qualification

The final portable run passes all 229 affected cases without skips, including
13 new cases. Actual scanner nodes feed original BMP/WAVE/MIDI bytes through
source-backed extraction, registered conversion, playback preparation and thumbnail
production after replacement/deletion. Two source generations produce distinct
original pixels through the same cache. Other cases cover loose-cursor retirement,
sealed admission, borrowed header state/cancellation, bounded WAVE metadata reads,
PE/NE aggregate overflow, compact union accounting and failed-capture refunds.

The first run had four fixture failures: Windows rejected `File.Move` with
overwrite against the opened files. The successor uses `File.Replace`, as Shared's
existing retained-file fixture does. A new asynchronous-disposal analyzer finding
was corrected without suppression. Original evidence is retained separately.
Full portable and Windows builds pass with 6 and 21 existing warnings respectively,
zero errors and no introduced warning identities or changed-file diagnostics.
Source, lock files and inherited staging remained unchanged during qualification.

The scoped WinUI ownership review found no introduced issue; the image decoder
keeps its cursor and random-access adapter scoped through decoding under the
existing preview lease. No XAML, controls, localization or styling changed.
Native interaction remains pending. Qualification uses existing restored assets
with `--no-restore`; it is not a fresh locked restore, publish or cross-platform
run. MIDI tests qualify input routing, not new synthesis fidelity. Private
snapshot-cleanup fault injection remains outside these checks.

The application base is `63da126fc82686fed3504d6d65a81f9bccae37e3`; the exact Shared
pin remains `d7080cceff754bc0c04a9a83447a235b52aa6022`. Evidence is retained in
canonical `Multitool.Shared/TestOutput/otv-source-input-limits-20261013` and the
tracked `Multitool.Shared/docs/validation/otv-source-input-limits-20261013.json`.
