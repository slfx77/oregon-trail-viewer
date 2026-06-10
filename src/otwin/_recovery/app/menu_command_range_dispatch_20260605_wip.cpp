// Focused semantic recovery for FUN_00404b30 / 0x00004b30.
//
// Default-disabled; enable only for focused byte-shape probes:
//   /DOTWIN_ENABLE_MENU_COMMAND_RANGE_DISPATCH_20260605_WIP=1

#ifndef OTWIN_ENABLE_MENU_COMMAND_RANGE_DISPATCH_20260605_WIP
#define OTWIN_ENABLE_MENU_COMMAND_RANGE_DISPATCH_20260605_WIP 0
#endif

#if OTWIN_ENABLE_MENU_COMMAND_RANGE_DISPATCH_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_00404b30_20260605;
typedef long LPARAM_00404b30_20260605;
typedef unsigned int UINT_00404b30_20260605;
typedef unsigned int WPARAM_00404b30_20260605;

typedef int (__stdcall *IsWindowProc_00404b30_20260605)(
    HWND_00404b30_20260605 window);
typedef int (__stdcall *PostMessageProc_00404b30_20260605)(
    HWND_00404b30_20260605 window,
    UINT_00404b30_20260605 message,
    WPARAM_00404b30_20260605 wparam,
    LPARAM_00404b30_20260605 lparam);
typedef long (__stdcall *SendMessageProc_00404b30_20260605)(
    HWND_00404b30_20260605 window,
    UINT_00404b30_20260605 message,
    WPARAM_00404b30_20260605 wparam,
    LPARAM_00404b30_20260605 lparam);
typedef int (__stdcall *DestroyWindowProc_00404b30_20260605)(
    HWND_00404b30_20260605 window);

extern "C" __declspec(dllimport) int __stdcall IsWindow(
    HWND_00404b30_20260605 window);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    HWND_00404b30_20260605 window,
    UINT_00404b30_20260605 message,
    WPARAM_00404b30_20260605 wparam,
    LPARAM_00404b30_20260605 lparam);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    HWND_00404b30_20260605 window,
    UINT_00404b30_20260605 message,
    WPARAM_00404b30_20260605 wparam,
    LPARAM_00404b30_20260605 lparam);
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(
    HWND_00404b30_20260605 window);

#pragma comment(lib, "user32.lib")

extern "C" HWND_00404b30_20260605 g_activeScreenDialogWindow;
extern "C" int g_saveGameDialogRefreshPending_00404b30 = 0;
extern "C" int g_savedGameTextRefreshPending_00404b30 = 0;

extern "C" int __cdecl OtRiverEnsureScratchBuffer_RealCpp();
extern "C" void __cdecl OtReleaseCachedGlobalHandle_RealCpp();
extern "C" int __cdecl OtLoadSavedGameFromDialog_0000c4e0_Wip(
    HWND_00404b30_20260605 owner_window);
extern "C" int __cdecl OtSaveGamePathDialogHelper_0000c880_20260605_Wip(
    HWND_00404b30_20260605 owner_window);
extern "C" int __cdecl OtSavedGameTextExport_0000cb20_RealCpp(
    HWND_00404b30_20260605 owner_window);

#pragma pack(push, 1)
struct MainWindowCloseState_00403470 {
    char reserved_00[8];
    int interaction_state;

    int OtIsCloseConfirmationState_RealCpp() const;
};

struct CloseConfirmationState_00403410 {
    char reserved_00[4];
    HWND_00404b30_20260605 main_window;

    int OtConfirmCloseTransition_00403410_RealCpp();
};

struct StateTransitionConfirmation_00003390 {
    char reserved_00[4];
    HWND_00404b30_20260605 main_window;
    int interaction_state;

    int OtConfirmStateTransitionMsgBox_00003390_RealCpp();
};

struct ActiveScreenDialogState_004034d0 {
    char reserved_00[8];
    int interaction_state;

    void OtDestroyActiveScreenDialog_RealCpp();
};

struct MenuCommandRangeDispatch_00404b30_20260605 {
    char reserved_00[4];
    HWND_00404b30_20260605 main_window;
    int interaction_state;

