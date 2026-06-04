// Source-only semantic WIP for OtDrawTrailConditionGauge @ 0x0042ad80.
//
// Kept disabled by default so accepted manifest rows and link order remain
// stable. Define OTWIN_ENABLE_DRAW_TRAIL_CONDITION_GAUGE_20260603_WIP for
// focused source-shape experiments.

#if defined(OTWIN_ENABLE_DRAW_TRAIL_CONDITION_GAUGE_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HDC_0042ad80;
typedef void* HGDIOBJ_0042ad80;
typedef void* HPEN_0042ad80;
typedef void* HBRUSH_0042ad80;
typedef unsigned long COLORREF_0042ad80;

extern "C" __declspec(dllimport) HPEN_0042ad80 __stdcall CreatePen(
    int style,
    int width,
    COLORREF_0042ad80 color);
extern "C" __declspec(dllimport) HGDIOBJ_0042ad80 __stdcall SelectObject(
    HDC_0042ad80 dc,
    HGDIOBJ_0042ad80 object);
extern "C" __declspec(dllimport) int __stdcall MoveToEx(
    HDC_0042ad80 dc,
    int x,
    int y,
    void* point);
extern "C" __declspec(dllimport) int __stdcall LineTo(
    HDC_0042ad80 dc,
    int x,
    int y);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(
    HGDIOBJ_0042ad80 object);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    HDC_0042ad80 dc,
    int mode);
extern "C" __declspec(dllimport) unsigned int __stdcall SetTextAlign(
    HDC_0042ad80 dc,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* module,
    unsigned int resource_id,
    char* buffer,
    int buffer_length);
extern "C" __declspec(dllimport) int __stdcall FillRect(
    HDC_0042ad80 dc,
    const void* rect,
    HBRUSH_0042ad80 brush);
extern "C" __declspec(dllimport) COLORREF_0042ad80 __stdcall GetTextColor(
    HDC_0042ad80 dc);
extern "C" __declspec(dllimport) COLORREF_0042ad80 __stdcall SetTextColor(
    HDC_0042ad80 dc,
    COLORREF_0042ad80 color);
extern "C" __declspec(dllimport) int __stdcall TextOutA(
    HDC_0042ad80 dc,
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
        HDC_0042ad80 dc,
        int clip_x,
        int clip_y);
};

struct JourneyState_0042ad80_20260603 {
    char reserved_000[0x52];
    short condition_id;
};

struct Rect_0042ad80_20260603 {
    int left;
    int top;
    int right;
    int bottom;
};

struct TrailConditionGaugeState_0042ad80_20260603 {
    char reserved_000[0x980];
    PositionedBitmap_0040b7b0_Semantic gauge_bitmap;
    char reserved_981[0x17];
    int gauge_left;
    int gauge_top;
    int gauge_right;
    int label_bottom_base;

    void OtDrawTrailConditionGauge_0042ad80_RealCpp(HDC_0042ad80 dc);
    void OtDrawTrailConditionGaugeLiteral_0042ad80_RealCpp(HDC_0042ad80 dc);
    void OtDrawTrailConditionGaugeRegister_0042ad80_RealCpp(HDC_0042ad80 dc);
    void OtDrawTrailConditionGaugeRegisterDirect_0042ad80_RealCpp(
        HDC_0042ad80 dc);
    void OtDrawTrailConditionGaugeRegisterObject_0042ad80_RealCpp(
        HDC_0042ad80 dc);
    void OtDrawTrailConditionGaugePtrText_0042ad80_RealCpp(HDC_0042ad80 dc);
    void OtDrawTrailConditionGaugeFrameProbe_0042ad80_RealCpp(
        HDC_0042ad80 dc);
    void OtDrawTrailConditionGaugeScheduleProbe_0042ad80_RealCpp(
        HDC_0042ad80 dc);
    void OtDrawTrailConditionGaugePtrDirect_0042ad80_RealCpp(
        HDC_0042ad80 dc);
    void OtDrawTrailConditionGaugePtrRegister_0042ad80_RealCpp(
        HDC_0042ad80 dc);
};
#pragma pack(pop)

extern "C" JourneyState_0042ad80_20260603* g_journeyState_0042ad80 = 0;
extern "C" void* g_resourceModule_0042ad80 = 0;
extern "C" HBRUSH_0042ad80 g_statusPanelBrush_0042ad80 = 0;
extern "C" HGDIOBJ_0042ad80 g_statusPanelFont_0042ad80 = 0;

