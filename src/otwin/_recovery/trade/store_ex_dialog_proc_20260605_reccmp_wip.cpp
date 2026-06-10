// Isolated semantic recovery WIP for OtStoreExDialogProc @ 0x004096b0.
//
// Default-disabled so normal match-candidate builds keep using the current
// root scaffold WIP row. Enable for focused local byte diffs with:
//   /DOTWIN_ENABLE_STORE_EX_DIALOG_PROC_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_STORE_EX_DIALOG_PROC_20260605_RECCMP_WIP
#define OTWIN_ENABLE_STORE_EX_DIALOG_PROC_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_STORE_EX_DIALOG_PROC_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_004096b0;
typedef void* HDC_004096b0;
typedef void* HBRUSH_004096b0;
typedef void* HPALETTE_004096b0;
typedef void* HGDIOBJ_004096b0;
typedef void* HCURSOR_004096b0;
typedef unsigned int UINT_004096b0;
typedef unsigned int WPARAM_004096b0;
typedef long LPARAM_004096b0;
typedef long LONG_004096b0;
typedef unsigned long DWORD_004096b0;

typedef HCURSOR_004096b0 (__stdcall *LoadCursorAProc_004096b0)(
    void* instance,
    const void* cursor_name);
typedef HCURSOR_004096b0 (__stdcall *SetCursorProc_004096b0)(
    HCURSOR_004096b0 cursor);
typedef HPALETTE_004096b0 (__stdcall *SelectPaletteProc_004096b0)(
    HDC_004096b0 dc,
    HPALETTE_004096b0 palette,
    int force_background);
typedef int (__stdcall *UnrealizeObjectProc_004096b0)(
    HGDIOBJ_004096b0 object);
typedef unsigned int (__stdcall *RealizePaletteProc_004096b0)(
    HDC_004096b0 dc);
typedef int (__stdcall *GetClientRectProc_004096b0)(
    HWND_004096b0 window,
    void* rect);
typedef int (__stdcall *FillRectProc_004096b0)(
    HDC_004096b0 dc,
    const void* rect,
    HBRUSH_004096b0 brush);
typedef long (__stdcall *GetWindowLongAProc_004096b0)(
    HWND_004096b0 window,
    int index);
typedef DWORD_004096b0 (__stdcall *GetDialogBaseUnitsProc_004096b0)();
typedef HWND_004096b0 (__stdcall *GetParentProc_004096b0)(
    HWND_004096b0 window);
typedef int (__stdcall *GetWindowRectProc_004096b0)(
    HWND_004096b0 window,
    void* rect);
typedef int (__stdcall *ClientToScreenProc_004096b0)(
    HWND_004096b0 window,
    void* point);
typedef int (__stdcall *SetWindowPosProc_004096b0)(
    HWND_004096b0 window,
    HWND_004096b0 insert_after,
    int x,
    int y,
    int width,
    int height,
    unsigned int flags);
typedef int (__stdcall *MessageBoxAProc_004096b0)(
    HWND_004096b0 owner,
    const char* text,
    const char* caption,
    unsigned int type);
typedef void (__stdcall *PostQuitMessageProc_004096b0)(int exit_code);
typedef long (__stdcall *SetWindowLongAProc_004096b0)(
    HWND_004096b0 window,
    int index,
    long value);
typedef HWND_004096b0 (__stdcall *GetDlgItemProc_004096b0)(
    HWND_004096b0 dialog,
    int control_id);
typedef HWND_004096b0 (__stdcall *SetFocusProc_004096b0)(
    HWND_004096b0 window);
typedef long (__stdcall *SendMessageAProc_004096b0)(
    HWND_004096b0 window,
    UINT_004096b0 message,
    WPARAM_004096b0 wparam,
    LPARAM_004096b0 lparam);
typedef int (__stdcall *DestroyWindowProc_004096b0)(HWND_004096b0 window);

extern "C" __declspec(dllimport) HGDIOBJ_004096b0 __stdcall SelectObject(
    HDC_004096b0 dc,
    HGDIOBJ_004096b0 object);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    HDC_004096b0 dc,
    int mode);
extern "C" __declspec(dllimport) unsigned int __stdcall SetTextColor(
    HDC_004096b0 dc,
    unsigned int color);

