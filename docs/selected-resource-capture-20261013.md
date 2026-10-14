# Selected resource capture

This records the `f1c5613` component. The later [retained source integration](retained-resource-inputs-20261013.md) reuses scan captures in GUI paths; standalone path APIs retain the selected-capture behavior described here.

Opening one PE or NE resource now captures only its resolved payload. Previously,
`ResourceContainer.OpenRead` captured every indexed payload before returning one
cursor. Catalog previews and original extraction use this same entry point.
Whole-module `Load`, byte APIs and public signatures remain unchanged.

Both paths share the existing metadata parser. PE still validates the entire
resource tree and resolves explicit, neutral or lowest-language identities. NE
retains numeric-only selection, last-duplicate resolution, sector padding and
deferred extent validation. Invalid metadata and unreadable selected payloads
remain failures; an I/O failure in an unrelated payload no longer prevents
opening a valid selection.

The selected range is copied through the existing `ResourcePayloadStore` and
returned through Shared's cursor-first `OwnedReadStream`. The result remains
independent of later source rewrites, deletion or disposal. Borrowed source
positions and ownership remain intact. Cancellation and failed admission reuse
the existing cleanup diagnostics and retry owner.

Metadata work and storage still depend on the complete index. Payload I/O and
capture storage now depend on selected bytes instead of the union of all indexed
payloads. Existing bounded copying and spill-to-disk policy are unchanged.

## Qualification

All 54 focused cases pass without skips, including 22 new cases covering PE32,
PE32+, NE, selected byte counts,
unread unrelated ranges, whole-module compatibility, language and numeric
identities, malformed metadata, original errors, cancellation and independent
captures. Sparse fixtures place five-byte PE or 256-byte padded NE selections
beside 64 MiB or 8 MiB unrelated payloads without allocating those payloads.
Full portable and Windows builds pass with 6 and 21 existing warnings respectively
and zero errors. There are no introduced warning identities or changed-file
findings. Builds use existing restored assets with locked-mode properties and
`--no-restore`; this is not fresh locked-restore or publication evidence. Source,
locks and inherited staging are unchanged through qualification. Terminal evidence
is retained in canonical `Multitool.Shared/TestOutput/otv-selected-resource-20261013`;
the tracked receipt is
[`otv-selected-resource-20261013.json`](../../Multitool.Shared/docs/validation/otv-selected-resource-20261013.json).

The existing Shared pin is unchanged. This optimization captures at `OpenRead`,
not when the catalog is scanned; mutation between listing and opening remains an
explicit limitation. New selected-route tests do not inject private snapshot
cleanup failures or exercise spill-sized selections. Existing store-level
coverage and the original ownership implementation remain in place. Native
interaction, platform publication and wider resource fidelity remain open.
