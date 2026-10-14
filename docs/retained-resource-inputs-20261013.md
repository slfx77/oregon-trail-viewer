# Retained embedded resource inputs

This records the `63da126` component. The subsequent
[source input limits](source-input-limits-20261013.md) component closes its loose
path reopening and aggregate small-module payload-memory gaps; the historical
qualification and remaining discovery limits below retain their original scope.

A completed Oregon source scan now keeps its original PE/NE resource captures.
The catalog, Data reads and extraction, embedded previews, thumbnails, conversion
and palette fallback reuse those captures instead of reopening module paths.
Changing or deleting the original modules after scanning therefore does not
silently change the resources presented by that source generation.

## Ownership and compatibility

`OregonResourceInputs` owns one existing compact resource capture per original
module. Disposable language facades borrow it. Scanner nodes carry that input
context; they do not become additional source or navigation owners. Once the
scan and catalog finish, admission is sealed. Palette fallback retains the
original sibling order, including later candidates needed when an earlier
palette is unreadable. Resource-language identities and original paths still
control selection and output naming.

The existing BrowserSession lease retains the source across previews and jobs.
Source retirement closes admission, cancels and drains scanning, then retires
modules through Shared's ordered retry owner. Data extraction borrows the same
source under its already-owned job lease. Its stream-opening bridge runs only
on the existing worker; it does not block the UI thread. The naming root is
captured before files can disappear.

Public path-based scanning, loading and extraction remain available to CLI and
other callers. Their signatures, output policy and open-time behavior remain.
An explicit unsupported AssetReference occurrence token is now rejected instead
of being ignored; exact catalog paths already carry embedded language identity.

## Storage and limits

Existing compact captures copy resource payloads, not executable code or unused
file regions. Each module retains at most 1 MiB of payload in memory; larger
unions use delete-on-close snapshot storage with bounded copying. Metadata and
the aggregate of small retained modules still scale with the source. This is
not an aggregate session memory cap. Retiring the source releases its captures;
no corpus copy or persistent backup is created.

Loose files still open their original paths later. Filesystem discovery is not
atomic: changes between the conversion scan and the catalog's filesystem walk
can omit entries or fail admission. This change guarantees reuse of admitted
embedded bytes after a successful scan, not a filesystem-wide snapshot.

## Qualification

All 180 affected tests pass, including eight new cases through actual scanner
nodes, source-backed extraction, registered conversions and BrowserSession/job
ownership. These check PE/NE originals after rewrite/deletion, language-specific
pixels and sibling palettes, replacement while a job retains the old source,
sealed admission, canceled/failed scans and forged occurrence rejection.

Full portable and Windows builds pass with 6 and 21 existing warnings respectively,
zero errors and no introduced warning identities or changed-file findings. Three
initial analyzer findings were corrected without suppressions; the original and
successor test runs both pass all 180 cases. The original source manifest and
logs remain available. Final source, locks and inherited staging are unchanged
through qualification; the exact Shared pin remains
`d7080cceff754bc0c04a9a83447a235b52aa6022`.

The focused WinUI review found no introduced UI-thread, lease, binding,
localization or accessibility issue. Native interaction is still unexecuted.
Builds use existing restored assets and `--no-restore`, not a fresh locked restore
or a clean publish. New tests do not inject an in-flight scan-drain race or a
private cleanup failure. Wider format, performance, quality and release gates
remain open.

Evidence is retained in canonical
`Multitool.Shared/TestOutput/otv-retained-resources-20261013`, with tracked
[qualification](../../Multitool.Shared/docs/validation/otv-retained-resources-20261013.json).
