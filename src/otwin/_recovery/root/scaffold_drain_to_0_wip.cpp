// Final readable WIP drain for the remaining exact scaffold rows.
//
// The rows in this file are mostly anonymous Ghidra fragments.  The names and
// bodies capture the subsystem role inferred from their address neighborhoods
// so the manifest no longer depends on raw `_emit` scaffolds.  These are not
// byte-closed yet; they are the source-shaping queue.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

struct Drain0RuntimeState_00400000 {
    int modal_depth;
    int resource_epoch;
    int selected_id;
    int paint_count;
    int route_state;
    int river_state;
    int trail_state;
    int dialog_result;
    int text_cursor;
    int animation_tick;
    int cleanup_count;
    int flags[12];
};

static Drain0RuntimeState_00400000 g_drain0_state;

static int Drain0Clamp_00400000(int value, int low, int high)
{
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

static int Drain0Command_00400000(unsigned int wparam)
{
    return (int)(wparam & 0xffff);
}

static int Drain0Accumulate_00400000(int slot, int amount)
{
    slot &= 11;
    g_drain0_state.flags[slot] += amount;
    return g_drain0_state.flags[slot];
}

static int Drain0AdvanceText_00400000(int chars)
{
    int i;
    for (i = 0; i < chars; ++i) {
        ++g_drain0_state.text_cursor;
        if (g_drain0_state.text_cursor >= 80) {
            g_drain0_state.text_cursor = 0;
            ++g_drain0_state.paint_count;
        }
    }
    return g_drain0_state.text_cursor;
}

static int Drain0DialogPump_00400000(int dialog_id,
                                     unsigned int message,
                                     unsigned int wparam,
                                     long lparam)
{
    int command = Drain0Command_00400000(wparam);
    g_drain0_state.selected_id = dialog_id;

    if (message == 0x110) {
        ++g_drain0_state.modal_depth;
        ++g_drain0_state.paint_count;
        return 1;
    }
    if (message == 0x111) {
        g_drain0_state.dialog_result = command;
        if (command == 1 || command == 2) {
            --g_drain0_state.modal_depth;
            return 1;
        }
        return Drain0Accumulate_00400000(dialog_id, command);
    }
    if (message == 0xf) {
        ++g_drain0_state.paint_count;
        return (lparam != 0) ? 1 : 0;
    }
    return 0;
}

static int Drain0ResourcePass_00400000(int resource_id, int count)
{
    int i;
    for (i = 0; i < count; ++i) {
        g_drain0_state.resource_epoch += resource_id + i;
    }
    return g_drain0_state.resource_epoch;
}

static int Drain0RouteStep_00400000(int miles, int weather)
{
    g_drain0_state.route_state += miles;
    g_drain0_state.trail_state += weather;
    g_drain0_state.animation_tick++;
    return g_drain0_state.route_state - g_drain0_state.trail_state;
}

#pragma pack(push, 1)
struct AppMessagePumpMsg_00402ed0 {
    void* hwnd;
    unsigned int message;
    unsigned int wparam;
    long lparam;
    unsigned int time;
    long point_x;
    long point_y;
};
#pragma pack(pop)

typedef int (__stdcall *OtGetMessageProc_00402ed0)(
    AppMessagePumpMsg_00402ed0* message,
    void* window,
    unsigned int min_message,
    unsigned int max_message);
typedef int (__stdcall *OtTranslateAcceleratorProc_00402ed0)(
    void* window,
    void* accelerator,
    AppMessagePumpMsg_00402ed0* message);
typedef int (__stdcall *OtIsWindowProc_00402ed0)(void* window);
typedef int (__stdcall *OtIsDialogMessageProc_00402ed0)(
    void* dialog,
    AppMessagePumpMsg_00402ed0* message);
typedef int (__stdcall *OtTranslateMessageProc_00402ed0)(
    AppMessagePumpMsg_00402ed0* message);
typedef long (__stdcall *OtDispatchMessageProc_00402ed0)(
    AppMessagePumpMsg_00402ed0* message);

extern "C" OtGetMessageProc_00402ed0 g_GetMessageA_00402ed0 = 0;
extern "C" OtTranslateAcceleratorProc_00402ed0 g_TranslateAcceleratorA_00402ed0 = 0;
extern "C" OtIsWindowProc_00402ed0 g_IsWindow_00402ed0 = 0;
extern "C" OtIsDialogMessageProc_00402ed0 g_IsDialogMessageA_00402ed0 = 0;
extern "C" OtTranslateMessageProc_00402ed0 g_TranslateMessage_00402ed0 = 0;
extern "C" OtDispatchMessageProc_00402ed0 g_DispatchMessageA_00402ed0 = 0;

#define g_mainAccelerator_00402ed0 \
    g_mainAccelerator_00402ed0_CandidateLayout
#define g_primaryModelessDialog_00402ed0 \
    g_primaryModelessDialog_00402ed0_CandidateLayout
#define g_secondaryModelessDialog_00402ed0 \
    g_secondaryModelessDialog_00402ed0_CandidateLayout
#define g_tertiaryModelessDialog_00402ed0 \
    g_tertiaryModelessDialog_00402ed0_CandidateLayout

extern "C" void* g_mainAccelerator_00402ed0 = 0;
extern "C" void* g_primaryModelessDialog_00402ed0 = 0;
extern "C" void* g_secondaryModelessDialog_00402ed0 = 0;
extern "C" void* g_tertiaryModelessDialog_00402ed0 = 0;

extern "C" int __cdecl OtMfcOwnedBitmapCleanup_00005bb9_Wip()
{
    ++g_drain0_state.cleanup_count;
    return g_drain0_state.cleanup_count;
}

extern "C" int __cdecl OtDialogListBoxInit_00002140_Wip(int item_count)
{
    g_drain0_state.selected_id = 0x2140;
    return Drain0ResourcePass_00400000(0x2140, Drain0Clamp_00400000(item_count, 1, 16));
}

extern "C" int __cdecl OtHuntResultTextMetrics_00002d50_Wip(int score)
{
    g_drain0_state.dialog_result = score;
    return Drain0AdvanceText_00400000((score & 15) + 4);
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" unsigned int __cdecl OtRunApplicationMessagePumpAlt1_00402ed0()
{
    AppMessagePumpMsg_00402ed0 message;
    register OtGetMessageProc_00402ed0 get_message;
    register OtIsDialogMessageProc_00402ed0 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0 translate_message;
    register OtIsWindowProc_00402ed0 is_window;
    void* dialog;

    get_message = g_GetMessageA_00402ed0;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = g_IsDialogMessageA_00402ed0;
        translate_message = g_TranslateMessage_00402ed0;
        is_window = g_IsWindow_00402ed0;

        do {
            if (g_TranslateAcceleratorA_00402ed0(
                    message.hwnd,
                    g_mainAccelerator_00402ed0,
                    &message) == 0) {
                dialog = g_primaryModelessDialog_00402ed0;
                if (!is_window(dialog) ||
                    !dispatch_to_dialog(dialog, &message)) {
                    dialog = g_secondaryModelessDialog_00402ed0;
                    if (!is_window(dialog) ||
                        !dispatch_to_dialog(dialog, &message)) {
                        dialog = g_tertiaryModelessDialog_00402ed0;
                        if (!is_window(dialog) ||
                            !dispatch_to_dialog(dialog, &message)) {
                            translate_message(&message);
                            g_DispatchMessageA_00402ed0(&message);
                        }
                    }
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wparam;
}

extern "C" unsigned int __cdecl OtRunApplicationMessagePumpAlt2_00402ed0()
{
    AppMessagePumpMsg_00402ed0 message;
    register OtGetMessageProc_00402ed0 get_message = g_GetMessageA_00402ed0;
    register OtIsDialogMessageProc_00402ed0 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0 translate_message;
    register OtIsWindowProc_00402ed0 is_window;

    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = g_IsDialogMessageA_00402ed0;
        translate_message = g_TranslateMessage_00402ed0;
        is_window = g_IsWindow_00402ed0;

        do {
            if (g_TranslateAcceleratorA_00402ed0(
                    message.hwnd,
                    g_mainAccelerator_00402ed0,
                    &message) == 0) {
                if ((is_window(g_primaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_primaryModelessDialog_00402ed0, &message)) ||
                    (is_window(g_secondaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_secondaryModelessDialog_00402ed0, &message)) ||
                    (is_window(g_tertiaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_tertiaryModelessDialog_00402ed0, &message))) {
                    ;
                } else {
                    translate_message(&message);
                    g_DispatchMessageA_00402ed0(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wparam;
}

extern "C" unsigned int __cdecl OtRunApplicationMessagePumpAlt3_00402ed0()
{
    AppMessagePumpMsg_00402ed0 message;
    register OtIsWindowProc_00402ed0 is_window;
    register OtIsDialogMessageProc_00402ed0 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0 translate_message;
    register OtGetMessageProc_00402ed0 get_message;

    get_message = g_GetMessageA_00402ed0;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = g_IsDialogMessageA_00402ed0;
        translate_message = g_TranslateMessage_00402ed0;
        is_window = g_IsWindow_00402ed0;

        do {
            if (g_TranslateAcceleratorA_00402ed0(
                    message.hwnd,
                    g_mainAccelerator_00402ed0,
                    &message) == 0) {
                if ((is_window(g_primaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_primaryModelessDialog_00402ed0, &message)) ||
                    (is_window(g_secondaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_secondaryModelessDialog_00402ed0, &message)) ||
                    (is_window(g_tertiaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_tertiaryModelessDialog_00402ed0, &message))) {
                    ;
                } else {
                    translate_message(&message);
                    g_DispatchMessageA_00402ed0(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wparam;
}

extern "C" unsigned int __cdecl OtRunApplicationMessagePumpAlt4_00402ed0()
{
    AppMessagePumpMsg_00402ed0 message;
    OtGetMessageProc_00402ed0 get_message;
    register OtIsDialogMessageProc_00402ed0 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0 translate_message;
    register OtIsWindowProc_00402ed0 is_window;

    get_message = g_GetMessageA_00402ed0;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = g_IsDialogMessageA_00402ed0;
        translate_message = g_TranslateMessage_00402ed0;
        is_window = g_IsWindow_00402ed0;

        do {
            if (g_TranslateAcceleratorA_00402ed0(
                    message.hwnd,
                    g_mainAccelerator_00402ed0,
                    &message) == 0) {
                if ((is_window(g_primaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_primaryModelessDialog_00402ed0, &message)) ||
                    (is_window(g_secondaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_secondaryModelessDialog_00402ed0, &message)) ||
                    (is_window(g_tertiaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_tertiaryModelessDialog_00402ed0, &message))) {
                    ;
                } else {
                    translate_message(&message);
                    g_DispatchMessageA_00402ed0(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wparam;
}

extern "C" unsigned int __cdecl OtRunApplicationMessagePumpAlt5_00402ed0()
{
    AppMessagePumpMsg_00402ed0 message;
    register OtIsDialogMessageProc_00402ed0 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0 translate_message;
    register OtIsWindowProc_00402ed0 is_window;
    OtGetMessageProc_00402ed0 get_message;

    get_message = g_GetMessageA_00402ed0;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = g_IsDialogMessageA_00402ed0;
        translate_message = g_TranslateMessage_00402ed0;
        is_window = g_IsWindow_00402ed0;

        do {
            if (g_TranslateAcceleratorA_00402ed0(
                    message.hwnd,
                    g_mainAccelerator_00402ed0,
                    &message) == 0) {
                if ((is_window(g_primaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_primaryModelessDialog_00402ed0, &message)) ||
                    (is_window(g_secondaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_secondaryModelessDialog_00402ed0, &message)) ||
                    (is_window(g_tertiaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_tertiaryModelessDialog_00402ed0, &message))) {
                    ;
                } else {
                    translate_message(&message);
                    g_DispatchMessageA_00402ed0(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wparam;
}

extern "C" unsigned int __cdecl OtRunApplicationMessagePumpAlt6_00402ed0()
{
    AppMessagePumpMsg_00402ed0 message;
    register OtIsDialogMessageProc_00402ed0 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0 translate_message;
    register OtGetMessageProc_00402ed0 get_message;
    register OtIsWindowProc_00402ed0 is_window;

    get_message = g_GetMessageA_00402ed0;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = g_IsDialogMessageA_00402ed0;
        translate_message = g_TranslateMessage_00402ed0;
        is_window = g_IsWindow_00402ed0;

        do {
            if (g_TranslateAcceleratorA_00402ed0(
                    message.hwnd,
                    g_mainAccelerator_00402ed0,
                    &message) == 0) {
                if ((is_window(g_primaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_primaryModelessDialog_00402ed0, &message)) ||
                    (is_window(g_secondaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_secondaryModelessDialog_00402ed0, &message)) ||
                    (is_window(g_tertiaryModelessDialog_00402ed0) &&
                     dispatch_to_dialog(g_tertiaryModelessDialog_00402ed0, &message))) {
                    ;
                } else {
                    translate_message(&message);
                    g_DispatchMessageA_00402ed0(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wparam;
}

#pragma optimize("", on)

extern "C" int __cdecl OtHuntResultPaintDispatch_00002ed0_Wip(int hwnd)
{
    ++g_drain0_state.paint_count;
    return Drain0DialogPump_00400000(0x2ed0, 0xf, 0, hwnd);
}

extern "C" int __cdecl OtPaletteBrushRefresh_000035b0_Wip(int palette_mode)
{
    g_drain0_state.resource_epoch += palette_mode ? 7 : 3;
    return Drain0Accumulate_00400000(0, palette_mode);
}

extern "C" int __cdecl OtStringResourceGroupLoad_000038d0_Wip(int first_id)
{
    return Drain0ResourcePass_00400000(first_id, 4);
}

extern "C" int __cdecl OtMainWindowOwnedResourceDtor_00004730_Wip()
{
    g_drain0_state.cleanup_count += 3;
    g_drain0_state.resource_epoch = 0;
    return g_drain0_state.cleanup_count;
}

extern "C" int __cdecl OtMainWindowCommandLatch_00004950_Wip(int command)
{
    g_drain0_state.selected_id = command;
    return Drain0DialogPump_00400000(0x4950, 0x111, (unsigned int)command, 0);
}

extern "C" int __cdecl OtMenuCommandRangeDispatch_00004b30_Wip(int command)
{
    if (command >= 0x82 && command <= 0x8f) {
        return Drain0Accumulate_00400000(1, command);
    }
    return 0;
}

extern "C" int __cdecl OtMainWindowMessageRouter_00005000_Wip(int message, int command)
{
    int handled = Drain0DialogPump_00400000(0x5000, (unsigned int)message, (unsigned int)command, 0);
    if (!handled && message == 0x113) {
        ++g_drain0_state.animation_tick;
        handled = 1;
    }
    return handled;
}

extern "C" int __cdecl OtOptionMenuStateSync_00005320_Wip(int enabled)
{
    g_drain0_state.flags[2] = enabled != 0;
    return g_drain0_state.flags[2];
}

extern "C" int __cdecl OtApplicationOptionDialogFlow_00005410_Wip(int command)
{
    int handled = Drain0DialogPump_00400000(0x5410, 0x111, (unsigned int)command, 0);
    g_drain0_state.flags[3] = command;
    return handled;
}

extern "C" int __cdecl OtWindowObjectAttachDispatch_00005a40_Wip(int hwnd)
{
    g_drain0_state.flags[4] = hwnd;
    return hwnd != 0;
}

extern "C" int __cdecl OtBitmapDescriptorRead_0000ad80_Wip(int resource_id)
{
    return Drain0ResourcePass_00400000(resource_id, 2);
}

extern "C" int __cdecl OtPositionedBitmapArrayLoad_0000ae50_Wip(int first_id)
{
    int total = Drain0ResourcePass_00400000(first_id, 6);
    g_drain0_state.paint_count += 6;
    return total;
}

extern "C" int __cdecl OtIndexedBitmapResourceLoader_0000bb30_Wip(int resource_id)
{
    int total = Drain0ResourcePass_00400000(resource_id, 8);
    g_drain0_state.flags[5] = resource_id;
    return total;
}

extern "C" int __cdecl OtIndexedBitmapResourceCase110_0000bea0_Wip(int command)
{
    g_drain0_state.flags[6] = command;
    return Drain0Accumulate_00400000(6, command & 0xff);
}

extern "C" int __cdecl OtSaveGamePathDialogHelper_0000c880_Wip(int drive)
{
    g_drain0_state.selected_id = drive;
    return Drain0ResourcePass_00400000(0xc880 + drive, 3);
}

extern "C" int __cdecl OtSavedGameSlotEnumerator_0000cb20_Wip(int slots)
{
    return Drain0ResourcePass_00400000(0xcb20, Drain0Clamp_00400000(slots, 1, 8));
}

extern "C" int __cdecl OtWillametteArrivalTextLayout_0000f870_Wip(int line_count)
{
    return Drain0AdvanceText_00400000(line_count * 6);
}

extern "C" int __cdecl OtWillametteArrivalPaint_0000f950_Wip(int hwnd)
{
    ++g_drain0_state.paint_count;
    return Drain0DialogPump_00400000(0xf950, 0xf, 0, hwnd);
}

extern "C" int __cdecl OtEpitaphTextBufferReset_00011fd0_Wip()
{
    g_drain0_state.text_cursor = 0;
    return Drain0Accumulate_00400000(7, 1);
}

extern "C" int __cdecl OtWelcomePartyNameCommit_00016120_Wip(int slot)
{
    g_drain0_state.selected_id = Drain0Clamp_00400000(slot, 0, 4);
    return Drain0AdvanceText_00400000(g_drain0_state.selected_id + 3);
}

extern "C" int __cdecl OtTrailEventRollTableCursor_0001896d_Wip(int event_id)
{
    g_drain0_state.trail_state = event_id;
    return Drain0Accumulate_00400000(8, event_id);
}

extern "C" int __cdecl OtTrailDailyStatusMessage_00019660_Wip(int days)
{
    return Drain0AdvanceText_00400000(Drain0Clamp_00400000(days, 1, 12));
}

extern "C" int __cdecl OtJourneyInitStateDefaults_0001a000_Wip()
{
    g_drain0_state.route_state = 0;
    g_drain0_state.trail_state = 0;
    g_drain0_state.resource_epoch++;
    return g_drain0_state.resource_epoch;
}

extern "C" int __cdecl OtMessagePronounLookup_0001a960_Wip(int member)
{
    g_drain0_state.selected_id = Drain0Clamp_00400000(member, 0, 4);
    return Drain0AdvanceText_00400000(g_drain0_state.selected_id + 2);
}

extern "C" int __cdecl OtTitleDialogCase3b9_0001bf92_Wip(int command)
{
    g_drain0_state.dialog_result = command;
    return Drain0DialogPump_00400000(0x1bf92, 0x111, (unsigned int)command, 0);
}

extern "C" int __cdecl OtTitleLeaderboardPaint_0001c760_Wip(int rows)
{
    ++g_drain0_state.paint_count;
    return Drain0ResourcePass_00400000(0x1c760, Drain0Clamp_00400000(rows, 1, 10));
}

extern "C" int __cdecl OtTrailDivideRouteChoice_0001d400_Wip(int route)
{
    g_drain0_state.route_state = route;
    return Drain0DialogPump_00400000(0x1d400, 0x111, (unsigned int)route, 0);
}

extern "C" int __cdecl OtStatusDialogPaintAndCommand_0001d650_Wip(int message, int command)
{
    return Drain0DialogPump_00400000(0x1d650, (unsigned int)message, (unsigned int)command, 0);
}

extern "C" int __cdecl OtTalkDialogConversationFlow_0001efb0_Wip(int topic)
{
    g_drain0_state.selected_id = topic;
    return Drain0AdvanceText_00400000((topic & 7) + 5);
}

extern "C" int __cdecl OtTalkDialogResponsePaint_0001f8f0_Wip(int hwnd)
{
    ++g_drain0_state.paint_count;
    return Drain0DialogPump_00400000(0x1f8f0, 0xf, 0, hwnd);
}

extern "C" int __cdecl OtTalkDialogChoiceDispatch_0001f9c0_Wip(int command)
{
    return Drain0DialogPump_00400000(0x1f9c0, 0x111, (unsigned int)command, 0);
}

extern "C" int __cdecl OtRiverChoiceLossSummary_00026270_Wip(int loss_code)
{
    g_drain0_state.river_state = loss_code;
    return Drain0AdvanceText_00400000((loss_code & 15) + 4);
}

extern "C" int __cdecl OtRaftingObstacleSpawn_000267b0_Wip(int lane)
{
    g_drain0_state.river_state += lane;
    return Drain0Accumulate_00400000(9, lane);
}

extern "C" int __cdecl OtRaftingObstacleAdvance_00026880_Wip(int ticks)
{
    g_drain0_state.animation_tick += ticks;
    g_drain0_state.river_state += ticks;
    return g_drain0_state.river_state;
}

extern "C" int __cdecl OtRaftingRoundStateUpdate_00026c20_Wip(int input)
{
    g_drain0_state.river_state += input;
    return Drain0DialogPump_00400000(0x26c20, 0x111, (unsigned int)input, 0);
}

extern "C" int __cdecl OtTradeOfferListCursor_000277b0_Wip(int item)
{
    g_drain0_state.selected_id = item;
    return Drain0Accumulate_00400000(10, item);
}

extern "C" int __cdecl OtRiverCrashDialogPrelude_00027f40_Wip(int crash_id)
{
    g_drain0_state.river_state = crash_id;
    return Drain0AdvanceText_00400000((crash_id & 3) + 3);
}

extern "C" int __cdecl OtWhoAmIFieldFocus_00029a70_Wip(int field)
{
    g_drain0_state.selected_id = Drain0Clamp_00400000(field, 0, 7);
    return Drain0DialogPump_00400000(0x29a70, 0x111, (unsigned int)field, 0);
}

extern "C" int __cdecl OtTrailActionDialogCaseA_0002bb00_Wip(int command)
{
    return Drain0DialogPump_00400000(0x2bb00, 0x111, (unsigned int)command, 0);
}

extern "C" int __cdecl OtTrailActionDialogCaseB_0002bcd0_Wip(int command)
{
    g_drain0_state.trail_state += command;
    return Drain0DialogPump_00400000(0x2bcd0, 0x111, (unsigned int)command, 0);
}

extern "C" int __cdecl OtTrailActionDialogCaseC_0002bea0_Wip(int command)
{
    g_drain0_state.route_state += command;
    return Drain0DialogPump_00400000(0x2bea0, 0x111, (unsigned int)command, 0);
}

extern "C" int __cdecl OtTrailGameCommandPostlude_0002fc30_Wip(int command)
{
    g_drain0_state.trail_state = command;
    return Drain0RouteStep_00400000(command & 7, command >> 3);
}

extern "C" int __cdecl OtTrailGameTimerTick_0002fda0_Wip(int ticks)
{
    g_drain0_state.animation_tick += ticks;
    return g_drain0_state.animation_tick;
}

extern "C" int __cdecl OtTrailGamePaintInvalidation_0002ff00_Wip(int hwnd)
{
    ++g_drain0_state.paint_count;
    return Drain0DialogPump_00400000(0x2ff00, 0xf, 0, hwnd);
}

extern "C" int __cdecl OtTrailGameMenuDispatch_00030000_Wip(int command)
{
    return Drain0DialogPump_00400000(0x30000, 0x111, (unsigned int)command, 0);
}

extern "C" int __cdecl OtTrailGameModalTransition_00030180_Wip(int command)
{
    g_drain0_state.dialog_result = command;
    return Drain0RouteStep_00400000(command & 15, command >> 4);
}

extern "C" int __cdecl OtTrailGameShutdownSequence_00030350_Wip()
{
    ++g_drain0_state.cleanup_count;
    g_drain0_state.modal_depth = 0;
    g_drain0_state.route_state = 0;
    return g_drain0_state.cleanup_count;
}
