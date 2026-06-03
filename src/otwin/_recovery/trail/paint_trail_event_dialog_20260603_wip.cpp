// Default-disabled source-shape probe for OtPaintTrailEventDialog @ 0x004227f0.
//
// Enable only for focused comparison builds:
//   -ExtraCompileFlags /DOTWIN_ENABLE_PAINT_TRAIL_EVENT_DIALOG_20260603_WIP

#if defined(OTWIN_ENABLE_PAINT_TRAIL_EVENT_DIALOG_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* (__stdcall *BeginPaintFn_004227f0_20260603)(
    void* window,
    void* paint);
typedef int (__stdcall *EndPaintFn_004227f0_20260603)(
    void* window,
    const void* paint);
typedef void* (__stdcall *SelectPaletteFn_004227f0_20260603)(
    void* dc,
    void* palette,
    int force_background);
typedef int (__stdcall *UnrealizeObjectFn_004227f0_20260603)(void* object);
typedef unsigned int (__stdcall *RealizePaletteFn_004227f0_20260603)(
    void* dc);
typedef long (__stdcall *GetWindowLongAFn_004227f0_20260603)(
    void* window,
    int index);
typedef void* (__stdcall *SelectObjectFn_004227f0_20260603)(
    void* dc,
    void* object);
typedef int (__stdcall *SetBkModeFn_004227f0_20260603)(
    void* dc,
    int mode);
typedef unsigned long (__stdcall *SetTextColorFn_004227f0_20260603)(
    void* dc,
    unsigned long color);
typedef int (__stdcall *DrawTextAFn_004227f0_20260603)(
    void* dc,
    const char* text,
    int text_length,
    void* rect,
    unsigned int format);

extern "C" BeginPaintFn_004227f0_20260603
    PTR_BeginPaint_004227f0_20260603 = 0;
extern "C" EndPaintFn_004227f0_20260603
    PTR_EndPaint_004227f0_20260603 = 0;
extern "C" SelectPaletteFn_004227f0_20260603
    PTR_SelectPalette_004227f0_20260603 = 0;
extern "C" UnrealizeObjectFn_004227f0_20260603
    PTR_UnrealizeObject_004227f0_20260603 = 0;
extern "C" RealizePaletteFn_004227f0_20260603
    PTR_RealizePalette_004227f0_20260603 = 0;
extern "C" GetWindowLongAFn_004227f0_20260603
    PTR_GetWindowLongA_004227f0_20260603 = 0;
extern "C" SelectObjectFn_004227f0_20260603
    PTR_SelectObject_004227f0_20260603 = 0;
extern "C" SetBkModeFn_004227f0_20260603
    PTR_SetBkMode_004227f0_20260603 = 0;
extern "C" SetTextColorFn_004227f0_20260603
    PTR_SetTextColor_004227f0_20260603 = 0;
extern "C" DrawTextAFn_004227f0_20260603
    PTR_DrawTextA_004227f0_20260603 = 0;

extern "C" char* __cdecl strcpy(char* dst, const char* src);
extern "C" char* __cdecl strcat(char* dst, const char* src);
extern "C" unsigned int __cdecl strlen(const char* text);
#pragma intrinsic(strcpy, strcat, strlen)

extern "C" void* DAT_004390bc;

extern "C" void* g_trailEventFont_004227f0_20260603 = 0;
extern "C" short g_activeTrailEventId_004227f0_20260603 = 0;

static const char g_gravePrefix_004227f0_20260603[] = "Here lies ";
static const char g_graveSeparator_004227f0_20260603[] = ", ";

#pragma pack(push, 1)
struct PaintStruct_004227f0_20260603 {
    void* hdc;
    int fErase;
    int rcPaintLeft;
    int rcPaintTop;
    int rcPaintRight;
    int rcPaintBottom;
    int fRestore;
    int fIncUpdate;
    unsigned char rgbReserved[32];
};

struct Rect_004227f0_20260603 {
    int left;
    int top;
    int right;
    int bottom;
};

struct PositionedBitmap_0040b7b0_Semantic {
    char opaque[1];

    int OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        void* dc,
        int source_x,
        int source_y);
};

struct GraveRecord_004227f0_20260603 {
    char reserved_00[8];
    char name[15];
    char epitaph[1];
};
#pragma pack(pop)

extern "C" PositionedBitmap_0040b7b0_Semantic*
    g_trailEventBitmap_004227f0_20260603 = 0;
extern "C" GraveRecord_004227f0_20260603*
    g_graveRecord_004227f0_20260603 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtPaintTrailEventDialog_000227f0_20260603_Wip(
    void* dialog)
{
    void* dc;
    Rect_004227f0_20260603 text_rect;
    char grave_text[100];
    PaintStruct_004227f0_20260603 paint;
    PositionedBitmap_0040b7b0_Semantic* event_bitmap;
    SelectPaletteFn_004227f0_20260603 select_palette;
    RealizePaletteFn_004227f0_20260603 realize_palette;

    dc = PTR_BeginPaint_004227f0_20260603(dialog, &paint);
    select_palette = PTR_SelectPalette_004227f0_20260603;
    select_palette(dc, DAT_004390bc, 0);
    PTR_UnrealizeObject_004227f0_20260603(DAT_004390bc);
    realize_palette = PTR_RealizePalette_004227f0_20260603;
    realize_palette(dc);

    event_bitmap = reinterpret_cast<PositionedBitmap_0040b7b0_Semantic*>(
        PTR_GetWindowLongA_004227f0_20260603(dialog, 8) + 0x140);
    event_bitmap->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);

    if (g_activeTrailEventId_004227f0_20260603 == 12) {
        for (int clear_index = 0; clear_index < 25; ++clear_index) {
            reinterpret_cast<unsigned long*>(grave_text)[clear_index] = 0;
        }

        GraveRecord_004227f0_20260603* grave_record =
            g_graveRecord_004227f0_20260603;

        strcpy(grave_text, g_gravePrefix_004227f0_20260603);
        strcpy(
            grave_text + strlen(grave_text),
            grave_record->name);
        strcat(grave_text, g_graveSeparator_004227f0_20260603);
        strcpy(
            grave_text + strlen(grave_text),
            grave_record->epitaph);

        text_rect.top = 0x28;
        text_rect.left = 0x55;
        text_rect.bottom = 0xaa;
        text_rect.right = 0xd2;

        SetBkModeFn_004227f0_20260603 set_bk_mode =
            PTR_SetBkMode_004227f0_20260603;
        SetTextColorFn_004227f0_20260603 set_text_color =
            PTR_SetTextColor_004227f0_20260603;
        DrawTextAFn_004227f0_20260603 draw_text =
            PTR_DrawTextA_004227f0_20260603;

        set_bk_mode(dc, 1);
        PTR_SelectObject_004227f0_20260603(
            dc,
            g_trailEventFont_004227f0_20260603);
        set_text_color(dc, 0x8080);
        draw_text(dc, grave_text, -1, &text_rect, 0x11);

        --text_rect.left;
        --text_rect.top;
        set_text_color(dc, 0);
        draw_text(dc, grave_text, -1, &text_rect, 0x11);
    }

    PTR_EndPaint_004227f0_20260603(dialog, &paint);
}

#pragma optimize("", on)

#endif
