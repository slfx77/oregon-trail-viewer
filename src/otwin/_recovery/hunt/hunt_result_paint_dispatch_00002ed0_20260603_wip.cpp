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

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt8()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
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
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt9()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsWindowProc_00402ed0_20260603 is_window = IsWindow;
    register OtGetMessageProc_00402ed0_20260603 get_message = GetMessageA;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;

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
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt10()
{
    OtMsg_00402ed0_20260603 message;
    register OtGetMessageProc_00402ed0_20260603 get_message = GetMessageA;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window = IsWindow;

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
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt11()
{
    OtMsg_00402ed0_20260603 message;
    register OtGetMessageProc_00402ed0_20260603 get_message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    void* accelerator;

    get_message = GetMessageA;
    if (get_message(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = IsDialogMessageA;
        accelerator = DAT_004390b4;
        translate_message = TranslateMessage;
        is_window = IsWindow;

        do {
            if (TranslateAcceleratorA(message.hwnd, accelerator, &message) == 0) {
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
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt12()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt15()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;

    dispatch_to_dialog = IsDialogMessageA;
    if (GetMessageA(&message, 0, 0, 0) != 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt16()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;

    dispatch_to_dialog = IsDialogMessageA;
    translate_message = TranslateMessage;
    is_window = IsWindow;
    if (GetMessageA(&message, 0, 0, 0) != 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt17()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;

    is_window = IsWindow;
    if (GetMessageA(&message, 0, 0, 0) != 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt18()
{
    OtMsg_00402ed0_20260603 message;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt19()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;

    while (GetMessageA(&message, 0, 0, 0) != 0) {
        dispatch_to_dialog = IsDialogMessageA;
        translate_message = TranslateMessage;
        is_window = IsWindow;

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
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt20()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt21()
{
    OtMsg_00402ed0_20260603 message;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtIsWindowProc_00402ed0_20260603 is_window;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt22()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt23()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt24()
{
    OtMsg_00402ed0_20260603 message;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;

    __asm {}
    if (GetMessageA(&message, 0, 0, 0) != 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt25()
{
    OtMsg_00402ed0_20260603 message;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        __asm {}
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt26()
{
    OtMsg_00402ed0_20260603 message;
    register OtGetMessageProc_00402ed0_20260603 get_message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;

    if ((get_message = GetMessageA)(&message, 0, 0, 0) != 0) {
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
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt27()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtGetMessageProc_00402ed0_20260603 get_message;

    if ((get_message = GetMessageA)(&message, 0, 0, 0) != 0) {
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
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt28()
{
    OtMsg_00402ed0_20260603 message;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtGetMessageProc_00402ed0_20260603 get_message;

    if ((get_message = GetMessageA)(&message, 0, 0, 0) != 0) {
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
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt29()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtGetMessageProc_00402ed0_20260603 get_message;

    if ((get_message = GetMessageA)(&message, 0, 0, 0) != 0) {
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
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt30()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsWindowProc_00402ed0_20260603 is_window;
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt31()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsWindowProc_00402ed0_20260603 is_window;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt32()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsWindowProc_00402ed0_20260603 is_window;
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt33()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtIsWindowProc_00402ed0_20260603 is_window;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt34()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        void* accelerator;
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsWindowProc_00402ed0_20260603 is_window;

        dispatch_to_dialog = IsDialogMessageA;
        accelerator = DAT_004390b4;
        translate_message = TranslateMessage;
        is_window = IsWindow;

        do {
            if (TranslateAcceleratorA(message.hwnd, accelerator, &message) == 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt35()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register void* accelerator;
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsWindowProc_00402ed0_20260603 is_window;

        dispatch_to_dialog = IsDialogMessageA;
        accelerator = DAT_004390b4;
        translate_message = TranslateMessage;
        is_window = IsWindow;

        do {
            if (TranslateAcceleratorA(message.hwnd, accelerator, &message) == 0) {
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt36()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        void* accelerator;
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsWindowProc_00402ed0_20260603 is_window;

        dispatch_to_dialog = IsDialogMessageA;
        accelerator = DAT_004390b4;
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt37()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsWindowProc_00402ed0_20260603 is_window;

        dispatch_to_dialog = IsDialogMessageA;
        is_window = IsWindow;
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt38()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsWindowProc_00402ed0_20260603 is_window;

        translate_message = TranslateMessage;
        dispatch_to_dialog = IsDialogMessageA;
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt39()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsWindowProc_00402ed0_20260603 is_window;

        is_window = IsWindow;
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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt40()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsWindowProc_00402ed0_20260603 is_window;

        translate_message = TranslateMessage;
        is_window = IsWindow;
        dispatch_to_dialog = IsDialogMessageA;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt41()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsWindowProc_00402ed0_20260603 is_window;

        is_window = IsWindow;
        translate_message = TranslateMessage;
        dispatch_to_dialog = IsDialogMessageA;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt42()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;

        dispatch_to_dialog = IsDialogMessageA;

        do {
            register OtTranslateMessageProc_00402ed0_20260603 translate_message;
            register OtIsWindowProc_00402ed0_20260603 is_window;

            translate_message = TranslateMessage;
            is_window = IsWindow;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt43()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;

        dispatch_to_dialog = IsDialogMessageA;

        do {
            if (TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message) == 0) {
                register OtTranslateMessageProc_00402ed0_20260603 translate_message;
                register OtIsWindowProc_00402ed0_20260603 is_window;

                translate_message = TranslateMessage;
                is_window = IsWindow;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt44()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtIsWindowProc_00402ed0_20260603 is_window;

        dispatch_to_dialog = IsDialogMessageA;
        is_window = IsWindow;

        do {
            if (TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message) == 0) {
                register OtTranslateMessageProc_00402ed0_20260603 translate_message;

                translate_message = TranslateMessage;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt45()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        OtTranslateMessageProc_00402ed0_20260603 translate_message;
        OtIsWindowProc_00402ed0_20260603 is_window;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt46()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        OtTranslateMessageProc_00402ed0_20260603 translate_message;
        OtIsWindowProc_00402ed0_20260603 is_window;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt47()
{
    OtMsg_00402ed0_20260603 message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
        register OtTranslateMessageProc_00402ed0_20260603 translate_message;
        register OtIsWindowProc_00402ed0_20260603 is_window;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0);
    }

    return message.wParam;
}

#pragma optimize("", on)

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt13()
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
OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt14()
{
    OtMsg_00402ed0_20260603 message;
    register OtIsWindowProc_00402ed0_20260603 is_window = IsWindow;
    register OtGetMessageProc_00402ed0_20260603 get_message = GetMessageA;
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;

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

#endif
