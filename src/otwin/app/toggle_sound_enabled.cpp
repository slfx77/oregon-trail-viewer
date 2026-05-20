// Semantic candidate for OtToggleSoundEnabled @ 0x00405870.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strcpy)

extern "C" __declspec(dllimport) int __stdcall IsIconic(void* window);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall sndPlaySoundA(
    const char* sound,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char* section,
    const char* key,
    const char* value,
    const char* file);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "kernel32.lib")

extern "C" int g_soundEnabled_00405870 = 0;
extern "C" void* g_activeScreenWindow_00405870 = 0;
extern "C" const char* g_iniFilePath_00405870 = 0;

extern "C" char g_iniSoundKey_00405870[] = "Sound";
extern "C" char g_soundOnValue_00405870[] = "on";
extern "C" char g_soundOffValue_00405870[] = "off";
extern "C" char g_iniGameConfiguration_00405870[] = "Game Configuration";

#pragma pack(push, 1)
struct ApplicationSoundOption_00405870 {
    char reserved_00[4];
    void* main_window;

    void OtToggleMenuItemCheckState_00405870(int command_id, int check_state);
    void OtToggleSoundEnabled_00405870_RealCpp();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void ApplicationSoundOption_00405870::OtToggleMenuItemCheckState_00405870(
    int,
    int)
{
}

void ApplicationSoundOption_00405870::OtToggleSoundEnabled_00405870_RealCpp()
{
    char value[4];

    if (g_soundEnabled_00405870 != 0) {
        strcpy(value, g_soundOffValue_00405870);
        g_soundEnabled_00405870 = 0;
        if (g_activeScreenWindow_00405870 != 0) {
            if (IsIconic(main_window) == 0) {
                PostMessageA(g_activeScreenWindow_00405870, 0x0469, 0, 0);
            }
        }
        sndPlaySoundA(0, 0);
    } else {
        strcpy(value, g_soundOnValue_00405870);
        g_soundEnabled_00405870 = 1;
        if (g_activeScreenWindow_00405870 != 0) {
            if (IsIconic(main_window) == 0) {
                PostMessageA(g_activeScreenWindow_00405870, 0x0468, 0, 0);
            }
        }
    }

    WritePrivateProfileStringA(
        g_iniGameConfiguration_00405870,
        g_iniSoundKey_00405870,
        value,
        g_iniFilePath_00405870);
    OtToggleMenuItemCheckState_00405870(0x7a, 3);
}

#pragma optimize("", on)