typedef int (__stdcall *DeleteObjectFn_0042ad80)(HGDIOBJ_0042ad80 object);
typedef int (__stdcall *LoadStringAFn_0042ad80)(
    void* module,
    unsigned int resource_id,
    char* buffer,
    int buffer_length);
typedef COLORREF_0042ad80 (__stdcall *SetTextColorFn_0042ad80)(
    HDC_0042ad80 dc,
    COLORREF_0042ad80 color);

extern "C" LoadStringAFn_0042ad80 PTR_LoadStringA_0042ad80 = 0;
extern "C" SetTextColorFn_0042ad80 PTR_SetTextColor_0042ad80 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailConditionGaugeState_0042ad80_20260603::
    OtDrawTrailConditionGauge_0042ad80_RealCpp(HDC_0042ad80 dc)
{
    HPEN_0042ad80 pen;
    HGDIOBJ_0042ad80 old_pen;
    HGDIOBJ_0042ad80 old_font;
    COLORREF_0042ad80 old_color;
    COLORREF_0042ad80 condition_color;
    short condition;
    Rect_0042ad80_20260603 label_rect;
    char condition_text[40];

    gauge_bitmap.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);

    pen = CreatePen(0, 2, 0x01000029ul);
    old_pen = SelectObject(dc, pen);
    MoveToEx(
        dc,
        gauge_left + ((gauge_right - gauge_left) / 2) - 1,
        gauge_top + 0x2d,
        0);
    LineTo(
        dc,
        gauge_left + ((gauge_right - gauge_left) / 2) - 1,
        gauge_top +
            ((9 -
              static_cast<int>(g_journeyState_0042ad80->condition_id)) *
             5));
    SelectObject(dc, old_pen);
    DeleteObject(pen);

    old_font = SelectObject(dc, g_statusPanelFont_0042ad80);
    SetBkMode(dc, 1);
    SetTextAlign(dc, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 0; index < 10; ++index) {
        clear[index] = 0;
    }

    LoadStringA(
        g_resourceModule_0042ad80,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_0042ad80->condition_id) + 0x80),
        condition_text,
        0x27);

    label_rect.left = gauge_left - 0x0f;
    label_rect.top = label_bottom_base + 5;
    label_rect.bottom = label_bottom_base + 0x16;
    label_rect.right = gauge_right + 0x0f;
    FillRect(dc, &label_rect, g_statusPanelBrush_0042ad80);

    condition = g_journeyState_0042ad80->condition_id;
    old_color = GetTextColor(dc);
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

    SetTextColor(dc, condition_color);
    TextOutA(
        dc,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    SetTextColor(dc, old_color);
    SelectObject(dc, old_font);
}

void TrailConditionGaugeState_0042ad80_20260603::
    OtDrawTrailConditionGaugeLiteral_0042ad80_RealCpp(HDC_0042ad80 param_2)
{
    HDC_0042ad80 device_context;
    HPEN_0042ad80 pen;
    HGDIOBJ_0042ad80 old_object;
    COLORREF_0042ad80 old_color;
    COLORREF_0042ad80 condition_color;
    short condition;
    Rect_0042ad80_20260603 label_rect;
    char condition_text[40];

    device_context = param_2;
    reinterpret_cast<PositionedBitmap_0040b7b0_Semantic*>(
        reinterpret_cast<char*>(this) + 0x980)
        ->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
            device_context,
            0,
            0);

    pen = CreatePen(0, 2, 0x01000029ul);
    old_object = SelectObject(device_context, pen);
    MoveToEx(
        device_context,
        ((this->gauge_right - this->gauge_left) / 2) + this->gauge_left - 1,
        this->gauge_top + 0x2d,
        0);
    LineTo(
        device_context,
        ((this->gauge_right - this->gauge_left) / 2) + this->gauge_left - 1,
        this->gauge_top +
            (9 -
             static_cast<int>(g_journeyState_0042ad80->condition_id)) *
                5);
    SelectObject(device_context, old_object);
    DeleteObject(pen);

    old_object = SelectObject(device_context, g_statusPanelFont_0042ad80);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 10; index != 0; --index) {
        clear[0] = 0;
        ++clear;
    }

    LoadStringA(
        g_resourceModule_0042ad80,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_0042ad80->condition_id) + 0x80),
        condition_text,
        0x27);

    label_rect.left = this->gauge_left - 0x0f;
    label_rect.top = this->label_bottom_base + 5;
    label_rect.bottom = this->label_bottom_base + 0x16;
    label_rect.right = this->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80);

    condition = g_journeyState_0042ad80->condition_id;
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
    SelectObject(device_context, old_object);
}

