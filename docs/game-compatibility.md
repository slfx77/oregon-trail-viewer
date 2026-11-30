# Game compatibility

<!-- game-compatibility:begin -->

**The target is Supported for every applicable game build and media type, alongside the six framework milestones.** Ratings cover OTV’s normal product workflows. The inventory contains two available builds of The Oregon Trail, the Windows 3.1 and Windows 95 programs on one CD, and no catalogued build awaiting media. Each program folder has its own row.

| Rating | Meaning |
|---|---|
| S · Supported | The build’s applicable media can be opened, viewed or played, and exported through the ordinary workflow. Representative real assets have been checked and no material gap is known within that cell’s stated scope. |
| P · Partial | At least one part works for the build. Coverage, fidelity, or verification of the end-user workflow is incomplete. |
| CLI | A dedicated command has verified output. The complete GUI workflow is open. |
| No | A known missing implementation prevents the workflow. |
| ? · Unverified | The available evidence is insufficient to rate this build and media type. |
| N/A | An audit of the original build establishes that it has no applicable media of this type. |

**Columns.** Resources covers the Data catalog of loose files and PE/NE resources: browsing, the text and hex reader, and extraction of original bytes. Images includes positioned-bitmap descriptors, raw indexed bitmaps, DIB, icon and cursor resources, and loose BMP and ICO files. OTV applies the game’s palette resources to these images and has no separate palette view or export, so palettes have no column of their own. Audio covers WAVE sound: the loose `.M` and `.S` files and the RIFF/WAVE resources inside the program modules. Music covers the loose MIDI files: preview, and conversion to WAVE through an SF2 or DLS bank. Text covers string tables, prose resources such as guidebook entries and credits, and the WinHelp guide `OREGON.HLP`. Video, Scripts and the 3D columns of other matrices are omitted. Neither program folder contains a movie or script file, the resource audit leaves no unclassified RCDATA payload, and the game draws indexed bitmaps and sprites. The QuickTime movies on the disc belong to demos of other MECC products. Composed screens such as the trail map with its route line are not rated: OTV shows their parts as images and has no map or scene view.

### Current work

