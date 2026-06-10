// Isolated semantic recovery WIP for FUN_0041d400 / 0x0001d400.
//
// Default-disabled so normal match-candidate builds keep using the current
// root drain-to-zero WIP row. Enable with
//   /DOTWIN_ENABLE_TRAIL_DIVIDE_ROUTE_CHOICE_20260605_WIP=1
// for focused local byte diffs.

#ifndef OTWIN_ENABLE_TRAIL_DIVIDE_ROUTE_CHOICE_20260605_WIP
#define OTWIN_ENABLE_TRAIL_DIVIDE_ROUTE_CHOICE_20260605_WIP 0
#endif

#if OTWIN_ENABLE_TRAIL_DIVIDE_ROUTE_CHOICE_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0041d400_20260605;
typedef long LPARAM_0041d400_20260605;
typedef unsigned int UINT_0041d400_20260605;
typedef unsigned int WPARAM_0041d400_20260605;
typedef unsigned long DWORD_0041d400_20260605;

typedef DWORD_0041d400_20260605 (__stdcall
    *GetDialogBaseUnitsProc_0041d400_20260605)();
typedef HWND_0041d400_20260605 (__stdcall
    *GetParentProc_0041d400_20260605)(HWND_0041d400_20260605 window);
typedef int (__stdcall *GetWindowRectProc_0041d400_20260605)(
    HWND_0041d400_20260605 window,
    void* rect);
typedef int (__stdcall *GetClientRectProc_0041d400_20260605)(
    HWND_0041d400_20260605 window,
    void* rect);
typedef int (__stdcall *ClientToScreenProc_0041d400_20260605)(
    HWND_0041d400_20260605 window,
    void* point);
typedef int (__stdcall *SetWindowPosProc_0041d400_20260605)(
    HWND_0041d400_20260605 window,
    HWND_0041d400_20260605 insert_after,
    int x,
    int y,
    int width,
    int height,
    unsigned int flags);
typedef int (__stdcall *MessageBoxAProc_0041d400_20260605)(
    HWND_0041d400_20260605 owner,
    const char* text,
    const char* caption,
    unsigned int type);
typedef void (__stdcall *PostQuitMessageProc_0041d400_20260605)(
    int exit_code);
typedef long (__stdcall *SetWindowLongAProc_0041d400_20260605)(
    HWND_0041d400_20260605 window,
    int index,
    long value);
typedef HWND_0041d400_20260605 (__stdcall
    *GetDlgItemProc_0041d400_20260605)(
        HWND_0041d400_20260605 dialog,
        int control_id);
typedef HWND_0041d400_20260605 (__stdcall
    *SetFocusProc_0041d400_20260605)(HWND_0041d400_20260605 window);
typedef long (__stdcall *SendMessageAProc_0041d400_20260605)(
    HWND_0041d400_20260605 window,
    UINT_0041d400_20260605 message,
    WPARAM_0041d400_20260605 wparam,
    LPARAM_0041d400_20260605 lparam);

extern "C" GetDialogBaseUnitsProc_0041d400_20260605
    PTR_GetDialogBaseUnits_0041d400_20260605 = 0;
extern "C" GetParentProc_0041d400_20260605
    PTR_GetParent_0041d400_20260605 = 0;
extern "C" GetWindowRectProc_0041d400_20260605
    PTR_GetWindowRect_0041d400_20260605 = 0;
extern "C" GetClientRectProc_0041d400_20260605
    PTR_GetClientRect_0041d400_20260605 = 0;
extern "C" ClientToScreenProc_0041d400_20260605
    PTR_ClientToScreen_0041d400_20260605 = 0;
extern "C" SetWindowPosProc_0041d400_20260605
    PTR_SetWindowPos_0041d400_20260605 = 0;
extern "C" MessageBoxAProc_0041d400_20260605
    PTR_MessageBoxA_0041d400_20260605 = 0;
extern "C" PostQuitMessageProc_0041d400_20260605
    PTR_PostQuitMessage_0041d400_20260605 = 0;
extern "C" SetWindowLongAProc_0041d400_20260605
    PTR_SetWindowLongA_0041d400_20260605 = 0;
extern "C" GetDlgItemProc_0041d400_20260605
    PTR_GetDlgItem_0041d400_20260605 = 0;
extern "C" SetFocusProc_0041d400_20260605
    PTR_SetFocus_0041d400_20260605 = 0;
extern "C" SendMessageAProc_0041d400_20260605
    PTR_SendMessageA_0041d400_20260605 = 0;

extern "C" void* DAT_004390a8_0041d400_20260605 = 0;

extern "C" int __cdecl OtStartupCommandLineNormalize_20260605_RealCpp(
    const char* profile_key,
    void* rect);
extern "C" void __cdecl OtScaleWindowToDialogCoords_00001370_Wip(
    HWND_0041d400_20260605 parent,
    HWND_0041d400_20260605 child,
    int dialog_unit_width,
    int dialog_unit_height);
extern "C" void __cdecl
    OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
        HWND_0041d400_20260605 dialog,
        int control_id,
        int dialog_unit_width,
        int dialog_unit_height);
extern "C" void __cdecl OtResizeControl_RealCpp(
    HWND_0041d400_20260605 dialog,
    int control_id,
    int width,
    int height);
