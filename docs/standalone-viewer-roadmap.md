# Standalone Viewer Roadmap

The Oregon Trail graphics viewer will be a standalone C# tool that lives inside `OTWINRe`. Its job is to validate recovered formats, inspect indexed graphics and palettes, and support later modernization work without making this repo depend on any external application.

`NeversoftMultitool` is relevant here only as a layout reference. Its repo shape is a good starting point for how to separate app code, research utilities, and documentation, but the Oregon Trail viewer remains an `OTWINRe` project with its own code, data flow, and validation workflow.

For the current parallel-session bootstrap, use `docs/viewer-handoff-plan.md` as the concrete starting point.

## Repo Placement

The intended split inside this repo is:

- `src/`: end-user application code, including the future standalone viewer
- `tools/`: diagnostics, probes, exporters, and one-off research helpers
- `docs/`: format notes, workflow docs, and recovery planning
- `tests/`: automated validation for parsers, exports, and viewer-facing data contracts

That keeps extraction and reverse-engineering helpers separate from the eventual viewer UI while still allowing both sides to evolve in the same repo.

## Viewer Inputs

The reverse-engineering side should hand the viewer stable decoded outputs instead of raw guessed-at containers. At a minimum, the viewer-facing contract should include:

- indexed image data
- palette data in a stable RGBA-oriented representation
- image dimensions and stride metadata
- source provenance metadata for validation against the original asset location
- optional validation assets such as exported BMP/PNG references when available

These outputs should come from tooling in `OTWINRe`, not from `NeversoftMultitool` or any shared runtime layer.

## Short-Term Roadmap

1. Use the probe and future format tools in this repo to identify where the real Oregon Trail graphics and palettes live.
2. Add exporters for confirmed indexed-image and palette formats so results can be inspected repeatably.
3. Stand up a dedicated C# viewer inside `OTWINRe` that consumes those decoded outputs and renders them interactively.

## Viewer Goals

- inspect paletted graphics without guessing at palette application
- swap palettes or inspect raw indices during format validation
- compare decoded output against original on-disk or resource-backed assets
- export validation images once the decode path is trusted

## Why This Structure

- reverse engineering, matching work, and viewer validation stay in one repo
- research utilities remain isolated from the end-user tool surface
- layout conventions from `NeversoftMultitool` can be reused without introducing any dependency on that codebase
