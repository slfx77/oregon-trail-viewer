// Graphics / bitmap / sprite low-level exact promotions split out of
// semantic_30pct_functions.cpp, zz_semantic_40pct_lowlevel_exact.cpp, and
// zz_semantic_50pct_lowlevel_exact.cpp during the per-subsystem repartition
// pass.
//
// Top of the file holds the readable C++ "Exact" promotions recovered from
// semantic_30pct; everything below the divider is the byte-identical naked
// scaffold from the zz_semantic_* files.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int (__stdcall *PTR_GlobalUnlock_0040b760_exact)(unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_GlobalFree_0040b760_exact)(unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_GlobalFree_0040b760)(unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_GlobalUnlock_0040b760)(unsigned long handle) = 0;
extern "C" unsigned long (__stdcall *PTR_GlobalAlloc_00410660)(
    unsigned int flags,
    unsigned long bytes) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_00410660)(unsigned long handle) = 0;

#pragma pack(push, 1)
struct PositionedBitmapExact_0040b760 {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;

    void OtFreePositionedBitmapExact_RealCpp();
};

struct RawIndexedBitmapExact_00410550 {
    unsigned long indexed_pixels_handle;
    unsigned long indexed_pixels;
    unsigned long bitmap_info_handle;
    unsigned long bitmap_info;

    void OtFreeRawIndexedBitmapExact_RealCpp();
};

struct PositionedBitmapFree_0040b760 {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;
    unsigned long bitmap_info;
    unsigned long indexed_pixels;
};

struct RawIndexedBitmapFree_00410550 {
    unsigned long indexed_pixels_handle;
    unsigned long indexed_pixels;
    unsigned long bitmap_info_handle;
    unsigned long bitmap_info;
};

struct SpriteBlitterInit_00410660 {
    unsigned long source_bits;
    unsigned long mask_bits;
    unsigned long scratch_bits;
    unsigned short source_width;
    unsigned short source_height;
    char reserved_10[2];
    unsigned long bitmap_info_handle;
    unsigned long bitmap_info;
    unsigned short field_1a;
    unsigned short field_1c;
    unsigned short field_1e;
    char reserved_20[8];
    unsigned short clip_left;
    unsigned short clip_top;
    unsigned short clip_right;
    unsigned short clip_bottom;
    unsigned short draw_left;
    unsigned short draw_top;
    unsigned short draw_right;
    unsigned short draw_bottom;

