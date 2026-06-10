// Isolated default-disabled probes for OtDrawTrailConditionGauge @ 0x0042ad80.
//
// Enable only for focused comparison builds:
//   -ExtraCompileFlags /DOTWIN_ENABLE_DRAW_TRAIL_CONDITION_GAUGE_20260605_RECCMP_WIP

#if defined(OTWIN_ENABLE_DRAW_TRAIL_CONDITION_GAUGE_20260605_RECCMP_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HDC_0042ad80_20260605;
typedef void* HGDIOBJ_0042ad80_20260605;
typedef void* HPEN_0042ad80_20260605;
typedef void* HBRUSH_0042ad80_20260605;
typedef unsigned long COLORREF_0042ad80_20260605;

extern "C" __declspec(dllimport) HPEN_0042ad80_20260605 __stdcall CreatePen(
    int style,
    int width,
    COLORREF_0042ad80_20260605 color);
extern "C" __declspec(dllimport) HGDIOBJ_0042ad80_20260605 __stdcall SelectObject(
    HDC_0042ad80_20260605 dc,
    HGDIOBJ_0042ad80_20260605 object);
extern "C" __declspec(dllimport) int __stdcall MoveToEx(
    HDC_0042ad80_20260605 dc,
    int x,
    int y,
    void* point);
extern "C" __declspec(dllimport) int __stdcall LineTo(
    HDC_0042ad80_20260605 dc,
    int x,
    int y);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(
    HGDIOBJ_0042ad80_20260605 object);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    HDC_0042ad80_20260605 dc,
    int mode);
extern "C" __declspec(dllimport) unsigned int __stdcall SetTextAlign(
    HDC_0042ad80_20260605 dc,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* module,
    unsigned int resource_id,
    char* buffer,
    int buffer_length);
extern "C" __declspec(dllimport) int __stdcall FillRect(
    HDC_0042ad80_20260605 dc,
    const void* rect,
    HBRUSH_0042ad80_20260605 brush);
extern "C" __declspec(dllimport) COLORREF_0042ad80_20260605 __stdcall GetTextColor(
    HDC_0042ad80_20260605 dc);
extern "C" __declspec(dllimport) COLORREF_0042ad80_20260605 __stdcall SetTextColor(
    HDC_0042ad80_20260605 dc,
    COLORREF_0042ad80_20260605 color);
extern "C" __declspec(dllimport) int __stdcall TextOutA(
    HDC_0042ad80_20260605 dc,
    int x,
    int y,
    const char* text,
    int text_length);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

extern "C" unsigned int __cdecl strlen(const char* text);
#pragma intrinsic(strlen)

#pragma pack(push, 1)
struct PositionedBitmap_0040b7b0_Semantic {
    char opaque[1];

    int OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        HDC_0042ad80_20260605 dc,
        int clip_x,
        int clip_y);
};

struct JourneyState_0042ad80_20260605 {
    char reserved_000[0x52];
    short condition_id;
};

struct Rect_0042ad80_20260605 {
    int left;
    int top;
    int right;
    int bottom;
};

struct TrailConditionGaugeState_0042ad80_20260605 {
    char reserved_000[0x980];
    PositionedBitmap_0040b7b0_Semantic gauge_bitmap;
    char reserved_981[0x17];
    int gauge_left;
    int gauge_top;
    int gauge_right;
    int label_bottom_base;

    void OtDrawTrailConditionGaugeDirect_0042ad80_20260605_RealCpp(
        HDC_0042ad80_20260605 dc);
    void OtDrawTrailConditionGaugePtrCalls_0042ad80_20260605_RealCpp(
        HDC_0042ad80_20260605 dc);
    void OtDrawTrailConditionGaugeRegisterSchedule_0042ad80_20260605_RealCpp(
        HDC_0042ad80_20260605 dc);
    void OtDrawTrailConditionGaugePtrRegister_0042ad80_20260605_RealCpp(
        HDC_0042ad80_20260605 dc);
    void OtDrawTrailConditionGaugeOldPenRegister_0042ad80_20260605_RealCpp(
        HDC_0042ad80_20260605 dc);
};
#pragma pack(pop)

extern "C" JourneyState_0042ad80_20260605* g_journeyState_0042ad80_20260605 = 0;
extern "C" void* g_resourceModule_0042ad80_20260605 = 0;
extern "C" HBRUSH_0042ad80_20260605 g_statusPanelBrush_0042ad80_20260605 = 0;
extern "C" HGDIOBJ_0042ad80_20260605 g_statusPanelFont_0042ad80_20260605 = 0;

