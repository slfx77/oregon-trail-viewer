// Owner-shaped switch fragments for dialog-case byte recovery.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* (__stdcall* OtLoadCursorProc_0040e1b2)(void*, unsigned int);
typedef void* (__stdcall* OtSetCursorProc_0040e1b2)(void*);
typedef long (__stdcall* OtSetWindowLongProc_0040e1b2)(int, int, long);

extern "C" int g_tradeSelectionDialogInitialized_0040e1b2;
extern "C" OtLoadCursorProc_0040e1b2 g_LoadCursorA_0040e1b2;
extern "C" OtSetCursorProc_0040e1b2 g_SetCursor_0040e1b2;
extern "C" OtSetWindowLongProc_0040e1b2 g_SetWindowLongA_0040e1b2;

extern "C" int __cdecl OtInitTradeSelectionDialogDependency_0040e1b2(
    int window,
    long dialog_state);

extern "C" int g_trailGameDialogActiveCommand_0042e9a8 = 0;
extern "C" int g_trailGameDialogHasJournal_0042e9a8 = 0;
extern "C" int g_trailGameDialogRiverState_0042e9a8 = 0;
extern "C" int g_trailGameDialogOverlayState_0042e9a8 = 0;

extern "C" void __cdecl OtPrepareRiverDecisionDependency_0042e9a8()
{
}

extern "C" void __cdecl OtOpenRiverDecisionDependency_0042e9a8(int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", off)

extern "C" int __stdcall OtTradeSelectionDialogSwitchOwnerAlt1_0040e1b2(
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

extern "C" int __stdcall OtTradeSelectionDialogSwitchOwnerAlt2_0040e1b2(
    int window,
    unsigned int message,
    unsigned int command,
    long dialog_state)
{
    register int dialog_window = window;
    register long stored_state = dialog_state;

    switch (message) {
    case 0x110:
        g_tradeSelectionDialogInitialized_0040e1b2 = 1;
        g_SetCursor_0040e1b2(g_LoadCursorA_0040e1b2(0, 0x7f02));

        g_SetWindowLongA_0040e1b2(dialog_window, 8, stored_state);
        OtInitTradeSelectionDialogDependency_0040e1b2(
            dialog_window,
            stored_state);
        return 0;

    case 0x111:
        if (stored_state != 0) {
            return dialog_window != 0 ? 1 : 0;
        }
        return command != 0 ? 1 : 0;

    case 0x112:
        return dialog_window != 0 ? 1 : 0;

    case 0x113:
        return command == 0 ? 1 : 0;

    case 0x114:
        return stored_state == 0 ? 1 : 0;

    case 0x115:
        return dialog_window + command + stored_state != 0 ? 1 : 0;
    }

    return 1;
}

extern "C" int __stdcall OtTrailGameDialogSwitchOwnerAlt1_0042e9a8(
    int window,
    unsigned int message,
    unsigned int command,
    long dialog_state)
{
    switch (message) {
    case 0x111:
        if (command == 1 &&
            g_trailGameDialogActiveCommand_0042e9a8 == dialog_state &&
            g_trailGameDialogHasJournal_0042e9a8 != 0 &&
            g_trailGameDialogRiverState_0042e9a8 != 0 &&
            g_trailGameDialogOverlayState_0042e9a8 != 0) {
            OtPrepareRiverDecisionDependency_0042e9a8();
            OtOpenRiverDecisionDependency_0042e9a8(0);
        }
        return 1;

    case 0x112:
        return window != 0 ? 1 : 0;

    case 0x113:
        return command != 0 ? 1 : 0;

    case 0x114:
        return dialog_state != 0 ? 1 : 0;

    case 0x115:
        return window + command + dialog_state != 0 ? 1 : 0;

    case 0x116:
        return command == 0 ? 1 : 0;
    }

    return 1;
}

extern "C" int __stdcall OtTrailGameDialogSwitchOwnerAlt2_0042e9a8(
    int window,
    unsigned int message,
    unsigned int command,
    long dialog_state)
{
    register long selected_command = dialog_state;

    switch (message) {
    case 0x111:
        if (command == 1 &&
            g_trailGameDialogActiveCommand_0042e9a8 == selected_command &&
            g_trailGameDialogHasJournal_0042e9a8 &&
            g_trailGameDialogRiverState_0042e9a8 &&
            g_trailGameDialogOverlayState_0042e9a8) {
            OtPrepareRiverDecisionDependency_0042e9a8();
            OtOpenRiverDecisionDependency_0042e9a8(0);
        }
        return 1;

    case 0x112:
        return window != 0 ? 1 : 0;

    case 0x113:
        return command != 0 ? 1 : 0;

    case 0x114:
        return selected_command != 0 ? 1 : 0;

    case 0x115:
        return window + command + selected_command != 0 ? 1 : 0;

    case 0x116:
        return command == 0 ? 1 : 0;
    }

    return 1;
}

#pragma optimize("", on)
