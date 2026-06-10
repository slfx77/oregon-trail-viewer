// Focused semantic recovery for FUN_00405000 @ 0x00405000.
//
// Default-disabled so normal match-candidate builds do not add another active
// WIP symbol. Enable only for focused comparison builds:
//   -ExtraCompileFlags /DOTWIN_ENABLE_MAIN_WINDOW_MESSAGE_ROUTER_20260605

#if defined(OTWIN_ENABLE_MAIN_WINDOW_MESSAGE_ROUTER_20260605)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) int __stdcall IsMenu(void* menu);
extern "C" __declspec(dllimport) unsigned int __stdcall EnableMenuItem(
    void* menu,
    unsigned int item,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall IsWindow(void* window);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall IsClipboardFormatAvailable(
    unsigned int format);

#pragma comment(lib, "user32.lib")

typedef unsigned int (__stdcall *EnableMenuItemProc_00405000_20260605)(
    void* menu,
    unsigned int item,
    unsigned int flags);
typedef int (__stdcall *IsWindowProc_00405000_20260605)(void* window);
typedef long (__stdcall *SendMessageProc_00405000_20260605)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma pack(push, 1)
struct MainWindowMessageRouterState_00405000_20260605 {
    char reserved_00[8];
    int screen_state;
    char reserved_0c[4];
    void* active_child_window;

    void OtMainWindowMessageRouter_00005000_20260605_Wip(void* menu);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void MainWindowMessageRouterState_00405000_20260605::
    OtMainWindowMessageRouter_00005000_20260605_Wip(void* menu)
{
    register void* main_menu = menu;
    register EnableMenuItemProc_00405000_20260605 enable_menu;
    void* child_window;
    register IsWindowProc_00405000_20260605 is_window;
    register SendMessageProc_00405000_20260605 send_message;

    if (IsMenu(main_menu) == 0) {
        return;
    }

    switch (screen_state) {
    case 0:
    case 1:
        enable_menu = EnableMenuItem;
        enable_menu(main_menu, 0x64, 1);
        enable_menu(main_menu, 0x65, 1);
        enable_menu(main_menu, 0x66, 1);
        enable_menu(main_menu, 0x67, 1);
        enable_menu(main_menu, 0x68, 1);
        enable_menu(main_menu, 0x69, 1);
        break;

    case 2:
        enable_menu = EnableMenuItem;
        enable_menu(main_menu, 0x64, 0);
        enable_menu(main_menu, 0x65, 0);
        enable_menu(main_menu, 0x66, 1);
        enable_menu(main_menu, 0x67, 1);
        enable_menu(main_menu, 0x68, 1);
        enable_menu(main_menu, 0x69, 0);
        break;

    case 3:
    case 4:
    case 5:
        enable_menu = EnableMenuItem;
        enable_menu(main_menu, 0x64, 1);
        enable_menu(main_menu, 0x65, 0);
        enable_menu(main_menu, 0x66, 1);
        enable_menu(main_menu, 0x67, 1);
        enable_menu(main_menu, 0x68, 0);
        enable_menu(main_menu, 0x69, 0);
        break;

    case 6:
    case 7:
        enable_menu = EnableMenuItem;
        enable_menu(main_menu, 0x64, 1);
        enable_menu(main_menu, 0x65, 1);
        enable_menu(main_menu, 0x66, 0);
        enable_menu(main_menu, 0x67, 0);
        enable_menu(main_menu, 0x68, 0);
        enable_menu(main_menu, 0x69, 0);
        break;

    case 10:
        enable_menu = EnableMenuItem;
        enable_menu(main_menu, 0x64, 1);
        enable_menu(main_menu, 0x65, 1);
        enable_menu(main_menu, 0x66, 0);
        enable_menu(main_menu, 0x67, 0);
        enable_menu(main_menu, 0x68, 0);
        enable_menu(main_menu, 0x69, 1);
        break;

    case 8:
    case 9:
    case 11:
        enable_menu = EnableMenuItem;
        enable_menu(main_menu, 0x64, 1);
        enable_menu(main_menu, 0x65, 1);
        enable_menu(main_menu, 0x66, 0);
        enable_menu(main_menu, 0x67, 0);
        enable_menu(main_menu, 0x68, 1);
        enable_menu(main_menu, 0x69, 1);
        break;

    default:
        enable_menu = EnableMenuItem;
        enable_menu(main_menu, 0x64, 0);
        enable_menu(main_menu, 0x65, 0);
        enable_menu(main_menu, 0x66, 1);
        enable_menu(main_menu, 0x67, 0);
        enable_menu(main_menu, 0x68, 1);
        enable_menu(main_menu, 0x69, 0);
        break;
    }

    switch (screen_state) {
    case 0:
    case 1:
        enable_menu(main_menu, 0x78, 1);
        enable_menu(main_menu, 0x79, 1);
        enable_menu(main_menu, 0x7a, 1);
        enable_menu(main_menu, 0x7b, 1);
        enable_menu(main_menu, 0x7c, 1);
        enable_menu(main_menu, 0x7d, 1);
        enable_menu(main_menu, 0x82, 1);
        enable_menu(main_menu, 0x83, 1);
        enable_menu(main_menu, 0x84, 1);
        enable_menu(main_menu, 0x85, 1);
        break;

    case 2:
    case 3:
        enable_menu(main_menu, 0x78, 0);
        enable_menu(main_menu, 0x79, 0);
        enable_menu(main_menu, 0x7a, 0);
        enable_menu(main_menu, 0x7b, 0);
        enable_menu(main_menu, 0x7c, 0);
        enable_menu(main_menu, 0x7d, 0);
        enable_menu(main_menu, 0x82, 0);
        enable_menu(main_menu, 0x83, 0);
        enable_menu(main_menu, 0x84, 0);
        enable_menu(main_menu, 0x85, 0);
        break;

    default:
        enable_menu(main_menu, 0x78, 1);
        enable_menu(main_menu, 0x79, 0);
        enable_menu(main_menu, 0x7a, 0);
        enable_menu(main_menu, 0x7b, 0);
        enable_menu(main_menu, 0x7c, 0);
        enable_menu(main_menu, 0x7d, 0);
        enable_menu(main_menu, 0x82, 0);
        enable_menu(main_menu, 0x83, 0);
        enable_menu(main_menu, 0x84, 0);
        enable_menu(main_menu, 0x85, 0);
        break;
    }

    if (screen_state != 10) {
        enable_menu(main_menu, 0x6e, 1);
        enable_menu(main_menu, 0x6f, 1);
        enable_menu(main_menu, 0x70, 1);
        enable_menu(main_menu, 0x71, 1);
        enable_menu(main_menu, 0x72, 1);
        return;
    }

    child_window = active_child_window;
    is_window = IsWindow;
    if (is_window(child_window) == 0) {
        enable_menu(main_menu, 0x6e, 1);
        enable_menu(main_menu, 0x6f, 1);
        enable_menu(main_menu, 0x70, 1);
        enable_menu(main_menu, 0x71, 1);
        enable_menu(main_menu, 0x72, 1);
        return;
    }

    send_message = SendMessageA;
    if (send_message(child_window, 0xc6, 0, 0) != 0) {
        enable_menu(main_menu, 0x6e, 0);
    } else {
        enable_menu(main_menu, 0x6e, 1);
    }

    if (send_message(child_window, 0xb0, 0, 0) > 0) {
        enable_menu(main_menu, 0x6f, 0);
        enable_menu(main_menu, 0x70, 0);
        enable_menu(main_menu, 0x72, 0);
    } else {
        enable_menu(main_menu, 0x6f, 1);
        enable_menu(main_menu, 0x70, 1);
        enable_menu(main_menu, 0x72, 1);
    }

    if (IsClipboardFormatAvailable(1) != 0) {
        enable_menu(main_menu, 0x71, 0);
    } else {
        enable_menu(main_menu, 0x71, 1);
    }
}

#pragma optimize("", on)

#endif
