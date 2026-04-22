// Reconstructed OTWIN32 river-crossing graphics behavior.
//
// Evidence:
// - tools/ghidra/otwin32/output/twentyseventh_graphics_decompile.c
// - tools/ghidra/otwin32/output/onehundredninth_graphics_decompile.c
// - tools/ghidra/otwin32/output/onehundredfortyseventh_audio_labeled_decompile.c
//
// Status:
// - Source notes only. This file is part of the native sanity target so the
//   recovered subsystem organization stays syntactically checked.

namespace otwin::reconstructed::river {

// RiverCrossingState fields observed so far:
// - +0x04: crossing animation/result mode used by OtRenderRiverCrossingBackdrop.
// - +0x06: normalized crossing variant; route value 0x67 maps to 100 or 0x65.
// - +0x18..+0x37: saved palette entries 0x71..0x78.
// - +0x38: cached Oregon32.exe embedded crash WAVE handle, RT_RCDATA 0x4e3e.
// - +0x40: child/static caption window shown over the crossing view.
// - +0x44/+0x48: 55000-byte scratch buffer handle and locked pointer.
// - +0x4c..+0x88: sprite-layer resource handles and locked source pointers.
// - +0x8c: base RawIndexedBitmap, loaded from RT_RCDATA 0x4e36 as 300x177.
// - +0x90..+0xac: eight SpriteBlitter layer pointers.

// 004285a0
//
// Allocates the dedicated river-crossing scene state. The base fording/crossing
// backdrop is an indexed RT_RCDATA image, not a disk file, and the moving wagon
// and aftermath pieces are separate sprite-layer RCDATA blocks.
void OtCreateRiverCrossingState()
{
    // Save palette entries 0x71..0x78 before starting the crossing animation.
    // Allocate a 55000-byte scratch buffer for compositing sprite layers.
    //
    // state->base_bitmap = OtLoadRawIndexedBitmap(resource_module, 300, 177, 0x4e36);
    //
    // Always-created layers:
    // - state+0x94: resource 0x4e37, 110x74, initial x=190, y=103, active.
    // - state+0x90: resource 0x4e38, 110x74, initial x=-230, y=-114,
    //   active only when the crossing mode is not one of 2, 3, 5, or 7.
    // - state+0x98: one of 0x4e2a, 0x4e2c, or 0x4e2f, 109x69,
    //   initial x=136, y=71, active.
    //
    // Additional loss/crash layers are created for crossing modes 2, 3, 5, or 7:
    // - state+0x9c: one of 0x4e2b, 0x4e2d, or 0x4e30, 109x69, initially inactive.
    // - state+0xa0: resource 0x4e32, 53x24, initially inactive.
    // - state+0xa4: resource 0x4e33, 37x19, initially inactive.
    // - state+0xa8: resource 0x4e34, 32x27, initially inactive.
    // - state+0xac: resource 0x4e35, 18x14, initially inactive.
    //
    // If wave support is enabled, start logical clip "crssingw.wav" through the
    // MCI wave path while the crossing view is active.
}

// 00427f00
//
// Shows the river-crossing caption child window, blits the base bitmap at
// dialog coordinate x=0x3b, y=1, then renders the current layered overlay.
void OtShowRiverCrossingView()
{
    // ShowWindow(state->caption_window, SW_SHOW);
    // OtBlitRawIndexedBitmap(state->base_bitmap, dc, 0x3b, 1);
    // OtUpdateRiverCrossingOverlay(state, dc, owner_window);
}

// 00427e80
//
// Advances the two moving wagon/river sprite layers and redraws the complete
// river overlay stack.
void OtUpdateRiverCrossingOverlay()
{
    // state->layer[1].x += 2; state->layer[1].y += 1;
    // state->layer[0].x += 2; state->layer[0].y += 1;
    //
    // OtRenderRiverCrossingBackdrop(state, owner_window);
    // OtRenderRiverCrossingSpriteLayer(state, dc, 1);
    // OtRenderRiverCrossingSpriteLayer(state, dc, 0);
    // OtRenderRiverCrossingRemainingLayers(state, dc, owner_window);
}

// 00428520
//
// Rebuilds one layer's dirty rectangle by extracting the background into the
// scratch buffer, compositing every active river sprite, then blitting the
// rebuilt indexed buffer back to the crossing view.
void OtRenderRiverCrossingSpriteLayer()
{
    // if (state->layer[layer_index] == nullptr) return;
    // OtExtractSpriteRegionToBuffer(state->base_bitmap, state->scratch_pixels);
    // for each layer in state->layer[0..7]:
    //   if (layer exists and layer->state != 0) {
    //       OtCompositeSpriteIntoBuffer(target_layer, state->scratch_pixels, state->base_bitmap);
    //   }
    // OtBlitSpriteBuffer(target_layer, dc, state->base_bitmap, state->scratch_pixels);
}

// 00428d70
//
// Loads one river sprite-layer RCDATA block and initializes the shared
// SpriteBlitter fields used by the compositing primitive.
void OtInitRiverSpriteLayerFromResource()
{
    // FindResourceA(resource_module, MAKEINTRESOURCEA(resource_id), RT_RCDATA);
    // LoadResource/LockResource into the layer's source-pixel pointer.
    // Seed width, height, x, y, frame count, transparent index 0x17, and the
    // mode/frame field before rebuilding the layer BITMAPINFO.
}

// 00428e80
//
// VC4 byte-matched wrapper: draws the remaining river-crossing sprite layers
// after the two primary moving layers have been rendered.
void OtRenderRiverCrossingRemainingLayers()
{
    // OtRenderRiverCrossingSpriteLayer(state, dc, 2);
    // OtRenderRiverCrossingSpriteLayer(state, dc, 3);
    // OtRenderRiverCrossingSpriteLayer(state, dc, 4);
    // OtRenderRiverCrossingSpriteLayer(state, dc, 5);
    // OtRenderRiverCrossingSpriteLayer(state, dc, 6);
    // OtRenderRiverCrossingSpriteLayer(state, dc, 7);
}

// 00428ed0
//
// VC4 byte-matched helper: stops active asynchronous sndPlaySound playback and,
// when the MCI wave backend is enabled, tail-jumps to the wave stop helper.
void OtStopSfxAndWaveAudioForRiverCrossing()
{
    // if (sound_enabled) {
    //     sndPlaySoundA(nullptr, 0);
    //     if (wave_audio_enabled) OtStopWaveAudio();
    // }
}

}  // namespace otwin::reconstructed::river
