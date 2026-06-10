// Focused semantic recovery for FUN_00401570 @ 0x00401570.
//
// Default-disabled so normal match-candidate builds keep using the current
// root drain-to-50 WIP row. Enable only for focused comparison builds:
//   /DOTWIN_ENABLE_RUNTIME_DIALOG_DISPATCH_00001570_20260605_WIP=1

#ifndef OTWIN_ENABLE_RUNTIME_DIALOG_DISPATCH_00001570_20260605_WIP
#define OTWIN_ENABLE_RUNTIME_DIALOG_DISPATCH_00001570_20260605_WIP 0
#endif

#if OTWIN_ENABLE_RUNTIME_DIALOG_DISPATCH_00001570_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")

extern "C" __declspec(dllimport) void* __stdcall BeginPaint(
    void* window,
    void* paint);
extern "C" __declspec(dllimport) int __stdcall EndPaint(
    void* window,
    void* paint);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    void* window,
    void* rect);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(
    void* window,
    void* rect);
extern "C" __declspec(dllimport) void* __stdcall GetParent(void* window);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(
    void* window,
    void* point);
extern "C" __declspec(dllimport) void* __stdcall GetDC(void* window);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(
    void* window,
    void* dc);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(
    void* window,
    int index);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(
    void* window,
    int index,
    long value);
extern "C" __declspec(dllimport) int __stdcall GetUpdateRect(
    void* window,
    void* rect,
    int erase);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    void* window,
    void* insert_after,
    int x,
    int y,
    int width,
    int height,
    unsigned int flags);
extern "C" __declspec(dllimport) void* __stdcall GetDlgItem(
    void* dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall IsWindow(void* window);
extern "C" __declspec(dllimport) void* __stdcall SetFocus(void* window);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    void* window,
    const char* text);
extern "C" __declspec(dllimport) unsigned long __stdcall GetDialogBaseUnits();
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void* window,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int exit_code);
extern "C" __declspec(dllimport) int __stdcall EndDialog(
    void* dialog,
    int result);

extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    void* dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    void* dc);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    void* dc,
    int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(
    void* dc,
    unsigned long color);
extern "C" __declspec(dllimport) int __stdcall DrawTextA(
    void* dc,
    const char* text,
    int text_length,
    void* rect,
    unsigned int format);
extern "C" __declspec(dllimport) int __stdcall GetTextMetricsA(
    void* dc,
    void* metrics);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(
    void* dc,
    void* object);
extern "C" __declspec(dllimport) int __stdcall FillRect(
    void* dc,
    const void* rect,
    void* brush);

extern "C" void* __fastcall OtInitPositionedBitmap_RealCpp(void* bitmap);
extern "C" void __fastcall OtFreePositionedBitmap_RealCpp(void* bitmap);
extern "C" int __fastcall OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
    void* bitmap,
    void* dc,
    int source_x,
    int source_y);
extern "C" void __cdecl OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
    void* dialog,
    int control_id,
    int dialog_unit_width,
    int dialog_unit_height);
extern "C" void __cdecl OtResizeControl_RealCpp(
    void* dialog,
    int control_id,
    int width,
    int height);

extern void* __cdecl operator new(unsigned int bytes);
extern void __cdecl operator delete(void* block);

extern "C" void* DAT_004390a8 = 0;
extern "C" void* DAT_004390bc;
extern "C" void* DAT_004390c0 = 0;
extern "C" void* DAT_004390d4 = 0;
extern "C" int DAT_00439048 = 0;
extern "C" const char* DAT_0043b4a0 = 0;
extern "C" const char* DAT_0043b4a4 = 0;
extern "C" unsigned int DAT_0043b4a8 = 0;

extern "C" const char g_runtimeDialogAllocMessage_00401570_20260605[] =
    "Can't allocate local memory";
extern "C" const char g_runtimeDialogAllocCaption_00401570_20260605[] =
    "OTMsgInfo";

#pragma pack(push, 1)
struct OtRect_00401570_20260605 {
    int left;
    int top;
    int right;
    int bottom;
};