extern "C" LoadCursorAProc_004096b0 PTR_LoadCursorA_004096b0 = 0;
extern "C" SetCursorProc_004096b0 PTR_SetCursor_004096b0 = 0;
extern "C" SelectPaletteProc_004096b0 PTR_SelectPalette_004096b0 = 0;
extern "C" UnrealizeObjectProc_004096b0 PTR_UnrealizeObject_004096b0 = 0;
extern "C" RealizePaletteProc_004096b0 PTR_RealizePalette_004096b0 = 0;
extern "C" GetClientRectProc_004096b0 PTR_GetClientRect_004096b0 = 0;
extern "C" FillRectProc_004096b0 PTR_FillRect_004096b0 = 0;
extern "C" GetWindowLongAProc_004096b0 PTR_GetWindowLongA_004096b0 = 0;
extern "C" GetDialogBaseUnitsProc_004096b0
    PTR_GetDialogBaseUnits_004096b0 = 0;
extern "C" GetParentProc_004096b0 PTR_GetParent_004096b0 = 0;
extern "C" GetWindowRectProc_004096b0 PTR_GetWindowRect_004096b0 = 0;
extern "C" ClientToScreenProc_004096b0 PTR_ClientToScreen_004096b0 = 0;
extern "C" SetWindowPosProc_004096b0 PTR_SetWindowPos_004096b0 = 0;
extern "C" MessageBoxAProc_004096b0 PTR_MessageBoxA_004096b0 = 0;
extern "C" PostQuitMessageProc_004096b0 PTR_PostQuitMessage_004096b0 = 0;
extern "C" SetWindowLongAProc_004096b0 PTR_SetWindowLongA_004096b0 = 0;
extern "C" GetDlgItemProc_004096b0 PTR_GetDlgItem_004096b0 = 0;
extern "C" SetFocusProc_004096b0 PTR_SetFocus_004096b0 = 0;
extern "C" SendMessageAProc_004096b0 PTR_SendMessageA_004096b0 = 0;
extern "C" DestroyWindowProc_004096b0 PTR_DestroyWindow_004096b0 = 0;

extern "C" void* DAT_004390a8 = 0;
extern "C" void* DAT_004390ac;
extern "C" HPALETTE_004096b0 DAT_004390bc;
extern "C" HBRUSH_004096b0 DAT_004390c0 = 0;
extern "C" HWND_004096b0 DAT_004390cc = 0;
extern "C" HGDIOBJ_004096b0 DAT_004390d8 = 0;
extern "C" int DAT_004390e8 = 0;
extern "C" int DAT_00439100 = 0;
extern "C" int DAT_00439108 = 0;

extern "C" const char s_Unable_to_allocate_dialog_inform_00439158[] =
    "Unable to allocate dialog information.";
extern "C" const char s_matthelp_wav_004395c4[] = "matthelp.wav";
extern "C" const char s_StoreExDlgProc_004395d4[] = "StoreExDlgProc";

extern "C" void __cdecl OtScaleWindowToDialogCoords_00001370_Wip(
    HWND_004096b0 parent,
    HWND_004096b0 child,
    int dialog_unit_width,
    int dialog_unit_height);
extern "C" void __cdecl
    OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
        HWND_004096b0 dialog,
        int control_id,
        int dialog_unit_width,
        int dialog_unit_height);
extern "C" int __cdecl OtSelectDialogCursor_0040d530_RealCpp(
    int force_busy_cursor,
    void* window);
extern "C" void __cdecl OtResizeControl_RealCpp(
    HWND_004096b0 dialog,
    int control_id,
    int width,
    int height);
extern "C" void* __fastcall OtInitPositionedBitmap_RealCpp(void* bitmap);
extern "C" void __fastcall OtFreePositionedBitmap_RealCpp(void* bitmap);
extern "C" void __cdecl OtOpenWaveAudioFile_0000d110_RealCpp(
    void* owner,
    char* logical_name);
extern "C" void __cdecl OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
extern "C" void __cdecl OtStopWaveAudioDirectImport_0040d480_RealCpp();
extern "C" void __cdecl OtCloseWaveAudioDevice_0040d0a0_RealCpp();

#pragma pack(push, 1)
struct Rect_004096b0 {
    int left;
    int top;
    int right;
    int bottom;
};

struct Point_004096b0 {
    int x;
    int y;
};

