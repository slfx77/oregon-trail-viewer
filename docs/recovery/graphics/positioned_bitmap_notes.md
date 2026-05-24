// Reconstructed OTWIN32 positioned-bitmap and descriptor helpers.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_decompile.c
// - tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_neighborhood.txt
//
// Status:
// - Real semantic C++ reconstruction for the shared descriptor-backed bitmap
//   loader used by dialogs, overlays, and trail-map displays.
// - The original object uses 32-bit handles/pointers; the semantic structs in
//   `indexed_bitmap_primitives.h` keep native pointer types for readability.

#include "indexed_bitmap_primitives.h"

namespace otwin::reconstructed::graphics {

bool OtLoadPositionedBitmapDescriptor(PositionedBitmap* bitmap, HMODULE module, unsigned short descriptor_id);

// 0040b690
//
// Loads a four-short rectangle from custom resource type 0x7da. The resource
// stores x, y, width, height; the in-memory object stores left, top, right,
// bottom.
bool OtLoadRectFromResource(ResourceRect* out_rect, HMODULE module, LPCSTR resource_id)
{
    if (out_rect == nullptr || resource_id == nullptr) {
        return false;
    }

    HRSRC resource_info =
        FindResourceA(module, resource_id, OtMakeIntResource(kResourceTypeRectangleBounds));
    HGLOBAL resource_handle = LoadResource(module, resource_info);
    if (resource_handle == nullptr) {
        return false;
    }

    const auto* resource_words = static_cast<const short*>(LockResource(resource_handle));
    if (resource_words == nullptr) {
        FreeResource(resource_handle);
        return false;
    }

    out_rect->left = resource_words[0];
    out_rect->top = resource_words[1];
    out_rect->right = resource_words[0] + resource_words[2];
    out_rect->bottom = resource_words[1] + resource_words[3];
    FreeResource(resource_handle);
    return true;
}

// 0040b720
//
// Clears the owned bitmap/resource pointers. The original only zeroes the first
// four fields, leaving the geometry cached by the descriptor untouched.
PositionedBitmap* OtInitPositionedBitmap(PositionedBitmap* bitmap)
{
    if (bitmap == nullptr) {
        return nullptr;
    }

    bitmap->bitmap_info_handle = nullptr;
    bitmap->indexed_pixels_handle = nullptr;
    bitmap->bitmap_info = nullptr;
    bitmap->indexed_pixels = nullptr;
    return bitmap;
}

// 0040b730
//
// Convenience constructor used throughout dialog setup code: clear the object,
// then load a type-0x7d2 positioned-bitmap descriptor.
PositionedBitmap* OtInitAndLoadPositionedBitmap(PositionedBitmap* bitmap,
                                                HMODULE module,
                                                unsigned short descriptor_id)
{
    OtInitPositionedBitmap(bitmap);
    OtLoadPositionedBitmapDescriptor(bitmap, module, descriptor_id);
    return bitmap;
}

// 0040b760
//
// Releases the two owned allocations: the DIB_PAL_COLORS BITMAPINFO block and
// the copied indexed-pixel payload.
void OtFreePositionedBitmap(PositionedBitmap* bitmap)
{
    if (bitmap == nullptr) {
        return;
    }

    OtReleaseGlobalMemory(&bitmap->bitmap_info_handle);
    OtReleaseGlobalMemory(&bitmap->indexed_pixels_handle);
    bitmap->bitmap_info = nullptr;
    bitmap->indexed_pixels = nullptr;
}

// 0040b7b0
//
// Draws a positioned bitmap with StretchDIBits. If the requested source X
// offset plus the destination width crosses the source bitmap width, the draw
// wraps and is emitted as two blits.
bool OtBlitWrappedPositionedBitmap(const PositionedBitmap* bitmap, HDC dc, int source_x, int source_y)
{
    if (bitmap == nullptr || bitmap->indexed_pixels == nullptr || bitmap->bitmap_info == nullptr) {
        return false;
    }

    int draw_x = bitmap->x;
    int draw_y = bitmap->y;
    int draw_width = bitmap->width;
    const int draw_height = bitmap->height;
    const int source_width_remaining = bitmap->bitmap_info->bmiHeader.biWidth - source_x;

    if (source_width_remaining < draw_width) {
        const int wrapped_width = draw_width - source_width_remaining;

        StretchDIBits(dc,
                      draw_x,
                      draw_y,
                      source_width_remaining,
                      draw_height,
                      source_x,
                      source_y,
                      source_width_remaining,
                      draw_height,
                      bitmap->indexed_pixels,
                      bitmap->bitmap_info,
                      kDibPalColors,
                      kRasterOpSrcCopy);

        draw_x += source_width_remaining;
        draw_width = wrapped_width;
        source_x = 0;
    }

    StretchDIBits(dc,
                  draw_x,
                  draw_y,
                  draw_width,
                  draw_height,
                  source_x,
                  source_y,
                  draw_width,
                  draw_height,
                  bitmap->indexed_pixels,
                  bitmap->bitmap_info,
                  kDibPalColors,
                  kRasterOpSrcCopy);
    return true;
}

// 0040b870
//
// Loads an RT_RCDATA indexed-pixel payload, copies it into owned memory, and
// rebuilds the 8-bit DIB_PAL_COLORS BITMAPINFO used by StretchDIBits.
//
// Important rendering detail:
// - The allocation is 0x228 bytes, not 0x428, because the color table stores
//   256 WORD palette indexes rather than 256 RGBQUAD values.
// - The descriptor geometry can be refreshed independently of the pixel reload,
//   which is why some callers pass zero width/height to preserve the current
//   rectangle while changing only the image payload.
bool OtLoadIndexedBitmapFromResource(PositionedBitmap* bitmap,
                                     HMODULE module,
                                     unsigned short bitmap_resource_id,
                                     short x,
                                     short y,
                                     unsigned short width,
                                     unsigned short height)
{
    if (bitmap == nullptr) {
        return false;
    }

    if (width != 0 && height != 0) {
        bitmap->x = x;
        bitmap->y = y;
        bitmap->width = width;
        bitmap->height = height;
        bitmap->x_mirror = x;
        bitmap->y_mirror = y;
        bitmap->right = x + width;
        bitmap->bottom = y + height;
    }

    OtReleaseGlobalMemory(&bitmap->bitmap_info_handle);
    OtReleaseGlobalMemory(&bitmap->indexed_pixels_handle);
    bitmap->bitmap_info = nullptr;
    bitmap->indexed_pixels = nullptr;

    bitmap->bitmap_info_handle = GlobalAlloc(0, kPaletteBitmapInfoBytes);
    if (bitmap->bitmap_info_handle == nullptr) {
        return false;
    }

    bitmap->bitmap_info = static_cast<IndexedBitmapInfo256*>(GlobalLock(bitmap->bitmap_info_handle));
    if (bitmap->bitmap_info == nullptr) {
        GlobalFree(bitmap->bitmap_info_handle);
        bitmap->bitmap_info_handle = nullptr;
        return false;
    }

    OtInitializeIndexedBitmapInfo(bitmap->bitmap_info, bitmap->width, bitmap->height);

    if (bitmap_resource_id == 0) {
        return false;
    }

    HRSRC resource_info =
        FindResourceA(module, OtMakeIntResource(bitmap_resource_id), OtMakeIntResource(kResourceTypeRawIndexedPixels));
    return OtCopyResourceBytesToOwnedBuffer(
        module, resource_info, &bitmap->indexed_pixels_handle, &bitmap->indexed_pixels);
}

// 0040ba40
//
// Loads a custom type-0x7d2 descriptor:
//
//   int16_t x;
//   int16_t y;
//   int16_t width;
//   int16_t height;
//   int16_t bitmap_resource_id;
//
// When the final field is positive, the referenced RT_RCDATA image is loaded
// immediately through OtLoadIndexedBitmapFromResource.
bool OtLoadPositionedBitmapDescriptor(PositionedBitmap* bitmap, HMODULE module, unsigned short descriptor_id)
{
    if (bitmap == nullptr || descriptor_id == 0) {
        return false;
    }

    HRSRC resource_info = FindResourceA(
        module, OtMakeIntResource(descriptor_id), OtMakeIntResource(kResourceTypePositionedBitmapDescriptor));
    HGLOBAL resource_handle = LoadResource(module, resource_info);
    if (resource_handle == nullptr) {
        return false;
    }

    const auto* descriptor_words = static_cast<const short*>(LockResource(resource_handle));
    if (descriptor_words == nullptr) {
        FreeResource(resource_handle);
        return false;
    }

    bitmap->x = descriptor_words[0];
    bitmap->y = descriptor_words[1];
    bitmap->width = static_cast<unsigned short>(descriptor_words[2]);
    bitmap->height = static_cast<unsigned short>(descriptor_words[3]);
    bitmap->x_mirror = descriptor_words[0];
    bitmap->y_mirror = descriptor_words[1];
    bitmap->right = descriptor_words[0] + descriptor_words[2];
    bitmap->bottom = descriptor_words[1] + descriptor_words[3];

    if (descriptor_words[4] > 0) {
        OtLoadIndexedBitmapFromResource(bitmap,
                                        module,
                                        static_cast<unsigned short>(descriptor_words[4]),
                                        descriptor_words[0],
                                        descriptor_words[1],
                                        static_cast<unsigned short>(descriptor_words[2]),
                                        static_cast<unsigned short>(descriptor_words[3]));
    }

    FreeResource(resource_handle);
    return true;
}

}  // namespace otwin::reconstructed::graphics
