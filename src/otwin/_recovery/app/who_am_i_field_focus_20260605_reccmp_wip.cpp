// Isolated reccmp probes for FUN_00429a70 / Who Am I field-focus paint.
//
// Default-disabled so normal candidate builds do not add active WIP symbols.
// Enable only for focused comparison builds:
//   -ExtraCompileFlags /DOTWIN_ENABLE_WHO_AM_I_FIELD_FOCUS_20260605_RECCMP=1

#if defined(OTWIN_ENABLE_WHO_AM_I_FIELD_FOCUS_20260605_RECCMP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_00429a70;
typedef void* HDC_00429a70;
typedef void* HGDIOBJ_00429a70;
typedef void* HPALETTE_00429a70;
typedef void* HPEN_00429a70;
typedef long LONG_00429a70;
typedef unsigned long COLORREF_00429a70;
typedef HPEN_00429a70 (__stdcall* CreatePenFn_00429a70)(
    int style,
    int width,
    COLORREF_00429a70 color);

struct Point_00429a70 {
    long x;
    long y;
};

struct Rect_00429a70 {
    long left;
    long top;
    long right;
    long bottom;
};

struct TextMetricA_00429a70 {
    long tmHeight;
    long tmAscent;
    long tmDescent;
    long tmInternalLeading;
    long tmExternalLeading;
    long tmAveCharWidth;
    long tmMaxCharWidth;
    long tmWeight;
    unsigned char tmItalic;
    unsigned char tmUnderlined;
    unsigned char tmStruckOut;
    unsigned char tmFirstChar;
    unsigned char tmLastChar;
    unsigned char tmDefaultChar;
    unsigned char tmBreakChar;
    unsigned char tmPitchAndFamily;
    unsigned char tmCharSet;
    long tmOverhang;
    long tmDigitizedAspectX;
    long tmDigitizedAspectY;
};

struct PaintStruct_00429a70 {
    HDC_00429a70 hdc;
    int erase;
    Rect_00429a70 paint_rect;
    int restore;
    int inc_update;
    unsigned char rgb_reserved[32];
};

struct IndexedBitmapWidth_00429a70 {
    unsigned long size;
    int width;
};

struct PositionedBitmap_0040b7b0_Semantic {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;
    IndexedBitmapWidth_00429a70* bitmap_info;
    unsigned char* indexed_pixels;
    short x;
    short y;
    short width;
    short height;
    int x_mirror;
    int y_mirror;
    int right;
    int bottom;

    int OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        void* dc,
        int source_x,
        int source_y);
};

struct WhoAmIFieldFocusState_00429a70 {
    char reserved_000[0xf0];
    PositionedBitmap_0040b7b0_Semantic backdrop;
};

struct WhoAmIFieldFocusLocals_00429a70 {
    Point_00429a70 point;
    int top;
    int left;
    Rect_00429a70 rect;
    HGDIOBJ_00429a70 old_object;
    int gap_88;
    int gap_84;
    int gap_80;
    int bottom;
    TextMetricA_00429a70 metrics;
    PaintStruct_00429a70 paint;
};

struct WhoAmIFieldFocusVolatileLocals_00429a70 {
    Point_00429a70 point;
    volatile int top;
    volatile int left;
    Rect_00429a70 rect;
    HGDIOBJ_00429a70 old_object;
    int gap_88;
    int gap_84;
    int gap_80;
    volatile int bottom;
    TextMetricA_00429a70 metrics;
    PaintStruct_00429a70 paint;
};

extern "C" HPALETTE_00429a70 DAT_004390bc;
extern "C" HGDIOBJ_00429a70 DAT_004390c0 = 0;

extern "C" __declspec(dllimport) HDC_00429a70 __stdcall BeginPaint(
    HWND_00429a70 window,
    PaintStruct_00429a70* paint);
extern "C" __declspec(dllimport) int __stdcall EndPaint(
    HWND_00429a70 window,
    const PaintStruct_00429a70* paint);
extern "C" __declspec(dllimport) HPALETTE_00429a70 __stdcall SelectPalette(
    HDC_00429a70 dc,
    HPALETTE_00429a70 palette,
    int force_background);
extern "C" __declspec(dllimport) int __stdcall UnrealizeObject(
    HGDIOBJ_00429a70 object);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    HDC_00429a70 dc);
extern "C" __declspec(dllimport) LONG_00429a70 __stdcall GetWindowLongA(
    HWND_00429a70 window,
    int index);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    HWND_00429a70 window,
    Rect_00429a70* rect);
