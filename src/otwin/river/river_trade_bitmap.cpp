// Promotion: OtRiver_DrawTradeBitmap @ 0x004278f0.
//
// Repaints the trade-dialog bitmap layer inside a BeginPaint/EndPaint scope:
// selects the game palette, realizes it, blits the trade bitmap at (0x30, 0xf),
// and marks the trade view as bitmap-active.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* (__stdcall *PTR_BeginPaint_004278f0)(void* window, void* paint_struct) = 0;
extern "C" int (__stdcall *PTR_EndPaint_004278f0)(void* window, void* paint_struct) = 0;
extern "C" void* (__stdcall *PTR_SelectPalette_004278f0)(void* dc, void* palette, int force) = 0;
extern "C" unsigned int (__stdcall *PTR_RealizePalette_004278f0)(void* dc) = 0;

extern "C" void* g_gamePalette_004278f0 = 0;

#pragma pack(push, 1)
struct PaintStruct_004278f0 {
    char data[0x40];
};

struct RawIndexedBitmap_004105a0_TradeView {
    void OtBlitRawIndexedBitmap_Dependency(void* dc, int x, int y);
};

struct RiverTradeView_004278f0 {
    char reserved_00[0x64];
    int trade_bitmap_active;
    char reserved_68[0x0c];
    RawIndexedBitmap_004105a0_TradeView* trade_bitmap;
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void RawIndexedBitmap_004105a0_TradeView::OtBlitRawIndexedBitmap_Dependency(
    void*, int, int)
{
}

#pragma optimize("a", on)
extern "C" void __cdecl OtRiver_DrawTradeBitmap_RealCpp(
    void* window,
    RiverTradeView_004278f0* state)
{
    PaintStruct_004278f0 ps;
    register void* w = window;
    register void* dc;

    dc = PTR_BeginPaint_004278f0(w, &ps);
    PTR_SelectPalette_004278f0(dc, g_gamePalette_004278f0, 0);
    PTR_RealizePalette_004278f0(dc);
    state->trade_bitmap->OtBlitRawIndexedBitmap_Dependency(dc, 0x30, 0x0f);
    state->trade_bitmap_active = 1;
    PTR_EndPaint_004278f0(w, &ps);
}
#pragma optimize("a", off)
