// Reconstructed OTWIN32 river-crossing graphics behavior.
//
// Evidence:
// - tools/ghidra/otwin32/output/twentyseventh_graphics_decompile.c
// - tools/ghidra/otwin32/output/onehundredninth_graphics_decompile.c
// - tools/ghidra/otwin32/output/onehundredfortyseventh_audio_labeled_decompile.c
//
// Status:
// - Real semantic C++ reconstruction for the river-crossing sprite-layer
//   initialization, update loop, and audio stop helpers.
// - The backdrop-selection functions at 0x428020..0x428370 are still external
//   dependencies; this file keeps them injectable rather than faking unknown
//   scene logic.

#include "../graphics/indexed_bitmap_primitives.h"
#include "../graphics/sprite_blitter_primitives.h"

namespace otwin::reconstructed::river
{

    using otwin::reconstructed::graphics::BOOL;
    using otwin::reconstructed::graphics::DWORD;
    using otwin::reconstructed::graphics::FindResourceA;
    using otwin::reconstructed::graphics::FreeResource;
    using otwin::reconstructed::graphics::GlobalAlloc;
    using otwin::reconstructed::graphics::GlobalLock;
    using otwin::reconstructed::graphics::HDC;
    using otwin::reconstructed::graphics::HGLOBAL;
    using otwin::reconstructed::graphics::HMODULE;
    using otwin::reconstructed::graphics::HRSRC;
    using otwin::reconstructed::graphics::LoadResource;
    using otwin::reconstructed::graphics::LockResource;
    using otwin::reconstructed::graphics::LPCSTR;
    using otwin::reconstructed::graphics::OtBlitRawIndexedBitmap;
    using otwin::reconstructed::graphics::OtBlitSpriteBuffer;
    using otwin::reconstructed::graphics::OtCompositeSpriteIntoBuffer;
    using otwin::reconstructed::graphics::OtExtractSpriteRegionToBuffer;
    using otwin::reconstructed::graphics::OtInitRawIndexedBitmap;
    using otwin::reconstructed::graphics::OtInitSpriteBlitter;
    using otwin::reconstructed::graphics::OtLoadRawIndexedBitmap;
    using otwin::reconstructed::graphics::OtMakeIntResource;
    using otwin::reconstructed::graphics::OtResetSpriteBlitterBitmapInfo;
    using otwin::reconstructed::graphics::PositionedBitmap;
    using otwin::reconstructed::graphics::RawIndexedBitmap;
    using otwin::reconstructed::graphics::SpriteBlitter;
    using otwin::reconstructed::graphics::WORD;

    using HWND = void *;
    using HMENU = void *;
    using HPALETTE = void *;

    constexpr WORD kRiverBaseBitmapResourceId = 0x4e36;
    constexpr WORD kRiverPrimaryLayerResourceId = 0x4e37;
    constexpr WORD kRiverSecondaryLayerResourceId = 0x4e38;
    constexpr WORD kRiverFordResourceId = 0x4e2f;
    constexpr WORD kRiverFerryResourceId = 0x4e2c;
    constexpr WORD kRiverFloatResourceId = 0x4e2a;
    constexpr WORD kRiverLossFordResourceId = 0x4e30;
    constexpr WORD kRiverLossFerryResourceId = 0x4e2d;
    constexpr WORD kRiverLossFloatResourceId = 0x4e2b;
    constexpr WORD kRiverCrashPiece1ResourceId = 0x4e32;
    constexpr WORD kRiverCrashPiece2ResourceId = 0x4e33;
    constexpr WORD kRiverCrashPiece3ResourceId = 0x4e34;
    constexpr WORD kRiverCrashPiece4ResourceId = 0x4e35;
    constexpr DWORD kGlobalAllocZeroInit = 0x40;
    constexpr DWORD kRiverScratchBufferBytes = 55000;
    constexpr int kShowWindowShow = 5;
    constexpr int kRiverBaseBitmapWidth = 300;
    constexpr int kRiverBaseBitmapHeight = 0xb1;
    constexpr unsigned short kRiverSpriteTransparentIndex = 0x17;
    constexpr short kRiverGuideChoice = 0x67;
    constexpr short kRiverFordChoice = 100;
    constexpr short kRiverFloatChoice = 0x65;
    constexpr short kRiverFerryChoice = 0x66;
    constexpr short kRiverWaveCrashMode2 = 2;
    constexpr short kRiverWaveCrashMode3 = 3;
    constexpr short kRiverWaveCrashMode5 = 5;
    constexpr short kRiverWaveCrashMode7 = 7;
    constexpr const char kStaticClassName[] = "STATIC";
    constexpr const char kRiverCrossingWaveName[] = "crssingw.wav";
    constexpr unsigned long kStaticCenteredChildStyle = 0x40000001ul;

#ifndef OTWIN_RECONSTRUCTED_WINAPI
#if defined(_MSC_VER)
#define OTWIN_RECONSTRUCTED_WINAPI __stdcall
#else
#define OTWIN_RECONSTRUCTED_WINAPI
#endif
#endif