// Retained as source-shape ballast; the caption closure showed VC4 can change
// allocation when otherwise-unused import-pointer declarations are removed.
extern "C" int (__stdcall *PTR_FillRect_0042ad80_20260605)(
    HDC_0042ad80_20260605 dc,
    const void* rect,
    HBRUSH_0042ad80_20260605 brush) = 0;
extern "C" COLORREF_0042ad80_20260605 (__stdcall *PTR_SetTextColor_0042ad80_20260605)(
    HDC_0042ad80_20260605 dc,
    COLORREF_0042ad80_20260605 color) = 0;
extern "C" int (__stdcall *PTR_LoadStringA_0042ad80_20260605)(
    void* module,
    unsigned int resource_id,
    char* buffer,
    int buffer_length) = 0;

typedef int (__stdcall *DeleteObjectFn_0042ad80_20260605)(
    HGDIOBJ_0042ad80_20260605 object);
typedef int (__stdcall *LoadStringAFn_0042ad80_20260605)(
    void* module,
    unsigned int resource_id,
    char* buffer,
    int buffer_length);

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailConditionGaugeState_0042ad80_20260605::
    OtDrawTrailConditionGaugeDirect_0042ad80_20260605_RealCpp(
        HDC_0042ad80_20260605 dc)
{
    register TrailConditionGaugeState_0042ad80_20260605* state = this;
    register HDC_0042ad80_20260605 device_context = dc;
    HPEN_0042ad80_20260605 pen;
    HGDIOBJ_0042ad80_20260605 old_pen;
    HGDIOBJ_0042ad80_20260605 old_font;
    COLORREF_0042ad80_20260605 old_color;
    COLORREF_0042ad80_20260605 condition_color;
    short condition;
    Rect_0042ad80_20260605 label_rect;
    char condition_text[40];

    state->gauge_bitmap.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        device_context,
        0,
        0);

    pen = CreatePen(0, 2, 0x01000029ul);
    old_pen = SelectObject(device_context, pen);
    MoveToEx(
        device_context,
        state->gauge_left + ((state->gauge_right - state->gauge_left) / 2) -
            1,
        state->gauge_top + 0x2d,
        0);
    LineTo(
        device_context,
        state->gauge_left + ((state->gauge_right - state->gauge_left) / 2) -
            1,
        state->gauge_top +
            (9 -
             static_cast<int>(g_journeyState_0042ad80_20260605->condition_id)) *
                5);
    SelectObject(device_context, old_pen);
    DeleteObject(pen);

    old_font = SelectObject(device_context, g_statusPanelFont_0042ad80_20260605);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int i = 0; i < 10; ++i) {
        clear[i] = 0;
    }

    LoadStringA(
        g_resourceModule_0042ad80_20260605,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_0042ad80_20260605->condition_id) +
            0x80),
        condition_text,
        0x27);

    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = state->label_bottom_base + 5;
    label_rect.bottom = state->label_bottom_base + 0x16;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80_20260605);

    condition = g_journeyState_0042ad80_20260605->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        condition_color = 0x000000fful;
    }
    else if (condition == 4) {
        condition_color = 0x0000007ful;
    }
    else if (condition == 3) {
        condition_color = 0x007f00fful;
    }
    else if (condition == 2) {
        condition_color = 0x007f007ful;
    }
    else if (condition == 1) {
        condition_color = 0x007f0000ul;
    }
    else {
        condition_color = 0x00ff0000ul;
    }

    SetTextColor(device_context, condition_color);
    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    SetTextColor(device_context, old_color);
    SelectObject(device_context, old_font);
}

