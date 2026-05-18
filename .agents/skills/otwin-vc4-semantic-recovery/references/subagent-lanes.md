# Subagent Lanes

Use these lanes when the user authorizes parallel subagent work. Promotion edits remain serialized by the main agent.

## Early Lanes

- `GFX`: `OtUpdateLabeledBitmapDisplay`, `OtDrawTrailMapProgressSegment`, `OtBlitRawIndexedBitmap`.
  - Keep serial inside one lane because existing trials share graphics files and state models.
  - Known source anchors: `src/otwin/graphics/graphics_pipeline_recovery.cpp`, `src/otwin/_exact/graphics/labeled_bitmap_display.cpp`, `src/otwin/trail/trail_map_rendering.cpp`, `src/otwin/graphics/raw_indexed_bitmap_notes.cpp`.
  - Known Ghidra anchors: `onehundredfiftythird_trail_map_display_decompile.c`, `onehundredfiftieth_resource_primitives_decompile.c`.
- `HUNT`: `OtShouldTriggerGraveSiteEvent`, `OtRedrawHuntSpriteSlot`, `OtRedrawHuntSceneWithoutSpriteSlot`.
  - Keep the redraw pair together.
  - Known Ghidra anchors: `seventyfirst_graphics_decompile.c`, `fiftyfifth_graphics_decompile.c`, `fiftyeighth_graphics_decompile.c`.
- `RIVER-GFX`: `OtRenderRiverCrossingBackdrop`, `OtRenderRiverCrossingSpriteLayer`, `OtInitRiverSpriteLayerFromResource`, then `OtUpdateRiverCrossingOverlay`.
  - Do leaf rendering/state helpers before overlay.
  - Known Ghidra anchors: `twentyseventh_graphics_decompile.c`, `onehundredninth_graphics_decompile.c`.
- `TRAIL-VIEW`: `OtRenderTrailTravelScene`, `OtRenderTrailTravelOverlay`, `OtRenderTrailConditionOverlayFrame`, `OtDestroyTrailTravelViewport`, `OtUpdateTrailViewportRouteStripState`, `OtAdvanceTrailViewportStripScroll`.
  - Keep as one model-building lane because the functions likely share state layout.
  - Known Ghidra anchors: `onehundredthirtythird_graphics_decompile.c`, `thirtyfirst_graphics_decompile.c`.
- `TRAIL-STATE`: small journey/party helpers only, isolated WIP TUs.

## Deferred

- Audio/MCI helpers until another lane discovers a new allocator technique.
- Big dialog procs until smaller rows prove repeatable patterns.
- Anonymous `FUN_*` and `switchD_*` until surrounding context justifies names and semantics.

## Scaffold Source Selection

- The accepted source of truth is the manifest row in `tools/otmatch/functions.vc40-real-cpp.csv`.
- Generated files in `src/otwin/_exact/generated/` may contain duplicate byte scaffolds used to reach full coverage.
- Prefer the manifest's `candidate_symbol` when choosing the exact target to replace.
- Do not delete generated scaffold bodies unless the manifest no longer references them and the change is part of a reviewed promotion.

## Assignment Template

Use this shape for worker prompts:

```text
You are not alone in this codebase. Do not revert or rewrite changes outside your assigned files.

Task: prepare/attempt <function> at RVA <rva>.
Owned files: <one WIP TU or read-only dossier only>.
Do not edit tools/otmatch/functions.vc40-real-cpp.csv, docs/exact-to-semantic-backlog.md, or generated scaffold files.

Read:
- docs/exact-to-semantic-backlog.md
- docs/coaxing-playbook.md
- relevant src/otwin subsystem files
- relevant Ghidra output under tools/ghidra/otwin32/output

Return:
- candidate symbol and exact scaffold symbol
- current residual/diff summary
- dependencies and likely destination
- exact files changed, if any
- verification commands run and results
```