    int OtMenuCommandRangeDispatch_00004b30_20260605_Wip(
        unsigned int command_id,
        long notify_code);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

int MenuCommandRangeDispatch_00404b30_20260605::
    OtMenuCommandRangeDispatch_00004b30_20260605_Wip(
        unsigned int command_id,
        long)
{
    register MenuCommandRangeDispatch_00404b30_20260605* state = this;

    switch (command_id & 0xffff) {
    case 0x64:
        if (((MainWindowCloseState_00403470*)state)->
                OtIsCloseConfirmationState_RealCpp() != 0) {
            PostMessageA(state->main_window, 0x047c, 0, 0);
            return 0;
        }

        PostMessageA(state->main_window, 0x046e, 0, 0);
        return 0;

    case 0x65:
        if (((MainWindowCloseState_00403470*)state)->
                OtIsCloseConfirmationState_RealCpp() != 0) {
            PostMessageA(state->main_window, 0x047c, 0, 0);
            return 0;
        }

        if (state->interaction_state == 0x0d ||
            state->interaction_state == 0x0b ||
            state->interaction_state == 0x0c) {
            ((CloseConfirmationState_00403410*)state)->
                OtConfirmCloseTransition_00403410_RealCpp();
        }

        if (OtRiverEnsureScratchBuffer_RealCpp() == 0) {
            return 0;
        }

        if (OtLoadSavedGameFromDialog_0000c4e0_Wip(state->main_window) != 0) {
            PostMessageA(state->main_window, 0x0472, 0, 0);
            return 0;
        }

        OtReleaseCachedGlobalHandle_RealCpp();
        return 0;

    case 0x66: {
        if (IsWindow(g_activeScreenDialogWindow) != 0) {
            SendMessageA(
                g_activeScreenDialogWindow,
                0x0465,
                0,
                0);
        }

        if (OtSaveGamePathDialogHelper_0000c880_20260605_Wip(
                state->main_window) != 0) {
            g_saveGameDialogRefreshPending_00404b30 = 0;
        }

        if (IsWindow(g_activeScreenDialogWindow) != 0) {
            PostMessageA(
                g_activeScreenDialogWindow,
                0x0467,
                0,
                0);
            return 0;
        }
        break;
    }

    case 0x67: {
        if (IsWindow(g_activeScreenDialogWindow) != 0) {
            SendMessageA(
                g_activeScreenDialogWindow,
                0x0465,
                0,
                0);
        }

        if (OtSavedGameTextExport_0000cb20_RealCpp(state->main_window) != 0) {
            g_savedGameTextRefreshPending_00404b30 = 0;
        }

        if (IsWindow(g_activeScreenDialogWindow) != 0) {
            PostMessageA(
                g_activeScreenDialogWindow,
                0x0467,
                0,
                0);
            return 0;
        }
        break;
    }

    case 0x68:
        if (((MainWindowCloseState_00403470*)state)->
                OtIsCloseConfirmationState_RealCpp() != 0) {
            PostMessageA(state->main_window, 0x047c, 0, 0);
            return 0;
        }

        if (((StateTransitionConfirmation_00003390*)state)->
                OtConfirmStateTransitionMsgBox_00003390_RealCpp() != 0) {
            ((ActiveScreenDialogState_004034d0*)state)->
                OtDestroyActiveScreenDialog_RealCpp();
            PostMessageA(state->main_window, 0x046d, 0, 0);
            return 0;
        }
        break;

    case 0x69:
        if (((MainWindowCloseState_00403470*)state)->
                OtIsCloseConfirmationState_RealCpp() != 0) {
            PostMessageA(state->main_window, 0x047c, 0, 0);
            return 0;
        }

        if (((StateTransitionConfirmation_00003390*)state)->
                OtConfirmStateTransitionMsgBox_00003390_RealCpp() != 0) {
            if (state->interaction_state == 0x0d ||
                state->interaction_state == 0x0b ||
                state->interaction_state == 0x0c) {
                ((CloseConfirmationState_00403410*)state)->
                    OtConfirmCloseTransition_00403410_RealCpp();
            }

            DestroyWindow(state->main_window);
            return 0;
        }

        if (state->interaction_state == 0x0d ||
            state->interaction_state == 0x0b ||
            state->interaction_state == 0x0c) {
            ((CloseConfirmationState_00403410*)state)->
                OtConfirmCloseTransition_00403410_RealCpp();
        }
        break;
    }

    return 0;
}

#pragma optimize("", on)

#endif