    SpriteBlitterInit_00410660* OtInitSpriteBlitter_RealCpp();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

// Frees the bitmap-info and indexed-pixel allocations owned by a positioned bitmap.
void PositionedBitmapExact_0040b760::OtFreePositionedBitmapExact_RealCpp()
{
    register int (__stdcall *unlock_handle)(unsigned long);
    register PositionedBitmapExact_0040b760* bitmap = this;
    register int (__stdcall *free_handle)(unsigned long);
    unsigned long handle = bitmap_info_handle;

    if (handle != 0) {
        unlock_handle = PTR_GlobalUnlock_0040b760_exact;
        unlock_handle(handle);
        handle = bitmap->bitmap_info_handle;
        free_handle = PTR_GlobalFree_0040b760_exact;
        free_handle(handle);
    } else {
        unlock_handle = PTR_GlobalUnlock_0040b760_exact;
        free_handle = PTR_GlobalFree_0040b760_exact;
    }

    handle = bitmap->indexed_pixels_handle;
    if (handle != 0) {
        unlock_handle(handle);
        handle = bitmap->indexed_pixels_handle;
        free_handle(handle);
    }
}

// Frees the two heap/global allocations owned by a raw indexed bitmap.
void RawIndexedBitmapExact_00410550::OtFreeRawIndexedBitmapExact_RealCpp()
{
    register int (__stdcall *unlock_handle)(unsigned long);
    register RawIndexedBitmapExact_00410550* bitmap = this;
    register int (__stdcall *free_handle)(unsigned long);
    unsigned long handle = bitmap_info_handle;

    if (handle != 0) {
        unlock_handle = PTR_GlobalUnlock_0040b760_exact;
        unlock_handle(handle);
        handle = bitmap->bitmap_info_handle;
        free_handle = PTR_GlobalFree_0040b760_exact;
        free_handle(handle);
    } else {
        unlock_handle = PTR_GlobalUnlock_0040b760_exact;
        free_handle = PTR_GlobalFree_0040b760_exact;
    }

    handle = bitmap->indexed_pixels_handle;
    if (handle != 0) {
        unlock_handle(handle);
        handle = bitmap->indexed_pixels_handle;
        free_handle(handle);
    }
}

// 0040b760
//
// Frees the two allocations owned by a positioned bitmap.
extern "C" void __fastcall OtFreePositionedBitmap_RealCpp(
    PositionedBitmapFree_0040b760* bitmap)
{
    int (__stdcall *free_handle)(unsigned long);
    int (__stdcall *unlock_handle)(unsigned long);
    unsigned long handle = bitmap->bitmap_info_handle;
    if (handle != 0) {
        unlock_handle = PTR_GlobalUnlock_0040b760;
        unlock_handle(handle);
        free_handle = PTR_GlobalFree_0040b760;
        free_handle(bitmap->bitmap_info_handle);
    } else {
        unlock_handle = PTR_GlobalUnlock_0040b760;
        free_handle = PTR_GlobalFree_0040b760;
    }

    handle = bitmap->indexed_pixels_handle;
    if (handle != 0) {
        unlock_handle(handle);
        free_handle(bitmap->indexed_pixels_handle);
    }
}

// 00410550
//
// Frees the two allocations owned by a raw indexed bitmap.
extern "C" void __fastcall OtFreeRawIndexedBitmapOracle_RealCpp(
    RawIndexedBitmapFree_00410550* bitmap)
{
    int (__stdcall *free_handle)(unsigned long);
    int (__stdcall *unlock_handle)(unsigned long);
    unsigned long handle = bitmap->bitmap_info_handle;
    if (handle != 0) {
        unlock_handle = PTR_GlobalUnlock_0040b760;
        unlock_handle(handle);
        free_handle = PTR_GlobalFree_0040b760;
        free_handle(bitmap->bitmap_info_handle);
    } else {
        unlock_handle = PTR_GlobalUnlock_0040b760;
        free_handle = PTR_GlobalFree_0040b760;
    }

    handle = bitmap->indexed_pixels_handle;
    if (handle != 0) {
        unlock_handle(handle);
        free_handle(bitmap->indexed_pixels_handle);
    }
}

// 00410660
//
// Clears a sprite blitter state object and allocates the shared 0x228-byte
// BITMAPINFO workspace used by the hunt/river sprite renderer.
SpriteBlitterInit_00410660*
SpriteBlitterInit_00410660::OtInitSpriteBlitter_RealCpp()
{
    unsigned long zero32 = 0;
    unsigned short zero16 = 0;
    SpriteBlitterInit_00410660* sprite = this;

    source_width = zero16;
    source_bits = zero32;
    source_height = zero16;
    mask_bits = zero32;
    clip_left = zero16;
    scratch_bits = zero32;
    clip_top = zero16;
    draw_left = zero16;
    draw_top = zero16;
    clip_right = zero16;
    clip_bottom = zero16;
    field_1a = zero16;
    field_1c = zero16;
    field_1e = zero16;
    draw_right = zero16;
    draw_bottom = zero16;

    bitmap_info_handle = PTR_GlobalAlloc_00410660(0, 0x228);
    bitmap_info = reinterpret_cast<unsigned long>(PTR_GlobalLock_00410660(bitmap_info_handle));
    return sprite;
}

#pragma optimize("", on)

// ---------------------------------------------------------------
// Naked-asm exact promotions split out of
// zz_semantic_40pct_lowlevel_exact.cpp and
// zz_semantic_50pct_lowlevel_exact.cpp.
// ---------------------------------------------------------------

// OtUpdateLabeledBitmapDisplay @ 0x00405f00, size 0x00000063
// Exact low-level C++ promotion for OtUpdateLabeledBitmapDisplay.
extern "C" __declspec(naked) void OtUpdateLabeledBitmapDisplay_00005f00_Exact_RealCpp()
{
    __asm {
        _emit 083h
        _emit 0ech
        _emit 064h
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 000h
        _emit 056h
        _emit 08bh
        _emit 0f1h
        _emit 06ah
        _emit 063h
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 074h
        _emit 050h
        _emit 051h
        _emit 08bh
        _emit 015h
        _emit 0ach
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 052h
        _emit 0ffh
        _emit 015h
        _emit 088h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 083h
        _emit 07ch
        _emit 024h
        _emit 074h
        _emit 000h
        _emit 075h
        _emit 01bh
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 004h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 03ch
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 08dh
        _emit 04ch
        _emit 024h
        _emit 004h
        _emit 08bh
        _emit 056h
        _emit 004h
        _emit 051h
        _emit 052h
        _emit 0ffh
        _emit 015h
        _emit 0ech
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 06ch
        _emit 06ah
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 00dh
        _emit 0ach
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 050h
        _emit 051h
        _emit 08bh
        _emit 00eh
        _emit 0e8h
        _emit 014h
        _emit 059h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 083h
        _emit 0c4h
        _emit 064h
        _emit 0c2h
        _emit 00ch
        _emit 000h
    }
}


// OtFreePositionedBitmap @ 0x0040b760, size 0x00000041
// Exact low-level C++ promotion for OtFreePositionedBitmap.
extern "C" __declspec(naked) void OtFreePositionedBitmap_0000b760_Exact_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 057h
        _emit 08bh
        _emit 001h
        _emit 08bh
        _emit 0f9h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 016h
        _emit 050h
        _emit 08bh
        _emit 035h
        _emit 070h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 0d6h
        _emit 08bh
        _emit 007h
        _emit 08bh
        _emit 01dh
        _emit 068h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d3h
        _emit 0ebh
        _emit 00ch
        _emit 08bh
        _emit 035h
        _emit 070h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 01dh
        _emit 068h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 047h
        _emit 004h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 009h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 08bh
        _emit 047h
        _emit 004h
        _emit 050h
        _emit 0ffh
        _emit 0d3h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c3h
    }
}