extern "C" __declspec(dllimport) int __stdcall GetTextMetricsA(
    HDC_00429a70 dc,
    TextMetricA_00429a70* metrics);
extern "C" __declspec(dllimport) HWND_00429a70 __stdcall GetDlgItem(
    HWND_00429a70 dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(
    HWND_00429a70 window,
    Rect_00429a70* rect);
extern "C" __declspec(dllimport) int __stdcall ScreenToClient(
    HWND_00429a70 window,
    Point_00429a70* point);
extern "C" __declspec(dllimport) HPEN_00429a70 __stdcall CreatePen(
    int style,
    int width,
    COLORREF_00429a70 color);
extern "C" __declspec(dllimport) HGDIOBJ_00429a70 __stdcall SelectObject(
    HDC_00429a70 dc,
    HGDIOBJ_00429a70 object);
extern "C" __declspec(dllimport) int __stdcall Rectangle(
    HDC_00429a70 dc,
    int left,
    int top,
    int right,
    int bottom);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(
    HGDIOBJ_00429a70 object);
extern "C" __declspec(dllimport) HWND_00429a70 __stdcall GetActiveWindow();
extern "C" __declspec(dllimport) int __stdcall IsChild(
    HWND_00429a70 parent,
    HWND_00429a70 child);
extern "C" __declspec(dllimport) HWND_00429a70 __stdcall SetFocus(
    HWND_00429a70 window);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl
OtWhoAmIFieldFocus_00029a70_20260605_ReccmpFirstDirectPenWip(
    HWND_00429a70 dialog)
{
    WhoAmIFieldFocusVolatileLocals_00429a70 locals;

    register HWND_00429a70 window = dialog;
    register HDC_00429a70 dc = BeginPaint(window, &locals.paint);

    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    {
        register PositionedBitmap_0040b7b0_Semantic* backdrop =
            &((WhoAmIFieldFocusState_00429a70*)GetWindowLongA(window, 8))->
                backdrop;
        backdrop->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
    }

    GetClientRect(window, &locals.rect);
    GetTextMetricsA(dc, &locals.metrics);

    GetWindowRect(GetDlgItem(window, 0x51f), &locals.rect);
    locals.point.x = locals.rect.left;
    locals.point.y = locals.rect.top;
    ScreenToClient(window, &locals.point);
    locals.left = locals.point.x;
    locals.left -= locals.metrics.tmMaxCharWidth / 2;
    locals.top = locals.point.y;
    locals.top -= locals.metrics.tmHeight / 4;

    GetWindowRect(GetDlgItem(window, 0x526), &locals.rect);
    locals.point.y = locals.rect.bottom;
    ScreenToClient(window, &locals.point);
    locals.bottom = locals.point.y + locals.metrics.tmHeight / 4;

    GetWindowRect(GetDlgItem(window, 0x131), &locals.rect);
    locals.point.x = locals.rect.right + locals.metrics.tmMaxCharWidth / 2;
    ScreenToClient(window, &locals.point);

    {
        register long right = locals.point.x;
        HPEN_00429a70 pen = CreatePen(0, 2, 0);

        locals.old_object = SelectObject(dc, pen);
        SelectObject(dc, DAT_004390c0);
        Rectangle(dc, locals.left, locals.top, right, locals.bottom);
        SelectObject(dc, locals.old_object);
        DeleteObject(pen);
    }

    {
        register HWND_00429a70 active_window = GetActiveWindow();

        if (IsChild(window, active_window) == 0) {
            active_window = GetActiveWindow();
            if (active_window != window) {
                goto done;
            }
        }
    }

    SetFocus(GetDlgItem(window, 0x528));

done:
    EndPaint(window, &locals.paint);
}

extern "C" void __cdecl
OtWhoAmIFieldFocus_00029a70_20260605_ReccmpWarmupIndirectPenWip(
    HWND_00429a70 dialog)
{
    WhoAmIFieldFocusLocals_00429a70 locals;

    register HWND_00429a70 window = dialog;
    register HDC_00429a70 dc = BeginPaint(window, &locals.paint);

    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    {
        register PositionedBitmap_0040b7b0_Semantic* backdrop =
            &((WhoAmIFieldFocusState_00429a70*)GetWindowLongA(window, 8))->
                backdrop;
        backdrop->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
    }

    GetClientRect(window, &locals.rect);
    GetTextMetricsA(dc, &locals.metrics);

    GetWindowRect(GetDlgItem(window, 0x51f), &locals.rect);
    locals.point.x = locals.rect.left;
    locals.point.y = locals.rect.top;
    ScreenToClient(window, &locals.point);
    locals.left = locals.point.x;
    locals.left -= locals.metrics.tmMaxCharWidth / 2;
    locals.top = locals.point.y;
    locals.top -= locals.metrics.tmHeight / 4;

    GetWindowRect(GetDlgItem(window, 0x526), &locals.rect);
    locals.point.y = locals.rect.bottom;
    ScreenToClient(window, &locals.point);
    locals.bottom = locals.metrics.tmHeight / 4 + locals.point.y;

    GetWindowRect(GetDlgItem(window, 0x131), &locals.rect);
    locals.point.x = locals.rect.right + locals.metrics.tmMaxCharWidth / 2;
    ScreenToClient(window, &locals.point);

    {
        register long right = locals.point.x;
        register CreatePenFn_00429a70 create_pen = CreatePen;
        HPEN_00429a70 pen = create_pen(0, 2, 0);

        locals.old_object = SelectObject(dc, pen);
        SelectObject(dc, DAT_004390c0);
        Rectangle(dc, locals.left, locals.top, right, locals.bottom);
        SelectObject(dc, locals.old_object);
        DeleteObject(pen);
    }

    {
        register HWND_00429a70 active_window = GetActiveWindow();

        if (IsChild(window, active_window) == 0) {
            active_window = GetActiveWindow();
            if (active_window != window) {
                goto done;
            }
        }
    }

    SetFocus(GetDlgItem(window, 0x528));

done:
    EndPaint(window, &locals.paint);
}

extern "C" void __cdecl
OtWhoAmIFieldFocus_00029a70_20260605_ReccmpWarmupVolatileFnPtrWip(
    HWND_00429a70 dialog)
{
    WhoAmIFieldFocusVolatileLocals_00429a70 locals;

    register HWND_00429a70 window = dialog;
    register HDC_00429a70 dc = BeginPaint(window, &locals.paint);

    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    {
        register PositionedBitmap_0040b7b0_Semantic* backdrop =
            &((WhoAmIFieldFocusState_00429a70*)GetWindowLongA(window, 8))->
                backdrop;
        backdrop->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
    }

    GetClientRect(window, &locals.rect);
    GetTextMetricsA(dc, &locals.metrics);

    GetWindowRect(GetDlgItem(window, 0x51f), &locals.rect);
    locals.point.x = locals.rect.left;
    locals.point.y = locals.rect.top;
    ScreenToClient(window, &locals.point);
    locals.left = locals.point.x;
    locals.left -= locals.metrics.tmMaxCharWidth / 2;
    locals.top = locals.point.y;
    locals.top -= locals.metrics.tmHeight / 4;

    GetWindowRect(GetDlgItem(window, 0x526), &locals.rect);
    locals.point.y = locals.rect.bottom;
    ScreenToClient(window, &locals.point);
    locals.bottom = locals.point.y + locals.metrics.tmHeight / 4;

    GetWindowRect(GetDlgItem(window, 0x131), &locals.rect);
    locals.point.x = locals.rect.right + locals.metrics.tmMaxCharWidth / 2;
    ScreenToClient(window, &locals.point);

    {
        register long right = locals.point.x;
        volatile CreatePenFn_00429a70 create_pen = CreatePen;
        HPEN_00429a70 pen = (*create_pen)(0, 2, 0);

        locals.old_object = SelectObject(dc, pen);
        SelectObject(dc, DAT_004390c0);
        Rectangle(dc, locals.left, locals.top, right, locals.bottom);
        SelectObject(dc, locals.old_object);
        DeleteObject(pen);
    }

    {
        register HWND_00429a70 active_window = GetActiveWindow();

        if (IsChild(window, active_window) == 0) {
            active_window = GetActiveWindow();
            if (active_window != window) {
                goto done;
            }
        }
    }

    SetFocus(GetDlgItem(window, 0x528));

done:
    EndPaint(window, &locals.paint);
}

extern "C" void __cdecl
OtWhoAmIFieldFocus_00029a70_20260605_ReccmpBaselineWip(
    HWND_00429a70 dialog)
{
    WhoAmIFieldFocusVolatileLocals_00429a70 locals;

    register HWND_00429a70 window = dialog;
    register HDC_00429a70 dc = BeginPaint(window, &locals.paint);

    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    {
        register PositionedBitmap_0040b7b0_Semantic* backdrop =
            &((WhoAmIFieldFocusState_00429a70*)GetWindowLongA(window, 8))->
                backdrop;
        backdrop->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
    }

    GetClientRect(window, &locals.rect);
    GetTextMetricsA(dc, &locals.metrics);

    GetWindowRect(GetDlgItem(window, 0x51f), &locals.rect);
    locals.point.x = locals.rect.left;
    locals.point.y = locals.rect.top;
    ScreenToClient(window, &locals.point);
    locals.left = locals.point.x;
    locals.left -= locals.metrics.tmMaxCharWidth / 2;
    locals.top = locals.point.y;
    locals.top -= locals.metrics.tmHeight / 4;

    GetWindowRect(GetDlgItem(window, 0x526), &locals.rect);
    locals.point.y = locals.rect.bottom;
    ScreenToClient(window, &locals.point);
    locals.bottom = locals.point.y + locals.metrics.tmHeight / 4;

    GetWindowRect(GetDlgItem(window, 0x131), &locals.rect);
    locals.point.x = locals.rect.right + locals.metrics.tmMaxCharWidth / 2;
    ScreenToClient(window, &locals.point);

    {
        register long right = locals.point.x;
        HPEN_00429a70 pen = CreatePen(0, 2, 0);

        locals.old_object = SelectObject(dc, pen);
        SelectObject(dc, DAT_004390c0);
        Rectangle(dc, locals.left, locals.top, right, locals.bottom);
        SelectObject(dc, locals.old_object);
        DeleteObject(pen);
    }

    {
        register HWND_00429a70 active_window = GetActiveWindow();

        if (IsChild(window, active_window) == 0) {
            active_window = GetActiveWindow();
            if (active_window != window) {
                goto done;
            }
        }
    }

    SetFocus(GetDlgItem(window, 0x528));

done:
    EndPaint(window, &locals.paint);
}

extern "C" void __cdecl
OtWhoAmIFieldFocus_00029a70_20260605_ReccmpArgScheduleWip(
    HWND_00429a70 dialog)
{
    WhoAmIFieldFocusVolatileLocals_00429a70 locals;

    register HWND_00429a70 window = dialog;
    register HDC_00429a70 dc = BeginPaint(window, &locals.paint);

    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    ((WhoAmIFieldFocusState_00429a70*)GetWindowLongA(window, 8))->
        backdrop.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);

    GetClientRect(window, &locals.rect);
    GetTextMetricsA(dc, &locals.metrics);

    GetWindowRect(GetDlgItem(window, 0x51f), &locals.rect);
    locals.point.x = locals.rect.left;
    locals.point.y = locals.rect.top;
    ScreenToClient(window, &locals.point);
    locals.left = locals.point.x;
    locals.left -= locals.metrics.tmMaxCharWidth / 2;
    locals.top = locals.point.y;
    locals.top -= locals.metrics.tmHeight / 4;

    GetWindowRect(GetDlgItem(window, 0x526), &locals.rect);
    locals.point.y = locals.rect.bottom;
    ScreenToClient(window, &locals.point);

    {
        register int bottom_adjust = locals.metrics.tmHeight / 4;
        GetWindowRect(
            GetDlgItem(
                (locals.bottom = bottom_adjust + locals.point.y, window),
                0x131),
            &locals.rect);
    }

    locals.point.x = locals.rect.right + locals.metrics.tmMaxCharWidth / 2;
    ScreenToClient(window, &locals.point);

    {
        register long right = locals.point.x;
        HPEN_00429a70 pen = CreatePen(0, 2, 0);

        locals.old_object = SelectObject(dc, pen);
        SelectObject(dc, DAT_004390c0);
        {
            register int left = locals.left;
            Rectangle(dc, left, locals.top, right, locals.bottom);
        }
        SelectObject(dc, locals.old_object);
        DeleteObject(pen);
    }

    {
        register HWND_00429a70 active_window = GetActiveWindow();

        if (IsChild(window, active_window) == 0) {
            active_window = GetActiveWindow();
            if (window != active_window) {
                goto done;
            }
        }
    }

    SetFocus(GetDlgItem(window, 0x528));

done:
    EndPaint(window, &locals.paint);
}