void TrailConditionGaugeState_0042ad80_20260603::
    OtDrawTrailConditionGaugeRegister_0042ad80_RealCpp(HDC_0042ad80 param_2)
{
    register TrailConditionGaugeState_0042ad80_20260603* state;
    register HDC_0042ad80 device_context;
    register HPEN_0042ad80 pen;
    HGDIOBJ_0042ad80 old_object;
    COLORREF_0042ad80 old_color;
    short condition;
    Rect_0042ad80_20260603 label_rect;
    char condition_text[40];

    state = this;
    device_context = param_2;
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
             static_cast<int>(g_journeyState_0042ad80->condition_id)) *
                5);
    SelectObject(device_context, old_object);
    DeleteObjectFn_0042ad80 delete_object = DeleteObject;
    delete_object(pen);

    old_object = SelectObject(device_context, g_statusPanelFont_0042ad80);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 10; index != 0; --index) {
        clear[0] = 0;
        ++clear;
    }

    LoadStringA(
        g_resourceModule_0042ad80,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_0042ad80->condition_id) + 0x80),
        condition_text,
        0x27);

    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = state->label_bottom_base + 5;
    label_rect.bottom = state->label_bottom_base + 0x16;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80);

    condition = g_journeyState_0042ad80->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        SetTextColor(device_context, 0x000000fful);
    }
    else if (condition == 4) {
        SetTextColor(device_context, 0x0000007ful);
    }
    else if (condition == 3) {
        SetTextColor(device_context, 0x007f00fful);
    }
    else if (condition == 2) {
        SetTextColor(device_context, 0x007f007ful);
    }
    else if (condition == 1) {
        SetTextColor(device_context, 0x007f0000ul);
    }
    else {
        SetTextColor(device_context, 0x00ff0000ul);
    }

    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    SetTextColor(device_context, old_color);
    SelectObject(device_context, old_object);
}

void TrailConditionGaugeState_0042ad80_20260603::
    OtDrawTrailConditionGaugeRegisterDirect_0042ad80_RealCpp(
        HDC_0042ad80 param_2)
{
    register TrailConditionGaugeState_0042ad80_20260603* state;
    register HDC_0042ad80 device_context;
    HPEN_0042ad80 pen;
    HGDIOBJ_0042ad80 old_object;
    COLORREF_0042ad80 old_color;
    short condition;
    Rect_0042ad80_20260603 label_rect;
    char condition_text[40];

    state = this;
    device_context = param_2;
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
             static_cast<int>(g_journeyState_0042ad80->condition_id)) *
                5);
    SelectObject(device_context, old_object);
    DeleteObject(pen);

    old_object = SelectObject(device_context, g_statusPanelFont_0042ad80);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 10; index != 0; --index) {
        clear[0] = 0;
        ++clear;
    }

    LoadStringA(
        g_resourceModule_0042ad80,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_0042ad80->condition_id) + 0x80),
        condition_text,
        0x27);

    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = state->label_bottom_base + 5;
    label_rect.bottom = state->label_bottom_base + 0x16;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80);

    condition = g_journeyState_0042ad80->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        SetTextColor(device_context, 0x000000fful);
    }
    else if (condition == 4) {
        SetTextColor(device_context, 0x0000007ful);
    }
    else if (condition == 3) {
        SetTextColor(device_context, 0x007f00fful);
    }
    else if (condition == 2) {
        SetTextColor(device_context, 0x007f007ful);
    }
    else if (condition == 1) {
        SetTextColor(device_context, 0x007f0000ul);
    }
    else {
        SetTextColor(device_context, 0x00ff0000ul);
    }

    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    SetTextColor(device_context, old_color);
    SelectObject(device_context, old_object);
}

