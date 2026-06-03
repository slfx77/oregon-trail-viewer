// 2026-06-03 isolated semantic recovery probe for
// FUN_00402ed0 / current OtHuntResultPaintDispatch_00002ed0_Wip.
//
// Default-disabled. Enable only for focused local diffs with:
//   /DOTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260603_WIP=1

#ifndef OTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260603_WIP
#define OTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260603_WIP 0
#endif

#if OTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma comment(lib, "user32.lib")

#pragma pack(push, 1)
struct OtMsg_00402ed0_20260603 {
    void* hwnd;
    unsigned int message;
    unsigned int wParam;
    long lParam;
    unsigned int time;
    long point_x;
    long point_y;
};
#pragma pack(pop)

typedef int (__stdcall *OtGetMessageProc_00402ed0_20260603)(
    OtMsg_00402ed0_20260603* message,
    void* window,
    unsigned int min_message,
    unsigned int max_message);
typedef int (__stdcall *OtTranslateAcceleratorProc_00402ed0_20260603)(
    void* window,
    void* accelerator,
    OtMsg_00402ed0_20260603* message);
typedef int (__stdcall *OtIsWindowProc_00402ed0_20260603)(void* window);
typedef int (__stdcall *OtIsDialogMessageProc_00402ed0_20260603)(
    void* dialog,
    OtMsg_00402ed0_20260603* message);
typedef int (__stdcall *OtTranslateMessageProc_00402ed0_20260603)(
    const OtMsg_00402ed0_20260603* message);
typedef long (__stdcall *OtDispatchMessageProc_00402ed0_20260603)(
    const OtMsg_00402ed0_20260603* message);

extern "C" __declspec(dllimport) int __stdcall GetMessageA(
    OtMsg_00402ed0_20260603* message,
    void* window,
    unsigned int min_message,
    unsigned int max_message);
extern "C" __declspec(dllimport) int __stdcall TranslateAcceleratorA(
    void* window,
    void* accelerator,
    OtMsg_00402ed0_20260603* message);
extern "C" __declspec(dllimport) int __stdcall IsWindow(void* window);
extern "C" __declspec(dllimport) int __stdcall IsDialogMessageA(
    void* dialog,
    OtMsg_00402ed0_20260603* message);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(
    const OtMsg_00402ed0_20260603* message);
extern "C" __declspec(dllimport) long __stdcall DispatchMessageA(
    const OtMsg_00402ed0_20260603* message);