extern "C" void* __fastcall OtInitPositionedBitmap_RealCpp(void* bitmap);
extern "C" void __fastcall OtFreePositionedBitmap_RealCpp(void* bitmap);

extern void* __cdecl operator new(unsigned int bytes);

extern "C" const char
    g_trailDivideRouteChoiceStatusDialogKey_0041d400_20260605[] =
        "Status Dialog";
extern "C" const char
    g_trailDivideRouteChoiceAllocationText_0041d400_20260605[] =
        "Can't allocate local memory";
extern "C" const char
    g_trailDivideRouteChoiceAllocationCaption_0041d400_20260605[] =
        "AboutDlgProc";

#pragma pack(push, 1)
struct Rect_0041d400_20260605 {
    int left;
    int top;
    int right;
    int bottom;
};

struct Point_0041d400_20260605 {
    int x;
    int y;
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

    PositionedBitmapDescriptorState_0040ba40();
    ~PositionedBitmapDescriptorState_0040ba40();
    int OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        void* module,
        short descriptor_id);
};

struct TrailDivideRouteChoiceBitmapState_0041d400_20260605 {
    PositionedBitmapDescriptorState_0040ba40 left_route;
    PositionedBitmapDescriptorState_0040ba40 right_route;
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

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtTrailDivideRouteChoice_0001d400_20260605_Wip(
    HWND_0041d400_20260605 dialog)
{
    Rect_0041d400_20260605 window_rect;
    Rect_0041d400_20260605 saved_rect;
    Rect_0041d400_20260605 parent_rect;
    Point_0041d400_20260605 center_point;
    int dialog_unit_width;
    int dialog_unit_height;
    register GetDialogBaseUnitsProc_0041d400_20260605 get_dialog_base_units;
    TrailDivideRouteChoiceBitmapState_0041d400_20260605* route_bitmaps;
    int control_id;

    get_dialog_base_units = PTR_GetDialogBaseUnits_0041d400_20260605;
    dialog_unit_width =
        static_cast<unsigned short>(get_dialog_base_units());
    dialog_unit_height =
        static_cast<unsigned short>(get_dialog_base_units() >> 16);

    OtScaleWindowToDialogCoords_00001370_Wip(
        PTR_GetParent_0041d400_20260605(dialog),
        dialog,
        dialog_unit_width,
        dialog_unit_height);

    PTR_GetWindowRect_0041d400_20260605(dialog, &window_rect);
    if (OtStartupCommandLineNormalize_20260605_RealCpp(
            g_trailDivideRouteChoiceStatusDialogKey_0041d400_20260605,
            &saved_rect) == 0) {
        PTR_GetClientRect_0041d400_20260605(
            PTR_GetParent_0041d400_20260605(dialog),
            &parent_rect);
        center_point.x =
            parent_rect.left + (parent_rect.right - parent_rect.left) / 2;
        center_point.y =
            parent_rect.top + (parent_rect.bottom - parent_rect.top) / 2;
        PTR_ClientToScreen_0041d400_20260605(
            PTR_GetParent_0041d400_20260605(dialog),
            &center_point);
        PTR_SetWindowPos_0041d400_20260605(
            dialog,
            0,
            center_point.x + (window_rect.left - window_rect.right) / 2,
            center_point.y + (window_rect.top - window_rect.bottom) / 2,
            window_rect.right - window_rect.left,
            window_rect.bottom - window_rect.top,
            4);
    } else {
        PTR_SetWindowPos_0041d400_20260605(
            dialog,
            0,
            saved_rect.left,
            saved_rect.top,
            window_rect.right - window_rect.left,
            window_rect.bottom - window_rect.top,
            4);
    }

    for (control_id = 0x10cc; control_id <= 0x10ee; ++control_id) {
        OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
            dialog,
            control_id,
            dialog_unit_width,
            dialog_unit_height);
    }
    OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
        dialog,
        300,
        dialog_unit_width,
        dialog_unit_height);

    route_bitmaps = new TrailDivideRouteChoiceBitmapState_0041d400_20260605;
    if (route_bitmaps == 0) {
        PTR_MessageBoxA_0041d400_20260605(
            PTR_GetParent_0041d400_20260605(dialog),
            g_trailDivideRouteChoiceAllocationText_0041d400_20260605,
            g_trailDivideRouteChoiceAllocationCaption_0041d400_20260605,
            0);
        PTR_PostQuitMessage_0041d400_20260605(0);
        return;
    }

    route_bitmaps->left_route.OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        DAT_004390a8_0041d400_20260605,
        0x2826);
    route_bitmaps->right_route.OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        DAT_004390a8_0041d400_20260605,
        0x2827);
    PTR_SetWindowLongA_0041d400_20260605(dialog, 8, (long)route_bitmaps);
    OtResizeControl_RealCpp(
        dialog,
        300,
        route_bitmaps->left_route.width,
        route_bitmaps->left_route.height);
    PTR_SetFocus_0041d400_20260605(
        PTR_GetDlgItem_0041d400_20260605(dialog, 300));
    PTR_SendMessageA_0041d400_20260605(dialog, 0x0401, 300, 0);
}

#pragma optimize("", on)

#endif