extern "C" void __cdecl
OtWhoAmIFieldFocus_00029a70_20260605_ReccmpBottomCallWip(
    HWND_00429a70 dialog)
{
    WhoAmIFieldFocusVolatileLocals_00429a70 locals;

    register HWND_00429a70 window = dialog;
    register HDC_00429a70 dc = BeginPaint(window, &locals.paint);

    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    {
        register PositionedBitmap_0040b7b0_Semantic* backdrop =
            &((WhoAmIFieldFocusState_00429a70*)GetWindowLongA(window, 8))->
                backdrop;
        backdrop->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
    }

    GetClientRect(window, &locals.rect);
    GetTextMetricsA(dc, &locals.metrics);

    GetWindowRect(GetDlgItem(window, 0x51f), &locals.rect);
    locals.point.x = locals.rect.left;
    locals.point.y = locals.rect.top;
    ScreenToClient(window, &locals.point);
    locals.left = locals.point.x;
    locals.left -= locals.metrics.tmMaxCharWidth / 2;
    locals.top = locals.point.y;
    locals.top -= locals.metrics.tmHeight / 4;

    GetWindowRect(GetDlgItem(window, 0x526), &locals.rect);
    locals.point.y = locals.rect.bottom;
    ScreenToClient(window, &locals.point);

    GetWindowRect(
        GetDlgItem(
            (locals.bottom = locals.metrics.tmHeight / 4 + locals.point.y,
             window),
            0x131),
        &locals.rect);

    locals.point.x = locals.rect.right + locals.metrics.tmMaxCharWidth / 2;
    ScreenToClient(window, &locals.point);

    {
        register long right = locals.point.x;
        HPEN_00429a70 pen = CreatePen(0, 2, 0);

        locals.old_object = SelectObject(dc, pen);
        SelectObject(dc, DAT_004390c0);
        Rectangle(dc, locals.left, locals.top, right, locals.bottom);
        SelectObject(dc, locals.old_object);
        DeleteObject(pen);
    }

    {
        register HWND_00429a70 active_window = GetActiveWindow();

        if (IsChild(window, active_window) == 0) {
            active_window = GetActiveWindow();
            if (window != active_window) {
                goto done;
            }
        }
    }

    SetFocus(GetDlgItem(window, 0x528));

done:
    EndPaint(window, &locals.paint);
}