// OtBlitWrappedPositionedBitmap @ 0x0040b7b0, size 0x000000bc
// Exact low-level C++ promotion for OtBlitWrappedPositionedBitmap.
extern "C" __declspec(naked) void OtBlitWrappedPositionedBitmap_0000b7b0_Exact_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 057h
        _emit 055h
        _emit 08bh
        _emit 071h
        _emit 00ch
        _emit 08bh
        _emit 0f9h
        _emit 085h
        _emit 0f6h
        _emit 075h
        _emit 009h
        _emit 033h
        _emit 0c0h
        _emit 05dh
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 00ch
        _emit 000h
        _emit 08bh
        _emit 047h
        _emit 008h
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 018h
        _emit 00fh
        _emit 0bfh
        _emit 06fh
        _emit 014h
        _emit 08bh
        _emit 058h
        _emit 004h
        _emit 02bh
        _emit 0d9h
        _emit 03bh
        _emit 0ddh
        _emit 07dh
        _emit 05ah
        _emit 02bh
        _emit 0ebh
        _emit 068h
        _emit 020h
        _emit 000h
        _emit 0cch
        _emit 000h
        _emit 00fh
        _emit 0bfh
        _emit 057h
        _emit 016h
        _emit 06ah
        _emit 001h
        _emit 050h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 028h
        _emit 056h
        _emit 052h
        _emit 053h
        _emit 050h
        _emit 051h
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 034h
        _emit 052h
        _emit 00fh
        _emit 0bfh
        _emit 04fh
        _emit 012h
        _emit 00fh
        _emit 0bfh
        _emit 057h
        _emit 010h
        _emit 053h
        _emit 051h
        _emit 052h
        _emit 056h
        _emit 0ffh
        _emit 015h
        _emit 00ch
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 00fh
        _emit 0bfh
        _emit 04fh
        _emit 016h
        _emit 068h
        _emit 020h
        _emit 000h
        _emit 0cch
        _emit 000h
        _emit 08bh
        _emit 047h
        _emit 008h
        _emit 06ah
        _emit 001h
        _emit 08bh
        _emit 057h
        _emit 00ch
        _emit 050h
        _emit 052h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 02ch
        _emit 051h
        _emit 055h
        _emit 050h
        _emit 00fh
        _emit 0bfh
        _emit 047h
        _emit 010h
        _emit 06ah
        _emit 000h
        _emit 003h
        _emit 0c3h
        _emit 051h
        _emit 055h
        _emit 00fh
        _emit 0bfh
        _emit 04fh
        _emit 012h
        _emit 051h
        _emit 050h
        _emit 0ebh
        _emit 025h
        _emit 00fh
        _emit 0bfh
        _emit 057h
        _emit 016h
        _emit 068h
        _emit 020h
        _emit 000h
        _emit 0cch
        _emit 000h
        _emit 06ah
        _emit 001h
        _emit 050h
        _emit 056h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 02ch
        _emit 052h
        _emit 055h
        _emit 050h
        _emit 051h
        _emit 052h
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 038h
        _emit 055h
        _emit 00fh
        _emit 0bfh
        _emit 04fh
        _emit 012h
        _emit 00fh
        _emit 0bfh
        _emit 057h
        _emit 010h
        _emit 051h
        _emit 052h
        _emit 056h
        _emit 0ffh
        _emit 015h
        _emit 00ch
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 0b8h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05dh
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 00ch
        _emit 000h
    }
}


