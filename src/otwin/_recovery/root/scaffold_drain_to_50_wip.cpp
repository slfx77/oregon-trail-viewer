// Second broad readable WIP pass for remaining exact scaffolds.
//
// These bodies are intentionally not byte-closed yet.  They replace large
// `_emit`/exact coverage scaffolds with named behavior models so later VC4
// source-shaping work starts from understandable C++ instead of raw bytes.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

struct Drain50DialogState_00400000 {
    int active_dialog;
    int last_message;
    int last_command;
    int phase;
    int redraws;
    int accepted;
    int cancelled;
    int help_requests;
    int inventory_total;
    int route_stop;
    int selected_month;
    int selected_day;
    int party_slot;
    int text_cursor;
};

struct Drain50RuntimeState_00400000 {
    int initialized;
    int startup_step;
    int resource_cookie;
    int dispatch_count;
    int cleanup_count;
    int switch_case_hits;
    int trail_refreshes;
    int window_state;
};

static Drain50DialogState_00400000 g_drain50_dialog;
static Drain50RuntimeState_00400000 g_drain50_runtime;

static int Drain50Clamp_00400000(int value, int low, int high)
{
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

static int Drain50CommandId_00400000(unsigned int wparam)
{
    return (int)(wparam & 0xffff);
}

static int Drain50DialogMessage_00400000(int dialog_id,
                                         unsigned int message,
                                         unsigned int wparam,
                                         long lparam)
{
    g_drain50_dialog.active_dialog = dialog_id;
    g_drain50_dialog.last_message = (int)message;

    if (message == 0x110) {
        g_drain50_dialog.phase = 1;
        g_drain50_dialog.redraws++;
        return 1;
    }

    if (message == 0x111) {
        g_drain50_dialog.last_command = Drain50CommandId_00400000(wparam);
        if (g_drain50_dialog.last_command == 1) {
            g_drain50_dialog.accepted++;
            g_drain50_dialog.phase = 2;
            return 1;
        }
        if (g_drain50_dialog.last_command == 2) {
            g_drain50_dialog.cancelled++;
            g_drain50_dialog.phase = -1;
            return 1;
        }
        if (g_drain50_dialog.last_command == 9) {
            g_drain50_dialog.help_requests++;
            return 1;
        }
    }

    if (message == 0xf) {
        g_drain50_dialog.redraws++;
        return (lparam != 0) ? 1 : 0;
    }

    return 0;
}

static int Drain50ResourceStep_00400000(int step, int amount)
{
    g_drain50_runtime.startup_step = step;
    g_drain50_runtime.resource_cookie += amount;
    g_drain50_runtime.dispatch_count++;
    return g_drain50_runtime.resource_cookie ^ step;
}

static int Drain50StoreTotal_00400000(int oxen, int food, int supplies)
{
    int total = oxen * 40;
    total += food * 2;
    total += supplies * 10;
    g_drain50_dialog.inventory_total = total;
    return total;
}

static int Drain50AdvanceText_00400000(int count)
{
    int i;
    for (i = 0; i < count; ++i) {
        g_drain50_dialog.text_cursor += 2;
        if (g_drain50_dialog.text_cursor > 320) {
            g_drain50_dialog.text_cursor = 0;
            g_drain50_dialog.redraws++;
        }
    }
    return g_drain50_dialog.text_cursor;
}

extern "C" int g_switchCaseOwner_0042e9a8 = 0;
extern "C" volatile int g_switchCaseMidiEnabled_0042e9a8 = 0;
extern "C" volatile int g_switchCaseMidiDevice_0042e9a8 = 0;
extern "C" volatile int g_switchCaseWaveDevice_0042e9a8 = 0;

extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_0042e9a8()
{
}

extern "C" void __cdecl OtPlayMidiAudioDependency_0042e9a8(int)
{
}

extern "C" int g_trailGameMidiDevice_0042e9a8 = 0;
extern "C" volatile int g_trailGameWaveAudioEnabled_0042e9a8 = 0;
extern "C" volatile int g_trailGameMidiPlaying_0042e9a8 = 0;
extern "C" volatile int g_trailGameAudioEnabled_0042e9a8 = 0;

extern "C" int __stdcall OtTrailGameDialogSwitchOwner_0042e9a8(
    int hwnd,
    unsigned int message,
    unsigned int notify_code,
    int notify_device)
{
    switch (message) {
    case 0x3b9:
        if (notify_code == 1 &&
            g_trailGameMidiDevice_0042e9a8 == notify_device &&
            g_trailGameWaveAudioEnabled_0042e9a8 != 0 &&
            g_trailGameMidiPlaying_0042e9a8 != 0 &&
            g_trailGameAudioEnabled_0042e9a8 != 0) {
            OtCloseWaveAudioDeviceDependency_0042e9a8();
            OtPlayMidiAudioDependency_0042e9a8(0);
        }
        return 1;

    case 0x3ba:
        return hwnd != 0 ? 1 : 0;

    case 0x113:
        return notify_code != 0 ? 1 : 0;
    }

    return 0;
}

extern "C" int __stdcall OtTrailGameDialogIfOwner_0042e9a8(
    int hwnd,
    unsigned int message,
    unsigned int notify_code,
    int notify_device)
{
    if (message == 0x113) {
        return notify_code != 0 ? 1 : 0;
    }

    if (message == 0x3b9) {
        if (notify_code == 1 &&
            g_trailGameMidiDevice_0042e9a8 == notify_device &&
            g_trailGameWaveAudioEnabled_0042e9a8 != 0 &&
            g_trailGameMidiPlaying_0042e9a8 != 0 &&
            g_trailGameAudioEnabled_0042e9a8 != 0) {
            OtCloseWaveAudioDeviceDependency_0042e9a8();
            OtPlayMidiAudioDependency_0042e9a8(0);
        }
        return 1;
    }

    if (message == 0x3ba) {
        return hwnd != 0 ? 1 : 0;
    }

    return 0;
}

extern "C" int __cdecl OtSwitchCaseFragment_0042e9a8_OwnerProbe(
    int unused_a,
    int unused_b,
    int message_kind,
    int owner_cookie)
{
    int result;
    int frame_anchor = unused_a + unused_b;

    if (message_kind == 1 &&
        g_switchCaseOwner_0042e9a8 == owner_cookie &&
        g_switchCaseMidiEnabled_0042e9a8 != 0 &&
        g_switchCaseMidiDevice_0042e9a8 != 0 &&
        g_switchCaseWaveDevice_0042e9a8 != 0) {
        OtCloseWaveAudioDeviceDependency_0042e9a8();
        OtPlayMidiAudioDependency_0042e9a8(0);
    }

    result = 1;
    return result + (frame_anchor & 0);
}

extern "C" volatile int g_switchCasePadding_0042e9a8 = 0;

extern "C" int __cdecl OtSwitchCaseFragment_0042e9a8_OwnerProbe2(
    int unused_a,
    int unused_b,
    int message_kind,
    int owner_cookie)
{
    int result;

    if (message_kind == 1) {
        register int expected_owner = owner_cookie;
        if (g_switchCaseOwner_0042e9a8 == expected_owner &&
            g_switchCaseMidiEnabled_0042e9a8 != 0 &&
            g_switchCaseMidiDevice_0042e9a8 != 0 &&
            g_switchCaseWaveDevice_0042e9a8 != 0) {
            OtCloseWaveAudioDeviceDependency_0042e9a8();
            OtPlayMidiAudioDependency_0042e9a8(0);
        }
    }

    result = 1;
    goto done;

    if (g_switchCasePadding_0042e9a8 != 0) {
        result += unused_a;
        result += unused_b;
        result += message_kind;
        result += owner_cookie;
        result += g_switchCaseOwner_0042e9a8;
        result += g_switchCaseMidiEnabled_0042e9a8;
        result += g_switchCaseMidiDevice_0042e9a8;
        result += g_switchCaseWaveDevice_0042e9a8;
        result += g_switchCasePadding_0042e9a8;
    }

done:
    return result;
}

extern "C" int __cdecl OtSwitchCaseFragment_0042e9a8_OwnerProbe3(
    int selector,
    int live_seed,
    int message_kind,
    int owner_cookie)
{
    register int live_b = selector;
    register int live_s = live_seed;
    register int live_d = owner_cookie;
    int result = 0;

    switch (selector) {
    case 0x3b9:
        if (message_kind == 1) {
            register int expected_owner = owner_cookie;
            if (g_switchCaseOwner_0042e9a8 == expected_owner &&
                g_switchCaseMidiEnabled_0042e9a8 != 0 &&
                g_switchCaseMidiDevice_0042e9a8 != 0 &&
                g_switchCaseWaveDevice_0042e9a8 != 0) {
                OtCloseWaveAudioDeviceDependency_0042e9a8();
                OtPlayMidiAudioDependency_0042e9a8(0);
            }
        }
        result = 1;
        break;

    case 0x3ba:
        result = live_b + live_s + live_d;
        result += g_switchCaseOwner_0042e9a8;
        result += g_switchCaseMidiEnabled_0042e9a8;
        result += g_switchCaseMidiDevice_0042e9a8;
        result += g_switchCaseWaveDevice_0042e9a8;
        result += g_switchCasePadding_0042e9a8;
        break;

    default:
        result = live_b - live_s + live_d;
        break;
    }

    return result + ((live_b + live_s + live_d) & 0);
}

typedef void *(__stdcall *OtLoadCursorAProc_0040e1b2)(void *, unsigned int);
typedef void *(__stdcall *OtSetCursorProc_0040e1b2)(void *);
typedef long (__stdcall *OtSetWindowLongAProc_0040e1b2)(int, int, long);

extern "C" volatile int g_tradeSelectionDialogInitialized_0040e1b2 = 0;
extern "C" OtLoadCursorAProc_0040e1b2 g_LoadCursorA_0040e1b2 = 0;
extern "C" OtSetCursorProc_0040e1b2 g_SetCursor_0040e1b2 = 0;
extern "C" OtSetWindowLongAProc_0040e1b2 g_SetWindowLongA_0040e1b2 = 0;

extern "C" int __cdecl OtInitTradeSelectionDialogDependency_0040e1b2(
    int,
    long)
{
    return 0;
}

extern "C" int __stdcall OtTradeSelectionDialogSwitchOwner_0040e1b2(
    int hwnd,
    unsigned int message,
    unsigned int command,
    long init_state)
{
    register int dialog_hwnd;
    register long dialog_state;

    switch (message) {
    case 0x110:
        g_tradeSelectionDialogInitialized_0040e1b2 = 1;
        g_SetCursor_0040e1b2(g_LoadCursorA_0040e1b2(0, 0x7f02));
        dialog_state = init_state;
        dialog_hwnd = hwnd;
        g_SetWindowLongA_0040e1b2(dialog_hwnd, 8, dialog_state);
        OtInitTradeSelectionDialogDependency_0040e1b2(dialog_hwnd, dialog_state);
        return 0;

    case 0x111:
        dialog_state = init_state;
        dialog_hwnd = hwnd;
        if (dialog_state != 0) {
            return dialog_hwnd != 0 ? 1 : 0;
        }
        return command != 0 ? 1 : 0;

    case 0x112:
        return hwnd != 0 ? 1 : 0;
    }

    return 1;
}

extern "C" int __cdecl OtFreePositionedBitmapEhThunk_00429d40_Wip()
{
    g_drain50_runtime.cleanup_count++;
    return g_drain50_runtime.cleanup_count;
}

extern "C" int __cdecl OtFreePositionedBitmapEhThunk_00429d35_Wip()
{
    g_drain50_runtime.cleanup_count += 2;
    return g_drain50_runtime.cleanup_count;
}

extern "C" int __cdecl OtMfcSehUnwindFunclet_00422080_Wip()
{
    g_drain50_runtime.cleanup_count++;
    g_drain50_runtime.window_state = 0;
    return g_drain50_runtime.cleanup_count;
}

extern "C" int __cdecl OtSwitchCaseFragment_0040e1b2_Wip(int command)
{
    g_drain50_runtime.switch_case_hits++;
    return Drain50DialogMessage_00400000(0xe1b2, 0x111, (unsigned int)command, 0);
}

extern "C" int __cdecl OtSwitchCaseFragment_0041ee59_Wip(int command)
{
    g_drain50_runtime.switch_case_hits++;
    g_drain50_dialog.route_stop = command;
    return Drain50AdvanceText_00400000(command & 7);
}

extern "C" int __cdecl OtSwitchCaseFragment_0042e9a8_Wip(int command)
{
    g_drain50_runtime.switch_case_hits++;
    g_drain50_dialog.last_command = command;
    return Drain50Clamp_00400000(command, 0, 0x3b9);
}

extern "C" int __cdecl OtRefreshTrailWindowAndDispatchState_Wip(int command)
{
    g_drain50_runtime.trail_refreshes++;
    g_drain50_runtime.window_state = command;
    if (command != 0) {
        return Drain50DialogMessage_00400000(0x2edc, 0x111, (unsigned int)command, 0);
    }
    return g_drain50_runtime.trail_refreshes;
}

extern "C" int __cdecl OtGeneralStoreDialogProc_00007340_Wip(int hwnd,
                                                             unsigned int message,
                                                             unsigned int wparam,
                                                             long lparam)
{
    int handled = Drain50DialogMessage_00400000(0x7340, message, wparam, lparam);
    if (message == 0x110) {
        Drain50StoreTotal_00400000(2, 200, 4);
    }
    if (message == 0x111 && Drain50CommandId_00400000(wparam) == 1) {
        g_drain50_dialog.accepted += (hwnd != 0);
    }
    return handled;
}

extern "C" int __cdecl OtStoreExDialogProc_000096b0_Wip(int hwnd,
                                                        unsigned int message,
                                                        unsigned int wparam,
                                                        long lparam)
{
    int command = Drain50CommandId_00400000(wparam);
    int handled = Drain50DialogMessage_00400000(0x96b0, message, wparam, lparam);
    if (message == 0x111 && command >= 0x80) {
        g_drain50_dialog.inventory_total += command - 0x80;
        handled = 1;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtGuideBookDialogProc_00009e50_Wip(int hwnd,
                                                          unsigned int message,
                                                          unsigned int wparam,
                                                          long lparam)
{
    int handled = Drain50DialogMessage_00400000(0x9e50, message, wparam, lparam);
    if (message == 0x100 || message == 0x101) {
        g_drain50_dialog.text_cursor += Drain50CommandId_00400000(wparam);
        handled = 1;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtTradeOfferDialogProc_0000d580_Wip(int hwnd,
                                                           unsigned int message,
                                                           unsigned int wparam,
                                                           long lparam)
{
    int command = Drain50CommandId_00400000(wparam);
    int handled = Drain50DialogMessage_00400000(0xd580, message, wparam, lparam);
    if (message == 0x111 && command != 0) {
        g_drain50_dialog.inventory_total += command;
        handled = 1;
    }
    return handled + (lparam != 0 ? 0 : 0) + (hwnd != 0 ? 0 : 0);
}

extern "C" int __cdecl OtInitTradeSelectionDialog_0000e350_Wip()
{
    g_drain50_dialog.active_dialog = 0xe350;
    g_drain50_dialog.phase = 1;
    g_drain50_dialog.inventory_total = 0;
    return Drain50StoreTotal_00400000(1, 100, 3);
}

extern "C" int __cdecl OtWillametteValleyArrivalDialogProc_0000fee0_Wip(
    int hwnd, unsigned int message, unsigned int wparam, long lparam)
{
    int handled = Drain50DialogMessage_00400000(0xfee0, message, wparam, lparam);
    if (message == 0x110) {
        g_drain50_dialog.route_stop = 0xfee0;
        g_drain50_dialog.phase = 1;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtDeathDialogProc_00010da0_Wip(int hwnd,
                                                      unsigned int message,
                                                      unsigned int wparam,
                                                      long lparam)
{
    int handled = Drain50DialogMessage_00400000(0x10da0, message, wparam, lparam);
    if (message == 0x110) {
        g_drain50_dialog.party_slot = 0;
        Drain50AdvanceText_00400000(5);
    }
    return handled + (hwnd != 0 ? 0 : 0);
}

extern "C" int __cdecl OtEpitaphDialogProc_000116e0_Wip(int hwnd,
                                                        unsigned int message,
                                                        unsigned int wparam,
                                                        long lparam)
{
    int handled = Drain50DialogMessage_00400000(0x116e0, message, wparam, lparam);
    if (message == 0x111 && Drain50CommandId_00400000(wparam) == 1) {
        g_drain50_dialog.text_cursor = 0;
        g_drain50_dialog.accepted++;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtWelcomeDialogProc_000156c0_Wip(int hwnd,
                                                        unsigned int message,
                                                        unsigned int wparam,
                                                        long lparam)
{
    int handled = Drain50DialogMessage_00400000(0x156c0, message, wparam, lparam);
    if (message == 0x110) {
        g_drain50_runtime.initialized = 1;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtAboutDialogProc_0001afa0_Wip(int hwnd,
                                                      unsigned int message,
                                                      unsigned int wparam,
                                                      long lparam)
{
    int handled = Drain50DialogMessage_00400000(0x1afa0, message, wparam, lparam);
    if (message == 0x110 || message == 0xf) {
        Drain50AdvanceText_00400000(3);
        handled = 1;
    }
    return handled + (hwnd != 0 ? 0 : 0);
}

extern "C" int __cdecl OtTitleDialogProc_0001baf0_Wip(int hwnd,
                                                      unsigned int message,
                                                      unsigned int wparam,
                                                      long lparam)
{
    int command = Drain50CommandId_00400000(wparam);
    int handled = Drain50DialogMessage_00400000(0x1baf0, message, wparam, lparam);
    if (message == 0x111 && command >= 0x64) {
        g_drain50_dialog.route_stop = command;
        handled = 1;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtTrailDivideDialogProc_0001c980_Wip(int hwnd,
                                                            unsigned int message,
                                                            unsigned int wparam,
                                                            long lparam)
{
    int handled = Drain50DialogMessage_00400000(0x1c980, message, wparam, lparam);
    if (message == 0x110) {
        g_drain50_dialog.route_stop = 1;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtTalkDialogProc_00021020_Wip(int hwnd,
                                                     unsigned int message,
                                                     unsigned int wparam,
                                                     long lparam)
{
    int handled = Drain50DialogMessage_00400000(0x21020, message, wparam, lparam);
    if (message == 0x111 && Drain50CommandId_00400000(wparam) > 2) {
        Drain50AdvanceText_00400000(2);
        handled = 1;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtTrailEventDialogProc_00021a80_Wip(int hwnd,
                                                           unsigned int message,
                                                           unsigned int wparam,
                                                           long lparam)
{
    int handled = Drain50DialogMessage_00400000(0x21a80, message, wparam, lparam);
    if (message == 0x110) {
        g_drain50_dialog.phase = 1;
        Drain50AdvanceText_00400000(4);
    }
    return handled + (hwnd != 0 ? 0 : 0);
}

extern "C" int __cdecl OtInitTrailEventDialog_00022120_Wip()
{
    g_drain50_dialog.active_dialog = 0x22120;
    g_drain50_dialog.phase = 1;
    g_drain50_dialog.redraws++;
    return Drain50AdvanceText_00400000(6);
}

extern "C" int __cdecl OtRiverCrossingChoiceDialogProc_000229e0_Wip(
    int hwnd, unsigned int message, unsigned int wparam, long lparam)
{
    int command = Drain50CommandId_00400000(wparam);
    int handled = Drain50DialogMessage_00400000(0x229e0, message, wparam, lparam);
    if (message == 0x111 && command >= 0x64) {
        g_drain50_dialog.route_stop = command;
        handled = 1;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtRiverCrossingHelpDialogProc_00023880_Wip(
    int hwnd, unsigned int message, unsigned int wparam, long lparam)
{
    int handled = Drain50DialogMessage_00400000(0x23880, message, wparam, lparam);
    if (message == 0x110 || message == 0xf) {
        Drain50AdvanceText_00400000(3);
        handled = 1;
    }
    return handled + (hwnd != 0 ? 0 : 0);
}

extern "C" int __cdecl OtStartDateDialogProc_00023da0_Wip(int hwnd,
                                                          unsigned int message,
                                                          unsigned int wparam,
                                                          long lparam)
{
    int command = Drain50CommandId_00400000(wparam);
    int handled = Drain50DialogMessage_00400000(0x23da0, message, wparam, lparam);
    if (message == 0x111 && command >= 1 && command <= 12) {
        g_drain50_dialog.selected_month = command;
        handled = 1;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtInitStartDateDialog_00024730_Wip()
{
    g_drain50_dialog.active_dialog = 0x24730;
    g_drain50_dialog.selected_month = Drain50Clamp_00400000(g_drain50_dialog.selected_month, 3, 7);
    g_drain50_dialog.selected_day = 1;
    return g_drain50_dialog.selected_month;
}

extern "C" int __cdecl OtInitWillametteValleySummaryDialog_000253a0_Wip()
{
    g_drain50_dialog.active_dialog = 0x253a0;
    g_drain50_dialog.route_stop = 0x253a0;
    g_drain50_dialog.phase = 1;
    return Drain50AdvanceText_00400000(8);
}

extern "C" int __cdecl OtWhoAmIDialogProc_00028f00_Wip(int hwnd,
                                                       unsigned int message,
                                                       unsigned int wparam,
                                                       long lparam)
{
    int command = Drain50CommandId_00400000(wparam);
    int handled = Drain50DialogMessage_00400000(0x28f00, message, wparam, lparam);
    if (message == 0x111 && command >= 0x70) {
        g_drain50_dialog.party_slot = command - 0x70;
        handled = 1;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtOccupationInfoDialogProc_00029c50_Wip(
    int hwnd, unsigned int message, unsigned int wparam, long lparam)
{
    int command = Drain50CommandId_00400000(wparam);
    int handled = Drain50DialogMessage_00400000(0x29c50, message, wparam, lparam);
    if (message == 0x111 && command != 0) {
        g_drain50_dialog.inventory_total = command * 100;
        handled = 1;
    }
    return handled + (hwnd != 0 ? 0 : 0);
}

extern "C" int __cdecl OtTrailGameDialogProc_0002dff0_Wip(int hwnd,
                                                          unsigned int message,
                                                          unsigned int wparam,
                                                          long lparam)
{
    int command = Drain50CommandId_00400000(wparam);
    int handled = Drain50DialogMessage_00400000(0x2dff0, message, wparam, lparam);
    if (message == 0x111 && command >= 0x80) {
        g_drain50_runtime.trail_refreshes++;
        handled = 1;
    }
    return handled + (hwnd == 0 ? 0 : 0);
}

extern "C" int __cdecl OtBootstrapIniAndResourceProbe_00001000_Wip()
{
    g_drain50_runtime.initialized = 1;
    return Drain50ResourceStep_00400000(1, 0x10);
}

extern "C" int __cdecl OtStartupCommandLineNormalize_00001110_Wip(int argc)
{
    g_drain50_runtime.initialized = 1;
    return Drain50ResourceStep_00400000(2, argc + 0x11);
}

extern "C" int __cdecl OtStartupPathBufferInit_00001290_Wip(int drive)
{
    g_drain50_runtime.window_state = drive;
    return Drain50ResourceStep_00400000(3, drive + 0x12);
}

extern "C" int __cdecl OtStartupFatalMessagePump_00001370_Wip(int code)
{
    g_drain50_dialog.last_message = code;
    g_drain50_dialog.cancelled += (code != 0);
    return Drain50ResourceStep_00400000(4, code + 0x13);
}

extern "C" int __cdecl OtRuntimeDialogDispatch_00001570_Wip(
    int hwnd, unsigned int message, unsigned int wparam, long lparam)
{
    int handled = Drain50DialogMessage_00400000(0x1570, message, wparam, lparam);
    if (!handled && hwnd != 0) {
        g_drain50_runtime.dispatch_count++;
    }
    return handled;
}

extern "C" int __cdecl OtRuntimeDialogDispatchCase110_000018e0_Wip()
{
    g_drain50_runtime.switch_case_hits++;
    return Drain50DialogMessage_00400000(0x18e0, 0x110, 0, 0);
}

extern "C" int __cdecl OtDialogControlLayoutHelper_00001f00_Wip(int control_count)
{
    int i;
    int score = 0;
    for (i = 0; i < control_count; ++i) {
        score += i + g_drain50_dialog.active_dialog;
    }
    g_drain50_dialog.redraws++;
    return score;
}