    extern "C"
    {
        HWND OTWIN_RECONSTRUCTED_WINAPI CreateWindowExA(unsigned long ex_style,
                                                        const char *class_name,
                                                        const char *window_name,
                                                        unsigned long style,
                                                        int x,
                                                        int y,
                                                        int width,
                                                        int height,
                                                        HWND parent,
                                                        HMENU menu,
                                                        HMODULE instance,
                                                        void *parameter);
        BOOL OTWIN_RECONSTRUCTED_WINAPI ShowWindow(HWND window, int command);
        BOOL OTWIN_RECONSTRUCTED_WINAPI sndPlaySoundA(LPCSTR sound_name, unsigned int flags);
        unsigned int OTWIN_RECONSTRUCTED_WINAPI GetPaletteEntries(
            HPALETTE palette, unsigned int start_index, unsigned int entry_count, void *entries);
    }

    struct PaletteEntry
    {
        unsigned char red;
        unsigned char green;
        unsigned char blue;
        unsigned char flags;
    };

    struct RiverCrossingState
    {
        int reserved_00;
        short crossing_mode;              // +0x04
        short normalized_crossing_choice; // +0x06
        int primary_sprite_columns;       // +0x0c
        int secondary_sprite_columns;     // +0x10
        char reserved_14[0x04];
        PaletteEntry saved_palette_entries[8]; // +0x18
        HGLOBAL crash_wave_resource_handle;    // +0x38
        HWND caption_window;                   // +0x40
        HGLOBAL scratch_buffer_handle;         // +0x44
        unsigned char *scratch_pixels;         // +0x48
        HGLOBAL layer_resource_handles[8];     // +0x4c
        RawIndexedBitmap *base_bitmap;         // +0x8c
        SpriteBlitter *layers[8];              // +0x90
    };

    using AllocateRawIndexedBitmapFn = RawIndexedBitmap *(*)();
    using AllocateSpriteBlitterFn = SpriteBlitter *(*)();
    using RenderRiverCrossingBackdropFn = void (*)(RiverCrossingState *state, HDC dc, HWND owner_window);
    using OpenWaveAudioFileFn = void (*)(HWND owner_window, const char *logical_name);
    using PlayWaveAudioFn = void (*)();
    using StopWaveAudioFn = void (*)();

    namespace
    {

        bool OtRiverCrossingUsesLossLayers(short crossing_mode)
        {
            return crossing_mode == kRiverWaveCrashMode2 || crossing_mode == kRiverWaveCrashMode3 ||
                   crossing_mode == kRiverWaveCrashMode5 || crossing_mode == kRiverWaveCrashMode7;
        }

        short OtNormalizeRiverCrossingChoice(short crossing_choice, short crossing_mode)
        {
            if (crossing_choice == kRiverGuideChoice)
            {
                return crossing_mode < 4 ? kRiverFordChoice : kRiverFloatChoice;
            }

            return crossing_choice;
        }

        SpriteBlitter *OtAllocateAndInitRiverLayer(AllocateSpriteBlitterFn allocate_sprite_blitter)
        {
            if (allocate_sprite_blitter == nullptr)
            {
                return nullptr;
            }

            SpriteBlitter *layer = allocate_sprite_blitter();
            if (layer != nullptr)
            {
                OtInitSpriteBlitter(layer);
            }

            return layer;
        }

    } // namespace

    bool OtInitRiverSpriteLayerFromResource(HMODULE module,
                                            unsigned short resource_id,
                                            SpriteBlitter *layer,
                                            HGLOBAL *out_resource_handle,
                                            unsigned short width,
                                            unsigned short height,
                                            short x,
                                            short y,
                                            unsigned short columns_per_row,
                                            short mode_or_variant);
    void OtUpdateRiverCrossingOverlay(RiverCrossingState *state,
                                      HDC dc,
                                      HWND owner_window,
                                      RenderRiverCrossingBackdropFn render_backdrop);
    void OtRenderRiverCrossingSpriteLayer(RiverCrossingState *state, HDC dc, int layer_index);
    void OtRenderRiverCrossingRemainingLayers(RiverCrossingState *state, HDC dc);

