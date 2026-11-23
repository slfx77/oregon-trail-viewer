# Portable viewer operations

This milestone adds a working command line to OregonTrailViewer while preserving Windows GUI startup with no arguments. It changes the C# viewer and its tests only. The native Oregon Trail reconstruction, matching manifests, VC4 requirements, and original game files are outside this change.

## Commands

```text
OregonTrailViewer help
OregonTrailViewer capabilities
OregonTrailViewer scan "game-folder" --json
OregonTrailViewer inspect "game.dll" --json
OregonTrailViewer extract "game.dll" --id "<ID returned by scan>" -o originals --json
OregonTrailViewer convert "game-folder" -o converted --json
OregonTrailViewer convert "music.mid" --soundfont "bank.sf2" -o converted
OregonTrailViewer convert "music.mid" --dls "bank.dls" -o converted
```

`--id` is repeatable. Omit it to extract all original assets or convert all supported assets. Selecting an unsupported conversion explicitly returns an item failure and suggests extracting the original bytes. `scan` and `inspect` accept a file or folder and report stable source-relative IDs, resource identities, sizes, conversion availability, and kinds. IDs distinguish numeric names from named resources and include the PE language ID. Machine-readable JSON never includes live GUI state. `capabilities` reports schema version 1 and the current platform boundaries.

Exit codes are 0 for success, 1 for an operation or item failure, 2 for invalid arguments or unknown selected IDs, and 130 for cancellation. Ctrl+C cancels discovery, extraction, and conversion. Recursive discovery skips symbolic links/junctions. An output subdirectory is excluded from the same command's input scan, so subsequent conversions do not convert their earlier results.

Existing output files require `--force`. Converted output retains the input directory hierarchy; each source file has a directory with a stable digest suffix, followed by a language directory and the existing image/audio/text layout. Unsafe path components receive safe names with digests. The source directory suffix distinguishes case differences and repeated filenames. Original resource extraction additionally separates resource type, name, and language. A selected resource's name cannot escape the output directory. Temporary WAV and extraction files are removed after failures/cancellation; previously completed items remain available. Batch conversion stages each source/language group and reports per-item failures, including overwrite conflicts.

## Portable implementation

PE32 and PE32+ resources now use a managed reader instead of loading the executable with Windows APIs. The reader validates directory ranges, section-backed payload ranges, name bounds, directory nesting, repeated directories/cycles, duplicate identities, and language IDs. Resource lookup with an explicit language is exact. Legacy numeric lookup chooses neutral language first and then the lowest language ID. Related resources such as an icon's image or a descriptor's palette prefer the selected language and fall back deterministically. Palette caches separate language variants.

The scanner and asset catalog retain named RCDATA resources, all PE language variants, and all raw PE resource types. Existing managed NE reading remains available; named NE resources remain unsupported. Original extraction covers assets without a registered converter. PNG, CSV, and WAVE operations reuse the existing format converters. `BatchConverter` now consumes the supplied selected nodes directly and does not consult checkbox state. The GUI already supplies only checked nodes.

MIDI rendering accepts an explicit SF2 or DLS bank. Windows keeps its own local `gm.dls` as the default; other systems require an explicit bank. DLS conversion and MeltySynth rendering are managed. PCM output uses 4,096-frame buffers, checks cancellation between blocks, handles the final short block, and rejects output beyond RIFF's size limit. Memory still includes the MIDI document, bank, and synthesizer state; PCM buffers do not grow with track duration. No bank or derived soundfont is redistributed.

Windows MediaPlayer/MCI playback remains in the GUI. This milestone does not add a Linux audio device backend, mesh capture, a map renderer, video decoding, or new game-specific format support. On non-Windows systems, the project targets `net10.0` only; Windows builds retain both the portable target and WinUI target.

## Verification

Build with the machine-serialized wrapper on the shared development machine:

```powershell
./tools/scripts/build.ps1 -Isolated -Property @('TargetFrameworks=net10.0', 'RestoreAdditionalProjectSources=C:/path/to/Multitool.Shared/TestOutput/packages')
dotnet tests/OregonTrailViewer.Tests/bin/Release/net10.0/OregonTrailViewer.Tests.dll
```

