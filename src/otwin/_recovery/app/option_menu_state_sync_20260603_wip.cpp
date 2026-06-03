// Semantic source-shape trials for FUN_00405320 @ 0x00405320.

#ifndef OTWIN_ENABLE_OPTION_MENU_STATE_SYNC_20260603_WIP
#define OTWIN_ENABLE_OPTION_MENU_STATE_SYNC_20260603_WIP 0
#endif

#if OTWIN_ENABLE_OPTION_MENU_STATE_SYNC_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

typedef void* Hdc_00005320;
typedef void* Hfont_00005320;
typedef void* Hwnd_00005320;

#pragma pack(push, 1)
struct LogFontA_00005320 {
    long height;
    long width;
    long escapement;
    long orientation;
    long weight;
    unsigned char italic;
    unsigned char underline;
    unsigned char strike_out;
    unsigned char char_set;
    unsigned char out_precision;
    unsigned char clip_precision;
    unsigned char quality;
    unsigned char pitch_and_family;
    char face_name[32];
};

struct TextMetricA_00005320 {
    long height;
    long ascent;
    long descent;
    long internal_leading;
    long external_leading;
    long average_char_width;
    long max_char_width;
    long weight;
    long overhang;
    long digitized_aspect_x;
    long digitized_aspect_y;
    unsigned char first_char;
    unsigned char last_char;
    unsigned char default_char;
    unsigned char break_char;
    unsigned char italic;
    unsigned char underlined;
    unsigned char struck_out;
    unsigned char pitch_and_family;
    unsigned char char_set;
};

struct ApplicationOptionMenuStateSync_00005320 {
    char reserved_00[4];
    Hwnd_00005320 main_window;

    void OtOptionMenuStateSyncAlt1_00005320();
};
#pragma pack(pop)

extern "C" void __cdecl OtCoverageFn_00430c50(
    char* destination,
    const char* source,
    int max_count);

extern "C" __declspec(dllimport) Hfont_00005320 __stdcall
CreateFontIndirectA(const LogFontA_00005320* log_font);
extern "C" __declspec(dllimport) Hdc_00005320 __stdcall GetDC(Hwnd_00005320 window);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(
    Hdc_00005320 dc,
    Hfont_00005320 object);
extern "C" __declspec(dllimport) int __stdcall GetTextMetricsA(
    Hdc_00005320 dc,
    TextMetricA_00005320* metrics);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    Hwnd_00005320 owner,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(
    Hwnd_00005320 window,
    Hdc_00005320 dc);

extern "C" Hfont_00005320 g_optionMenuFont_004390d4_00005320 = 0;
extern "C" Hfont_00005320 g_dialogFont_004390d8_00005320 = 0;
extern "C" const char g_optionFontFaceName_004394cc_00005320[] = "MS Sans Serif";
extern "C" const char g_smallFontWarningText_00439378_00005320[] =
    "This program requires small fonts.";
extern "C" const char g_warningCaption_004394c0_00005320[] = "Warning";

#pragma optimize("s", off)
#pragma optimize("t", on)

void ApplicationOptionMenuStateSync_00005320::OtOptionMenuStateSyncAlt1_00005320()
{
    LogFontA_00005320 log_font;
    TextMetricA_00005320 text_metrics;
    register ApplicationOptionMenuStateSync_00005320* state = this;
    register int font_height = 0x10;
    register int zero = 0;
    Hdc_00005320 dc;

    log_font.height = 20;
    log_font.width = font_height;
    log_font.escapement = zero;
    log_font.orientation = zero;
    log_font.italic = (unsigned char)zero;
    log_font.underline = (unsigned char)zero;
    log_font.strike_out = (unsigned char)zero;
    log_font.char_set = (unsigned char)zero;
    log_font.weight = 600;
    log_font.out_precision = 6;
    log_font.clip_precision = 0x80;
    log_font.quality = 2;
    log_font.pitch_and_family = 0x20;
    OtCoverageFn_00430c50(
        log_font.face_name,
        g_optionFontFaceName_004394cc_00005320,
        0x1f);

    g_optionMenuFont_004390d4_00005320 = CreateFontIndirectA(&log_font);
    log_font.height = font_height;
    log_font.width = 10;
    log_font.weight = 500;
    g_dialogFont_004390d8_00005320 = CreateFontIndirectA(&log_font);

    dc = GetDC(state->main_window);
    SelectObject(dc, g_optionMenuFont_004390d4_00005320);
    GetTextMetricsA(dc, &text_metrics);

    if (text_metrics.height != 20) {
        MessageBoxA(
            (Hwnd_00005320)zero,
            g_smallFontWarningText_00439378_00005320,
            g_warningCaption_004394c0_00005320,
            0x30);
    }

    ReleaseDC(state->main_window, dc);
}

#pragma optimize("", on)

#endif