void TrailConditionGaugeState_0042ad80_20260605::
    OtDrawTrailConditionGaugePtrCalls_0042ad80_20260605_RealCpp(
        HDC_0042ad80_20260605 dc)
{
    register TrailConditionGaugeState_0042ad80_20260605* state = this;
    register HDC_0042ad80_20260605 device_context = dc;
    HPEN_0042ad80_20260605 pen;
    HGDIOBJ_0042ad80_20260605 old_pen;
    HGDIOBJ_0042ad80_20260605 old_font;
    COLORREF_0042ad80_20260605 old_color;
    COLORREF_0042ad80_20260605 condition_color;
    short condition;
    Rect_0042ad80_20260605 label_rect;
    char condition_text[40];

    state->gauge_bitmap.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        device_context,
        0,
        0);

    pen = CreatePen(0, 2, 0x01000029ul);
    old_pen = SelectObject(device_context, pen);
    MoveToEx(
        device_context,
        state->gauge_left + ((state->gauge_right - state->gauge_left) / 2) -
            1,
        state->gauge_top + 0x2d,
        0);
    LineTo(
        device_context,
        state->gauge_left + ((state->gauge_right - state->gauge_left) / 2) -
            1,
        state->gauge_top +
            (9 -
             static_cast<int>(g_journeyState_0042ad80_20260605->condition_id)) *
                5);
    SelectObject(device_context, old_pen);
    {
        DeleteObjectFn_0042ad80_20260605 delete_object = DeleteObject;
        delete_object(pen);
    }

    old_font = SelectObject(device_context, g_statusPanelFont_0042ad80_20260605);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int i = 0; i < 10; ++i) {
        clear[i] = 0;
    }

    {
        register LoadStringAFn_0042ad80_20260605 load_string = LoadStringA;
        load_string(
            g_resourceModule_0042ad80_20260605,
            static_cast<unsigned int>(
                static_cast<int>(
                    g_journeyState_0042ad80_20260605->condition_id) + 0x80),
            condition_text,
            0x27);
    }

    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = state->label_bottom_base + 5;
    label_rect.bottom = state->label_bottom_base + 0x16;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80_20260605);

    condition = g_journeyState_0042ad80_20260605->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        condition_color = 0x000000fful;
    }
    else if (condition == 4) {
        condition_color = 0x0000007ful;
    }
    else if (condition == 3) {
        condition_color = 0x007f00fful;
    }
    else if (condition == 2) {
        condition_color = 0x007f007ful;
    }
    else if (condition == 1) {
        condition_color = 0x007f0000ul;
    }
    else {
        condition_color = 0x00ff0000ul;
    }

    SetTextColor(device_context, condition_color);
    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    SetTextColor(device_context, old_color);
    SelectObject(device_context, old_font);
}

void TrailConditionGaugeState_0042ad80_20260605::
    OtDrawTrailConditionGaugeRegisterSchedule_0042ad80_20260605_RealCpp(
        HDC_0042ad80_20260605 dc)
{
    register TrailConditionGaugeState_0042ad80_20260605* state = this;
    register HDC_0042ad80_20260605 device_context = dc;
    register HPEN_0042ad80_20260605 pen;
    HGDIOBJ_0042ad80_20260605 old_pen;
    HGDIOBJ_0042ad80_20260605 old_font;
    COLORREF_0042ad80_20260605 old_color;
    COLORREF_0042ad80_20260605 condition_color;
    short condition;
    int marker_delta;
    int label_base;
    Rect_0042ad80_20260605 label_rect;
    char condition_text[40];

    state->gauge_bitmap.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        device_context,
        0,
        0);

    pen = CreatePen(0, 2, 0x01000029ul);
    old_pen = SelectObject(device_context, pen);
    MoveToEx(
        device_context,
        state->gauge_left + ((state->gauge_right - state->gauge_left) / 2) -
            1,
        state->gauge_top + 0x2d,
        0);
    marker_delta = 9;
    marker_delta -=
        static_cast<int>(g_journeyState_0042ad80_20260605->condition_id);
    marker_delta += marker_delta * 4;
    LineTo(
        device_context,
        state->gauge_left + ((state->gauge_right - state->gauge_left) / 2) -
            1,
        state->gauge_top + marker_delta);
    SelectObject(device_context, old_pen);
    {
        DeleteObjectFn_0042ad80_20260605 delete_object = DeleteObject;
        delete_object(pen);
    }

    old_font = SelectObject(device_context, g_statusPanelFont_0042ad80_20260605);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int i = 0; i < 10; ++i) {
        clear[i] = 0;
    }

    {
        register LoadStringAFn_0042ad80_20260605 load_string = LoadStringA;
        load_string(
            g_resourceModule_0042ad80_20260605,
            static_cast<unsigned int>(
                static_cast<int>(
                    g_journeyState_0042ad80_20260605->condition_id) + 0x80),
            condition_text,
            0x27);
    }

    label_base = state->label_bottom_base;
    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = label_base + 5;
    label_base += 0x16;
    label_rect.bottom = label_base;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80_20260605);

    condition = g_journeyState_0042ad80_20260605->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        condition_color = 0x000000fful;
    }
    else if (condition == 4) {
        condition_color = 0x0000007ful;
    }
    else if (condition == 3) {
        condition_color = 0x007f00fful;
    }
    else if (condition == 2) {
        condition_color = 0x007f007ful;
    }
    else if (condition == 1) {
        condition_color = 0x007f0000ul;
    }
    else {
        condition_color = 0x00ff0000ul;
    }

    SetTextColor(device_context, condition_color);
    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    SetTextColor(device_context, old_color);
    SelectObject(device_context, old_font);
}