extern "C" void* DAT_004390b4 = 0;
extern "C" void* DAT_004390c8 = 0;
extern "C" void* DAT_004390cc = 0;
extern "C" void* DAT_004390d0 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260603_HuntWip()
{
    OtMsg_00402ed0_20260603 message;
    register OtGetMessageProc_00402ed0_20260603 get_message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    void* dialog;

    get_message = GetMessageA;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = IsDialogMessageA;
        translate_message = TranslateMessage;
        is_window = IsWindow;

        do {
            if (TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message) == 0) {
                dialog = DAT_004390c8;
                if (!is_window(dialog) ||
                    !dispatch_to_dialog(dialog, &message)) {
                    dialog = DAT_004390cc;
                    if (!is_window(dialog) ||
                        !dispatch_to_dialog(dialog, &message)) {
                        dialog = DAT_004390d0;
                        if (!is_window(dialog) ||
                            !dispatch_to_dialog(dialog, &message)) {
                            translate_message(&message);
                            DispatchMessageA(&message);
                        }
                    }
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt1()
{
    OtMsg_00402ed0_20260603 message;
    register OtGetMessageProc_00402ed0_20260603 get_message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;

    get_message = GetMessageA;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = IsDialogMessageA;
        translate_message = TranslateMessage;
        is_window = IsWindow;

        do {
            if (TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message) == 0) {
                if ((!is_window(DAT_004390c8) ||
                     !dispatch_to_dialog(DAT_004390c8, &message)) &&
                    (!is_window(DAT_004390cc) ||
                     !dispatch_to_dialog(DAT_004390cc, &message)) &&
                    (!is_window(DAT_004390d0) ||
                     !dispatch_to_dialog(DAT_004390d0, &message))) {
                    translate_message(&message);
                    DispatchMessageA(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt2()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtGetMessageProc_00402ed0_20260603 get_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;

    get_message = GetMessageA;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = IsDialogMessageA;
        translate_message = TranslateMessage;
        is_window = IsWindow;

        do {
            if (TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message) == 0) {
                if ((!is_window(DAT_004390c8) ||
                     !dispatch_to_dialog(DAT_004390c8, &message)) &&
                    (!is_window(DAT_004390cc) ||
                     !dispatch_to_dialog(DAT_004390cc, &message)) &&
                    (!is_window(DAT_004390d0) ||
                     !dispatch_to_dialog(DAT_004390d0, &message))) {
                    translate_message(&message);
                    DispatchMessageA(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt3()
{
    OtMsg_00402ed0_20260603 message;
    register OtGetMessageProc_00402ed0_20260603 get_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;

    get_message = GetMessageA;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = IsDialogMessageA;
        translate_message = TranslateMessage;
        is_window = IsWindow;

        do {
            if (TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message) == 0) {
                if ((!is_window(DAT_004390c8) ||
                     !dispatch_to_dialog(DAT_004390c8, &message)) &&
                    (!is_window(DAT_004390cc) ||
                     !dispatch_to_dialog(DAT_004390cc, &message)) &&
                    (!is_window(DAT_004390d0) ||
                     !dispatch_to_dialog(DAT_004390d0, &message))) {
                    translate_message(&message);
                    DispatchMessageA(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt4()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtGetMessageProc_00402ed0_20260603 get_message;

    get_message = GetMessageA;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = IsDialogMessageA;
        translate_message = TranslateMessage;
        is_window = IsWindow;

        do {
            if (TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message) == 0) {
                if ((!is_window(DAT_004390c8) ||
                     !dispatch_to_dialog(DAT_004390c8, &message)) &&
                    (!is_window(DAT_004390cc) ||
                     !dispatch_to_dialog(DAT_004390cc, &message)) &&
                    (!is_window(DAT_004390d0) ||
                     !dispatch_to_dialog(DAT_004390d0, &message))) {
                    translate_message(&message);
                    DispatchMessageA(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt5()
{
    OtMsg_00402ed0_20260603 message;
    OtGetMessageProc_00402ed0_20260603 get_message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;

    get_message = GetMessageA;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = IsDialogMessageA;
        translate_message = TranslateMessage;
        is_window = IsWindow;

        do {
            if (TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message) == 0) {
                if ((!is_window(DAT_004390c8) ||
                     !dispatch_to_dialog(DAT_004390c8, &message)) &&
                    (!is_window(DAT_004390cc) ||
                     !dispatch_to_dialog(DAT_004390cc, &message)) &&
                    (!is_window(DAT_004390d0) ||
                     !dispatch_to_dialog(DAT_004390d0, &message))) {
                    translate_message(&message);
                    DispatchMessageA(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt6()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtGetMessageProc_00402ed0_20260603 get_message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;

    is_window = IsWindow;
    get_message = GetMessageA;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = IsDialogMessageA;
        translate_message = TranslateMessage;

        do {
            if (TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message) == 0) {
                if ((!is_window(DAT_004390c8) ||
                     !dispatch_to_dialog(DAT_004390c8, &message)) &&
                    (!is_window(DAT_004390cc) ||
                     !dispatch_to_dialog(DAT_004390cc, &message)) &&
                    (!is_window(DAT_004390d0) ||
                     !dispatch_to_dialog(DAT_004390d0, &message))) {
                    translate_message(&message);
                    DispatchMessageA(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt7()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtGetMessageProc_00402ed0_20260603 get_message;

    is_window = IsWindow;
    get_message = GetMessageA;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = IsDialogMessageA;
        translate_message = TranslateMessage;

        do {
            if (TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message) == 0) {
                if ((!is_window(DAT_004390c8) ||
                     !dispatch_to_dialog(DAT_004390c8, &message)) &&
                    (!is_window(DAT_004390cc) ||
                     !dispatch_to_dialog(DAT_004390cc, &message)) &&
                    (!is_window(DAT_004390d0) ||
                     !dispatch_to_dialog(DAT_004390d0, &message))) {
                    translate_message(&message);
                    DispatchMessageA(&message);
                }
            }
        } while (get_message(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

#pragma optimize("", on)

#endif