    // 004285a0
    //
    // Allocates and initializes the dedicated river-crossing scene state. The base
    // crossing backdrop is an indexed RT_RCDATA image, and the moving wagon plus
    // aftermath pieces are separate sprite-layer resources.
    RiverCrossingState *OtCreateRiverCrossingState(RiverCrossingState *state,
                                                   HMODULE module,
                                                   HWND owner_window,
                                                   HPALETTE palette,
                                                   short crossing_choice,
                                                   short crossing_mode,
                                                   const char *caption_text,
                                                   int sound_enabled,
                                                   int wave_audio_enabled,
                                                   AllocateRawIndexedBitmapFn allocate_raw_indexed_bitmap,
                                                   AllocateSpriteBlitterFn allocate_sprite_blitter,
                                                   OpenWaveAudioFileFn open_wave_audio_file,
                                                   PlayWaveAudioFn play_wave_audio)
    {
        if (state == nullptr)
        {
            return nullptr;
        }

        state->scratch_buffer_handle = nullptr;
        state->scratch_pixels = nullptr;
        for (int index = 0; index < 8; ++index)
        {
            state->layer_resource_handles[index] = nullptr;
            state->layers[index] = nullptr;
        }

        state->crash_wave_resource_handle = nullptr;
        state->base_bitmap = nullptr;
        GetPaletteEntries(palette, 0x71, 8, state->saved_palette_entries);

        state->crossing_mode = crossing_mode;
        state->normalized_crossing_choice = OtNormalizeRiverCrossingChoice(crossing_choice, crossing_mode);

        const bool use_loss_layers = OtRiverCrossingUsesLossLayers(crossing_mode);
        state->scratch_buffer_handle = GlobalAlloc(kGlobalAllocZeroInit, kRiverScratchBufferBytes);
        state->scratch_pixels = static_cast<unsigned char *>(GlobalLock(state->scratch_buffer_handle));

        if (allocate_raw_indexed_bitmap != nullptr)
        {
            state->base_bitmap = allocate_raw_indexed_bitmap();
            if (state->base_bitmap != nullptr)
            {
                OtInitRawIndexedBitmap(state->base_bitmap);
                OtLoadRawIndexedBitmap(state->base_bitmap,
                                       module,
                                       kRiverBaseBitmapWidth,
                                       kRiverBaseBitmapHeight,
                                       OtMakeIntResource(kRiverBaseBitmapResourceId));
            }
        }

        state->layers[1] = OtAllocateAndInitRiverLayer(allocate_sprite_blitter);
        OtInitRiverSpriteLayerFromResource(module,
                                           kRiverPrimaryLayerResourceId,
                                           state->layers[1],
                                           &state->layer_resource_handles[0],
                                           0x6e,
                                           0x4a,
                                           0xbe,
                                           0x67,
                                           1,
                                           kRiverFordChoice);
        if (state->layers[1] != nullptr)
        {
            state->layers[1]->active_state = 1;
        }

        state->layers[0] = OtAllocateAndInitRiverLayer(allocate_sprite_blitter);
        OtInitRiverSpriteLayerFromResource(module,
                                           kRiverSecondaryLayerResourceId,
                                           state->layers[0],
                                           &state->layer_resource_handles[1],
                                           0x6e,
                                           0x4a,
                                           static_cast<short>(-0xe6),
                                           static_cast<short>(-0x72),
                                           1,
                                           kRiverFloatChoice);
        if (state->layers[0] != nullptr)
        {
            state->layers[0]->active_state = use_loss_layers ? 0 : 1;
        }

        unsigned short center_resource_id = kRiverFloatResourceId;
        if (state->normalized_crossing_choice == kRiverFordChoice)
        {
            center_resource_id = kRiverFordResourceId;
            state->secondary_sprite_columns = 3;
            state->primary_sprite_columns = 4;
        }
        else
        {
            state->secondary_sprite_columns = 2;
            state->primary_sprite_columns = 1;
            if (state->normalized_crossing_choice == kRiverFerryChoice)
            {
                center_resource_id = kRiverFerryResourceId;
            }
        }

        state->layers[2] = OtAllocateAndInitRiverLayer(allocate_sprite_blitter);
        OtInitRiverSpriteLayerFromResource(module,
                                           center_resource_id,
                                           state->layers[2],
                                           &state->layer_resource_handles[2],
                                           0x6d,
                                           0x45,
                                           0x88,
                                           0x47,
                                           static_cast<unsigned short>(state->primary_sprite_columns),
                                           0);
        if (state->layers[2] != nullptr)
        {
            state->layers[2]->active_state = 1;
        }

        if (use_loss_layers)
        {
            unsigned short loss_resource_id = kRiverLossFloatResourceId;
            if (crossing_mode == kRiverWaveCrashMode2 || crossing_mode == kRiverWaveCrashMode3)
            {
                state->secondary_sprite_columns = 3;
                loss_resource_id = kRiverLossFordResourceId;
            }
            else if (crossing_mode == kRiverWaveCrashMode7)
            {
                state->secondary_sprite_columns = 2;
                loss_resource_id = kRiverLossFerryResourceId;
            }
            else
            {
                state->secondary_sprite_columns = 1;
            }

            state->layers[3] = OtAllocateAndInitRiverLayer(allocate_sprite_blitter);
            OtInitRiverSpriteLayerFromResource(module,
                                               loss_resource_id,
                                               state->layers[3],
                                               &state->layer_resource_handles[3],
                                               0x6d,
                                               0x45,
                                               0x88,
                                               0x47,
                                               static_cast<unsigned short>(state->secondary_sprite_columns),
                                               0);

            state->layers[4] = OtAllocateAndInitRiverLayer(allocate_sprite_blitter);
            OtInitRiverSpriteLayerFromResource(module,
                                               kRiverCrashPiece1ResourceId,
                                               state->layers[4],
                                               &state->layer_resource_handles[4],
                                               0x35,
                                               0x18,
                                               0,
                                               0,
                                               1,
                                               0);

            state->layers[5] = OtAllocateAndInitRiverLayer(allocate_sprite_blitter);
            OtInitRiverSpriteLayerFromResource(module,
                                               kRiverCrashPiece2ResourceId,
                                               state->layers[5],
                                               &state->layer_resource_handles[5],
                                               0x25,
                                               0x13,
                                               0,
                                               0,
                                               1,
                                               0);

            state->layers[6] = OtAllocateAndInitRiverLayer(allocate_sprite_blitter);
            OtInitRiverSpriteLayerFromResource(module,
                                               kRiverCrashPiece3ResourceId,
                                               state->layers[6],
                                               &state->layer_resource_handles[6],
                                               0x20,
                                               0x1b,
                                               0,
                                               0,
                                               1,
                                               0);

            state->layers[7] = OtAllocateAndInitRiverLayer(allocate_sprite_blitter);
            OtInitRiverSpriteLayerFromResource(module,
                                               kRiverCrashPiece4ResourceId,
                                               state->layers[7],
                                               &state->layer_resource_handles[7],
                                               0x12,
                                               0x0e,
                                               0,
                                               0,
                                               1,
                                               0);
        }

        state->caption_window = CreateWindowExA(0,
                                                kStaticClassName,
                                                caption_text,
                                                kStaticCenteredChildStyle,
                                                0x3c,
                                                0xb3,
                                                299,
                                                0x15,
                                                owner_window,
                                                reinterpret_cast<HMENU>(static_cast<long long>(-1)),
                                                module,
                                                nullptr);

        if (sound_enabled != 0 && wave_audio_enabled != 0 && open_wave_audio_file != nullptr &&
            play_wave_audio != nullptr)
        {
            open_wave_audio_file(owner_window, kRiverCrossingWaveName);
            play_wave_audio();
        }

        return state;
    }