struct DrawItemStruct_004096b0 {
    unsigned int control_type;
    unsigned int control_id;
    unsigned int item_id;
    unsigned int item_action;
    unsigned int item_state;
    HWND_004096b0 item_window;
    HDC_004096b0 dc;
    Rect_004096b0 item_rect;
    unsigned int item_data;
};

struct PositionedBitmapDescriptorState_004096b0 {
    char reserved_00[0x10];
    short left;
    short top;
    short width;
    short height;
    int left_int;
    int top_int;
    int right;
    int bottom;

    PositionedBitmapDescriptorState_004096b0();
    ~PositionedBitmapDescriptorState_004096b0();
    int OtLoadPositionedBitmapDescriptor_004096b0(void* module, short descriptor_id);
    void OtBlitWrappedPositionedBitmap_004096b0(HDC_004096b0 dc, int x, int y);
};

struct PositionedBitmapDescriptorState_0040ba40 {
    char reserved_00[0x10];
    short left;
    short top;
    short width;
    short height;
    int left_int;
    int top_int;
    int right;
    int bottom;

    int OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        void* module,
        short descriptor_id);
};

struct PositionedBitmap_0040b7b0_Semantic {
    int OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        void* dc,
        int x,
        int y);
};

struct StoreExDialogState_004096b0 {
    PositionedBitmapDescriptorState_004096b0 control_132_up;
    PositionedBitmapDescriptorState_004096b0 control_132_down;
    PositionedBitmapDescriptorState_004096b0 control_133_up;
    PositionedBitmapDescriptorState_004096b0 control_133_down;
    PositionedBitmapDescriptorState_004096b0 control_300_up;
    PositionedBitmapDescriptorState_004096b0 control_300_down;
};
#pragma pack(pop)

PositionedBitmapDescriptorState_004096b0::
    PositionedBitmapDescriptorState_004096b0()
{
    OtInitPositionedBitmap_RealCpp(this);
}

PositionedBitmapDescriptorState_004096b0::
    ~PositionedBitmapDescriptorState_004096b0()
{
    OtFreePositionedBitmap_RealCpp(this);
}

int PositionedBitmapDescriptorState_004096b0::
    OtLoadPositionedBitmapDescriptor_004096b0(void* module, short descriptor_id)
{
    return ((PositionedBitmapDescriptorState_0040ba40*)this)
        ->OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
            module,
            descriptor_id);
}

void PositionedBitmapDescriptorState_004096b0::
    OtBlitWrappedPositionedBitmap_004096b0(
        HDC_004096b0 dc,
        int x,
        int y)
{
    ((PositionedBitmap_0040b7b0_Semantic*)this)
        ->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, x, y);
}