void TrailConditionGaugeState_0042ad80_20260603::
    OtDrawTrailConditionGaugeRegisterObject_0042ad80_RealCpp(
        HDC_0042ad80 param_2)
{
    register TrailConditionGaugeState_0042ad80_20260603* state;
    register HDC_0042ad80 device_context;
    HPEN_0042ad80 pen;
    register HGDIOBJ_0042ad80 old_object;
    COLORREF_0042ad80 old_color;
    short condition;
    Rect_0042ad80_20260603 label_rect;
    char condition_text[40];

    state = this;
    device_context = param_2;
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
             static_cast<int>(g_journeyState_0042ad80->condition_id)) *
                5);
    SelectObject(device_context, old_object);
    DeleteObject(pen);

    old_object = SelectObject(device_context, g_statusPanelFont_0042ad80);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 10; index != 0; --index) {
        clear[0] = 0;
        ++clear;
    }

    LoadStringA(
        g_resourceModule_0042ad80,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_0042ad80->condition_id) + 0x80),
        condition_text,
        0x27);

    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = state->label_bottom_base + 5;
    label_rect.bottom = state->label_bottom_base + 0x16;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80);

    condition = g_journeyState_0042ad80->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        SetTextColor(device_context, 0x000000fful);
    }
    else if (condition == 4) {
        SetTextColor(device_context, 0x0000007ful);
    }
    else if (condition == 3) {
        SetTextColor(device_context, 0x007f00fful);
    }
    else if (condition == 2) {
        SetTextColor(device_context, 0x007f007ful);
    }
    else if (condition == 1) {
        SetTextColor(device_context, 0x007f0000ul);
    }
    else {
        SetTextColor(device_context, 0x00ff0000ul);
    }

    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    SetTextColor(device_context, old_color);
    SelectObject(device_context, old_object);
}

void TrailConditionGaugeState_0042ad80_20260603::
    OtDrawTrailConditionGaugePtrText_0042ad80_RealCpp(HDC_0042ad80 param_2)
{
    register TrailConditionGaugeState_0042ad80_20260603* state;
    register HDC_0042ad80 device_context;
    HGDIOBJ_0042ad80 old_pen;
    HPEN_0042ad80 pen;
    register HGDIOBJ_0042ad80 old_font;
    COLORREF_0042ad80 old_color;
    short condition;
    Rect_0042ad80_20260603 label_rect;
    char condition_text[40];

    state = this;
    device_context = param_2;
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
             static_cast<int>(g_journeyState_0042ad80->condition_id)) *
                5);
    SelectObject(device_context, old_pen);
    {
        DeleteObjectFn_0042ad80 delete_object = DeleteObject;
        delete_object(pen);
    }

    old_font = SelectObject(device_context, g_statusPanelFont_0042ad80);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 10; index != 0; --index) {
        clear[0] = 0;
        ++clear;
    }

    {
        register LoadStringAFn_0042ad80 load_string =
            PTR_LoadStringA_0042ad80;
        load_string(
            g_resourceModule_0042ad80,
            static_cast<unsigned int>(
                static_cast<int>(g_journeyState_0042ad80->condition_id) +
                0x80),
            condition_text,
            0x27);
    }

    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = state->label_bottom_base + 5;
    label_rect.bottom = state->label_bottom_base + 0x16;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80);

    condition = g_journeyState_0042ad80->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        PTR_SetTextColor_0042ad80(device_context, 0x000000fful);
    }
    else if (condition == 4) {
        PTR_SetTextColor_0042ad80(device_context, 0x0000007ful);
    }
    else if (condition == 3) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f00fful);
    }
    else if (condition == 2) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f007ful);
    }
    else if (condition == 1) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f0000ul);
    }
    else {
        PTR_SetTextColor_0042ad80(device_context, 0x00ff0000ul);
    }

    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    PTR_SetTextColor_0042ad80(device_context, old_color);
    SelectObject(device_context, old_font);
}

