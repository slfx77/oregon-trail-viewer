// Semantic recovery for the secondary application option toggle @ 0x00405770.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strcpy)

extern "C" __declspec(dllimport) int __stdcall IsWindow(void* window);
extern "C" __declspec(dllimport) int __stdcall IsIconic(void* window);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char* section,
    const char* key,
    const char* value,
    const char* file);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "kernel32.lib")

extern "C" int g_secondaryOptionEnabled_00405770 = 0;
extern "C" void* g_activeScreenWindow_00405770 = 0;
extern "C" const char* g_iniFilePath_00405770 = 0;

extern "C" char g_secondaryOptionKey_00405770[] = "Option";
extern "C" char g_secondaryOptionOnValue_00405770[] = "on";
extern "C" char g_secondaryOptionOffValue_00405770[] = "off";
extern "C" char g_iniGameConfiguration_00405770[] = "Game Configuration";

#pragma pack(push, 1)
struct ApplicationSecondaryOption_00405770 {
    char reserved_00[4];
    void* main_window;

    void OtToggleMenuItemCheckState_00405770(int command_id, int check_state);
    void OtToggleOtherApplicationOption_00405770_RealCpp();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void ApplicationSecondaryOption_00405770::OtToggleMenuItemCheckState_00405770(
    int,
    int)
{
}

void ApplicationSecondaryOption_00405770::OtToggleOtherApplicationOption_00405770_RealCpp()
{
    char value[4];

    if (g_secondaryOptionEnabled_00405770 != 0) {
        strcpy(value, g_secondaryOptionOffValue_00405770);
        g_secondaryOptionEnabled_00405770 = 0;
        if (IsWindow(g_activeScreenWindow_00405770) != 0) {
            if (IsIconic(main_window) == 0) {
                PostMessageA(g_activeScreenWindow_00405770, 0x046b, 0, 0);
            }
        }
    } else {
        strcpy(value, g_secondaryOptionOnValue_00405770);
        g_secondaryOptionEnabled_00405770 = 1;
        if (IsWindow(g_activeScreenWindow_00405770) != 0) {
            if (IsIconic(main_window) == 0) {
                PostMessageA(g_activeScreenWindow_00405770, 0x046a, 0, 0);
            }
        }
    }

    WritePrivateProfileStringA(
        g_iniGameConfiguration_00405770,
        g_secondaryOptionKey_00405770,
        value,
        g_iniFilePath_00405770);
    OtToggleMenuItemCheckState_00405770(0x79, 2);
}

#pragma optimize("", on)
