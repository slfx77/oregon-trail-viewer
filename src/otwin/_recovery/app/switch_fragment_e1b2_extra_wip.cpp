// Extra no-ASM C++ probes for switch-case fragment 0x0040e1b2.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void *(__stdcall *OtLoadCursorProc_0040e1b2)(void *, unsigned int);
typedef void *(__stdcall *OtSetCursorProc_0040e1b2)(void *);
typedef long (__stdcall *OtSetWindowLongProc_0040e1b2)(int, int, long);

extern "C" int g_tradeSelectionDialogInitialized_0040e1b2;
extern "C" OtLoadCursorProc_0040e1b2 g_LoadCursorA_0040e1b2;
extern "C" OtSetCursorProc_0040e1b2 g_SetCursor_0040e1b2;
extern "C" OtSetWindowLongProc_0040e1b2 g_SetWindowLongA_0040e1b2;

extern "C" int __cdecl OtInitTradeSelectionDialogDependency_0040e1b2(
    int window,
    long dialog_state);

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)

extern "C" int __stdcall OtSwitchCaseFragment_0040e1b2_ExtraCandidate1(
    int window,
    unsigned int message,
    unsigned int command,
    long dialog_state)
{
    register int dialog_window;
    register long stored_state;

    g_tradeSelectionDialogInitialized_0040e1b2 = 1;
    g_SetCursor_0040e1b2(g_LoadCursorA_0040e1b2(0, 0x7f02));

    stored_state = dialog_state;
    dialog_window = window;
    g_SetWindowLongA_0040e1b2(dialog_window, 8, stored_state);
    OtInitTradeSelectionDialogDependency_0040e1b2(dialog_window, stored_state);
    return 0;
}

extern "C" int __stdcall OtSwitchCaseFragment_0040e1b2_ExtraCandidate2(
    int window,
    unsigned int message,
    unsigned int command,
    long dialog_state)
{
    register long stored_state = dialog_state;
    register int dialog_window = window;

    g_tradeSelectionDialogInitialized_0040e1b2 = 1;
    g_SetCursor_0040e1b2(g_LoadCursorA_0040e1b2(0, 0x7f02));
    g_SetWindowLongA_0040e1b2(dialog_window, 8, stored_state);
    OtInitTradeSelectionDialogDependency_0040e1b2(dialog_window, stored_state);
    return 0;
}

extern "C" int __stdcall OtSwitchCaseFragment_0040e1b2_ExtraCandidate3(
    int window,
    unsigned int message,
    unsigned int command,
    long dialog_state)
{
    g_tradeSelectionDialogInitialized_0040e1b2 = 1;
    g_SetCursor_0040e1b2(g_LoadCursorA_0040e1b2(0, 0x7f02));
    g_SetWindowLongA_0040e1b2(window, 8, dialog_state);
    OtInitTradeSelectionDialogDependency_0040e1b2(window, dialog_state);
    return 0;
}

#pragma optimize("y", off)

extern "C" int __stdcall OtSwitchCaseFragment_0040e1b2_ExtraCandidate4(
    int window,
    unsigned int message,
    unsigned int command,
    long dialog_state)
{
    register int dialog_window;
    register long stored_state;

    g_tradeSelectionDialogInitialized_0040e1b2 = 1;
    g_SetCursor_0040e1b2(g_LoadCursorA_0040e1b2(0, 0x7f02));

    stored_state = dialog_state;
    dialog_window = window;
    g_SetWindowLongA_0040e1b2(dialog_window, 8, stored_state);
    OtInitTradeSelectionDialogDependency_0040e1b2(dialog_window, stored_state);
    return 0;
}

extern "C" int __stdcall OtSwitchCaseFragment_0040e1b2_ExtraCandidate5(
    int window,
    unsigned int message,
    unsigned int command,
    long dialog_state)
{
    g_tradeSelectionDialogInitialized_0040e1b2 = 1;
    g_SetCursor_0040e1b2(g_LoadCursorA_0040e1b2(0, 0x7f02));
    g_SetWindowLongA_0040e1b2(window, 8, dialog_state);
    OtInitTradeSelectionDialogDependency_0040e1b2(window, dialog_state);
    return 0;
}

#if defined(OTWIN_ENABLE_SWITCH_E1B2_PARENT_FRAME_PROBE)
extern "C" int __stdcall OtSwitchCaseFragment_0040e1b2_ParentFrameCandidate6(
    int window,
    unsigned int message,
    unsigned int command,
    long dialog_state)
{
    register int dialog_window;
    register long stored_state;

    switch (message) {
    case 0x110:
        g_tradeSelectionDialogInitialized_0040e1b2 = 1;
        g_SetCursor_0040e1b2(g_LoadCursorA_0040e1b2(0, 0x7f02));

        stored_state = dialog_state;
        dialog_window = window;
        g_SetWindowLongA_0040e1b2(dialog_window, 8, stored_state);
        OtInitTradeSelectionDialogDependency_0040e1b2(
            dialog_window,
            stored_state);
        return 0;

    case 0x111:
        if (dialog_state != 0) {
            return window != 0 ? 1 : 0;
        }
        return command != 0 ? 1 : 0;

    case 0x112:
        return window != 0 ? 1 : 0;

    case 0x113:
        return command == 0 ? 1 : 0;

    case 0x114:
        return dialog_state == 0 ? 1 : 0;

    case 0x115:
        return window + command + dialog_state != 0 ? 1 : 0;
    }

    return 1;
}
#endif

#pragma optimize("y", on)

#pragma optimize("", on)
