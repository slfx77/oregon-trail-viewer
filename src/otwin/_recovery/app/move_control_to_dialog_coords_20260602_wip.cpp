// 2026-06-02 isolated probes for OtMoveControlToDialogCoords @ 0x00401480.
//
// These are recovery-only source-shape trials. Keep inactive unless a symbol is
// being measured or a byte-closed candidate is intentionally retained.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OT_MOVE_CONTROL_20260602_ENABLE_PROBES
#define OT_MOVE_CONTROL_20260602_ENABLE_PROBES 0
#endif

#if OT_MOVE_CONTROL_20260602_ENABLE_PROBES

typedef int (__stdcall *OtIsWindow_00401480_Probe)(void* window);
typedef void* (__stdcall *OtGetDlgItem_00401480_Probe)(void* dialog, int item_id);
typedef int (__stdcall *OtGetWindowRect_00401480_Probe)(void* window, void* rect);
typedef int (__stdcall *OtScreenToClient_00401480_Probe)(void* window, void* point);
typedef int (__stdcall *OtSetWindowPos_00401480_Probe)(
    void* window,
    void* insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags);

static OtIsWindow_00401480_Probe PTR_IsWindow_00401480_20260602 = 0;
static OtGetDlgItem_00401480_Probe PTR_GetDlgItem_00401480_20260602 = 0;
static OtGetWindowRect_00401480_Probe PTR_GetWindowRect_00401480_20260602 = 0;
static OtScreenToClient_00401480_Probe PTR_ScreenToClient_00401480_20260602 = 0;
static OtSetWindowPos_00401480_Probe PTR_SetWindowPos_00401480_20260602 = 0;

struct OtRect_00401480_20260602 {
    long left;
    long top;
    long right;
    long bottom;
};

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtMoveControlToDialogCoordsSplitRectVolatileArgs_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    long rect[4];
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect + 2);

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

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsChildFirstSplitRect_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    int child_id;
    long rect[4];
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, child_id), rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect + 2);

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

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsScreenLocalPoints_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    OtScreenToClient_00401480_Probe screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), rect);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260602;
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

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsOriginalExprVolatileArgs_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    long rect[4];

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect + 2);

    rect[2] = (rect[2] - rect[0]) + new_x;
    rect[3] = (rect[3] - rect[1]) + new_y;
    rect[0] = new_x;
    rect[1] = new_y;

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsOriginalExprNoTemps_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    long rect[4];

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect + 2);

    rect[2] = (rect[2] - rect[0]) + new_x;
    rect[3] = (rect[3] - rect[1]) + new_y;
    rect[0] = new_x;
    rect[1] = new_y;

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        rect[2] - rect[0],
        rect[3] - rect[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsScreenAfterFirstDirect_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    OtScreenToClient_00401480_Probe screen_to_client;
    long rect[4];
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    screen_to_client = PTR_ScreenToClient_00401480_20260602;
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

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0],
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsSplitRectArgExpr_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    long rect[4];
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect + 2);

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

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsChildFirstArgExpr_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    int child_id;
    long rect[4];
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, child_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, child_id), rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect + 2);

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

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, child_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsScreenLocalArgExpr_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    OtScreenToClient_00401480_Probe screen_to_client;
    long rect[4];
    long* point;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), rect);
    point = rect;
    screen_to_client = PTR_ScreenToClient_00401480_20260602;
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

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsDirectGetSplitArg_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    long rect[4];
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    if (is_window(PTR_GetDlgItem_00401480_20260602(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(
        PTR_GetDlgItem_00401480_20260602(dialog, control_id),
        rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect + 2);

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

    PTR_SetWindowPos_00401480_20260602(
        PTR_GetDlgItem_00401480_20260602(dialog, control_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterChildDirectGet_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    register int child_id;
    long rect[4];
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    child_id = control_id;
    if (is_window(PTR_GetDlgItem_00401480_20260602(dialog, child_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(
        PTR_GetDlgItem_00401480_20260602(dialog, child_id),
        rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect + 2);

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

    PTR_SetWindowPos_00401480_20260602(
        PTR_GetDlgItem_00401480_20260602(dialog, child_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsStructExpr_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    OtRect_00401480_20260602 rect;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), &rect);
    PTR_ScreenToClient_00401480_20260602(dialog, &rect.left);
    PTR_ScreenToClient_00401480_20260602(dialog, &rect.right);

    rect.right = (rect.right - rect.left) + new_x;
    rect.bottom = (rect.bottom - rect.top) + new_y;
    rect.left = new_x;
    rect.top = new_y;

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        rect.right - rect.left,
        rect.bottom - rect.top,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsStructNewArg_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    OtRect_00401480_20260602 rect;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), &rect);
    PTR_ScreenToClient_00401480_20260602(dialog, &rect.left);
    PTR_ScreenToClient_00401480_20260602(dialog, &rect.right);

    rect.right = (rect.right - rect.left) + new_x;
    rect.bottom = (rect.bottom - rect.top) + new_y;
    rect.left = new_x;
    rect.top = new_y;

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        rect.right - new_x,
        rect.bottom - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsStructScreenLocal_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    OtScreenToClient_00401480_Probe screen_to_client;
    OtRect_00401480_20260602 rect;
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), &rect);
    screen_to_client = PTR_ScreenToClient_00401480_20260602;
    screen_to_client(dialog, &rect.left);
    screen_to_client(dialog, &rect.right);

    right = rect.right;
    bottom = rect.bottom;
    right -= rect.left;
    bottom -= rect.top;
    right += new_x;
    bottom += new_y;
    rect.left = new_x;
    rect.top = new_y;
    rect.right = right;
    rect.bottom = bottom;

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        rect.right - new_x,
        rect.bottom - new_y,
        4);
}

#define OT_MOVE_CONTROL_SCREEN_LOCAL_POINTS_BODY_20260602(name) \
extern "C" void __cdecl name( \
    void* dialog, \
    int control_id, \
    int new_x, \
    int new_y) \
{ \
    OtIsWindow_00401480_Probe is_window; \
    OtGetDlgItem_00401480_Probe get_dlg_item; \
    OtScreenToClient_00401480_Probe screen_to_client; \
    long rect[4]; \
    long* point; \
    long right; \
    long bottom; \
 \
    is_window = PTR_IsWindow_00401480_20260602; \
    if (is_window(dialog) == 0) { \
        return; \
    } \
 \
    get_dlg_item = PTR_GetDlgItem_00401480_20260602; \
    if (is_window(get_dlg_item(dialog, control_id)) == 0) { \
        return; \
    } \
 \
    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), rect); \
    point = rect; \
    screen_to_client = PTR_ScreenToClient_00401480_20260602; \
    screen_to_client(dialog, point); \
    screen_to_client(dialog, point + 2); \
 \
    right = rect[2]; \
    bottom = rect[3]; \
    right -= rect[0]; \
    bottom -= rect[1]; \
    right += new_x; \
    bottom += new_y; \
    rect[0] = new_x; \
    rect[1] = new_y; \
    rect[2] = right; \
    rect[3] = bottom; \
 \
    PTR_SetWindowPos_00401480_20260602( \
        get_dlg_item(dialog, control_id), \
        0, \
        new_x, \
        new_y, \
        ((volatile long*)rect)[2] - ((volatile long*)rect)[0], \
        ((volatile long*)rect)[3] - ((volatile long*)rect)[1], \
        4); \
}