    // 00427f00
    //
    // Shows the river-crossing caption child window, blits the base bitmap at
    // dialog coordinate x=0x3b, y=1, then renders the current layered overlay.
    void OtShowRiverCrossingView(RiverCrossingState *state,
                                 HDC dc,
                                 HWND owner_window,
                                 RenderRiverCrossingBackdropFn render_backdrop)
    {
        if (state == nullptr || state->base_bitmap == nullptr)
        {
            return;
        }

        ShowWindow(state->caption_window, kShowWindowShow);
        OtBlitRawIndexedBitmap(state->base_bitmap, dc, 0x3b, 1);
        OtUpdateRiverCrossingOverlay(state, dc, owner_window, render_backdrop);
    }

    // 00427e80
    //
    // Advances the two moving wagon/river sprite layers and redraws the complete
    // river overlay stack.
    void OtUpdateRiverCrossingOverlay(RiverCrossingState *state,
                                      HDC dc,
                                      HWND owner_window,
                                      RenderRiverCrossingBackdropFn render_backdrop)
    {
        if (state == nullptr)
        {
            return;
        }

        if (state->layers[1] != nullptr)
        {
            state->layers[1]->requested_x = static_cast<short>(state->layers[1]->requested_x + 2);
            state->layers[1]->requested_y = static_cast<short>(state->layers[1]->requested_y + 1);
        }

        if (state->layers[0] != nullptr)
        {
            state->layers[0]->requested_x = static_cast<short>(state->layers[0]->requested_x + 2);
            state->layers[0]->requested_y = static_cast<short>(state->layers[0]->requested_y + 1);
        }

        if (render_backdrop != nullptr)
        {
            render_backdrop(state, dc, owner_window);
        }

        OtRenderRiverCrossingSpriteLayer(state, dc, 1);
        OtRenderRiverCrossingSpriteLayer(state, dc, 0);
        OtRenderRiverCrossingRemainingLayers(state, dc);
    }