void TrailConditionGaugeState_0042ad80_20260603::
    OtDrawTrailConditionGaugeFrameProbe_0042ad80_RealCpp(HDC_0042ad80 param_2)
{
    register TrailConditionGaugeState_0042ad80_20260603* state;
    register HDC_0042ad80 device_context;
    HGDIOBJ_0042ad80 old_pen;
    register HPEN_0042ad80 pen;
    register HGDIOBJ_0042ad80 old_font;
    COLORREF_0042ad80 old_color;
    short condition;
    Rect_0042ad80_20260603 label_rect;
    char condition_text[40];

    state = this;
    device_context = param_2;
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
             static_cast<int>(g_journeyState_0042ad80->condition_id)) *
                5);
    SelectObject(device_context, old_pen);
    DeleteObject(pen);

    old_font = SelectObject(device_context, g_statusPanelFont_0042ad80);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 10; index != 0; --index) {
        clear[0] = 0;
        ++clear;
    }

    LoadStringA(
        g_resourceModule_0042ad80,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_0042ad80->condition_id) + 0x80),
        condition_text,
        0x27);

    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = state->label_bottom_base + 5;
    label_rect.bottom = state->label_bottom_base + 0x16;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80);

    condition = g_journeyState_0042ad80->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        PTR_SetTextColor_0042ad80(device_context, 0x000000fful);
    }
    else if (condition == 4) {
        PTR_SetTextColor_0042ad80(device_context, 0x0000007ful);
    }
    else if (condition == 3) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f00fful);
    }
    else if (condition == 2) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f007ful);
    }
    else if (condition == 1) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f0000ul);
    }
    else {
        PTR_SetTextColor_0042ad80(device_context, 0x00ff0000ul);
    }

    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    PTR_SetTextColor_0042ad80(device_context, old_color);
    SelectObject(device_context, old_font);
}

void TrailConditionGaugeState_0042ad80_20260603::
    OtDrawTrailConditionGaugeScheduleProbe_0042ad80_RealCpp(HDC_0042ad80 param_2)
{
    register TrailConditionGaugeState_0042ad80_20260603* state;
    register HDC_0042ad80 device_context;
    HGDIOBJ_0042ad80 old_pen;
    HPEN_0042ad80 pen;
    register HGDIOBJ_0042ad80 old_font;
    COLORREF_0042ad80 old_color;
    short condition;
    int marker_delta;
    int label_base;
    Rect_0042ad80_20260603 label_rect;
    char condition_text[40];

    state = this;
    device_context = param_2;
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
    marker_delta -= static_cast<int>(g_journeyState_0042ad80->condition_id);
    marker_delta += marker_delta * 4;
    LineTo(
        device_context,
        state->gauge_left + ((state->gauge_right - state->gauge_left) / 2) -
            1,
        state->gauge_top + marker_delta);
    SelectObject(device_context, old_pen);
    {
        DeleteObjectFn_0042ad80 delete_object = DeleteObject;
        delete_object(pen);
    }

    old_font = SelectObject(device_context, g_statusPanelFont_0042ad80);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 10; index != 0; --index) {
        clear[0] = 0;
        ++clear;
    }

    {
        register LoadStringAFn_0042ad80 load_string =
            PTR_LoadStringA_0042ad80;
        load_string(
            g_resourceModule_0042ad80,
            static_cast<unsigned int>(
                static_cast<int>(g_journeyState_0042ad80->condition_id) +
                0x80),
            condition_text,
            0x27);
    }

    label_base = state->label_bottom_base;
    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = label_base + 5;
    label_base += 0x16;
    label_rect.bottom = label_base;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80);

    condition = g_journeyState_0042ad80->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        PTR_SetTextColor_0042ad80(device_context, 0x000000fful);
    }
    else if (condition == 4) {
        PTR_SetTextColor_0042ad80(device_context, 0x0000007ful);
    }
    else if (condition == 3) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f00fful);
    }
    else if (condition == 2) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f007ful);
    }
    else if (condition == 1) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f0000ul);
    }
    else {
        PTR_SetTextColor_0042ad80(device_context, 0x00ff0000ul);
    }

    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    PTR_SetTextColor_0042ad80(device_context, old_color);
    SelectObject(device_context, old_font);
}

