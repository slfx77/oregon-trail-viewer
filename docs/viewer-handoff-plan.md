# Viewer Handoff Plan

This document is the handoff for starting the standalone Oregon Trail viewer in a separate parallel session.

The viewer work should start as an asset-validation tool, not as a full game renderer. The reverse-engineering session has already recovered enough of the indexed bitmap and palette path to make that useful immediately.

## Goal

Stand up a standalone C# viewer inside `OTWINRe` that can:

- browse decoded paletted assets
- preview positioned bitmap layouts
- validate palettes and image decode output
- grow later into a scene/layout viewer without waiting for full gameplay decompilation

## Current State

These facts are solid enough to build against now:

- global palette loading is understood from `OtLoadGlobalPalette`
- positioned bitmap descriptors are understood from `OtLoadPositionedBitmapDescriptor`
- descriptor type `0x7d2` is five little-endian `short`s:
  - `x`
  - `y`
  - `width`
  - `height`
  - `bitmap_resource_id`
- indexed bitmap payloads behind those descriptors are decoding correctly
- the trail action button sheets, grouped contact sheets, and exported BMPs are already good enough to use as validation fixtures

## Known Good Artifacts

Use these as the first viewer inputs and regression fixtures:

- [tools/otresdump/main.cpp](/c:/Users/mmc99/source/repos/OTWINRe/tools/otresdump/main.cpp:1): current native extractor for descriptor-driven exports
- [descriptors.csv](/c:/Users/mmc99/source/repos/OTWINRe/tools/ghidra/otwin32/output/trail_descriptor_dump/descriptors.csv:1): descriptor metadata export
- [trail_controls_grouped.png](/c:/Users/mmc99/source/repos/OTWINRe/tools/ghidra/otwin32/output/trail_descriptor_dump/trail_controls_grouped.png:1): visual proof that decoded trail button assets are correct
- [trail_descriptor_sheet.png](/c:/Users/mmc99/source/repos/OTWINRe/tools/ghidra/otwin32/output/trail_descriptor_dump/trail_descriptor_sheet.png:1): descriptor contact sheet
- [tools/ghidra/otwin32/output/trail_descriptor_dump/bitmaps](/c:/Users/mmc99/source/repos/OTWINRe/tools/ghidra/otwin32/output/trail_descriptor_dump/bitmaps): per-descriptor BMP exports

## Recommended Session Scope

The parallel viewer session should explicitly avoid depending on unresolved reverse-engineering questions.

Start with:

- exported BMP + CSV ingestion
- asset list/tree UI
- image preview with zoom
- palette/index inspection hooks
- descriptor-based layout preview for a selected descriptor set

Do not block on:

- exact scene timers
- sprite compositing parity
- hunt gameplay logic
- river crossing state machines
- full game dialog recreation

## Suggested Milestones

### Milestone 0: Bootstrap

Goal: viewer shell exists and can load the current exported validation set.

Deliverables:

- C# project scaffold inside this repo
- file-open workflow for a dump folder
- grid/list browser for decoded assets
- image preview pane for exported BMPs

### Milestone 1: Descriptor Viewer

Goal: use `descriptors.csv` and exported bitmaps to inspect positioned assets as layout objects instead of loose files.

Deliverables:

- descriptor parser
- asset detail pane showing `x`, `y`, `width`, `height`, and source bitmap id
- simple canvas preview that places one or more descriptors at their decoded coordinates

### Milestone 2: Native Resource Viewer

Goal: stop relying only on pre-exported BMPs and start reading original resources directly from `Oregon32.exe` and `OREGON32.DLL`.

Deliverables:

- direct loader for descriptor type `0x7d2`
- direct loader for palette type `0x7d8`
- direct loader for the linked indexed bitmap payloads already validated by `otresdump`
- cross-check mode against existing exported BMP fixtures

### Milestone 3: Scene Validation

Goal: use recovered scene-specific descriptor groups to validate whole-screen layout composition.

Deliverables:

- scene grouping support
- layered canvas preview
- ability to toggle descriptor visibility and inspect ordering

## Interface Contract

The cleanest short-term contract between sessions is:

1. Reverse-engineering session continues to recover formats and emit stable exports.
2. Viewer session consumes those exports first.
3. Viewer session only moves to direct PE/resource parsing once the exported interpretation is trusted.

That means the viewer should initially support two input modes:

- exported mode:
  - `descriptors.csv`
  - decoded BMPs
- native mode:
  - `Oregon32.exe`
  - `OREGON32.DLL`

Exported mode should be implemented first because it removes ambiguity and gives immediate UI progress.

## Recommended Work Split

Reverse-engineering session keeps ownership of:

- format recovery
- Ghidra naming and subsystem mapping
- extractor/tool updates
- scene-specific behavioral interpretation

Viewer session keeps ownership of:

- C# application structure
- asset browser UI
- descriptor/layout canvas
- palette and image inspection UX
- validation workflows around exported/native asset comparison

## Immediate First Tasks

If starting the viewer session now, the first four tasks should be:

1. Create the standalone C# project in-repo and make it open a dump directory.
2. Load and display the BMPs from `trail_descriptor_dump/bitmaps`.
3. Parse `descriptors.csv` and attach metadata to each previewed asset.
4. Add a canvas mode that places selected assets using descriptor coordinates.

That is enough to produce a useful first viewer without waiting on more decompilation.

## Risks And Unknowns

These are still moving and should not be hardcoded into the viewer architecture yet:

- full custom bitmap container details outside the already validated descriptor-linked path
- sprite composition semantics for every scene
- all scene grouping rules
- exact behavior of every palette/animation edge case

Design the viewer so parsers and scene adapters can change without reshaping the UI.

## Success Check

The viewer handoff is successful when a separate session can:

- open the current trail dump
- browse decoded assets
- inspect descriptor metadata
- reproduce the trail button layout visually
- do all of that without needing any more reverse-engineering results first