static HBRUSH_004096b0 __cdecl OtStoreExDialogPaintButton_004096b0(
    HWND_004096b0 dialog,
    unsigned int control_id,
    long draw_item)
{
    StoreExDialogState_004096b0* state;
    DrawItemStruct_004096b0* draw;

    draw = (DrawItemStruct_004096b0*)draw_item;
    PTR_SelectPalette_004096b0(draw->dc, DAT_004390bc, 0);
    PTR_RealizePalette_004096b0(draw->dc);
    state = (StoreExDialogState_004096b0*)PTR_GetWindowLongA_004096b0(
        dialog,
        8);

    if (draw->item_action == 1) {
        if (control_id == 300) {
            state->control_300_up.OtBlitWrappedPositionedBitmap_004096b0(
                draw->dc,
                0,
                0);
        } else if (control_id == 0x132) {
            state->control_132_up.OtBlitWrappedPositionedBitmap_004096b0(
                draw->dc,
                0,
                0);
        } else if (control_id == 0x133) {
            state->control_133_up.OtBlitWrappedPositionedBitmap_004096b0(
                draw->dc,
                0,
                0);
        }
    } else if (draw->item_action == 2) {
        if ((draw->item_state & 1) == 0) {
            if (control_id == 300) {
                state->control_300_up.OtBlitWrappedPositionedBitmap_004096b0(
                    draw->dc,
                    0,
                    0);
            }
            if (control_id == 0x132) {
                state->control_132_up.OtBlitWrappedPositionedBitmap_004096b0(
                    draw->dc,
                    0,
                    0);
            }
            if (control_id == 0x133) {
                state->control_133_up.OtBlitWrappedPositionedBitmap_004096b0(
                    draw->dc,
                    0,
                    0);
            }
        } else {
            if (control_id == 300) {
                state->control_300_down.OtBlitWrappedPositionedBitmap_004096b0(
                    draw->dc,
                    0,
                    0);
            }
            if (control_id == 0x132) {
                state->control_132_down.OtBlitWrappedPositionedBitmap_004096b0(
                    draw->dc,
                    0,
                    0);
            }
            if (control_id == 0x133) {
                state->control_133_down.OtBlitWrappedPositionedBitmap_004096b0(
                    draw->dc,
                    0,
                    0);
            }
        }
    }

    return 0;
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" HBRUSH_004096b0 __stdcall
OtStoreExDialogProc_000096b0_20260605_ReccmpWip(
    HWND_004096b0 dialog,
    UINT_004096b0 message,
    HDC_004096b0 wparam,
    LPARAM_004096b0 lparam)
{
    Rect_004096b0 client_rect;
    Point_004096b0 center_point;
    Rect_004096b0 window_rect;
    StoreExDialogState_004096b0* state;
    unsigned int command_id;
    unsigned int dialog_unit_width;
    unsigned int dialog_unit_height;

    if (message < 0x15) {
        if (message == 0x14) {
            DAT_00439100 = 1;
            PTR_SetCursor_004096b0(
                PTR_LoadCursorA_004096b0(0, (const void*)0x7f02));
            PTR_SelectPalette_004096b0(wparam, DAT_004390bc, 0);
            PTR_UnrealizeObject_004096b0(DAT_004390bc);
            PTR_RealizePalette_004096b0(wparam);
            PTR_GetClientRect_004096b0(dialog, &window_rect);
            PTR_FillRect_004096b0(wparam, &window_rect, DAT_004390c0);
            DAT_00439100 = 0;
            PTR_SetCursor_004096b0(
                PTR_LoadCursorA_004096b0(0, (const void*)0x7f00));
            return (HBRUSH_004096b0)1;
        }

        if (message != 2) {
            return 0;
        }

        state = (StoreExDialogState_004096b0*)
            PTR_GetWindowLongA_004096b0(dialog, 8);
        if (state != 0) {
            delete state;
        }
        if (DAT_00439108 != 0 && DAT_004390e8 != 0) {
            OtCloseWaveAudioDevice_0040d0a0_RealCpp();
        }
        return (HBRUSH_004096b0)1;
    }

    if (message < 0x2c) {
        if (message != 0x2b) {
            if (message == 0x20) {
                return (HBRUSH_004096b0)OtSelectDialogCursor_0040d530_RealCpp(
                    DAT_00439100,
                    wparam);
            }
            return 0;
        }

        return OtStoreExDialogPaintButton_004096b0(
            dialog,
            (unsigned int)wparam,
            lparam);
    }

    state = (StoreExDialogState_004096b0*)DAT_004390e8;

    if (message < 0x139) {
        if (message == 0x138) {
            PTR_SelectPalette_004096b0(wparam, DAT_004390bc, 0);
            PTR_RealizePalette_004096b0(wparam);
            SelectObject(wparam, DAT_004390d8);
            SetBkMode(wparam, 1);
            SetTextColor(wparam, 0);
            return DAT_004390c0;
        }

        if (message == 0x110) {
            DAT_00439100 = 1;
            PTR_SetCursor_004096b0(
                PTR_LoadCursorA_004096b0(0, (const void*)0x7f02));
            DAT_004390cc = dialog;
            dialog_unit_width =
                (unsigned short)PTR_GetDialogBaseUnits_004096b0();
            dialog_unit_height = PTR_GetDialogBaseUnits_004096b0() >> 16;
            OtScaleWindowToDialogCoords_00001370_Wip(
                PTR_GetParent_004096b0(dialog),
                dialog,
                dialog_unit_width,
                dialog_unit_height);
            PTR_GetWindowRect_004096b0(dialog, &window_rect);
            PTR_GetClientRect_004096b0(
                PTR_GetParent_004096b0(dialog),
                &client_rect);
            center_point.x =
                client_rect.left + (client_rect.right - client_rect.left) / 2;
            center_point.y =
                client_rect.top + (client_rect.bottom - client_rect.top) / 2;
            PTR_ClientToScreen_004096b0(
                PTR_GetParent_004096b0(dialog),
                &center_point);
            PTR_SetWindowPos_004096b0(
                dialog,
                0,
                center_point.x + (window_rect.left - window_rect.right) / 2,
                center_point.y + (window_rect.top - window_rect.bottom) / 2,
                window_rect.right - window_rect.left,
                window_rect.bottom - window_rect.top,
                4);
            OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
                dialog,
                0x640,
                dialog_unit_width,
                dialog_unit_height);
            OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
                dialog,
                0x641,
                dialog_unit_width,
                dialog_unit_height);
            OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
                dialog,
                0x642,
                dialog_unit_width,
                dialog_unit_height);
            OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
                dialog,
                0x643,
                dialog_unit_width,
                dialog_unit_height);
            OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
                dialog,
                0x132,
                dialog_unit_width,
                dialog_unit_height);
            OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
                dialog,
                0x133,
                dialog_unit_width,
                dialog_unit_height);
            OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
                dialog,
                300,
                dialog_unit_width,
                dialog_unit_height);

            state = new StoreExDialogState_004096b0;

            if (state == 0) {
                PTR_MessageBoxA_004096b0(
                    PTR_GetParent_004096b0(dialog),
                    s_Unable_to_allocate_dialog_inform_00439158,
                    s_StoreExDlgProc_004395d4,
                    0);
                PTR_PostQuitMessage_004096b0(0);
                return 0;
            }

            if (DAT_00439108 != 0) {
                state->control_132_up.OtLoadPositionedBitmapDescriptor_004096b0(
                    DAT_004390a8,
                    0x282c);
                state->control_132_down.OtLoadPositionedBitmapDescriptor_004096b0(
                    DAT_004390a8,
                    0x282d);
                state->control_133_up.OtLoadPositionedBitmapDescriptor_004096b0(
                    DAT_004390a8,
                    0x282e);
                state->control_133_down.OtLoadPositionedBitmapDescriptor_004096b0(
                    DAT_004390a8,
                    0x282f);
                OtResizeControl_RealCpp(
                    dialog,
                    0x132,
                    state->control_132_up.width,
                    state->control_132_up.height);
                OtResizeControl_RealCpp(
                    dialog,
                    0x133,
                    state->control_133_up.width,
                    state->control_133_up.height);
            }
            state->control_300_up.OtLoadPositionedBitmapDescriptor_004096b0(
                DAT_004390a8,
                0x2826);
            state->control_300_down.OtLoadPositionedBitmapDescriptor_004096b0(
                DAT_004390a8,
                0x2827);
            OtResizeControl_RealCpp(
                dialog,
                300,
                state->control_300_up.width,
                state->control_300_up.height);
            PTR_SetWindowLongA_004096b0(dialog, 8, (long)state);
            PTR_SetFocus_004096b0(PTR_GetDlgItem_004096b0(dialog, 300));
            PTR_SendMessageA_004096b0(dialog, 0x401, 300, 0);
            return 0;
        }

        if (message != 0x111) {
            return 0;
        }

        command_id = (unsigned int)wparam & 0xffff;
        if (command_id == 300) {
            PTR_DestroyWindow_004096b0(dialog);
            DAT_004390cc = 0;
        } else if (command_id == 0x132) {
            if (DAT_004390e8 != 0) {
                OtOpenWaveAudioFile_0000d110_RealCpp(
                    dialog,
                    (char*)s_matthelp_wav_004395c4);
                OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
            }
        } else if (command_id == 0x133) {
            if (DAT_004390e8 != 0) {
                OtStopWaveAudioDirectImport_0040d480_RealCpp();
            }
        }

        return (HBRUSH_004096b0)1;
    }

    if (message < 0x464) {
        return 0;
    }

    if (message < 0x466) {
        if (DAT_00439108 == 0) {
            return (HBRUSH_004096b0)1;
        }
    } else {
        state = (StoreExDialogState_004096b0*)DAT_00439108;
        if (message != 0x469) {
            return 0;
        }
    }

    if (state != 0) {
        OtStopWaveAudioDirectImport_0040d480_RealCpp();
    }

    return (HBRUSH_004096b0)1;
}

#pragma optimize("", on)

#endif