void TrailConditionGaugeState_0042ad80_20260603::
    OtDrawTrailConditionGaugePtrDirect_0042ad80_RealCpp(HDC_0042ad80 dc)
{
    HPEN_0042ad80 pen;
    HGDIOBJ_0042ad80 old_pen;
    HGDIOBJ_0042ad80 old_font;
    COLORREF_0042ad80 old_color;
    short condition;
    Rect_0042ad80_20260603 label_rect;
    char condition_text[40];

    gauge_bitmap.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);

    pen = CreatePen(0, 2, 0x01000029ul);
    old_pen = SelectObject(dc, pen);
    MoveToEx(
        dc,
        gauge_left + ((gauge_right - gauge_left) / 2) - 1,
        gauge_top + 0x2d,
        0);
    LineTo(
        dc,
        gauge_left + ((gauge_right - gauge_left) / 2) - 1,
        gauge_top +
            ((9 -
              static_cast<int>(g_journeyState_0042ad80->condition_id)) *
             5));
    SelectObject(dc, old_pen);
    DeleteObject(pen);

    old_font = SelectObject(dc, g_statusPanelFont_0042ad80);
    SetBkMode(dc, 1);
    SetTextAlign(dc, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 10; index != 0; --index) {
        clear[0] = 0;
        ++clear;
    }

    PTR_LoadStringA_0042ad80(
        g_resourceModule_0042ad80,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_0042ad80->condition_id) + 0x80),
        condition_text,
        0x27);

    label_rect.left = gauge_left - 0x0f;
    label_rect.top = label_bottom_base + 5;
    label_rect.bottom = label_bottom_base + 0x16;
    label_rect.right = gauge_right + 0x0f;
    FillRect(dc, &label_rect, g_statusPanelBrush_0042ad80);

    condition = g_journeyState_0042ad80->condition_id;
    old_color = GetTextColor(dc);
    if (condition == 5) {
        PTR_SetTextColor_0042ad80(dc, 0x000000fful);
    }
    else if (condition == 4) {
        PTR_SetTextColor_0042ad80(dc, 0x0000007ful);
    }
    else if (condition == 3) {
        PTR_SetTextColor_0042ad80(dc, 0x007f00fful);
    }
    else if (condition == 2) {
        PTR_SetTextColor_0042ad80(dc, 0x007f007ful);
    }
    else if (condition == 1) {
        PTR_SetTextColor_0042ad80(dc, 0x007f0000ul);
    }
    else {
        PTR_SetTextColor_0042ad80(dc, 0x00ff0000ul);
    }

    TextOutA(
        dc,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    PTR_SetTextColor_0042ad80(dc, old_color);
    SelectObject(dc, old_font);
}

void TrailConditionGaugeState_0042ad80_20260603::
    OtDrawTrailConditionGaugePtrRegister_0042ad80_RealCpp(HDC_0042ad80 param_2)
{
    register TrailConditionGaugeState_0042ad80_20260603* state;
    register HDC_0042ad80 device_context;
    HPEN_0042ad80 pen;
    HGDIOBJ_0042ad80 old_object;
    COLORREF_0042ad80 old_color;
    short condition;
    Rect_0042ad80_20260603 label_rect;
    char condition_text[40];

    state = this;
    device_context = param_2;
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
             static_cast<int>(g_journeyState_0042ad80->condition_id)) *
                5);
    SelectObject(device_context, old_object);
    DeleteObject(pen);

    old_object = SelectObject(device_context, g_statusPanelFont_0042ad80);
    SetBkMode(device_context, 1);
    SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(condition_text);
    for (int index = 10; index != 0; --index) {
        clear[0] = 0;
        ++clear;
    }

    PTR_LoadStringA_0042ad80(
        g_resourceModule_0042ad80,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_0042ad80->condition_id) + 0x80),
        condition_text,
        0x27);

    label_rect.left = state->gauge_left - 0x0f;
    label_rect.top = state->label_bottom_base + 5;
    label_rect.bottom = state->label_bottom_base + 0x16;
    label_rect.right = state->gauge_right + 0x0f;
    FillRect(device_context, &label_rect, g_statusPanelBrush_0042ad80);

    condition = g_journeyState_0042ad80->condition_id;
    old_color = GetTextColor(device_context);
    if (condition == 5) {
        PTR_SetTextColor_0042ad80(device_context, 0x000000fful);
    }
    else if (condition == 4) {
        PTR_SetTextColor_0042ad80(device_context, 0x0000007ful);
    }
    else if (condition == 3) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f00fful);
    }
    else if (condition == 2) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f007ful);
    }
    else if (condition == 1) {
        PTR_SetTextColor_0042ad80(device_context, 0x007f0000ul);
    }
    else {
        PTR_SetTextColor_0042ad80(device_context, 0x00ff0000ul);
    }

    TextOutA(
        device_context,
        label_rect.left + ((label_rect.right - label_rect.left) / 2),
        label_rect.top,
        condition_text,
        strlen(condition_text));
    PTR_SetTextColor_0042ad80(device_context, old_color);
    SelectObject(device_context, old_object);
}

#pragma optimize("", on)

#endif