Synthetic fixtures cover PE32/PE32+, named/numeric resource identities, separate language payloads, malformed names/payloads, cycles, CLI selection and JSON, overwrite behavior, duplicate input filenames, language-specific text conversion, bounded MIDI PCM, cancellation, RIFF limits, and explicit SF2 rendering. They contain no game bytes. The private corpus can be made available through the existing `Sample` location; its manifest test now reports an explicit skip when both required PE binaries are absent.

The initial portable milestone was verified on Windows x64 with .NET 10.0.11:

- The complete solution, including `net10.0` and the WinUI Windows target, builds successfully with 0 errors. One existing RCS1075 warning remains in `BatchConverterPage` media teardown; the portable target and added code produce no warnings in the final full build.
- All 165 tests pass, with 0 failures and 0 skips, with the private corpus available at `Sample`.
- An end-to-end scan of `OREGON32.DLL` lists 521 original resources; all 421 supported resources convert successfully through the CLI with 0 item failures.
- The Windows WinExe also runs `capabilities` successfully with redirected standard output and exit code 0. No-argument startup still routes directly to the existing GUI entry point; interactive GUI playback was not manually exercised.

Initial logs and local corpus outputs are under the ignored `artifacts/modernization/` directory: `windows-build.log`, `portable-tests.log`, `corpus-pe-scan.json`, `corpus-conversion.json`, and `windows-cli-capabilities.json`. The later shared-shell and Linux validation results below supersede the initial test count and build warning.

## Shared Explore and settings milestone

Explore now uses the shared WinUI shell, with one folder/file source header. Data displays every
original asset's stable ID and resource metadata, including named/numeric type/name and language.
Assets keeps the existing preview and conversion tree. Maps is unavailable because this viewer
has no map renderer. The same controls remain in the visual tree as views switch.

`OregonAssetSource` adapts original loose files and PE/NE resources to `IAssetSource`; each resource
stream reads its exact catalog identity. The Data catalog and conversion tree share one scan.
The window owns a `BrowserSession`, refresh publishes a new generation, and source retirement
cancels obsolete scans/previews. Preview work holds a lease and suppresses obsolete completion;
late media callbacks cannot update a replaced player. String-table preview now honors the selected
resource language, as conversion already does.

Checkbox and folder tri-state selection remains in the existing tree and survives Data/Assets
navigation. A batch captures the selected nodes, source root and lease before its output picker.
It uses its own cancellation token, so changing the displayed source cannot cancel it or redirect
its output. The Cancel conversion button stops its remaining work; closing the window cancels the
job. Completed outputs remain available. A single loose input file is selectable as well as resources
inside a container. Existing overwrite refusal and relative output identities remain in force.

Windows startup still opens the GUI with no arguments; `--gui [input]` optionally selects an existing
folder/file. `preferences [--theme system|light|dark] [--language system|en-US] [--json]` uses the same
shared settings file as Application settings. Theme applies immediately. Language applies on
restart; this stage contains English shell strings and shared fallback. Detailed converter strings
have not all been migrated.

At this milestone, Core and WinUI were pinned to `0.1.0-preview.20260909.2` in `Directory.Packages.props`. Build the
shared repository packages first and provide its local `TestOutput/packages` restore source as in
the example above. Windows retains target `net10.0-windows10.0.19041.0` and minimum Windows
version 17763. The portable target remains `net10.0`.

The shared-shell Windows solution build passes with zero errors and zero warnings. All 170 tests
pass with zero failures and zero skips using the available private corpus. The added tests cover
exact resource streams, independent captured-batch ownership and paths, canceled/foreign source
references, refresh/retirement failure ownership, and shared preferences. Missing corpus fixtures
now produce explicit skips instead of silent early returns, and discovered NE nodes must actually
exist. Seven tests of the local Windows `gm.dls` bank explicitly skip on non-Windows platforms;
managed PE/NE corpus tests run wherever their fixtures exist.

Windows UI Automation smoke passed with `OREGON32.DLL`, a generated loose WAV file, and no source
arguments. It verified Data resource-identity metadata, retained checkbox selection across
Data/Assets navigation, a single folder picker, source refresh, and that unsupported Maps is absent.
Each launched application closed after the test. The script is reproducible:

