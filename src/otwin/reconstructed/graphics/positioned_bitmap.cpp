// Reconstructed OTWIN32 positioned-bitmap and descriptor helpers.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_decompile.c
// - tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_neighborhood.txt
//
// Status:
// - Compilable semantic reconstruction. Win32 allocation/resource calls are
//   still abstracted until this is moved into the byte-match candidate build.
// - Field names are descriptive placeholders until the original object layout
//   and calling conventions are fully recovered.

namespace otwin::reconstructed::graphics {

// PositionedBitmap layout observed so far:
// - +0x00: HGLOBAL bitmap_info_handle
// - +0x04: HGLOBAL indexed_pixels_handle
// - +0x08: BITMAPINFO* bitmap_info
// - +0x0c: uint8_t* indexed_pixels
// - +0x10/+0x12: int16_t x/y
// - +0x14/+0x16: uint16_t width/height
// - +0x18/+0x1c: int32_t x/y mirror fields
// - +0x20/+0x24: int32_t right/bottom

using Win32Address = unsigned long;
using Win32ModuleHandle = unsigned long;

struct PositionedBitmap {
    Win32Address bitmap_info_handle;    // +0x00
    Win32Address indexed_pixels_handle; // +0x04
    Win32Address bitmap_info;           // +0x08
    Win32Address indexed_pixels;        // +0x0c
};

using LoadPositionedBitmapDescriptorFn =
    bool (*)(PositionedBitmap* bitmap, Win32ModuleHandle module, unsigned short descriptor_id);

// 0040b690
//
// Loads a four-short rectangle from custom resource type 0x7da.
// The resource stores x, y, width, height; the in-memory object stores
// left, top, right, bottom.
bool OtLoadRectFromResource(/* Rect* out_rect, HMODULE module, LPCSTR resource_id */)
{
    // if (resource_id == nullptr) return false;
    //
    // HRSRC info = FindResourceA(module, resource_id, MAKEINTRESOURCEA(0x7da));
    // HGLOBAL handle = LoadResource(module, info);
    // if (handle == nullptr) return false;
    //
    // const int16_t* words = static_cast<const int16_t*>(LockResource(handle));
    // out_rect->left = words[0];
    // out_rect->top = words[1];
    // out_rect->right = words[0] + words[2];
    // out_rect->bottom = words[1] + words[3];
    // FreeResource(handle);
    // return true;
    return false;
}

// 0040b720
//
// Clears the resource handles and locked pointers for a positioned bitmap.
PositionedBitmap* OtInitPositionedBitmap(PositionedBitmap* bitmap)
{
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->indexed_pixels = 0;
    bitmap->bitmap_info = 0;
    return bitmap;
}

// 0040b730
//
// Convenience constructor used throughout dialog setup code: clear the object,
// then load a type-0x7d2 positioned-bitmap descriptor.
PositionedBitmap* OtInitAndLoadPositionedBitmap(PositionedBitmap* bitmap,
                                                Win32ModuleHandle module,
                                                unsigned short descriptor_id,
                                                LoadPositionedBitmapDescriptorFn load_descriptor)
{
    OtInitPositionedBitmap(bitmap);
    load_descriptor(bitmap, module, descriptor_id);
    return bitmap;
}

// 0040b760
//
// Frees the two owned GlobalAlloc blocks used by a positioned bitmap: the
// DIB/PAL_COLORS BITMAPINFO allocation and the copied indexed pixels.
void OtFreePositionedBitmap(/* PositionedBitmap* bitmap */)
{
    // if (bitmap->bitmap_info_handle != nullptr) {
    //     GlobalUnlock(bitmap->bitmap_info_handle);
    //     GlobalFree(bitmap->bitmap_info_handle);
    // }
    // if (bitmap->indexed_pixels_handle != nullptr) {
    //     GlobalUnlock(bitmap->indexed_pixels_handle);
    //     GlobalFree(bitmap->indexed_pixels_handle);
    // }
}

// 0040b7b0
//
// Draws a positioned bitmap with StretchDIBits. If the requested source X
// offset plus the destination width crosses the source bitmap width, the draw
// is split into two blits so the visual span wraps back to source X 0.
bool OtBlitWrappedPositionedBitmap(/* PositionedBitmap* bitmap, HDC dc, int source_x, int source_y */)
{
    // if (bitmap->indexed_pixels == nullptr) return false;
    //
    // int first_width = bitmap->width;
    // int remaining_source_width = bitmap->bitmap_info->bmiHeader.biWidth - source_x;
    // if (remaining_source_width < bitmap->width) {
    //     first_width = remaining_source_width;
    //     StretchDIBits(dc, bitmap->x, bitmap->y, first_width, bitmap->height,
    //                   source_x, source_y, first_width, bitmap->height,
    //                   bitmap->indexed_pixels, bitmap->bitmap_info,
    //                   DIB_PAL_COLORS, SRCCOPY);
    //
    //     StretchDIBits(dc, bitmap->x + first_width, bitmap->y,
    //                   bitmap->width - first_width, bitmap->height,
    //                   0, source_y, bitmap->width - first_width, bitmap->height,
    //                   bitmap->indexed_pixels, bitmap->bitmap_info,
    //                   DIB_PAL_COLORS, SRCCOPY);
    //     return true;
    // }
    //
    // StretchDIBits(dc, bitmap->x, bitmap->y, bitmap->width, bitmap->height,
    //               source_x, source_y, bitmap->width, bitmap->height,
    //               bitmap->indexed_pixels, bitmap->bitmap_info,
    //               DIB_PAL_COLORS, SRCCOPY);
    // return true;
    return false;
}

// 0040b870
//
// Loads an RT_RCDATA indexed-pixel payload, copies it into owned memory, and
// builds the 8-bit BITMAPINFO used for palette-index blits.
//
// Important rendering detail:
// - GlobalAlloc size is 0x228, not 0x428, because the BITMAPINFO color table is
//   256 WORD palette indexes for DIB_PAL_COLORS, not 256 RGBQUAD entries.
// - The palette-index table is initialized as 0..255.
bool OtLoadIndexedBitmapFromResource(
    /* PositionedBitmap* bitmap,
       HMODULE module,
       uint16_t bitmap_resource_id,
       int16_t x,
       int16_t y,
       uint16_t width,
       uint16_t height */)
{
    // If width/height are provided, mirror the descriptor geometry into the
    // positioned-bitmap fields before replacing any existing allocations.
    //
    // Free previous BITMAPINFO and indexed-pixel handles.
    // bitmap->bitmap_info_handle = GlobalAlloc(GMEM_FIXED, 0x228);
    // bitmap->bitmap_info = static_cast<BITMAPINFO*>(GlobalLock(bitmap->bitmap_info_handle));
    // bitmap->bitmap_info->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    // bitmap->bitmap_info->bmiHeader.biWidth = width;
    // bitmap->bitmap_info->bmiHeader.biHeight = height;
    // bitmap->bitmap_info->bmiHeader.biPlanes = 1;
    // bitmap->bitmap_info->bmiHeader.biBitCount = 8;
    // fill_pal_color_indexes(bitmap->bitmap_info, 0, 256);
    //
    // if (bitmap_resource_id == 0) return false;
    // HRSRC info = FindResourceA(module, MAKEINTRESOURCEA(bitmap_resource_id), RT_RCDATA);
    // HGLOBAL resource = LoadResource(module, info);
    // const void* source = LockResource(resource);
    // DWORD size = SizeofResource(module, info);
    //
    // bitmap->indexed_pixels_handle = GlobalAlloc(GMEM_FIXED, size);
    // bitmap->indexed_pixels = static_cast<uint8_t*>(GlobalLock(bitmap->indexed_pixels_handle));
    // memcpy(bitmap->indexed_pixels, source, size);
    // FreeResource(resource);
    // return true;
    return false;
}

// 0040ba40
//
// Loads a custom type-0x7d2 descriptor. The descriptor format is:
//
//   int16_t x;
//   int16_t y;
//   int16_t width;
//   int16_t height;
//   int16_t bitmap_resource_id;
//
// When bitmap_resource_id is positive, the referenced RT_RCDATA image is loaded
// immediately through OtLoadIndexedBitmapFromResource.
bool OtLoadPositionedBitmapDescriptor(
    /* PositionedBitmap* bitmap, HMODULE module, uint16_t descriptor_id */)
{
    // if (descriptor_id == 0) return false;
    // HRSRC info = FindResourceA(module, MAKEINTRESOURCEA(descriptor_id), MAKEINTRESOURCEA(0x7d2));
    // HGLOBAL handle = LoadResource(module, info);
    // if (handle == nullptr) return false;
    //
    // const int16_t* words = static_cast<const int16_t*>(LockResource(handle));
    // bitmap->x = words[0];
    // bitmap->y = words[1];
    // bitmap->width = words[2];
    // bitmap->height = words[3];
    // bitmap->right = words[0] + words[2];
    // bitmap->bottom = words[1] + words[3];
    //
    // if (words[4] > 0) {
    //     OtLoadIndexedBitmapFromResource(bitmap, module, words[4], words[0], words[1], words[2], words[3]);
    // }
    // FreeResource(handle);
    // return true;
    return false;
}

}  // namespace otwin::reconstructed::graphics