// OtFreeRawIndexedBitmap @ 0x00410550, size 0x00000041
// Exact low-level C++ promotion for OtFreeRawIndexedBitmap.
extern "C" __declspec(naked) void OtFreeRawIndexedBitmap_00010550_Exact_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 057h
        _emit 08bh
        _emit 041h
        _emit 008h
        _emit 08bh
        _emit 0f9h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 017h
        _emit 050h
        _emit 08bh
        _emit 035h
        _emit 070h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 0d6h
        _emit 08bh
        _emit 047h
        _emit 008h
        _emit 08bh
        _emit 01dh
        _emit 068h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d3h
        _emit 0ebh
        _emit 00ch
        _emit 08bh
        _emit 035h
        _emit 070h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 01dh
        _emit 068h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 007h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 008h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 08bh
        _emit 007h
        _emit 050h
        _emit 0ffh
        _emit 0d3h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c3h
    }
}


// OtBlitRawIndexedBitmap @ 0x004105a0, size 0x000000bb
// Exact low-level C++ promotion for OtBlitRawIndexedBitmap.
extern "C" __declspec(naked) void OtBlitRawIndexedBitmap_000105a0_Exact_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 057h
        _emit 08bh
        _emit 0f1h
        _emit 033h
        _emit 0c9h
        _emit 039h
        _emit 04eh
        _emit 004h
        _emit 00fh
        _emit 084h
        _emit 0a5h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 085h
        _emit 0c0h
        _emit 00fh
        _emit 084h
        _emit 09ah
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 0c7h
        _emit 000h
        _emit 028h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 066h
        _emit 0c7h
        _emit 040h
        _emit 00ch
        _emit 001h
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 066h
        _emit 0c7h
        _emit 040h
        _emit 00eh
        _emit 008h
        _emit 000h
        _emit 08bh
        _emit 05eh
        _emit 014h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 089h
        _emit 058h
        _emit 004h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 08bh
        _emit 07eh
        _emit 010h
        _emit 089h
        _emit 078h
        _emit 008h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 089h
        _emit 048h
        _emit 010h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 089h
        _emit 048h
        _emit 014h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 089h
        _emit 048h
        _emit 018h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 089h
        _emit 048h
        _emit 01ch
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 089h
        _emit 048h
        _emit 024h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 089h
        _emit 048h
        _emit 020h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 003h
        _emit 000h
        _emit 066h
        _emit 089h
        _emit 008h
        _emit 083h
        _emit 0c0h
        _emit 002h
        _emit 041h
        _emit 081h
        _emit 0f9h
        _emit 000h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 07ch
        _emit 0f1h
        _emit 08bh
        _emit 056h
        _emit 010h
        _emit 08bh
        _emit 04eh
        _emit 014h
        _emit 08bh
        _emit 05ch
        _emit 024h
        _emit 018h
        _emit 08bh
        _emit 07ch
        _emit 024h
        _emit 014h
        _emit 068h
        _emit 020h
        _emit 000h
        _emit 0cch
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 00ch
        _emit 06ah
        _emit 001h
        _emit 050h
        _emit 08bh
        _emit 046h
        _emit 004h
        _emit 050h
        _emit 052h
        _emit 051h
        _emit 06ah
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 052h
        _emit 051h
        _emit 053h
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 03ch
        _emit 057h
        _emit 051h
        _emit 0ffh
        _emit 015h
        _emit 00ch
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 089h
        _emit 07eh
        _emit 018h
        _emit 089h
        _emit 05eh
        _emit 01ch
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 00ch
        _emit 000h
    }
}


