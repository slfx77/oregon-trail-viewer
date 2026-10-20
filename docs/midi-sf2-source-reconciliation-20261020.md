# MIDI/SF2 source reconciliation

**SOURCE ONLY — UNBUILT / UNEXECUTED.** OTV base remains
`4a76a3299b1957a0e49c6287135b0a826abb74f1`; recorded/working Shared pin remains
`5fe04772fa18a6a6456fd4b0d5e114654bf9fdef`.

The existing seven-file candidate matches the authored source hashes in the
preserved `bcc4616d24c13edeca0b6df6e90c7b40539caddf6ac458d85afcf6c33097e141`
preparation before this correction. Its MIDI change flushes borrowed output only
after complete generation. Its SF2 change validates admitted RIFF/LIST/leaf extents
before the allocating parser, including original SF2, generated DLS-to-SF2 and
the existing cache conversion entry. Explicit bank/default/error/cancellation and
borrowed-input ownership policy remain the existing candidate's scope; valid
SoundFont samples and DLS parsing/conversion still allocate decoded representations.
Early InvalidDataException diagnostics for malformed SF2 extents/layouts are a
deliberate admission repair; byte-identical malformed-input messages are not
claimed as a refactoring guarantee. Valid-bank interpretation remains in the
existing parser.

The bounded review found one source blocker: `MidiSoundBank.ReadSoundFont` calls
`Sf2InputValidation` from the sibling `OregonTrailViewer.Core.Sf2` namespace without
importing that namespace. The correction adds only
`using OregonTrailViewer.Core.Sf2;` to `MidiSoundBank.cs`. No callable body, public
signature, option, default, error, test case or ownership behavior is changed.

Raw source transition for `src/OregonTrailViewer/Core/Playback/MidiSoundBank.cs`:

- Original authored SHA-256: `62673da039c0f634db6ae5e22bf366d7817e70a223d71b708b1fc23fe0544697`.
- Corrected SHA-256: `807596943f8154acba9877f5d33f4cff2526a227ee355fb0c714ac23cccf7777`.
- Exact single insertion: 34 bytes at zero-based byte offset 93; one LF-terminated import.
- Removing exactly that insertion reconstructs the original bytes and SHA-256.
- Every other raw byte is identical, including mixed line endings. All authored
  callable bodies are therefore byte-identical, not merely behavior-equivalent.

The existing source review and callable review under canonical Shared
`TestOutput/otv-sf2-admission-20261018/` remain historical source-only assessments
at their original file hashes. Their prior accepted-source wording did not detect
this import blocker and is not compiler/test acceptance. They are not rewritten
or silently rebound as whole-file reviews. The exact affected callable ranges
below retain their original raw hashes after the import-only offset transition:

| Historical callable | Original raw byte range | Current raw byte range | Unchanged callable SHA-256 |
| --- | --- | --- | --- |
| `MidiSoundBank.ReadSoundFont` | [5815, 6174) | [5849, 6208) | `d7c87b259e2146ad2c70b63ff9691962a250cd6b706fe22374d968fd18d25546` |
| `MidiSoundBank.Parse` | [8084, 9365) | [8118, 9399) | `d8fad71518835f6ad6092c51af3d0038c66c2443fe2b2efd9b0236238ce3162e` |

Ranges are zero-based, end exclusive. All declarations after the import move
by one source line; unchanged body bytes require no new algorithm/complexity
assessment. This table is a compact import/file-hash/range addendum only.

Historical `source-callable-review.json` SHA-256: `73c7d7940674a135df48a4b2739fc71c7b238be1279030f25ff0eb3b21aa14ad`.

The existing 60-case / 33-method preparation and its original seal remain
untouched and unexecuted. A later root-reviewed successor must identify the
corrected source hash and eventual committed source; the original preparation
must not be relabeled. Builds, analyzers, tests, deployment binding, native
listening/GUI and broader malformed/corpus/platform/M6/release gates remain open.

No SDK, evaluation, discovery, tests, processes, slots/queues, GUI/native, pin,
index, commit or mailbox action was performed. The six inherited paths, all
25 locks and the other six candidate files retain their original bytes.
