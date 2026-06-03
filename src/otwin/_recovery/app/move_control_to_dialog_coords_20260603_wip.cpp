// 2026-06-03 isolated probes for OtMoveControlToDialogCoords @ 0x00401480.
//
// Recovery-only source-shape trials. Keep inactive unless a symbol is being
// measured; the accepted manifest row must stay on the existing exact-backed
// candidate until one of these closes.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OT_MOVE_CONTROL_20260603_ENABLE_PROBES
#define OT_MOVE_CONTROL_20260603_ENABLE_PROBES 0
#endif

#if OT_MOVE_CONTROL_20260603_ENABLE_PROBES

typedef int (__stdcall *OtMoveControlIsWindow_20260603)(void* window);
typedef void* (__stdcall *OtMoveControlGetDlgItem_20260603)(
    void* dialog,
    int item_id);
typedef int (__stdcall *OtMoveControlGetWindowRect_20260603)(
    void* window,
    void* rect);
typedef int (__stdcall *OtMoveControlScreenToClient_20260603)(
    void* window,
    void* point);
typedef int (__stdcall *OtMoveControlSetWindowPos_20260603)(
    void* window,
    void* insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags);

static OtMoveControlIsWindow_20260603 PTR_IsWindow_00401480_20260603 = 0;
static OtMoveControlGetDlgItem_20260603 PTR_GetDlgItem_00401480_20260603 = 0;
static OtMoveControlGetWindowRect_20260603 PTR_GetWindowRect_00401480_20260603 = 0;
static OtMoveControlScreenToClient_20260603 PTR_ScreenToClient_00401480_20260603 = 0;
static OtMoveControlSetWindowPos_20260603 PTR_SetWindowPos_00401480_20260603 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", on)

extern "C" void __cdecl OtMoveControlToDialogCoordsChildFirstScreenLocalAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603 is_window;
    OtMoveControlGetDlgItem_20260603 get_dlg_item;
    OtMoveControlScreenToClient_20260603 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260603(get_dlg_item(dialog, child_id), rect);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260603;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsScreenLocalNewArgAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603 is_window;
    OtMoveControlGetDlgItem_20260603 get_dlg_item;
    OtMoveControlScreenToClient_20260603 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260603(get_dlg_item(dialog, control_id), rect);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260603;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsOrderedMathAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603 is_window;
    OtMoveControlGetDlgItem_20260603 get_dlg_item;
    OtMoveControlScreenToClient_20260603 screen_to_client;
    long rect[4];
    volatile long* rect_view;
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260603(get_dlg_item(dialog, control_id), rect);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260603;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    rect_view = rect;
    right = rect_view[2];
    bottom = rect_view[3];
    right -= rect_view[0];
    bottom -= rect_view[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsOrderedMathNewArgAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603 is_window;
    OtMoveControlGetDlgItem_20260603 get_dlg_item;
    OtMoveControlScreenToClient_20260603 screen_to_client;
    long rect[4];
    volatile long* rect_view;
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260603(get_dlg_item(dialog, control_id), rect);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260603;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    rect_view = rect;
    right = rect_view[2];
    bottom = rect_view[3];
    right -= rect_view[0];
    bottom -= rect_view[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsChildFirstOrderedMathNewArgAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603 is_window;
    OtMoveControlGetDlgItem_20260603 get_dlg_item;
    OtMoveControlScreenToClient_20260603 screen_to_client;
    int child_id;
    long rect[4];
    volatile long* rect_view;
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260603(get_dlg_item(dialog, child_id), rect);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260603;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    rect_view = rect;
    right = rect_view[2];
    bottom = rect_view[3];
    right -= rect_view[0];
    bottom -= rect_view[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsPointAdvanceAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603 is_window;
    OtMoveControlGetDlgItem_20260603 get_dlg_item;
    OtMoveControlScreenToClient_20260603 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260603(get_dlg_item(dialog, control_id), rect);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260603;
    screen_to_client(dialog, point);
    point += 2;
    screen_to_client(dialog, point);

    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsSharedPointAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603 is_window;
    OtMoveControlGetDlgItem_20260603 get_dlg_item;
    OtMoveControlScreenToClient_20260603 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603(get_dlg_item(dialog, control_id), point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTwoPointLocalsAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603 is_window;
    OtMoveControlGetDlgItem_20260603 get_dlg_item;
    OtMoveControlScreenToClient_20260603 screen_to_client;
    long rect[4];
    long* first_point;
    long* second_point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    first_point = rect;
    PTR_GetWindowRect_00401480_20260603(
        get_dlg_item(dialog, control_id),
        first_point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603;
    screen_to_client(dialog, first_point);
    second_point = rect + 2;
    screen_to_client(dialog, second_point);

    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsLateNewTempsAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603 is_window;
    OtMoveControlGetDlgItem_20260603 get_dlg_item;
    OtMoveControlScreenToClient_20260603 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;
    int x;
    int y;

    is_window = PTR_IsWindow_00401480_20260603;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260603(get_dlg_item(dialog, control_id), rect);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260603;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    x = new_x;
    y = new_y;
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603(
        get_dlg_item(dialog, control_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterChildIdAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603 is_window;
    OtMoveControlGetDlgItem_20260603 get_dlg_item;
    OtMoveControlScreenToClient_20260603 screen_to_client;
    register int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260603(get_dlg_item(dialog, child_id), rect);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260603;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

#pragma optimize("a", off)
#pragma optimize("", on)

#endif