1. **Windows 95 — Audio and Music.** On October 25 the published GUI exported the original `BLUP.M` byte for byte, converted `LAND18.S`, and previewed, sought and converted `GRUELING.MID` with `gm.dls` and with an explicit SF2 bank. WAV playback with half-seek, conversion cancellation and partial failure also passed. Perceptual listening remains open. The MIDI output has not been compared with the game’s own playback through the Windows MCI sequencer. [Media route limits](foundation-common-workflow-handoff.md#current-route-disposition)
2. **Windows 3.1 — all columns.** Real-data tests read `OREGON.EXE` and `OREGONSP.DLL` and convert icons, cursors, an embedded WAVE, string tables and prose. No recorded GUI check has opened either NE module. Named NE resources remain unsupported. [NE tests](../tests/OregonTrailViewer.Tests/Core/NeSampleSmokeTests.cs)
3. **Both builds — Images and Text.** The converter tests check output size, not pixels, so palette and descriptor fidelity against the running game is open. Loose `.ICO` files and `OREGON.HLP` appear in Data only as plain files. [Remaining work](foundation-common-workflow-handoff.md#remaining-work)

### Build ratings

Both rows come from the one local disc, which its `README.TXT` labels v1.2 for Windows and Macintosh. They are separate rows because each folder has its own program and resource modules. `OTWIN` holds the 16-bit NE `OREGON.EXE` (1995-9-7) and `OREGONSP.DLL`; `OTWIN32` holds the 32-bit PE `Oregon32.exe` (1996-4-5) and `OREGON32.DLL`. OTV reads them through different resource readers, and the tests cover them separately. The documents name no other Windows release, so there are no “media missing” rows. [Binary inventory](binary-inventory.md#primary-executables)

<details>
<summary>The Oregon Trail (2 builds)</summary>

| Platform | Build | Resources | Images | Audio | Music | Text |
|---|---|---|---|---|---|---|
| Windows 3.1 | 1995-9-7, Final; OTWIN | P | P | P | P | P |
| Windows 95 | 1996-4-5, Final; OTWIN32 | P | P | P | P | P |

</details>

### Reading the ratings

- **Shared loose media.** Both folders hold the same 155 `.M`, 24 `.S` and three `.MID` files and `OREGON.HLP`. A byte comparison on November 30, 2026 found all 183 identical, so checks on those files count for both rows. The program modules and loose icons differ, and `LOGO.BMP` is only in `OTWIN`. [Asset observations](binary-inventory.md#asset-observations)
- **Windows 3.1.** Real-data tests cover the NE reader, scanner and converters for `OREGON.EXE` and `OREGONSP.DLL`, and an April batch conversion of all four primary modules reported no failures. Every recorded GUI check of a program module used `OREGON32.DLL`. [Extraction check](asset-classification-review.md#extraction-check)
- **Audio and music.** GUI checks cover the native clock, seeking, conversion and cancellation, with no listening claim. OTV plays MIDI through Windows or its own synthesizer and converts it with `gm.dls` or a bank the user chooses; the game opened its MIDI files through the Windows MCI sequencer. [Audio playback notes](binary-inventory.md#audio-playback-notes)
- **Images.** Converter tests on real resources check that a PNG is written and is not trivially small; the cursor test also checks its 32 × 32 size and transparent mask. No test or record compares pixels with the running game. [Remaining work](foundation-common-workflow-handoff.md#remaining-work)
- **Outside the rows.** The Macintosh side of the disc appears in this extraction only as zero-byte entries. The CD audio tracks 2 to 11 listed in the disc’s `README.TXT`, the MECC demos, the AOL and registration software, and the installer files are not read by OTV and are not rated.

<!-- game-compatibility:end -->

## Evidence

One line per rated cell. Paths are relative to the repository root. Test classes are in `tests/OregonTrailViewer.Tests/Core/` and skip when `Sample/` is absent. `WORKING-STATE.md` means canonical Multitool.Shared’s file as read on November 30, 2026; its line numbers move as that file changes.

### Windows 3.1 · 1995-9-7, Final; OTWIN

- **Resources · P.** `NeSampleSmokeTests` detects both modules as NE and counts `OREGON.EXE`’s 2 RT_BITMAP, 46 RT_STRING, 187 RT_RCDATA, 122 descriptor and 1 palette resources; `docs/foundation-resource-capture-20261013.md:80-81` and `:111` record the real NE cases passing without skips. Open: GUI use of the NE modules; named NE resources (`docs/modernization.md:28`, `docs/foundation-common-workflow-handoff.md:208-209`).
- **Images · P.** `NeSampleSmokeTests` (`IconConverter_ExtractsPng_FromOregonExe`, `CursorConverter_ExtractsPng_FromOregonspDll`, `Scanner_OregonspHuntTarget0x07D4_HasExplicitNeRegistryDimensions`, `Scanner_NeRegistry_SurfacesAllExpectedCategories`); `docs/asset-classification-review.md:43-59` (batch conversion of all four primary modules, 0 failures). Open: pixel fidelity, GUI use, `LOGO.BMP` unchecked, loose `OTCD.ICO` not decoded (`src/OregonTrailViewer/Core/GameFolderScanner.cs:122-147`).
- **Audio · P.** `NeSampleSmokeTests.EmbeddedWaveConverter_ExtractsRiffPayload_FromOregonExe` writes RIFF/WAVE from an `OREGON.EXE` resource; the loose `.M`/`.S` files equal `OTWIN32`’s byte for byte (`cmp`, 2026-11-30), so the Windows 95 GUI checks below apply to them. Open: listening; GUI playback of an NE resource WAVE.
- **Music · P.** The three `.MID` files equal `OTWIN32`’s byte for byte (`cmp`, 2026-11-30); evidence and gaps as Windows 95 Music.
- **Text · P.** `RcDataTextConverterTests` (`Convert_TrailGuideEntry_WritesAsciiText` from `OREGONSP.DLL` 0x5654, `Convert_CreditsPage_IncludesDeveloperName` from `OREGON.EXE` 0x5DC0); `NeSampleSmokeTests.StringTableConverter_ExtractsMonthNames_FromOregonExe`; `RawBitmapManifestWriterTests.Write_NeContainer_ProducesManifestWithTextRows`. Open: `OREGON.HLP` not decoded; GUI use.

### Windows 95 · 1996-4-5, Final; OTWIN32

- **Resources · P.** `docs/modernization.md:49` (CLI lists 521 `OREGON32.DLL` resources) and `:94-96` (UI Automation smoke of Data metadata); `docs/compact-navigation.md:28-34`; `WORKING-STATE.md:5970-5972` (Data inspection and refresh checks stand). Open: native acceptance of original-byte extraction (`docs/foundation-common-workflow-handoff.md:173`, `:204-206`).
- **Images · P.** `RawBitmapConverterTests` (hunt background 0x4B00, event 0x4EEA, hunt target 0x07D5), `CursorConverterTests.Convert_RealRifleCursor_Writes32x32Png`, `SampleSmokeTests`; `docs/modernization.md:49` (all 421 supported resources convert, 0 failures); `WORKING-STATE.md:2631-2639` (published native thumbnail from `OREGON32.DLL`). Open: palette and descriptor fidelity (`docs/foundation-common-workflow-handoff.md:171`, `:208-209`); loose `OTCD.ICO` and `Otwin.ico` not decoded (`src/OregonTrailViewer/Core/GameFolderScanner.cs:122-147`).
- **Audio · P.** `WORKING-STATE.md:5505-5514` (published GUI exported `BLUP.M` byte-exact and converted `LAND18.S` to an 867,014-byte 22,050 Hz stereo WAV, no listening claim), `:5668-5671` (partial-success conversion of the `LAND18` pair), `:5970` (WAV playback and half-seek); `EmbeddedWaveConverterTests.Convert_RealEmbeddedWav_WritesValidRiffFile` (`OREGON32.DLL` 0x09C4); `docs/binary-inventory.md:32-33`. Open: perceptual listening (`WORKING-STATE.md:828`).
- **Music · P.** `WORKING-STATE.md:5671-5675` and `:5684-5689` (GUI preview and conversion of `GRUELING.MID` with `gm.dls` and an explicit SF2, 45.714 s, seek, cancel and close during three-file conversion); `DlsToSf2IntegrationTests.Convert_RealGmDls_RendersMidiThroughMeltySynth`; `docs/compact-navigation.md:69-71` (Linux CLI render). Open: listening and real-game fidelity (`docs/midi-sf2-qualification-20261020.md:29-30`).
- **Text · P.** `docs/modernization.md:49` (CLI converts all 421 supported `OREGON32.DLL` resources); `docs/asset-classification-review.md:22-27` and `:43-59` (88 + 18 text resources, 0 conversion failures); `RawBitmapManifestWriterTests.Write_AboutDialogText_PromotedWithSlug`. Open: `OREGON.HLP` not decoded; native document-view acceptance (`docs/foundation-documents-20261013.md:25-26`).
