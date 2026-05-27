// Semantic WIP for OtMoveControlToDialogCoords @ 0x00401480.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

static int (__stdcall *PTR_IsWindow_00401480_semantic)(void* window) = 0;
static void* (__stdcall *PTR_GetDlgItem_00401480_semantic)(
    void* dialog,
    int item_id) = 0;
static int (__stdcall *PTR_GetWindowRect_00401480_semantic)(
    void* window,
    void* rect) = 0;
static int (__stdcall *PTR_ScreenToClient_00401480_semantic)(
    void* window,
    void* point) = 0;
static int (__stdcall *PTR_SetWindowPos_00401480_semantic)(
    void* window,
    void* insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags) = 0;

extern "C" __declspec(dllimport) int __stdcall IsWindow(void* window);
extern "C" __declspec(dllimport) void* __stdcall GetDlgItem(
    void* dialog,
    int item_id);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(
    void* window,
    void* rect);
extern "C" __declspec(dllimport) int __stdcall ScreenToClient(
    void* window,
    void* point);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    void* window,
    void* insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags);

#pragma comment(lib, "user32.lib")

// External probe pointers intentionally perturb this isolated TU toward the
// older graphics-TU schedule without adding another .text candidate.
extern "C" int (__stdcall *PTR_IsWindow_00401480_app_probe)(void* window) = 0;
extern "C" void* (__stdcall *PTR_GetDlgItem_00401480_app_probe)(
    void* dialog,
    int item_id) = 0;
extern "C" int (__stdcall *PTR_GetWindowRect_00401480_app_probe)(
    void* window,
    void* rect) = 0;
extern "C" int (__stdcall *PTR_ScreenToClient_00401480_app_probe)(
    void* window,
    void* point) = 0;
extern "C" int (__stdcall *PTR_SetWindowPos_00401480_app_probe)(
    void* window,
    void* insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags) = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtMoveControlToDialogCoords_00001480_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    int (__stdcall *is_window)(void*) = PTR_IsWindow_00401480_semantic;
    if (is_window(dialog) == 0) {
        return;
    }

    void* (__stdcall *get_dlg_item)(void*, int) = PTR_GetDlgItem_00401480_semantic;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    long rect[4];
    PTR_GetWindowRect_00401480_semantic(get_dlg_item(dialog, control_id), rect);
    PTR_ScreenToClient_00401480_semantic(dialog, rect);
    PTR_ScreenToClient_00401480_semantic(dialog, rect + 2);

    rect[2] = (rect[2] - rect[0]) + new_x;
    rect[3] = (rect[3] - rect[1]) + new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    int cy = rect[3] - new_y;
    int cx = rect[2] - new_x;

    PTR_SetWindowPos_00401480_semantic(
        get_dlg_item(dialog, control_id),
        0,
        new_x,
        new_y,
        cx,
        cy,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsDirectImport_00001480_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    if (IsWindow(dialog) == 0) {
        return;
    }

    void* control = GetDlgItem(dialog, control_id);
    if (IsWindow(control) == 0) {
        return;
    }

    long rect[4];
    GetWindowRect(control, rect);
    ScreenToClient(dialog, rect);
    ScreenToClient(dialog, rect + 2);

    rect[2] = (rect[2] - rect[0]) + new_x;
    rect[3] = (rect[3] - rect[1]) + new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    int cy = rect[3] - new_y;
    int cx = rect[2] - new_x;

    SetWindowPos(
        control,
        0,
        new_x,
        new_y,
        cx,
        cy,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsRegisterOrder_00001480_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    register void* (__stdcall *get_dlg_item)(void*, int);
    register void* parent_dialog = dialog;
    register int child_id = control_id;
    register int (__stdcall *is_window)(void*);
    long rect[4];
    void* control;
    int width;
    int height;

    is_window = PTR_IsWindow_00401480_app_probe;
    if (is_window(parent_dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_app_probe;
    control = get_dlg_item(parent_dialog, child_id);
    if (is_window(control) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_app_probe(
        get_dlg_item(parent_dialog, child_id),
        rect);

    PTR_ScreenToClient_00401480_app_probe(parent_dialog, rect);
    PTR_ScreenToClient_00401480_app_probe(parent_dialog, rect + 2);

    rect[2] = (rect[2] - rect[0]) + new_x;
    rect[3] = (rect[3] - rect[1]) + new_y;
    rect[0] = new_x;
    rect[1] = new_y;

    height = rect[3] - new_y;
    width = rect[2] - new_x;

    PTR_SetWindowPos_00401480_app_probe(
        get_dlg_item(parent_dialog, child_id),
        0,
        new_x,
        new_y,
        width,
        height,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsOriginalRegisterStory_00001480_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    register void* parent_dialog = dialog;
    register int child_id = control_id;
    register int (__stdcall *is_window)(void*) =
        PTR_IsWindow_00401480_semantic;
    register void* (__stdcall *get_dlg_item)(void*, int) =
        PTR_GetDlgItem_00401480_semantic;
    long rect[4];
    long width;
    long height;

    if (is_window(parent_dialog) == 0) {
        return;
    }

    if (is_window(get_dlg_item(parent_dialog, child_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_semantic(
        get_dlg_item(parent_dialog, child_id),
        rect);

    PTR_ScreenToClient_00401480_semantic(parent_dialog, rect);
    PTR_ScreenToClient_00401480_semantic(parent_dialog, rect + 2);

    width = rect[2] - rect[0];
    height = rect[3] - rect[1];
    rect[2] = width + new_x;
    rect[3] = height + new_y;
    rect[0] = new_x;
    rect[1] = new_y;

    PTR_SetWindowPos_00401480_semantic(
        get_dlg_item(parent_dialog, child_id),
        0,
        new_x,
        new_y,
        rect[2] - new_x,
        rect[3] - new_y,
        4);
}

extern "C" void __cdecl OtMoveControlToDialogCoordsOriginalRegisterStoryB_00001480_Wip(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    register void* parent_dialog = dialog;
    register int child_id = control_id;
    register int (__stdcall *is_window)(void*);
    register void* (__stdcall *get_dlg_item)(void*, int);
    register int (__stdcall *screen_to_client)(void*, void*);
    long rect[4];
    long right;
    long bottom;

    is_window = PTR_IsWindow_00401480_semantic;
    if (is_window(parent_dialog) == 0) {
        return;
    }

    get_dlg_item = PTR_GetDlgItem_00401480_semantic;
    if (is_window(get_dlg_item(parent_dialog, child_id)) == 0) {
        return;
    }

    PTR_GetWindowRect_00401480_semantic(
        get_dlg_item(parent_dialog, child_id),
        rect);

    screen_to_client = PTR_ScreenToClient_00401480_semantic;
    screen_to_client(parent_dialog, rect);
    screen_to_client(parent_dialog, rect + 2);

    right = rect[2] - rect[0];
    bottom = rect[3] - rect[1];
    right += new_x;
    bottom += new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    rect[2] = right;
    rect[3] = bottom;

    PTR_SetWindowPos_00401480_semantic(
        get_dlg_item(parent_dialog, child_id),
        0,
        new_x,
        new_y,
        rect[2] - rect[0],
        rect[3] - rect[1],
        4);
}

#pragma optimize("", on)
