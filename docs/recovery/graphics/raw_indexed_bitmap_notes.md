// Reconstructed OTWIN32 raw indexed-bitmap helpers.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_decompile.c
// - tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_neighborhood.txt
//
// Status:
// - Real semantic C++ reconstruction for the plain indexed-bitmap container
//   used by hunt backdrops, rafting, the river crossing base image, and the
//   About-screen art.

#include "indexed_bitmap_primitives.h"

namespace otwin::reconstructed::graphics {

// 0040b710
//
// Clears the four handle/pointer fields at the start of a raw indexed bitmap
// object. The original leaves width, height, and last draw coordinates alone.
RawIndexedBitmap* OtInitRawIndexedBitmap(RawIndexedBitmap* bitmap)
{
    if (bitmap == nullptr) {
        return nullptr;
    }

    bitmap->indexed_pixels_handle = nullptr;
    bitmap->indexed_pixels = nullptr;
    bitmap->bitmap_info_handle = nullptr;
    bitmap->bitmap_info = nullptr;
    return bitmap;
}

// 00410490
//
// Initializes a raw indexed bitmap object and optionally copies an RT_RCDATA
// pixel payload into owned memory. Width and height are caller-supplied; the
// payload itself is raw indexed pixels with no embedded header.
//
// Byte-recovery status: see
// docs/recovery/graphics/load_raw_indexed_bitmap_00410490_2026_06_02_notes.md
// for the 2026-06-02 VC4 scheduling probe and mask-only asm reference.
RawIndexedBitmap* OtLoadRawIndexedBitmap(RawIndexedBitmap* bitmap,
                                         HMODULE module,
                                         int width,
                                         int height,
                                         LPCSTR bitmap_resource_id)
{
    if (bitmap == nullptr) {
        return nullptr;
    }

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = nullptr;
    bitmap->bitmap_info = nullptr;
    bitmap->indexed_pixels_handle = nullptr;
    bitmap->indexed_pixels = nullptr;

    bitmap->bitmap_info_handle = GlobalAlloc(0, kPaletteBitmapInfoBytes);
    if (bitmap->bitmap_info_handle != nullptr) {
        bitmap->bitmap_info = static_cast<IndexedBitmapInfo256*>(GlobalLock(bitmap->bitmap_info_handle));
    }

    if (bitmap_resource_id != nullptr) {
        HRSRC resource_info =
            FindResourceA(module, bitmap_resource_id, OtMakeIntResource(kResourceTypeRawIndexedPixels));
        OtCopyResourceBytesToOwnedBuffer(
            module, resource_info, &bitmap->indexed_pixels_handle, &bitmap->indexed_pixels);
    }

    return bitmap;
}

// 00410550
//
// Releases both allocations owned by a raw indexed bitmap.
void OtFreeRawIndexedBitmap(RawIndexedBitmap* bitmap)
{
    if (bitmap == nullptr) {
        return;
    }

    OtReleaseGlobalMemory(&bitmap->bitmap_info_handle);
    OtReleaseGlobalMemory(&bitmap->indexed_pixels_handle);
    bitmap->bitmap_info = nullptr;
    bitmap->indexed_pixels = nullptr;
}

// 004105a0
//
// Rebuilds the DIB_PAL_COLORS BITMAPINFO for the full image and blits the
// indexed pixels with StretchDIBits.
void OtBlitRawIndexedBitmap(RawIndexedBitmap* bitmap, HDC dc, int x, int y)
{
    if (bitmap == nullptr || bitmap->indexed_pixels == nullptr || bitmap->bitmap_info == nullptr) {
        return;
    }

    OtInitializeIndexedBitmapInfo(bitmap->bitmap_info, bitmap->width, bitmap->height);

    StretchDIBits(dc,
                  x,
                  y,
                  bitmap->width,
                  bitmap->height,
                  0,
                  0,
                  bitmap->width,
                  bitmap->height,
                  bitmap->indexed_pixels,
                  bitmap->bitmap_info,
                  kDibPalColors,
                  kRasterOpSrcCopy);

    bitmap->last_x = x;
    bitmap->last_y = y;
}

}  // namespace otwin::reconstructed::graphics
