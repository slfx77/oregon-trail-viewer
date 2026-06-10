// 2026-06-05 reccmp-focused semantic recovery WIP for
// FUN_00402ed0 / current OtHuntResultPaintDispatch_00002ed0_Wip.
//
// The manifest symbol name is stale: the original RVA is the application
// message pump, not hunt-result paint dispatch logic.
//
// Default-disabled. Enable only for focused local diffs with:
//   /DOTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260605_RECCMP_WIP
#define OTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma comment(lib, "user32.lib")

#pragma pack(push, 1)
struct OtMsg_00402ed0_20260605_Reccmp {
    void* hwnd;
    unsigned int message;
    unsigned int wParam;
    long lParam;
    unsigned int time;
    long point_x;
    long point_y;
};
#pragma pack(pop)

typedef int (__stdcall *OtIsDialogMessageProc_00402ed0_20260605_Reccmp)(
    void* dialog,
    OtMsg_00402ed0_20260605_Reccmp* message);
typedef int (__stdcall *OtTranslateMessageProc_00402ed0_20260605_Reccmp)(
    const OtMsg_00402ed0_20260605_Reccmp* message);
typedef int (__stdcall *OtIsWindowProc_00402ed0_20260605_Reccmp)(void* window);

extern "C" __declspec(dllimport) int __stdcall GetMessageA(
    OtMsg_00402ed0_20260605_Reccmp* message,
    void* window,
    unsigned int min_message,
    unsigned int max_message);
extern "C" __declspec(dllimport) int __stdcall TranslateAcceleratorA(
    void* window,
    void* accelerator,
    OtMsg_00402ed0_20260605_Reccmp* message);
extern "C" __declspec(dllimport) int __stdcall IsWindow(void* window);
extern "C" __declspec(dllimport) int __stdcall IsDialogMessageA(
    void* dialog,
    OtMsg_00402ed0_20260605_Reccmp* message);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(
    const OtMsg_00402ed0_20260605_Reccmp* message);
extern "C" __declspec(dllimport) long __stdcall DispatchMessageA(
    const OtMsg_00402ed0_20260605_Reccmp* message);

// Local accelerator stand-in avoids colliding with another active recovery TU
// that already owns DAT_004390b4 in the full candidate link.
extern "C" void* DAT_004390b4_00402ed0_20260605_Reccmp = 0;
extern "C" void* DAT_004390c8 = 0;
extern "C" void* DAT_004390cc = 0;
extern "C" void* DAT_004390d0 = 0;

#define DAT_004390b4 DAT_004390b4_00402ed0_20260605_Reccmp

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" unsigned int __cdecl
OtRunApplicationMessagePump_00002ed0_20260605_ReccmpWip()
{
    OtMsg_00402ed0_20260605_Reccmp message;

    if (GetMessageA(&message, 0, 0, 0) != 0) {
        register OtIsDialogMessageProc_00402ed0_20260605_Reccmp dispatch_to_dialog;
        void* accelerator;
        register OtTranslateMessageProc_00402ed0_20260605_Reccmp translate_message;
        register OtIsWindowProc_00402ed0_20260605_Reccmp is_window;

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
        } while (GetMessageA(&message, 0, 0, 0) != 0 &&
                 (accelerator = DAT_004390b4, 1));
    }

    return message.wParam;
}

#pragma optimize("", on)

#endif
