#pragma once

namespace otwin::reconstructed::graphics {

using BOOL = int;
using DWORD = unsigned int;
using UINT = unsigned int;
using WORD = unsigned short;
using LONG = int;
using LPCSTR = const char*;
using LPVOID = void*;
using HMODULE = void*;
using HRSRC = void*;
using HGLOBAL = void*;
using HDC = void*;

constexpr DWORD kBitmapInfoHeaderBytes = 0x28;
constexpr DWORD kPaletteBitmapInfoBytes = 0x228;
constexpr WORD kPaletteIndexCount = 256;
constexpr DWORD kBiRgb = 0;
constexpr UINT kDibPalColors = 1;
constexpr DWORD kRasterOpSrcCopy = 0x00cc0020;
constexpr WORD kResourceTypePositionedBitmapDescriptor = 0x07d2;
constexpr WORD kResourceTypeRawIndexedPixels = 0x000a;
constexpr WORD kResourceTypeRectangleBounds = 0x07da;

#ifndef OTWIN_RECONSTRUCTED_WINAPI
#if defined(_MSC_VER)
#define OTWIN_RECONSTRUCTED_WINAPI __stdcall
#else
#define OTWIN_RECONSTRUCTED_WINAPI
#endif
#endif

extern "C" {
HRSRC OTWIN_RECONSTRUCTED_WINAPI FindResourceA(HMODULE module, LPCSTR resource_name, LPCSTR resource_type);
HGLOBAL OTWIN_RECONSTRUCTED_WINAPI LoadResource(HMODULE module, HRSRC resource_info);
LPVOID OTWIN_RECONSTRUCTED_WINAPI LockResource(HGLOBAL resource_handle);
DWORD OTWIN_RECONSTRUCTED_WINAPI SizeofResource(HMODULE module, HRSRC resource_info);
HGLOBAL OTWIN_RECONSTRUCTED_WINAPI GlobalAlloc(UINT flags, DWORD bytes);
LPVOID OTWIN_RECONSTRUCTED_WINAPI GlobalLock(HGLOBAL handle);
BOOL OTWIN_RECONSTRUCTED_WINAPI GlobalUnlock(HGLOBAL handle);
HGLOBAL OTWIN_RECONSTRUCTED_WINAPI GlobalFree(HGLOBAL handle);
BOOL OTWIN_RECONSTRUCTED_WINAPI FreeResource(HGLOBAL resource_handle);
int OTWIN_RECONSTRUCTED_WINAPI StretchDIBits(
    HDC dc,
    int x_dest,
    int y_dest,
    int dest_width,
    int dest_height,
    int x_src,
    int y_src,
    int src_width,
    int src_height,
    const void* bits,
    const void* bitmap_info,
    UINT usage,
    DWORD raster_op);
}

struct ResourceRect {
    int left;
    int top;
    int right;
    int bottom;
};

struct BitmapInfoHeader {
    DWORD biSize;
    LONG biWidth;
    LONG biHeight;
    WORD biPlanes;
    WORD biBitCount;
    DWORD biCompression;
    DWORD biSizeImage;
    LONG biXPelsPerMeter;
    LONG biYPelsPerMeter;
    DWORD biClrUsed;
    DWORD biClrImportant;
};

static_assert(sizeof(BitmapInfoHeader) == kBitmapInfoHeaderBytes);

struct IndexedBitmapInfo256 {
    BitmapInfoHeader bmiHeader;
    WORD palette_indexes[kPaletteIndexCount];
};

static_assert(sizeof(IndexedBitmapInfo256) == kPaletteBitmapInfoBytes);

// Original OTWIN32 layout stores these handles and pointers as 32-bit fields.
// The semantic reconstruction keeps native pointer types so the code remains
// readable and host-compilable.
struct PositionedBitmap {
    HGLOBAL bitmap_info_handle;
    HGLOBAL indexed_pixels_handle;
    IndexedBitmapInfo256* bitmap_info;
    unsigned char* indexed_pixels;
    short x;
    short y;
    unsigned short width;
    unsigned short height;
    int x_mirror;
    int y_mirror;
    int right;
    int bottom;
};

// Original OTWIN32 layout:
// - +0x00: owned indexed-pixel handle
// - +0x04: indexed-pixel pointer
// - +0x08: owned BITMAPINFO handle
// - +0x0c: BITMAPINFO pointer
// - +0x10/+0x14/+0x18/+0x1c: height, width, last_x, last_y
struct RawIndexedBitmap {
    HGLOBAL indexed_pixels_handle;
    unsigned char* indexed_pixels;
    HGLOBAL bitmap_info_handle;
    IndexedBitmapInfo256* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;
};

bool OtLoadRectFromResource(ResourceRect* out_rect, HMODULE module, LPCSTR resource_id);
PositionedBitmap* OtInitPositionedBitmap(PositionedBitmap* bitmap);
PositionedBitmap* OtInitAndLoadPositionedBitmap(PositionedBitmap* bitmap, HMODULE module, unsigned short descriptor_id);
void OtFreePositionedBitmap(PositionedBitmap* bitmap);
bool OtBlitWrappedPositionedBitmap(const PositionedBitmap* bitmap, HDC dc, int source_x, int source_y);
bool OtLoadIndexedBitmapFromResource(PositionedBitmap* bitmap,
                                     HMODULE module,
                                     unsigned short bitmap_resource_id,
                                     short x,
                                     short y,
                                     unsigned short width,
                                     unsigned short height);
bool OtLoadPositionedBitmapDescriptor(PositionedBitmap* bitmap, HMODULE module, unsigned short descriptor_id);
RawIndexedBitmap* OtInitRawIndexedBitmap(RawIndexedBitmap* bitmap);
RawIndexedBitmap* OtLoadRawIndexedBitmap(
    RawIndexedBitmap* bitmap, HMODULE module, int width, int height, LPCSTR bitmap_resource_id);
void OtFreeRawIndexedBitmap(RawIndexedBitmap* bitmap);
void OtBlitRawIndexedBitmap(RawIndexedBitmap* bitmap, HDC dc, int x, int y);

inline LPCSTR OtMakeIntResource(WORD resource_id)
{
    return reinterpret_cast<LPCSTR>(static_cast<unsigned long long>(resource_id));
}

inline void OtInitializeIndexedBitmapInfo(IndexedBitmapInfo256* bitmap_info, int width, int height)
{
    if (bitmap_info == nullptr) {
        return;
    }

    bitmap_info->bmiHeader.biSize = kBitmapInfoHeaderBytes;
    bitmap_info->bmiHeader.biWidth = width;
    bitmap_info->bmiHeader.biHeight = height;
    bitmap_info->bmiHeader.biPlanes = 1;
    bitmap_info->bmiHeader.biBitCount = 8;
    bitmap_info->bmiHeader.biCompression = kBiRgb;
    bitmap_info->bmiHeader.biSizeImage = 0;
    bitmap_info->bmiHeader.biXPelsPerMeter = 0;
    bitmap_info->bmiHeader.biYPelsPerMeter = 0;
    bitmap_info->bmiHeader.biClrUsed = 0;
    bitmap_info->bmiHeader.biClrImportant = 0;

    for (WORD palette_index = 0; palette_index < kPaletteIndexCount; ++palette_index) {
        bitmap_info->palette_indexes[palette_index] = palette_index;
    }
}

inline void OtReleaseGlobalMemory(HGLOBAL* handle)
{
    if (handle != nullptr && *handle != nullptr) {
        GlobalUnlock(*handle);
        GlobalFree(*handle);
        *handle = nullptr;
    }
}

inline bool OtCopyResourceBytesToOwnedBuffer(HMODULE module,
                                             HRSRC resource_info,
                                             HGLOBAL* out_handle,
                                             unsigned char** out_bytes)
{
    if (out_handle == nullptr || out_bytes == nullptr) {
        return false;
    }

    *out_handle = nullptr;
    *out_bytes = nullptr;

    if (resource_info == nullptr) {
        return false;
    }

    HGLOBAL resource_handle = LoadResource(module, resource_info);
    if (resource_handle == nullptr) {
        return false;
    }

    const void* source_bytes = LockResource(resource_handle);
    if (source_bytes == nullptr) {
        FreeResource(resource_handle);
        return false;
    }

    const DWORD resource_bytes = SizeofResource(module, resource_info);
    HGLOBAL owned_handle = GlobalAlloc(0, resource_bytes);
    if (owned_handle == nullptr) {
        FreeResource(resource_handle);
        return false;
    }

    void* owned_bytes = GlobalLock(owned_handle);
    if (owned_bytes == nullptr) {
        GlobalFree(owned_handle);
        FreeResource(resource_handle);
        return false;
    }

    const auto* source_cursor = static_cast<const unsigned char*>(source_bytes);
    auto* destination_cursor = static_cast<unsigned char*>(owned_bytes);
    for (DWORD index = 0; index < resource_bytes; ++index) {
        destination_cursor[index] = source_cursor[index];
    }
    FreeResource(resource_handle);

    *out_handle = owned_handle;
    *out_bytes = static_cast<unsigned char*>(owned_bytes);
    return true;
}

}  // namespace otwin::reconstructed::graphics
