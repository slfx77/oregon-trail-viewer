# Native Explore navigation and batch categories

The viewer now uses a native WinUI sidebar with Explore > Data and Assets. Application settings
are a separate destination. Opening or refreshing a source updates the shared Explore session;
switching views or visiting Settings retains the source and selected resource. OTV does not offer
a Maps destination because it has no implemented map view.

The source actions appear once in the compact header. The redundant converter title and source
picker are hidden. The native sidebar collapses at compact widths, and the empty preview message
wraps within its column. At 800 by 520 pixels, Open Folder, Open File, Refresh, Categories,
selection actions, and Batch Convert remain visible.

Categories opens a scrollable flyout containing eleven native checkboxes. These categories control
batch selection: changing one updates its matching assets, Select All selects enabled categories,
and Deselect All clears asset selections. They do not hide catalog rows. Closing the flyout or
switching Data/Assets retains checked category and asset states. The new label, explanation, and
accessible name use the existing AppStrings catalog; this increment adds English catalog entries,
not additional translations.

## Windows acceptance

The final Release Windows build completed with zero warnings and errors in 43.95 seconds. Its
assembly and PDB identities match; all 75 available source documents matched their recorded
checksums, with ten additional generated documents explicitly recorded as virtual. The verified
output was published locally with `--no-build --no-restore`. Its executable SHA-256 is
`8308e3c4abb1a43a2c5cb95df566187f8b3141ec3ef01eb6f6535bb347746271`.

Native UI Automation verified the sidebar destinations, separate Settings destination, source
metadata identity, retained bitmap preview and resource selection, all eleven category checkboxes,
Select All/Deselect All semantics, and category state across navigation. Both native picker
cancellations preserved the current source and preview. Actual Open File and Open Folder acceptance
changed the source correctly and cleared the retired preview. The existing resource smoke helper
also passed against the private OREGON32.DLL fixture, including metadata identity and resource
checkbox retention.

Those behavior checks used the preceding Categories bundle, SHA-256
`883a2740b8d5513270612d777609519ed928c6cbc8278da3cdb6a7196fbec1af`. The final follow-up only bounded
the empty preview text width, moved the Categories strings into the existing catalog, and added
portable Linux RID lock coverage. The final bundle separately passed native navigation/settings,
preview retention, the localized accessibility label, guarded keyboard tab order, and the affected
800 by 520 layout check. The captured and visually reviewed screenshot shows the complete empty
preview text on two lines (207 by 38 pixels on the test host). Every owned GUI process was closed.

The reusable native resource smoke is `tools/scripts/test-explore-smoke.ps1`. It uses native
SelectionItem state for the new sidebar. Detailed generated-fixture, category, picker, and compact
tests and screenshots live in the companion Multitool.Shared repository's ignored
`TestOutput/pending-navigation/otv/` directory. `published-final-manifest.json` records the final
source/binary boundary; `final-source-binary-manifest.json` preserves the preceding Categories
boundary. Earlier failed harness attempts are retained. Picker actions verify the complete native
owner chain to the owned application window; keyboard input requires verified foreground ownership.

## Linux acceptance and dependencies

The exact shared package version is `0.1.0-preview.20260909.10`. The portable target is `net10.0`
with `win-x64;linux-x64` runtime lock coverage. The GUI target remains
`net10.0-windows10.0.19041.0`, runtime `win-x64`, minimum Windows version 17763. No existing macOS
runtime declaration was removed; this increment does not add macOS acceptance.

The immutable `acceptance-20260909-otv-native-navigation-v1` snapshot contains 1,156 OTV files.
Its source archive SHA-256 is
`790cf3dff6e3060f0ac2c38af04d55b3afc48c066b5d92df08895d2c6caf72e9`.
The full app framework/RID matrix and the independent single-target test project restored in
locked mode on Ubuntu 24.04 x64 under WSL2, .NET SDK 10.0.400/runtime 10.0.11. The app and test
lock files remained byte-identical before restore, after restore, and after publish. Subsequent
build and self-contained publish used `--no-restore`; the build produced zero warnings/errors.

All 170 portable tests ran: 163 passed, zero failed, and seven explicitly skipped because their
fixtures require the Windows-local gm.dls path. The published Linux executable cataloged 521
original OREGON32.DLL resources and converted all 421 supported items with zero failures. An
explicit existing DLS bank rendered GRUELING.MID to PCM16 stereo 44,100 Hz WAVE with 2,015,998
frames. This verifies actual managed MIDI conversion on Linux despite the seven platform-path
skips. The published Linux executable SHA-256 is
`f98bed06c78519716483d8b2fac5f3898ce4ed5413cf24e9417f1e0a34b24f67`.

The maintained companion scripts `tools/validation/prepare-linux-acceptance.py` and
`run-linux-acceptance.ps1` reproduce the snapshot and `otv` phase; private corpus files remain
external. The successful phase used immutable script SHA-256
`f291c64890bfc23e3d21ec6dfc0b16a910463839d9145b10b9bb6e2099a38350`.
The first phase stopped before restore because its lock preflight also matched an unrelated
otnedump utility lock. That failure log is retained, and the corrected verifier explicitly checks
the app and test lock paths. This documentation-only update follows the verified source snapshot.

These are local development acceptance results, not a public release or certification of every
supported Windows version. Audio-device listening and additional runtime platforms were not part
of this navigation increment.