void TrailConditionGaugeState_0042ad80_20260605::
    OtDrawTrailConditionGaugePtrRegister_0042ad80_20260605_RealCpp(
        HDC_0042ad80_20260605 dc)
{
    register TrailConditionGaugeState_0042ad80_20260605* state;
    register HDC_0042ad80_20260605 device_context;
    HPEN_0042ad80_20260605 pen;
    HGDIOBJ_0042ad80_20260605 old_object;
    COLORREF_0042ad80_20260605 old_color;
    short condition;
    Rect_0042ad80_20260605 label_rect;
    char condition_text[40];

    state = this;
    device_context = dc;
    state->gauge_bitmap.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        device_context,
        0,
        0);

    pen = CreatePen(0, 2, 0x01000029ul);
    old_object = SelectObject(device_context, pen);
    MoveToEx(
        device_context,
        state->gauge_left + ((state->gauge_right - state->gauge_left) / 2) -
            1,
        state->gauge_top + 0x2d,
        0);
    LineTo(
        device_context,
        state->gauge_left + ((state->gauge_right - state->gauge_left) / 2) -
            1,
        state->gauge_top +
            (9 -
             static_cast<int>(g_journeyState_0042ad80_20260605->condition_id)) *
                5);
    SelectObject(device_context, old_object);
    DeleteObject(pen);

    old_object = SelectObject(device_context, g_statusPanelFont_0042ad80_20260605);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 10; index != 0; --index) {
        clear[0] = 0;
        ++clear;
    }

    PTR_LoadStringA_0042ad80_20260605(
        g_resourceModule_0042ad80_20260605,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_0042ad80_20260605->condition_id) +
            0x80),
        condition_text,
        0x27);

    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = state->label_bottom_base + 5;
    label_rect.bottom = state->label_bottom_base + 0x16;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80_20260605);

    condition = g_journeyState_0042ad80_20260605->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x000000fful);
    }
    else if (condition == 4) {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x0000007ful);
    }
    else if (condition == 3) {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x007f00fful);
    }
    else if (condition == 2) {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x007f007ful);
    }
    else if (condition == 1) {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x007f0000ul);
    }
    else {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x00ff0000ul);
    }

    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    PTR_SetTextColor_0042ad80_20260605(device_context, old_color);
    SelectObject(device_context, old_object);
}

void TrailConditionGaugeState_0042ad80_20260605::
    OtDrawTrailConditionGaugeOldPenRegister_0042ad80_20260605_RealCpp(
        HDC_0042ad80_20260605 dc)
{
    register TrailConditionGaugeState_0042ad80_20260605* state;
    register HDC_0042ad80_20260605 device_context;
    register HGDIOBJ_0042ad80_20260605 old_pen;
    register HPEN_0042ad80_20260605 pen;
    HGDIOBJ_0042ad80_20260605 old_font;
    COLORREF_0042ad80_20260605 old_color;
    short condition;
    Rect_0042ad80_20260605 label_rect;
    char condition_text[40];

    state = this;
    device_context = dc;
    state->gauge_bitmap.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        device_context,
        0,
        0);

    pen = CreatePen(0, 2, 0x01000029ul);
    old_pen = SelectObject(device_context, pen);
    MoveToEx(
        device_context,
        state->gauge_left + ((state->gauge_right - state->gauge_left) / 2) -
            1,
        state->gauge_top + 0x2d,
        0);
    LineTo(
        device_context,
        state->gauge_left + ((state->gauge_right - state->gauge_left) / 2) -
            1,
        state->gauge_top +
            (9 -
             static_cast<int>(g_journeyState_0042ad80_20260605->condition_id)) *
                5);
    SelectObject(device_context, old_pen);
    {
        DeleteObjectFn_0042ad80_20260605 delete_object = DeleteObject;
        delete_object(pen);
    }

    old_font = SelectObject(device_context, g_statusPanelFont_0042ad80_20260605);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 10; index != 0; --index) {
        clear[0] = 0;
        ++clear;
    }

    PTR_LoadStringA_0042ad80_20260605(
        g_resourceModule_0042ad80_20260605,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_0042ad80_20260605->condition_id) +
            0x80),
        condition_text,
        0x27);

    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = state->label_bottom_base + 5;
    label_rect.bottom = state->label_bottom_base + 0x16;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80_20260605);

    condition = g_journeyState_0042ad80_20260605->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x000000fful);
    }
    else if (condition == 4) {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x0000007ful);
    }
    else if (condition == 3) {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x007f00fful);
    }
    else if (condition == 2) {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x007f007ful);
    }
    else if (condition == 1) {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x007f0000ul);
    }
    else {
        PTR_SetTextColor_0042ad80_20260605(device_context, 0x00ff0000ul);
    }

    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    PTR_SetTextColor_0042ad80_20260605(device_context, old_color);
    SelectObject(device_context, old_font);
}

#pragma optimize("", on)

#endif