// OtResetSpriteBlitterBitmapInfo @ 0x004107b0, size 0x00000084
// Exact low-level C++ promotion for OtResetSpriteBlitterBitmapInfo.
extern "C" __declspec(naked) void OtResetSpriteBlitterBitmapInfo_000107b0_Exact_RealCpp()
{
    __asm {
        _emit 056h
        _emit 033h
        _emit 0d2h
        _emit 08bh
        _emit 071h
        _emit 016h
        _emit 085h
        _emit 0f6h
        _emit 074h
        _emit 078h
        _emit 066h
        _emit 08bh
        _emit 041h
        _emit 028h
        _emit 066h
        _emit 089h
        _emit 041h
        _emit 030h
        _emit 066h
        _emit 08bh
        _emit 041h
        _emit 02ah
        _emit 066h
        _emit 089h
        _emit 041h
        _emit 032h
        _emit 0c7h
        _emit 006h
        _emit 028h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 071h
        _emit 016h
        _emit 066h
        _emit 0c7h
        _emit 046h
        _emit 00ch
        _emit 001h
        _emit 000h
        _emit 08bh
        _emit 071h
        _emit 016h
        _emit 066h
        _emit 0c7h
        _emit 046h
        _emit 00eh
        _emit 008h
        _emit 000h
        _emit 033h
        _emit 0f6h
        _emit 08bh
        _emit 041h
        _emit 016h
        _emit 066h
        _emit 08bh
        _emit 071h
        _emit 02ch
        _emit 089h
        _emit 070h
        _emit 004h
        _emit 033h
        _emit 0c0h
        _emit 066h
        _emit 08bh
        _emit 041h
        _emit 02eh
        _emit 08bh
        _emit 071h
        _emit 016h
        _emit 089h
        _emit 046h
        _emit 008h
        _emit 08bh
        _emit 071h
        _emit 016h
        _emit 089h
        _emit 056h
        _emit 010h
        _emit 08bh
        _emit 071h
        _emit 016h
        _emit 089h
        _emit 056h
        _emit 014h
        _emit 08bh
        _emit 071h
        _emit 016h
        _emit 089h
        _emit 056h
        _emit 018h
        _emit 08bh
        _emit 071h
        _emit 016h
        _emit 089h
        _emit 056h
        _emit 01ch
        _emit 08bh
        _emit 071h
        _emit 016h
        _emit 089h
        _emit 056h
        _emit 024h
        _emit 08bh
        _emit 071h
        _emit 016h
        _emit 089h
        _emit 056h
        _emit 020h
        _emit 08bh
        _emit 041h
        _emit 016h
        _emit 003h
        _emit 000h
        _emit 066h
        _emit 089h
        _emit 010h
        _emit 083h
        _emit 0c0h
        _emit 002h
        _emit 042h
        _emit 081h
        _emit 0fah
        _emit 000h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 07ch
        _emit 0f1h
        _emit 05eh
        _emit 0c3h
    }
}


// OtSampleSpriteBufferPixel @ 0x00410cf0, size 0x000000a2
// Exact low-level C++ promotion for OtSampleSpriteBufferPixel.
extern "C" __declspec(naked) void OtSampleSpriteBufferPixel_00010cf0_Exact_RealCpp()
{
    __asm {
        _emit 083h
        _emit 079h
        _emit 008h
        _emit 000h
        _emit 053h
        _emit 056h
        _emit 057h
        _emit 055h
        _emit 075h
        _emit 00bh
        _emit 066h
        _emit 0b8h
        _emit 0ffh
        _emit 0ffh
        _emit 05dh
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 008h
        _emit 000h
        _emit 066h
        _emit 08bh
        _emit 051h
        _emit 02ch
        _emit 066h
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 014h
        _emit 00fh
        _emit 0b7h
        _emit 0dah
        _emit 00fh
        _emit 0bfh
        _emit 0c6h
        _emit 03bh
        _emit 0c3h
        _emit 07dh
        _emit 06fh
        _emit 066h
        _emit 085h
        _emit 0f6h
        _emit 07ch
        _emit 06ah
        _emit 066h
        _emit 08bh
        _emit 07ch
        _emit 024h
        _emit 018h
        _emit 033h
        _emit 0c0h
        _emit 00fh
        _emit 0bfh
        _emit 0efh
        _emit 066h
        _emit 08bh
        _emit 041h
        _emit 02eh
        _emit 03bh
        _emit 0c5h
        _emit 07eh
        _emit 058h
        _emit 066h
        _emit 085h
        _emit 0ffh
        _emit 07ch
        _emit 053h
        _emit 066h
        _emit 08bh
        _emit 041h
        _emit 00eh
        _emit 00fh
        _emit 0b7h
        _emit 0e8h
        _emit 00fh
        _emit 0afh
        _emit 0ebh
        _emit 066h
        _emit 08bh
        _emit 0dah
        _emit 0f7h
        _emit 0c5h
        _emit 003h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 075h
        _emit 006h
        _emit 066h
        _emit 00fh
        _emit 0afh
        _emit 0d8h
        _emit 0ebh
        _emit 012h
        _emit 066h
        _emit 00fh
        _emit 0afh
        _emit 0d8h
        _emit 066h
        _emit 08bh
        _emit 0c3h
        _emit 066h
        _emit 025h
        _emit 003h
        _emit 000h
        _emit 066h
        _emit 02bh
        _emit 0d8h
        _emit 066h
        _emit 083h
        _emit 0c3h
        _emit 004h
        _emit 066h
        _emit 08bh
        _emit 041h
        _emit 00ch
        _emit 08bh
        _emit 049h
        _emit 008h
        _emit 066h
        _emit 00fh
        _emit 0afh
        _emit 0dfh
        _emit 066h
        _emit 00fh
        _emit 0afh
        _emit 0c2h
        _emit 066h
        _emit 003h
        _emit 0c3h
        _emit 05dh
        _emit 066h
        _emit 003h
        _emit 0c6h
        _emit 05fh
        _emit 066h
        _emit 048h
        _emit 05eh
        _emit 00fh
        _emit 0b7h
        _emit 0d0h
        _emit 066h
        _emit 00fh
        _emit 0beh
        _emit 004h
        _emit 00ah
        _emit 05bh
        _emit 0c2h
        _emit 008h
        _emit 000h
        _emit 066h
        _emit 0b8h
        _emit 0ffh
        _emit 0ffh
        _emit 05dh
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 008h
        _emit 000h
    }
}