    // 00428520
    //
    // Rebuilds one layer's dirty rectangle by extracting the background into the
    // scratch buffer, compositing every active river sprite, then blitting the
    // rebuilt indexed buffer back to the crossing view.
    void OtRenderRiverCrossingSpriteLayer(RiverCrossingState *state, HDC dc, int layer_index)
    {
        if (state == nullptr || state->base_bitmap == nullptr || state->scratch_pixels == nullptr)
        {
            return;
        }

        SpriteBlitter *target_layer = state->layers[layer_index];
        if (target_layer == nullptr)
        {
            return;
        }

        OtExtractSpriteRegionToBuffer(target_layer, state->base_bitmap, state->scratch_pixels);
        for (int index = 0; index < 8; ++index)
        {
            SpriteBlitter *layer = state->layers[index];
            if (layer != nullptr && layer->active_state != 0)
            {
                OtCompositeSpriteIntoBuffer(layer, target_layer, state->scratch_pixels, state->base_bitmap);
            }
        }

        OtBlitSpriteBuffer(target_layer, dc, state->base_bitmap, state->scratch_pixels);
    }

    // 00428d70
    //
    // Loads one river sprite-layer RCDATA block and initializes the shared
    // SpriteBlitter fields used by the compositing primitive.
    bool OtInitRiverSpriteLayerFromResource(HMODULE module,
                                            unsigned short resource_id,
                                            SpriteBlitter *layer,
                                            HGLOBAL *out_resource_handle,
                                            unsigned short width,
                                            unsigned short height,
                                            short x,
                                            short y,
                                            unsigned short columns_per_row,
                                            short mode_or_variant)
    {
        if (layer == nullptr || out_resource_handle == nullptr)
        {
            return false;
        }

        HRSRC resource_info =
            FindResourceA(module, OtMakeIntResource(resource_id), OtMakeIntResource(0x000a));
        HGLOBAL resource_handle = LoadResource(module, resource_info);
        *out_resource_handle = resource_handle;
        layer->source_resource_handle = resource_handle;
        if (resource_handle == nullptr)
        {
            return false;
        }

        layer->source_pixels = static_cast<unsigned char *>(LockResource(resource_handle));
        layer->previous_y = 0;
        layer->source_height = height;
        layer->source_frame = 0;
        layer->source_width = width;
        layer->mode_or_variant = mode_or_variant;
        layer->source_columns_per_row = columns_per_row;
        layer->requested_x = x;
        layer->unused_flags = 1;
        layer->transparent_index = kRiverSpriteTransparentIndex;
        layer->requested_y = y;
        layer->active_state = 0;
        layer->horizontal_flip = 0;
        OtResetSpriteBlitterBitmapInfo(layer);
        return true;
    }

    // 00428e80
    //
    // Draws the remaining river-crossing sprite layers after the two primary moving
    // layers have been rendered.
    void OtRenderRiverCrossingRemainingLayers(RiverCrossingState *state, HDC dc)
    {
        for (int layer_index = 2; layer_index < 8; ++layer_index)
        {
            OtRenderRiverCrossingSpriteLayer(state, dc, layer_index);
        }
    }

    // 00428ed0
    //
    // Stops active sndPlaySound playback and, when the MCI wave backend is enabled,
    // stops the current wave device too.
    void OtStopSfxAndWaveAudioForRiverCrossing(int sound_enabled,
                                               int wave_audio_enabled,
                                               StopWaveAudioFn stop_wave_audio)
    {
        if (sound_enabled != 0)
        {
            sndPlaySoundA(nullptr, 0);
            if (wave_audio_enabled != 0 && stop_wave_audio != nullptr)
            {
                stop_wave_audio();
            }
        }
    }

} // namespace otwin::reconstructed::river