struct OtPoint_00401570_20260605 {
    int x;
    int y;
};

struct OtPaintStruct_00401570_20260605 {
    char bytes[0x40];
};

struct OtTextMetricA_00401570_20260605 {
    int tmHeight;
    char bytes[0x34];
};

struct PositionedBitmap_0040b7b0_Semantic {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;
    void* bitmap_info;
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

struct PositionedBitmapDescriptorState_0040ba40 {
    char reserved_00[0x14];
    short width;
    short height;
    char reserved_18[0x10];

    PositionedBitmapDescriptorState_0040ba40();
    ~PositionedBitmapDescriptorState_0040ba40();
    int OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        void* module,
        short descriptor_id);
};

struct RuntimeDialogBitmapState_00401570_20260605 {
    PositionedBitmapDescriptorState_0040ba40 ok_default;
    PositionedBitmapDescriptorState_0040ba40 ok_pressed;
    PositionedBitmapDescriptorState_0040ba40 yes_default;
    PositionedBitmapDescriptorState_0040ba40 yes_pressed;
    PositionedBitmapDescriptorState_0040ba40 no_default;
    PositionedBitmapDescriptorState_0040ba40 no_pressed;
};
#pragma pack(pop)

PositionedBitmapDescriptorState_0040ba40::
    PositionedBitmapDescriptorState_0040ba40()
{
    OtInitPositionedBitmap_RealCpp(this);
}

PositionedBitmapDescriptorState_0040ba40::
    ~PositionedBitmapDescriptorState_0040ba40()
{
    OtFreePositionedBitmap_RealCpp(this);
}

#pragma inline_depth(255)

static __inline void OtRuntimeDialogBlitButton_00401570_20260605(
    PositionedBitmapDescriptorState_0040ba40* bitmap,
    void* dc)
{
    ((PositionedBitmap_0040b7b0_Semantic*)bitmap)->
        OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
}

static __inline int OtRuntimeDialogPaint_00401570_20260605(void* dialog)
{
    void* dc;
    OtPaintStruct_00401570_20260605 paint;
    OtRect_00401570_20260605 client_rect;

    dc = BeginPaint(dialog, &paint);
    GetClientRect(dialog, &client_rect);
    client_rect.left += 0x0c;
    client_rect.top += 0x0c;
    client_rect.right -= 0x0c;
    SetBkMode(dc, 1);
    SetTextColor(dc, 0);
    DrawTextA(
        dc,
        DAT_0043b4a4,
        -1,
        &client_rect,
        DAT_0043b4a8 | 0x0110);
    EndPaint(dialog, &paint);
    return 1;
}

static __inline int OtRuntimeDialogErase_00401570_20260605(
    void* dialog,
    void* dc)
{
    OtRect_00401570_20260605 rect;

    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);
    if (GetUpdateRect(dialog, &rect, 0) != 0) {
        FillRect(dc, &rect, DAT_004390c0);
    }
    return 1;
}