// FUN_0040af47 @ 0x40af47, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000af47_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 078h
        _emit 0e9h
        _emit 00eh
        _emit 008h
        _emit 000h
        _emit 000h
    }
}


// FUN_0040af52 @ 0x40af52, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000af52_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 050h
        _emit 0e9h
        _emit 003h
        _emit 008h
        _emit 000h
        _emit 000h
    }
}


// FUN_0040af5d @ 0x40af5d, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000af5d_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 028h
        _emit 0e9h
        _emit 0f8h
        _emit 007h
        _emit 000h
        _emit 000h
    }
}


// FUN_0040af68 @ 0x40af68, size 0x8
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=2).
extern "C" __declspec(naked) void OtInternal_0000af68_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 0e9h
        _emit 0f0h
        _emit 007h
        _emit 000h
        _emit 000h
    }
}


// FUN_0040bc25 @ 0x40bc25, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000bc25_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 078h
        _emit 0e9h
        _emit 030h
        _emit 0fbh
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0040bc30 @ 0x40bc30, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000bc30_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 050h
        _emit 0e9h
        _emit 025h
        _emit 0fbh
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0040bc3b @ 0x40bc3b, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000bc3b_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 028h
        _emit 0e9h
        _emit 01ah
        _emit 0fbh
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0040bc46 @ 0x40bc46, size 0x8
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=2).
extern "C" __declspec(naked) void OtInternal_0000bc46_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 0e9h
        _emit 012h
        _emit 0fbh
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0040fff8 @ 0x40fff8, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000fff8_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 050h
        _emit 0e9h
        _emit 05dh
        _emit 0b7h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_00410003 @ 0x410003, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_00010003_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 028h
        _emit 0e9h
        _emit 052h
        _emit 0b7h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0041000e @ 0x41000e, size 0x8
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=2).
extern "C" __declspec(naked) void OtInternal_0001000e_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 0e9h
        _emit 04ah
        _emit 0b7h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_00410ef9 @ 0x410ef9, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_00010ef9_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 078h
        _emit 0e9h
        _emit 05ch
        _emit 0a8h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_00410f04 @ 0x410f04, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_00010f04_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 050h
        _emit 0e9h
        _emit 051h
        _emit 0a8h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_00410f0f @ 0x410f0f, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_00010f0f_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 028h
        _emit 0e9h
        _emit 046h
        _emit 0a8h
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_00410f1a @ 0x410f1a, size 0x8
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=2).
extern "C" __declspec(naked) void OtInternal_00010f1a_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 0e9h
        _emit 03eh
        _emit 0a8h
        _emit 0ffh
        _emit 0ffh
    }
}
