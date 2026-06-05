// 2026-06-03 attempt 2 probes for OtMoveControlToDialogCoords @ 0x00401480.
//
// Recovery-only source-shape trials. Keep default-disabled; enable with
// OT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES for focused measurement.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES
#define OT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES 0
#endif

#if OT_MOVE_CONTROL_20260603_ATTEMPT2_ENABLE_PROBES

typedef int (__stdcall *OtMoveControlIsWindow_20260603_Attempt2)(void* window);
typedef void* (__stdcall *OtMoveControlGetDlgItem_20260603_Attempt2)(
    void* dialog,
    int item_id);
typedef int (__stdcall *OtMoveControlGetWindowRect_20260603_Attempt2)(
    void* window,
    void* rect);
typedef int (__stdcall *OtMoveControlScreenToClient_20260603_Attempt2)(
    void* window,
    void* point);
typedef int (__stdcall *OtMoveControlSetWindowPos_20260603_Attempt2)(
    void* window,
    void* insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags);

static OtMoveControlIsWindow_20260603_Attempt2 PTR_IsWindow_00401480_20260603_attempt2 = 0;
static OtMoveControlGetDlgItem_20260603_Attempt2 PTR_GetDlgItem_00401480_20260603_attempt2 = 0;
static OtMoveControlGetWindowRect_20260603_Attempt2 PTR_GetWindowRect_00401480_20260603_attempt2 = 0;
static OtMoveControlScreenToClient_20260603_Attempt2 PTR_ScreenToClient_00401480_20260603_attempt2 = 0;
static OtMoveControlSetWindowPos_20260603_Attempt2 PTR_SetWindowPos_00401480_20260603_attempt2 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", on)