static __inline int OtRuntimeDialogDrawButton_00401570_20260605(
    void* dialog,
    unsigned int control_id,
    long draw_item)
{
    RuntimeDialogBitmapState_00401570_20260605* state;
    void* dc;

    state = (RuntimeDialogBitmapState_00401570_20260605*)
        GetWindowLongA(dialog, 8);
    SelectPalette(*(void**)(draw_item + 0x18), DAT_004390bc, 0);
    dc = *(void**)(draw_item + 0x18);

    if (*(int*)(draw_item + 0x0c) == 1) {
        if (control_id == 0x012c) {
            OtRuntimeDialogBlitButton_00401570_20260605(
                &state->ok_default,
                dc);
            return 1;
        }
        if (control_id == 0x0134) {
            OtRuntimeDialogBlitButton_00401570_20260605(
                &state->yes_default,
                dc);
            return 1;
        }
        if (control_id == 0x0135) {
            OtRuntimeDialogBlitButton_00401570_20260605(
                &state->no_default,
                dc);
            return 1;
        }
        return 1;
    }

    if (*(int*)(draw_item + 0x0c) != 2) {
        return 1;
    }

    if ((*(unsigned char*)(draw_item + 0x10) & 1) != 0) {
        if (control_id == 0x012c) {
            OtRuntimeDialogBlitButton_00401570_20260605(
                &state->ok_pressed,
                dc);
            return 1;
        }
        if (control_id == 0x0134) {
            OtRuntimeDialogBlitButton_00401570_20260605(
                &state->yes_pressed,
                dc);
            return 1;
        }
        if (control_id == 0x0135) {
            OtRuntimeDialogBlitButton_00401570_20260605(
                &state->no_pressed,
                dc);
            return 1;
        }
        return 1;
    }

    if (control_id == 0x012c) {
        OtRuntimeDialogBlitButton_00401570_20260605(&state->ok_default, dc);
        return 1;
    }
    if (control_id == 0x0134) {
        OtRuntimeDialogBlitButton_00401570_20260605(&state->yes_default, dc);
        return 1;
    }
    if (control_id == 0x0135) {
        OtRuntimeDialogBlitButton_00401570_20260605(&state->no_default, dc);
        return 1;
    }

    return 1;
}

static __inline int OtRuntimeDialogCommand_00401570_20260605(
    void* dialog,
    unsigned int command)
{
    switch (command & 0xffff) {
    case 0x012c:
        EndDialog(dialog, 0);
        DAT_00439048 = 1;
        return 1;
    case 0x0134:
        EndDialog(dialog, 0);
        DAT_00439048 = 6;
        return 1;
    case 0x0135:
        EndDialog(dialog, 0);
        DAT_00439048 = 7;
        return 1;
    default:
        return 0;
    }
}

