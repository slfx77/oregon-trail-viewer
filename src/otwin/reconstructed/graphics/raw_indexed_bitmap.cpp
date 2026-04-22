// Reconstructed OTWIN32 raw indexed-bitmap helpers.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_decompile.c
// - tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_neighborhood.txt
//
// Status:
// - Source notes only. This file is not part of the build.

namespace otwin::reconstructed::graphics {

// RawIndexedBitmap layout observed so far:
// - +0x00: HGLOBAL indexed_pixels_handle
// - +0x04: uint8_t* indexed_pixels
// - +0x08: HGLOBAL bitmap_info_handle
// - +0x0c: BITMAPINFO* bitmap_info
// - +0x10: int32_t height
// - +0x14: int32_t width
// - +0x18/+0x1c: last drawn x/y

struct RawIndexedBitmapHandles {
    unsigned long indexed_pixels_handle;
    unsigned long indexed_pixels;
    unsigned long bitmap_info_handle;
    unsigned long bitmap_info;
};

// 0040b710
//
// Clears the four handle/pointer fields at the start of a raw indexed bitmap
// object. This is now byte-matched as real C++ in
// `matched/semantic_small_functions.cpp`.
RawIndexedBitmapHandles* OtInitRawIndexedBitmap(RawIndexedBitmapHandles* bitmap)
{
    bitmap->indexed_pixels_handle = 0;
    bitmap->indexed_pixels = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->bitmap_info = 0;
    return bitmap;
}

// 00410490
//
// Initializes a raw indexed bitmap object and optionally copies an RT_RCDATA
// pixel payload into owned memory. The caller supplies width/height separately;
// the payload itself is only copied, not parsed for dimensions.
void OtLoadRawIndexedBitmap(
    /* RawIndexedBitmap* bitmap,
       HMODULE module,
       int32_t width,
       int32_t height,
       LPCSTR bitmap_resource_id */)
{
    // bitmap->height = height;
    // bitmap->width = width;
    // bitmap->last_x = 0;
    // bitmap->last_y = 0;
    // bitmap->bitmap_info_handle = GlobalAlloc(GMEM_FIXED, 0x228);
    // bitmap->bitmap_info = static_cast<BITMAPINFO*>(GlobalLock(bitmap->bitmap_info_handle));
    //
    // if (bitmap_resource_id != nullptr) {
    //     HRSRC info = FindResourceA(module, bitmap_resource_id, RT_RCDATA);
    //     HGLOBAL resource = LoadResource(module, info);
    //     const void* source = LockResource(resource);
    //     DWORD size = SizeofResource(module, info);
    //
    //     bitmap->indexed_pixels_handle = GlobalAlloc(GMEM_FIXED, size);
    //     bitmap->indexed_pixels = static_cast<uint8_t*>(GlobalLock(bitmap->indexed_pixels_handle));
    //     memcpy(bitmap->indexed_pixels, source, size);
    //     FreeResource(resource);
    // }
}

// 00410550
//
// Releases both allocations owned by a raw indexed bitmap.
void OtFreeRawIndexedBitmap(/* RawIndexedBitmap* bitmap */)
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

// 004105a0
//
// Builds a DIB_PAL_COLORS BITMAPINFO for the full image and blits the copied
// indexed pixels with StretchDIBits. The 256-entry color table is made of WORD
// palette indexes, so the BITMAPINFO allocation is 0x228 bytes.
void OtBlitRawIndexedBitmap(/* RawIndexedBitmap* bitmap, HDC dc, int x, int y */)
{
    // if (bitmap->indexed_pixels == nullptr || bitmap->bitmap_info == nullptr) return;
    //
    // bitmap->bitmap_info->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    // bitmap->bitmap_info->bmiHeader.biWidth = bitmap->width;
    // bitmap->bitmap_info->bmiHeader.biHeight = bitmap->height;
    // bitmap->bitmap_info->bmiHeader.biPlanes = 1;
    // bitmap->bitmap_info->bmiHeader.biBitCount = 8;
    // bitmap->bitmap_info->bmiHeader.biCompression = BI_RGB;
    // bitmap->bitmap_info->bmiHeader.biSizeImage = 0;
    // fill_pal_color_indexes(bitmap->bitmap_info, 0, 256);
    //
    // StretchDIBits(dc, x, y, bitmap->width, bitmap->height,
    //               0, 0, bitmap->width, bitmap->height,
    //               bitmap->indexed_pixels, bitmap->bitmap_info,
    //               DIB_PAL_COLORS, SRCCOPY);
    // bitmap->last_x = x;
    // bitmap->last_y = y;
}

}  // namespace otwin::reconstructed::graphics