#pragma optimize("t", off)
#pragma optimize("s", on)
OT_MOVE_CONTROL_SCREEN_LOCAL_POINTS_BODY_20260602(
    OtMoveControlToDialogCoordsScreenLocalPointsSizeMode_20260602_Wip)
#pragma optimize("s", off)
#pragma optimize("t", on)

#pragma optimize("a", on)
OT_MOVE_CONTROL_SCREEN_LOCAL_POINTS_BODY_20260602(
    OtMoveControlToDialogCoordsScreenLocalPointsAliasOn_20260602_Wip)
#pragma optimize("a", off)

#undef OT_MOVE_CONTROL_SCREEN_LOCAL_POINTS_BODY_20260602

#pragma optimize("a", on)

extern "C" void __cdecl OtMoveControlToDialogCoordsOriginalExprAliasOn_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    long rect[4];
    int cy;
    int cx;

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect + 2);

    rect[2] = (rect[2] - rect[0]) + new_x;
    rect[3] = (rect[3] - rect[1]) + new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    cy = rect[3] - new_y;
    cx = rect[2] - new_x;

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        cx,
        cy,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsNoTempsAliasOn_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    long rect[4];

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect + 2);

    rect[2] = (rect[2] - rect[0]) + new_x;
    rect[3] = (rect[3] - rect[1]) + new_y;
    rect[0] = new_x;
    rect[1] = new_y;

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        rect[2] - rect[0],
        rect[3] - rect[1],
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsNewArgAliasOn_20260602_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    OtIsWindow_00401480_Probe is_window;
    OtGetDlgItem_00401480_Probe get_dlg_item;
    long rect[4];

    is_window = PTR_IsWindow_00401480_20260602;
    if (is_window(dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_20260602;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_20260602(get_dlg_item(dialog, control_id), rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect);
    PTR_ScreenToClient_00401480_20260602(dialog, rect + 2);

    rect[2] = (rect[2] - rect[0]) + new_x;
    rect[3] = (rect[3] - rect[1]) + new_y;
    rect[0] = new_x;
    rect[1] = new_y;

    PTR_SetWindowPos_00401480_20260602(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

#pragma optimize("a", off)

#pragma optimize("", on)

#endif
