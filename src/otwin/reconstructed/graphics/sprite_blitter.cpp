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

namespace otwin::reconstructed::graphics {

// SpriteBlitter fields observed so far:
// - +0x08: source sprite pixels
// - +0x0c: source frame/column index
// - +0x0e: source frame/columns-per-row value used in source stride
// - +0x10: transparent palette index
// - +0x12: HGLOBAL bitmap_info_handle
// - +0x16: BITMAPINFO* bitmap_info
// - +0x1a: horizontal flip flag
// - +0x20/+0x22: clipped destination x/y
// - +0x24/+0x26: clipped destination width/height
// - +0x28/+0x2a: requested destination x/y
// - +0x2c/+0x2e: source sprite width/height
// - +0x30/+0x32: previous/requested x/y mirrors used during clipping

using Win32GlobalHandle = unsigned long;

#pragma pack(push, 1)
struct SpriteBlitter {
    char reserved_00[0x12];
    Win32GlobalHandle bitmap_info_handle; // +0x12
};
#pragma pack(pop)

using GlobalUnlockFn = void (*)(Win32GlobalHandle handle);
using GlobalFreeFn = void (*)(Win32GlobalHandle handle);

// 00410660
//
// Clears the sprite descriptor and allocates the 0x228-byte DIB_PAL_COLORS
// BITMAPINFO block used when a composed sprite buffer is blitted.
void OtInitSpriteBlitter(/* SpriteBlitter* sprite */)
{
    // memset(selected short fields, 0);
    // sprite->bitmap_info_handle = GlobalAlloc(GMEM_FIXED, 0x228);
    // sprite->bitmap_info = static_cast<BITMAPINFO*>(GlobalLock(sprite->bitmap_info_handle));
}

// 004106c0
//
// Frees the BITMAPINFO allocation. Source sprite pixels are owned by the
// caller's resource/state block, not by this descriptor.
void OtFreeSpriteBlitter(SpriteBlitter* sprite, GlobalUnlockFn unlock_global, GlobalFreeFn free_global)
{
    if (sprite->bitmap_info_handle != 0) {
        unlock_global(sprite->bitmap_info_handle);
        free_global(sprite->bitmap_info_handle);
        sprite->bitmap_info_handle = 0;
    }
}

// 004106e0
//
// Blits an already prepared sprite buffer at the clipped destination rectangle.
// The caller passes a raw destination/scratch buffer; this helper only validates
// bounds, rebuilds width/height in BITMAPINFO, and calls StretchDIBits.
void OtBlitSpriteBuffer(
    /* SpriteBlitter* sprite, HDC dc, const RawIndexedBitmap* base_bitmap, const void* sprite_buffer */)
{
    // if (sprite_buffer == nullptr || sprite->bitmap_info == nullptr) return;
    // if (!clipped_rect_intersects(base_bitmap, sprite->clip_x, sprite->clip_y,
    //                              sprite->clip_width, sprite->clip_height)) return;
    //
    // sprite->previous_x = sprite->requested_x;
    // sprite->previous_y = sprite->requested_y;
    // sprite->bitmap_info->bmiHeader.biWidth = sprite->clip_width;
    // sprite->bitmap_info->bmiHeader.biHeight = sprite->clip_height;
    // sprite->bitmap_info->bmiHeader.biSizeImage = sprite->clip_width * sprite->clip_height;
    //
    // StretchDIBits(dc, base_bitmap->last_x + sprite->clip_x,
    //               base_bitmap->last_y + sprite->clip_y,
    //               sprite->clip_width, sprite->clip_height,
    //               0, 0, sprite->clip_width, sprite->clip_height,
    //               sprite_buffer, sprite->bitmap_info,
    //               DIB_PAL_COLORS, SRCCOPY);
}

// 004107b0
//
// Reinitializes the sprite BITMAPINFO for the currently selected source sprite
// dimensions and fills the DIB_PAL_COLORS table with palette indexes 0..255.
void OtResetSpriteBlitterBitmapInfo(/* SpriteBlitter* sprite */)
{
    // if (sprite->bitmap_info == nullptr) return;
    // sprite->previous_x = sprite->requested_x;
    // sprite->previous_y = sprite->requested_y;
    // sprite->bitmap_info->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    // sprite->bitmap_info->bmiHeader.biWidth = sprite->source_width;
    // sprite->bitmap_info->bmiHeader.biHeight = sprite->source_height;
    // sprite->bitmap_info->bmiHeader.biPlanes = 1;
    // sprite->bitmap_info->bmiHeader.biBitCount = 8;
    // fill_pal_color_indexes(sprite->bitmap_info, 0, 256);
}

// 00410840
//
// Copies the clipped background region that sits underneath the sprite into a
// temporary buffer. Both source and destination rows are padded to four-byte
// boundaries, and the source bitmap is treated as a bottom-up DIB.
void OtExtractSpriteRegionToBuffer(
    /* SpriteBlitter* sprite, const RawIndexedBitmap* source, uint8_t* scratch_buffer */)
{
    // if (scratch_buffer == nullptr) return;
    //
    // Compute the clipped destination x/y/width/height from requested and
    // previous sprite coordinates.
    // Reject empty or fully offscreen rectangles.
    // source_stride = align4(source->width);
    // scratch_stride = align4(sprite->clip_width);
    //
    // Copy clip_height rows from source->indexed_pixels into scratch_buffer,
    // preserving bottom-up row order.
}

// 00410a30
//
// Composites a sprite over a destination buffer with clipping. Pixels equal to
// the transparent palette index at +0x10 are skipped. When the flip flag at
// +0x1a is set, source pixels are consumed right-to-left.
void OtCompositeSpriteIntoBuffer(
    /* SpriteBlitter* sprite,
       const SpriteBlitter* destination_region,
       uint8_t* destination_buffer,
       const RawIndexedBitmap* base_bitmap */)
{
    // if (sprite->source_pixels == nullptr || destination_buffer == nullptr) return;
    // if (!rectangles_overlap(sprite source rect, destination_region clip rect)) return;
    //
    // source_stride = align4(sprite->source_width * sprite->source_columns_per_row);
    // destination_stride = align4(destination_region->clip_width);
    //
    // Walk the overlapping rows bottom-up. For each source byte:
    //   if (pixel != sprite->transparent_index) {
    //       *destination_pixel = pixel;
    //   }
    //
    // If sprite->horizontal_flip is set, decrement the source pointer within
    // each row instead of incrementing it.
}

// 00410cf0
//
// Samples one palette-index byte from a sprite sheet at local coordinates.
// Returns -1 if source pixels are absent or if x/y are outside the selected
// source sprite dimensions.
short OtSampleSpriteBufferPixel(/* const SpriteBlitter* sprite, int16_t x, int16_t y */)
{
    // if (sprite->source_pixels == nullptr) return -1;
    // if (x < 0 || x >= sprite->source_width) return -1;
    // if (y < 0 || y >= sprite->source_height) return -1;
    //
    // source_stride = align4(sprite->source_width * sprite->source_columns_per_row);
    // index = sprite->source_frame * sprite->source_width + source_stride * y + x - 1;
    // return static_cast<int8_t>(sprite->source_pixels[index]);
    return -1;
}

}  // namespace otwin::reconstructed::graphics