```powershell
./tools/scripts/test-explore-smoke.ps1 -Source 'Sample/Oregon Trail CD/OTWIN32/OREGON32.DLL'
./tools/scripts/test-explore-smoke.ps1
```

Evidence is in ignored `artifacts/modernization/explore-verified-build.log`, `explore-tests.log`,
`explore-gui-smoke.log`, `explore-single-file-smoke.log`, and `explore-noargs-smoke.log`.
Interactive playback listening, arbitrary archive extraction through Explore, new renderers,
additional translations, and native decompilation are outside this milestone.

## Linux runtime acceptance

On September 9, 2026, a fresh source-only snapshot was restored and built on Ubuntu 24.04 x64
under WSL2 using .NET SDK 10.0.400 and runtime 10.0.11. Build and self-contained `linux-x64`
publish completed with zero warnings and errors. The complete portable suite ran 170 tests:
163 passed, zero failed, and seven explicitly skipped because their fixtures use the Windows-local
`gm.dls` path. Private PE/NE corpus fixtures were available through an external `Sample` symlink;
none of the corpus tests were silently omitted.

The published Linux executable ran `help`, `capabilities`, and a JSON scan of `OREGON32.DLL`.
It found 521 original resources and successfully converted all 421 supported resources, with zero
item failures. A separate published CLI conversion supplied the host's existing bank explicitly
with `--dls /mnt/c/Windows/System32/drivers/gm.dls` and rendered `GRUELING.MID` to 16-bit stereo
WAVE at 44,100 Hz, containing 2,015,998 frames. This verifies managed DLS conversion and MIDI
rendering on Linux despite the seven platform-specific fixture skips; it does not add an audio
device playback backend. Game files and sound banks remain external to source and packages.

Reproduction scripts are in the companion `Multitool.Shared` repository under `tools/validation/`:

```powershell
python tools/validation/prepare-linux-acceptance.py --label my-otv-linux --apps otv
./tools/validation/run-linux-acceptance.ps1 -Label my-otv-linux -Phase prepare
./tools/validation/run-linux-acceptance.ps1 -Label my-otv-linux -Phase otv
```

The recorded run is `acceptance-20260909-v3` in that repository's ignored
`TestOutput/linux-acceptance/` directory. Its source manifest hashes every included file; the
archive SHA-256 is `62fb7c2905e4114bfe81083863ccf99cfb57b1b5658d436a07abbe9cd08b1a5f`.
The published executable SHA-256 is
`13e50c9f16229d7f0e1b35b80855c6ad07509d12450da4d6542dc33898a9c669`.
The snapshot precedes this documentation-only update. Detailed commands, environment, package
versions and evidence are recorded in the shared repository's `docs/linux-validation.md`.
Windows GUI validation is separate. No macOS runtime was available for acceptance testing.

The later [native navigation and Categories increment](compact-navigation.md) records the current
exact `.10` package pins, full lock matrix, final compact layout, and fresh Windows/Linux acceptance.

## Local Windows publish acceptance

On September 9, 2026, the verified Release GUI target published into a fresh local directory
using `--no-build --no-restore`, after current source/configuration and assembly/PDB source
checksums were verified. Publish completed without warnings or errors. The compressed
self-contained `win-x64` executable retains compile target 19041 and minimum Windows version
17763; GUI trimming was not enabled. Its SHA-256 is
`0ee0605d894dc0eb95c1e5ae4e5d7759e3afa24c522c657bb772e7c6be9c9bfe`.

The actual published executable passed no-argument startup, shared Explore navigation, source
refresh, and existing CLI routing. Original resource metadata and checkbox persistence passed;
the published CLI scan returned all 521 resources with their language identity. All owned GUI
processes closed after verification. The companion shared repository records commands, source
and binary hashes, exact options, and limits in `docs/windows-publish-awt-otv.md`, with ignored
evidence under `TestOutput/windows-publish-awt-otv-v1`. This was a local development publish on
the current Windows host, not a public release or certification of every supported OS version.