extern "C" void __cdecl
OtWhoAmIFieldFocus_00029a70_20260605_ReccmpRectangleTempsWip(
    HWND_00429a70 dialog)
{
    WhoAmIFieldFocusVolatileLocals_00429a70 locals;

    register HWND_00429a70 window = dialog;
    register HDC_00429a70 dc = BeginPaint(window, &locals.paint);

    SelectPalette(dc, DAT_004390bc, 0);
    UnrealizeObject(DAT_004390bc);
    RealizePalette(dc);

    {
        register PositionedBitmap_0040b7b0_Semantic* backdrop =
            &((WhoAmIFieldFocusState_00429a70*)GetWindowLongA(window, 8))->
                backdrop;
        backdrop->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
    }

    GetClientRect(window, &locals.rect);
    GetTextMetricsA(dc, &locals.metrics);

    GetWindowRect(GetDlgItem(window, 0x51f), &locals.rect);
    locals.point.x = locals.rect.left;
    locals.point.y = locals.rect.top;
    ScreenToClient(window, &locals.point);
    locals.left = locals.point.x;
    locals.left -= locals.metrics.tmMaxCharWidth / 2;
    locals.top = locals.point.y;
    locals.top -= locals.metrics.tmHeight / 4;

    GetWindowRect(GetDlgItem(window, 0x526), &locals.rect);
    locals.point.y = locals.rect.bottom;
    ScreenToClient(window, &locals.point);
    locals.bottom = locals.point.y + locals.metrics.tmHeight / 4;

    GetWindowRect(GetDlgItem(window, 0x131), &locals.rect);
    locals.point.x = locals.rect.right + locals.metrics.tmMaxCharWidth / 2;
    ScreenToClient(window, &locals.point);

    {
        register long right = locals.point.x;
        HPEN_00429a70 pen = CreatePen(0, 2, 0);

        locals.old_object = SelectObject(dc, pen);
        SelectObject(dc, DAT_004390c0);
        {
            register int bottom = locals.bottom;
            register int top = locals.top;
            register int left = locals.left;
            Rectangle(dc, left, top, right, bottom);
        }
        SelectObject(dc, locals.old_object);
        DeleteObject(pen);
    }

    {
        register HWND_00429a70 active_window = GetActiveWindow();

        if (IsChild(window, active_window) == 0) {
            active_window = GetActiveWindow();
            if (active_window != window) {
                goto done;
            }
        }
    }

    SetFocus(GetDlgItem(window, 0x528));

done:
    EndPaint(window, &locals.paint);
}

#pragma optimize("", on)

#endif