extern "C" void __cdecl OtMoveControlToDialogCoordsAttempt2BaselineAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatileChildAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    register int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = *(volatile int*)&control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatileChildNoPointAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    register int child_id;
    long rect[4];
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = *(volatile int*)&control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        rect);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, rect);
    screen_to_client(dialog, rect + 2);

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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterGetVolatileChildAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    register OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    register int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = *(volatile int*)&control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatilePointAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* volatile point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        (void*)point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, (void*)point);
    point = rect + 2;
    screen_to_client(dialog, (void*)point);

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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsWidthHeightTempsAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;
    int width;
    int height;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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
    height = ((volatile long*)rect)[3] - new_y;
    width = ((volatile long*)rect)[2] - new_x;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        width,
        height,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatileTouchThenGetAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    *(volatile int*)&control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatileRightBottomAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatileRightBottomTailTempsAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;
    int width;
    int height;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;
    height = ((volatile long*)rect)[3] - new_y;
    width = ((volatile long*)rect)[2] - new_x;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        width,
        height,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsIndexedPointAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, &point[0]);
    screen_to_client(dialog, &point[2]);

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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatileChildNoRegisterAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = *(volatile int*)&control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsPlainChildFirstAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatileChildWindowLocalAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    void* child_window;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = *(volatile int*)&control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    child_window = get_dlg_item(dialog, child_id);
    if (is_window(child_window) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsReloadPointAfterRectAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        point);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatileScreenLoadAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        point);
    point = rect;
    screen_to_client =
        *(volatile OtMoveControlScreenToClient_20260603_Attempt2*)
            &PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsOriginalMathTempsAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;
    int left;
    int top;
    int width;
    int height;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    left = new_x;
    top = new_y;
    right += left;
    bottom += top;
    rect[0] = left;
    rect[1] = top;
    rect[2] = right;
    rect[3] = bottom;
    height = rect[3] - top;
    width = rect[2] - left;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        left,
        top,
        width,
        height,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterParentVolatileChildAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    register void* parent_dialog;
    register int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    parent_dialog = dialog;
    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(parent_dialog) == 0) {
        return;
    }

    child_id = *(volatile int*)&control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(parent_dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(parent_dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(parent_dialog, point);
    screen_to_client(parent_dialog, point + 2);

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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(parent_dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterParentPlainChildAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    register void* parent_dialog;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    parent_dialog = dialog;
    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(parent_dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(parent_dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(parent_dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(parent_dialog, point);
    screen_to_client(parent_dialog, point + 2);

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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(parent_dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterParentRegisterGetAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    register OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    register void* parent_dialog;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    parent_dialog = dialog;
    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(parent_dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(parent_dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(parent_dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(parent_dialog, point);
    screen_to_client(parent_dialog, point + 2);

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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(parent_dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatileRightBottomStoreLeftAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= rect[0];
    bottom -= rect[1];
    right += new_x;
    bottom += new_y;
    ((volatile long*)rect)[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatileRectStoresAliasOn_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= rect[0];
    bottom -= rect[1];
    right += new_x;
    bottom += new_y;
    ((volatile long*)rect)[0] = new_x;
    ((volatile long*)rect)[1] = new_y;
    ((volatile long*)rect)[2] = right;
    ((volatile long*)rect)[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterChildPlainAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    register int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsBottomRightDeclAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long bottom;
    long right;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsBottomFirstLoadAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    bottom = rect[3];
    right = rect[2];
    right -= rect[0];
    bottom -= rect[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsPrecomputedPointsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* first_point;
    long* second_point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    first_point = rect;
    second_point = rect + 2;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        first_point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, first_point);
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsDirectScreenAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    PTR_ScreenToClient_00401480_20260603_attempt2(dialog, point);
    PTR_ScreenToClient_00401480_20260603_attempt2(dialog, point + 2);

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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterRightBottomAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    register long right;
    register long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsCallAssignAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    if (is_window(
            (get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2)(
                dialog,
                child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    (screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2)(
        dialog,
        point);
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsCallAssignLateArgsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    int x;
    int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    if (is_window(
            (get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2)(
                dialog,
                child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    (screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2)(
        dialog,
        point);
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsPlainSizeFromArgsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterChildSizeFromArgsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    register int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterChildSizeTempsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    register int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    int width;
    int height;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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
    height = rect[3] - new_y;
    width = rect[2] - new_x;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        width,
        height,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsChildPointerAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int* child_id_pointer;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id_pointer = &control_id;
    child_id = *child_id_pointer;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterGetVolatileChildPlainAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    register OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = *(volatile int*)&control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsScreenCallAssignAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    (screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2)(
        dialog,
        point);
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailRegisterArgsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    x = new_x;
    y = new_y;
    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailLateRegisterArgsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailMemoryThenRegisterAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    int x;
    int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailRegisterChildCommaAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = (child_id = control_id, PTR_GetDlgItem_00401480_20260603_attempt2);
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    x = new_x;
    y = new_y;
    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailRegisterPointCommaAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = (point = rect, PTR_ScreenToClient_00401480_20260603_attempt2);
    screen_to_client(dialog, point);
    point = rect + 2;
    screen_to_client(dialog, point);

    x = new_x;
    y = new_y;
    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailRegisterChildPointCommaAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = (child_id = control_id, PTR_GetDlgItem_00401480_20260603_attempt2);
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = (point = rect, PTR_ScreenToClient_00401480_20260603_attempt2);
    screen_to_client(dialog, point);
    point = rect + 2;
    screen_to_client(dialog, point);

    x = new_x;
    y = new_y;
    right = rect[2];
    bottom = rect[3];
    right -= rect[0];
    bottom -= rect[1];
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailVolatileRectRegisterArgsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    x = new_x;
    y = new_y;
    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailVolatileRectLateRegisterArgsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    x = new_x;
    y = new_y;
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailVolatileRectLateMemoryArgsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    int x;
    int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    x = new_x;
    y = new_y;
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailVolatileRectVolatileLeftStoreAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    x = new_x;
    y = new_y;
    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    right += x;
    bottom += y;
    ((volatile long*)rect)[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailVolatileRectFinalRectArgsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    x = new_x;
    y = new_y;
    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailVolatileRectVolatileArgsAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    x = *(volatile int*)&new_x;
    y = *(volatile int*)&new_y;
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailVolatileRectChildLoadFirstAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = *(volatile int*)&control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    x = new_x;
    y = new_y;
    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailVolatileRectRegisterChildLoadFirstAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    register int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = *(volatile int*)&control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    x = new_x;
    y = new_y;
    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailVolatileRectVolatilePointAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* volatile point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        (void*)point);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, (void*)point);
    point = rect + 2;
    screen_to_client(dialog, (void*)point);

    x = new_x;
    y = new_y;
    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailVolatileRectNoPointAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        rect);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, rect);
    screen_to_client(dialog, rect + 2);

    x = new_x;
    y = new_y;
    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    right += x;
    bottom += y;
    rect[0] = x;
    rect[1] = y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsTailVolatileRectAllVolatileStoresAliasOn_20260604_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;
    register int x;
    register int y;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
    screen_to_client(dialog, point);
    screen_to_client(dialog, point + 2);

    x = new_x;
    y = new_y;
    right = ((volatile long*)rect)[2];
    bottom = ((volatile long*)rect)[3];
    right -= ((volatile long*)rect)[0];
    bottom -= ((volatile long*)rect)[1];
    right += x;
    bottom += y;
    ((volatile long*)rect)[0] = x;
    ((volatile long*)rect)[1] = y;
    ((volatile long*)rect)[2] = right;
    ((volatile long*)rect)[3] = bottom;

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        x,
        y,
        ((volatile long*)rect)[2] - x,
        ((volatile long*)rect)[3] - y,
        4);
}

#pragma optimize("a", off)

extern "C" void __cdecl OtMoveControlToDialogCoordsPlainChildFirstAliasOff_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsVolatileChildAliasOff_20260603_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtMoveControlIsWindow_20260603_Attempt2 is_window;
    OtMoveControlGetDlgItem_20260603_Attempt2 get_dlg_item;
    OtMoveControlScreenToClient_20260603_Attempt2 screen_to_client;
    register int child_id;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260603_attempt2;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = *(volatile int*)&control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260603_attempt2;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    point = rect;
    PTR_GetWindowRect_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        point);
    screen_to_client = PTR_ScreenToClient_00401480_20260603_attempt2;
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

    PTR_SetWindowPos_00401480_20260603_attempt2(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

#pragma optimize("", on)

#endif
