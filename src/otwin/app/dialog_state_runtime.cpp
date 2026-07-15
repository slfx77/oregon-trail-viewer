// Product-owned dialog transition methods recovered from Oregon32.exe.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_00403410;

extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    HWND_00403410 owner,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(
    void* instance,
    const void* cursor_name);
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* cursor);
extern "C" __declspec(dllimport) int __stdcall IsWindow(HWND_00403410 window);
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(
    HWND_00403410 window);

#pragma comment(lib, "user32.lib")

extern "C" int g_savedGameTextRefreshPending_00404b30;
extern "C" HWND_00403410 g_activeScreenDialogWindow_00404dd0;

// Canonical product-tree owner for the original busy-cursor state at
// DAT_00439100. Other promoted users can bind to this storage as they leave
// exact/recovery scaffolding.
extern "C" int g_appBusyCursorActive_Product_004034d0 = 0;

extern "C" int __cdecl OtSavedGameTextExport_0000cb20_RealCpp(
    HWND_00403410 owner_window);

extern "C" const char g_closeConfirmationText_Product_00403410[] =
    "Do you want to save your trail journal?";
extern "C" const char g_closeConfirmationCaption_Product_00403410[] =
    "Game Over";

#pragma pack(push, 1)
struct CloseConfirmationState_00403410 {
    char reserved_00[4];
    HWND_00403410 main_window;

    int OtConfirmCloseTransition_Product_00403410();
};

struct ActiveScreenDialogState_004034d0 {
    char reserved_00[8];
    int interaction_state;

    void OtDestroyActiveScreenDialog_Product_004034d0();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma code_seg(".otsem")

// Offers to export the pending trail journal before closing the current game.
int CloseConfirmationState_00403410::
    OtConfirmCloseTransition_Product_00403410()
{
    if (g_savedGameTextRefreshPending_00404b30 != 0) {
        if (MessageBoxA(
                main_window,
                g_closeConfirmationText_Product_00403410,
                g_closeConfirmationCaption_Product_00403410,
                4) == 6) {
            OtSavedGameTextExport_0000cb20_RealCpp(main_window);
            g_savedGameTextRefreshPending_00404b30 = 0;
            return 1;
        }

        g_savedGameTextRefreshPending_00404b30 = 0;
        return 0;
    }

    return 0;
}

// Tears down the active game dialog while selecting the transition cursor.
void ActiveScreenDialogState_004034d0::
    OtDestroyActiveScreenDialog_Product_004034d0()
{
    int state = interaction_state;

    if (state == 0x0d || state == 0x0c) {
        ((CloseConfirmationState_00403410*)this)->
            OtConfirmCloseTransition_Product_00403410();
    }

    g_appBusyCursorActive_Product_004034d0 = 1;
    SetCursor(LoadCursorA(0, (const void*)0x7f02));

    if (IsWindow(g_activeScreenDialogWindow_00404dd0) != 0) {
        DestroyWindow(g_activeScreenDialogWindow_00404dd0);
        g_activeScreenDialogWindow_00404dd0 = 0;
    }
}

#pragma code_seg()
#pragma optimize("", on)
