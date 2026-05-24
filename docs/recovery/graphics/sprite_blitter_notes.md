// Reconstructed OTWIN32 sprite blitter and compositing helpers.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_decompile.c
// - tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_neighborhood.txt
//
// Status:
// - Compilable semantic reconstruction for helpers whose behavior is fully
//   recovered; larger compositing routines still carry source notes.
// - The same blitter primitive is used by hunt targets, About-screen animation,
//   rafting obstacles, and river-crossing overlays.

#include "sprite_blitter_primitives.h"

namespace otwin::reconstructed::graphics {

namespace {

unsigned int OtAlignToDword(unsigned int value)
{
    const unsigned int remainder = value & 3u;
    return remainder == 0 ? value : (value - remainder) + 4u;
}

int OtMaxInt(int left, int right)
{
    return left > right ? left : right;
}

int OtMinInt(int left, int right)
{
    return left < right ? left : right;
}

bool OtSpriteClipRectIntersectsBitmap(const SpriteBlitter* sprite, const RawIndexedBitmap* base_bitmap)
{
    if (sprite == nullptr || base_bitmap == nullptr) {
        return false;
    }

    if (sprite->clip_x >= base_bitmap->width || sprite->clip_y >= base_bitmap->height) {
        return false;
    }

    if (sprite->clip_x + sprite->clip_width - 1 < 0) {
        return false;
    }

    if (sprite->clip_y + sprite->clip_height - 1 < 0) {
        return false;
    }

    return true;
}

}  // namespace

// 00410660
//
// Clears the sprite descriptor and allocates the 0x228-byte DIB_PAL_COLORS
// BITMAPINFO block used when a composed sprite buffer is blitted.
SpriteBlitter* OtInitSpriteBlitter(SpriteBlitter* sprite)
{
    if (sprite == nullptr) {
        return nullptr;
    }

    sprite->source_resource_handle = nullptr;
    sprite->unused_flags = 0;
    sprite->source_pixels = nullptr;
    sprite->source_frame = 0;
    sprite->source_columns_per_row = 0;
    sprite->transparent_index = 0;
    sprite->reserved_11 = 0;
    sprite->bitmap_info_handle = GlobalAlloc(0, kPaletteBitmapInfoBytes);
    sprite->bitmap_info = static_cast<IndexedBitmapInfo256*>(GlobalLock(sprite->bitmap_info_handle));
    sprite->horizontal_flip = 0;
    sprite->mode_or_variant = 0;
    sprite->active_state = 0;
    sprite->clip_x = 0;
    sprite->clip_y = 0;
    sprite->clip_width = 0;
    sprite->clip_height = 0;
    sprite->requested_x = 0;
    sprite->requested_y = 0;
    sprite->source_width = 0;
    sprite->source_height = 0;
    sprite->previous_x = 0;
    sprite->previous_y = 0;
    return sprite;
}

// 004106c0
//
// Frees the BITMAPINFO allocation. Source sprite pixels are owned by the
// caller's resource/state block, not by this descriptor.
void OtFreeSpriteBlitter(SpriteBlitter* sprite)
{
    if (sprite == nullptr) {
        return;
    }

    OtReleaseGlobalMemory(&sprite->bitmap_info_handle);
    sprite->bitmap_info = nullptr;
}

// 004106e0
//
// Blits an already prepared sprite buffer at the clipped destination rectangle.
// The caller passes a raw destination/scratch buffer; this helper only validates
// bounds, rebuilds width/height in BITMAPINFO, and calls StretchDIBits.
void OtBlitSpriteBuffer(SpriteBlitter* sprite,
                        HDC dc,
                        const RawIndexedBitmap* base_bitmap,
                        const void* sprite_buffer)
{
    if (sprite == nullptr || sprite_buffer == nullptr || sprite->bitmap_info == nullptr) {
        return;
    }

    if (!OtSpriteClipRectIntersectsBitmap(sprite, base_bitmap)) {
        return;
    }

    sprite->previous_x = sprite->requested_x;
    sprite->previous_y = sprite->requested_y;
    sprite->bitmap_info->bmiHeader.biWidth = sprite->clip_width;
    sprite->bitmap_info->bmiHeader.biHeight = sprite->clip_height;
    sprite->bitmap_info->bmiHeader.biSizeImage = sprite->clip_width * sprite->clip_height;

    StretchDIBits(dc,
                  base_bitmap->last_x + sprite->clip_x,
                  base_bitmap->last_y + sprite->clip_y,
                  sprite->clip_width,
                  sprite->clip_height,
                  0,
                  0,
                  sprite->clip_width,
                  sprite->clip_height,
                  sprite_buffer,
                  sprite->bitmap_info,
                  kDibPalColors,
                  kRasterOpSrcCopy);
}

// 004107b0
//
// Reinitializes the sprite BITMAPINFO for the currently selected source sprite
// dimensions and fills the DIB_PAL_COLORS table with palette indexes 0..255.
void OtResetSpriteBlitterBitmapInfo(SpriteBlitter* sprite)
{
    if (sprite == nullptr || sprite->bitmap_info == nullptr) {
        return;
    }

    sprite->previous_x = sprite->requested_x;
    sprite->previous_y = sprite->requested_y;
    OtInitializeIndexedBitmapInfo(sprite->bitmap_info, sprite->source_width, sprite->source_height);
}

// 00410840
//
// Copies the clipped background region that sits underneath the sprite into a
// temporary buffer. Both source and destination rows are padded to four-byte
// boundaries, and the source bitmap is treated as a bottom-up DIB.
void OtExtractSpriteRegionToBuffer(SpriteBlitter* sprite,
                                   const RawIndexedBitmap* source,
                                   unsigned char* scratch_buffer)
{
    if (sprite == nullptr || source == nullptr || scratch_buffer == nullptr) {
        return;
    }

    const unsigned int source_stride = OtAlignToDword(static_cast<unsigned int>(source->width));

    sprite->clip_x = sprite->requested_x;
    if (sprite->previous_x <= sprite->requested_x) {
        sprite->clip_x = sprite->previous_x;
    }

    sprite->clip_y = sprite->requested_y;
    if (sprite->previous_y <= sprite->requested_y) {
        sprite->clip_y = sprite->previous_y;
    }

    sprite->clip_width =
        static_cast<unsigned short>(sprite->source_width + OtMaxInt(sprite->previous_x - sprite->requested_x,
                                                                    sprite->requested_x - sprite->previous_x));
    sprite->clip_height =
        static_cast<unsigned short>(sprite->source_height + OtMaxInt(sprite->previous_y - sprite->requested_y,
                                                                     sprite->requested_y - sprite->previous_y));

    if (!OtSpriteClipRectIntersectsBitmap(sprite, source)) {
        sprite->clip_width = 0;
        sprite->clip_height = 0;
        return;
    }

    if (source->width <= sprite->clip_x + sprite->clip_width - 1) {
        sprite->clip_width = static_cast<unsigned short>(source->width - sprite->clip_x);
    }

    if (source->height <= sprite->clip_y + sprite->clip_height - 1) {
        sprite->clip_height = static_cast<unsigned short>(source->height - sprite->clip_y);
    }

    if (sprite->clip_x < 0) {
        sprite->clip_width = static_cast<unsigned short>(sprite->clip_width + sprite->clip_x);
        sprite->clip_x = 0;
    }

    if (sprite->clip_y < 0) {
        sprite->clip_height = static_cast<unsigned short>(sprite->clip_height + sprite->clip_y);
        sprite->clip_y = 0;
    }

    if (sprite->clip_width == 0 || sprite->clip_height == 0 || source->indexed_pixels == nullptr) {
        return;
    }

    const unsigned int scratch_stride = OtAlignToDword(sprite->clip_width);
    unsigned char* scratch_row = scratch_buffer;
    unsigned char* const scratch_last_row =
        scratch_buffer + (static_cast<unsigned int>(sprite->clip_height) - 1u) * scratch_stride;

    unsigned char* source_row = source->indexed_pixels +
                                (((source->height - sprite->clip_y) - sprite->clip_height) * source_stride) +
                                sprite->clip_x;

    while (scratch_row <= scratch_last_row) {
        for (unsigned int column = 0; column < sprite->clip_width; ++column) {
            scratch_row[column] = source_row[column];
        }

        source_row += source_stride;
        scratch_row += scratch_stride;
    }
}

// 00410a30
//
// Composites a sprite over a destination buffer with clipping. Pixels equal to
// the transparent palette index at +0x10 are skipped. When the flip flag at
// +0x1a is set, source pixels are consumed right-to-left.
void OtCompositeSpriteIntoBuffer(const SpriteBlitter* sprite,
                                 const SpriteBlitter* destination_region,
                                 unsigned char* destination_buffer,
                                 const RawIndexedBitmap* base_bitmap)
{
    if (sprite == nullptr || destination_region == nullptr || destination_buffer == nullptr ||
        base_bitmap == nullptr || sprite->source_pixels == nullptr) {
        return;
    }

    if (!OtSpriteClipRectIntersectsBitmap(destination_region, base_bitmap)) {
        return;
    }

    const int destination_left = destination_region->clip_x;
    const int destination_top = destination_region->clip_y;
    const int destination_right = destination_region->clip_x + destination_region->clip_width;
    const int destination_bottom = destination_region->clip_y + destination_region->clip_height;

    const int sprite_left = sprite->requested_x;
    const int sprite_top = sprite->requested_y;
    const int sprite_right = sprite->requested_x + sprite->source_width;
    const int sprite_bottom = sprite->requested_y + sprite->source_height;

    const int overlap_left = OtMaxInt(destination_left, sprite_left);
    const int overlap_top = OtMaxInt(destination_top, sprite_top);
    const int overlap_right = OtMinInt(destination_right, sprite_right);
    const int overlap_bottom = OtMinInt(destination_bottom, sprite_bottom);

    if (overlap_left >= overlap_right || overlap_top >= overlap_bottom) {
        return;
    }

    const unsigned int overlap_width = static_cast<unsigned int>(overlap_right - overlap_left);
    const unsigned int overlap_height = static_cast<unsigned int>(overlap_bottom - overlap_top);
    const unsigned int destination_stride = OtAlignToDword(destination_region->clip_width);
    const unsigned int source_stride =
        OtAlignToDword(static_cast<unsigned int>(sprite->source_width) * sprite->source_columns_per_row);
    const unsigned int frame_offset = static_cast<unsigned int>(sprite->source_frame) * sprite->source_width;

    for (unsigned int row = 0; row < overlap_height; ++row) {
        const int world_y = overlap_top + static_cast<int>(row);
        const unsigned int destination_local_y = static_cast<unsigned int>(world_y - destination_top);
        const unsigned int destination_row =
            static_cast<unsigned int>(destination_region->clip_height - 1) - destination_local_y;
        unsigned char* destination_row_pixels = destination_buffer + destination_row * destination_stride;

        const unsigned int sprite_local_y = static_cast<unsigned int>(world_y - sprite_top);
        const unsigned int source_row =
            static_cast<unsigned int>(sprite->source_height - 1) - sprite_local_y;
        const unsigned char* source_row_pixels =
            sprite->source_pixels + frame_offset + source_row * source_stride;

        const unsigned int destination_local_x = static_cast<unsigned int>(overlap_left - destination_left);
        const unsigned int source_local_x = static_cast<unsigned int>(overlap_left - sprite_left);

        for (unsigned int column = 0; column < overlap_width; ++column) {
            unsigned int source_column = source_local_x + column;
            if (sprite->horizontal_flip != 0) {
                source_column = source_local_x + overlap_width - 1u - column;
            }

            const unsigned char pixel = source_row_pixels[source_column];
            if (pixel != sprite->transparent_index) {
                destination_row_pixels[destination_local_x + column] = pixel;
            }
        }
    }
}

// 00410cf0
//
// Samples one palette-index byte from a sprite sheet at local coordinates.
// Returns -1 if source pixels are absent or if x/y are outside the selected
// source sprite dimensions.
short OtSampleSpriteBufferPixel(const SpriteBlitter* sprite, short x, short y)
{
    if (sprite == nullptr || sprite->source_pixels == nullptr) {
        return -1;
    }

    if (x < 0 || x >= sprite->source_width) {
        return -1;
    }

    if (y < 0 || y >= sprite->source_height) {
        return -1;
    }

    const unsigned int source_stride =
        OtAlignToDword(static_cast<unsigned int>(sprite->source_width) * sprite->source_columns_per_row);
    const unsigned int source_offset =
        sprite->source_frame * sprite->source_width + source_stride * y + static_cast<unsigned short>(x) - 1u;
    return static_cast<short>(static_cast<signed char>(sprite->source_pixels[source_offset]));
}

}  // namespace otwin::reconstructed::graphics