static __inline long OtRuntimeDialogColor_00401570_20260605(void* dc)
{
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);
    SetBkMode(dc, 1);
    SetTextColor(dc, 0);
    SelectObject(dc, DAT_004390d4);
    return (long)DAT_004390c0;
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" long __stdcall OtRuntimeDialogDispatch_00001570_20260605_Wip(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam)
{
    RuntimeDialogBitmapState_00401570_20260605* state;

    switch (message) {
    case 0x0002:
        state = (RuntimeDialogBitmapState_00401570_20260605*)
            GetWindowLongA(dialog, 8);
        if (state != 0) {
            delete state;
        }
        return 1;

    case 0x000f:
        return OtRuntimeDialogPaint_00401570_20260605(dialog);

    case 0x0014:
        return OtRuntimeDialogErase_00401570_20260605(dialog, (void*)wparam);

    case 0x002b:
        return OtRuntimeDialogDrawButton_00401570_20260605(
            dialog,
            wparam,
            lparam);

    case 0x0110: {
        void* dc;
        void* control;
        unsigned long dialog_units;
        int dialog_unit_width;
        int dialog_unit_height;
        int text_height;
        RuntimeDialogBitmapState_00401570_20260605* init_state;
        OtRect_00401570_20260605 window_rect;
        OtRect_00401570_20260605 parent_rect;
        OtRect_00401570_20260605 client_rect;
        OtRect_00401570_20260605 draw_rect;
        OtRect_00401570_20260605 control_rect;
        OtPoint_00401570_20260605 center;
        OtTextMetricA_00401570_20260605 metrics;

        GetWindowRect(dialog, &window_rect);
        GetClientRect(GetParent(dialog), &parent_rect);
        center.x = parent_rect.left +
            (parent_rect.right - parent_rect.left) / 2;
        center.y = parent_rect.top +
            (parent_rect.bottom - parent_rect.top) / 2;
        ClientToScreen(GetParent(dialog), &center);

        dc = GetDC(dialog);
        GetClientRect(dialog, &client_rect);
        draw_rect.left = 0x0c;
        draw_rect.top = 0x0c;
        draw_rect.right = client_rect.right - 0x0c;
        text_height = DrawTextA(dc, DAT_0043b4a4, -1, &draw_rect, 0x0411);
        GetTextMetricsA(dc, &metrics);
        DAT_0043b4a8 = (text_height <= metrics.tmHeight * 3);
        window_rect.bottom += text_height + 0x0c;
        ReleaseDC(dialog, dc);

        SetWindowPos(
            dialog,
            0,
            center.x + (window_rect.left - window_rect.right) / 2,
            center.y + (window_rect.top - window_rect.bottom) / 2,
            window_rect.right - window_rect.left,
            window_rect.bottom - window_rect.top,
            4);

        GetClientRect(dialog, &client_rect);
        SetWindowTextA(dialog, DAT_0043b4a0);
        dialog_units = GetDialogBaseUnits();
        dialog_unit_width = (unsigned short)dialog_units;
        dialog_unit_height = (unsigned short)(GetDialogBaseUnits() >> 16);

        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            dialog,
            0x012c,
            dialog_unit_width,
            dialog_unit_height);
        control = GetDlgItem(dialog, 0x012c);
        if (IsWindow(control) != 0) {
            GetClientRect(control, &control_rect);
            SetWindowPos(
                control,
                0,
                (client_rect.right - control_rect.right) / 2,
                client_rect.bottom - control_rect.bottom - 0x0c,
                0,
                0,
                1);
            SetFocus(GetDlgItem(dialog, 0x012c));
            SendMessageA(dialog, 0x0401, 0x012c, 0);
        }

        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            dialog,
            0x0134,
            dialog_unit_width,
            dialog_unit_height);
        control = GetDlgItem(dialog, 0x0134);
        if (IsWindow(control) != 0) {
            GetClientRect(control, &control_rect);
            SetWindowPos(
                control,
                0,
                (client_rect.right / 2) -
                    ((control_rect.right +
                        ((control_rect.right >> 31) & 3)) >> 2) -
                    control_rect.right,
                client_rect.bottom - control_rect.bottom - 0x0c,
                0,
                0,
                1);
        }

        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            dialog,
            0x0135,
            dialog_unit_width,
            dialog_unit_height);
        control = GetDlgItem(dialog, 0x0135);
        if (IsWindow(control) != 0) {
            GetClientRect(control, &control_rect);
            SetWindowPos(
                control,
                0,
                ((control_rect.right + ((control_rect.right >> 31) & 3)) >>
                    2) + client_rect.right / 2,
                client_rect.bottom - control_rect.bottom - 0x0c,
                0,
                0,
                1);
        }

        init_state = new RuntimeDialogBitmapState_00401570_20260605;
        if (init_state == 0) {
            MessageBoxA(
                GetParent(dialog),
                g_runtimeDialogAllocMessage_00401570_20260605,
                g_runtimeDialogAllocCaption_00401570_20260605,
                0);
            PostQuitMessage(0);
            return 0;
        }

        init_state->yes_default.
            OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
                DAT_004390a8,
                0x2849);
        init_state->yes_pressed.
            OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
                DAT_004390a8,
                0x284a);
        init_state->no_default.
            OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
                DAT_004390a8,
                0x284b);
        init_state->no_pressed.
            OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
                DAT_004390a8,
                0x284c);
        init_state->ok_default.
            OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
                DAT_004390a8,
                0x2826);
        init_state->ok_pressed.
            OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
                DAT_004390a8,
                0x2827);

        SetWindowLongA(dialog, 8, (long)init_state);
        OtResizeControl_RealCpp(
            dialog,
            0x012c,
            init_state->ok_default.width,
            init_state->ok_default.height);
        OtResizeControl_RealCpp(
            dialog,
            0x0135,
            init_state->no_default.width,
            init_state->no_default.height);
        OtResizeControl_RealCpp(
            dialog,
            0x0134,
            init_state->yes_default.width,
            init_state->yes_default.height);

        return 0;
    }

    case 0x0111:
        return OtRuntimeDialogCommand_00401570_20260605(dialog, wparam);

    case 0x0136:
    case 0x0138:
        return OtRuntimeDialogColor_00401570_20260605((void*)wparam);

    default:
        return 0;
    }
}

#pragma optimize("", on)

#endif
