#ifndef OTWIN_ENABLE_APPLICATION_OPTION_DIALOG_FLOW_20260605_WIP
#define OTWIN_ENABLE_APPLICATION_OPTION_DIALOG_FLOW_20260605_WIP 0
#endif

#if OTWIN_ENABLE_APPLICATION_OPTION_DIALOG_FLOW_20260605_WIP

// Isolated semantic WIP for FUN_00405410 / application option-dialog flow.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strcmp)
#pragma intrinsic(memset)

#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")

extern "C" __declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(
    const char* section,
    const char* key,
    int default_value,
    const char* file_name);
extern "C" __declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(
    const char* section,
    const char* key,
    const char* default_value,
    char* returned_string,
    unsigned long size,
    const char* file_name);
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char* section,
    const char* key,
    const char* value,
    const char* file_name);
extern "C" __declspec(dllimport) void* __stdcall GetMenu(void* window);
extern "C" __declspec(dllimport) void* __stdcall GetSubMenu(
    void* menu,
    int position);
extern "C" __declspec(dllimport) unsigned int __stdcall CheckMenuItem(
    void* menu,
    unsigned int item,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall DeleteMenu(
    void* menu,
    unsigned int position,
    unsigned int flags);

extern "C" char* __cdecl _strlwr(char* text);

extern "C" int DAT_004390e0;
extern "C" int DAT_004390e4;
extern "C" const char* PTR_s_oregon_ini_004390dc;

extern "C" const char s_Game_Configuration_00439124[];
extern "C" const char s_simulation_speed_00439138[];
extern "C" const char s_hunt_time_0043914c[];

extern "C" int DAT_004390e8 = 0;
extern "C" int DAT_004390ec = 0;
extern "C" int DAT_004390f0 = 0;
extern "C" int DAT_004390f4 = 0;

extern "C" const char s_GraveSites_004394dc_00405410[] = "GraveSites";
extern "C" const char s_List_of_Legends_004394e8_00405410[] =
    "List of Legends";
extern "C" const char s_Music_004394f8_00405410[] = "Music";
extern "C" const char s_Sound_00439500_00405410[] = "Sound";
extern "C" const char s_on_00439508_00405410[] = "on";

#pragma pack(push, 1)
struct ApplicationOptionDialogFlow_00005410 {
    char reserved_00[4];
    void* main_window;

    void OtApplicationOptionDialogFlow_00005410_Candidate();
    void OtApplicationOptionDialogFlowAlt2_00005410_Candidate();
};
#pragma pack(pop)

#define OT_CLEAR_TEN_BYTES(buffer)     \
    do {                               \
        *(int*)&(buffer)[0] = 0;       \
        *(int*)&(buffer)[4] = 0;       \
        *(short*)&(buffer)[8] = 0;     \
    } while (0)

#pragma optimize("s", off)
#pragma optimize("t", on)

void ApplicationOptionDialogFlow_00005410::
    OtApplicationOptionDialogFlow_00005410_Candidate()
{
    char option_value[10];
    char configuration[] = "Game Configuration";
    char unused_menu_text[25];
    register ApplicationOptionDialogFlow_00005410* state = this;
    void* options_menu;

    DAT_004390e0 = GetPrivateProfileIntA(
        configuration,
        s_simulation_speed_00439138,
        4,
        PTR_s_oregon_ini_004390dc);
    DAT_004390e4 = GetPrivateProfileIntA(
        configuration,
        s_hunt_time_0043914c,
        60,
        PTR_s_oregon_ini_004390dc);

    OT_CLEAR_TEN_BYTES(option_value);
    GetPrivateProfileStringA(
        configuration,
        s_Sound_00439500_00405410,
        s_on_00439508_00405410,
        option_value,
        9,
        PTR_s_oregon_ini_004390dc);
    _strlwr(option_value);
    if (strcmp(option_value, s_on_00439508_00405410) == 0) {
        DAT_004390e8 = 1;
    } else {
        DAT_004390e8 = 0;
    }

    OT_CLEAR_TEN_BYTES(option_value);
    GetPrivateProfileStringA(
        configuration,
        s_Music_004394f8_00405410,
        s_on_00439508_00405410,
        option_value,
        9,
        PTR_s_oregon_ini_004390dc);
    _strlwr(option_value);
    if (strcmp(option_value, s_on_00439508_00405410) == 0) {
        DAT_004390ec = 1;
    } else {
        DAT_004390ec = 0;
    }

    OT_CLEAR_TEN_BYTES(option_value);
    GetPrivateProfileStringA(
        configuration,
        s_List_of_Legends_004394e8_00405410,
        s_on_00439508_00405410,
        option_value,
        9,
        PTR_s_oregon_ini_004390dc);
    if (strcmp(option_value, s_on_00439508_00405410) == 0) {
        DAT_004390f0 = 1;
        WritePrivateProfileStringA(
            configuration,
            s_List_of_Legends_004394e8_00405410,
            option_value,
            PTR_s_oregon_ini_004390dc);
    } else {
        DAT_004390f0 = 0;
    }

    OT_CLEAR_TEN_BYTES(option_value);
    GetPrivateProfileStringA(
        configuration,
        s_GraveSites_004394dc_00405410,
        s_on_00439508_00405410,
        option_value,
        9,
        PTR_s_oregon_ini_004390dc);
    if (strcmp(option_value, s_on_00439508_00405410) == 0) {
        DAT_004390f4 = 1;
        WritePrivateProfileStringA(
            configuration,
            s_GraveSites_004394dc_00405410,
            option_value,
            PTR_s_oregon_ini_004390dc);
    } else {
        DAT_004390f4 = 0;
    }

    options_menu = GetSubMenu(GetMenu(state->main_window), 2);

    memset(unused_menu_text, 0, sizeof(unused_menu_text));

    CheckMenuItem(options_menu, 0x7a, DAT_004390e8 == 0 ? 0 : 8);
    CheckMenuItem(
        options_menu,
        0x79,
        DAT_004390ec == 0 ? 0 : 8);
    if (DAT_004390f0 == 0) {
        DeleteMenu(options_menu, 0x7b, 0);
    }
}

void ApplicationOptionDialogFlow_00005410::
    OtApplicationOptionDialogFlowAlt2_00005410_Candidate()
{
    char configuration[] = "Game Configuration";
    char option_value[10];
    char unused_menu_text[25];
    register ApplicationOptionDialogFlow_00005410* state = this;
    void* options_menu;

    DAT_004390e0 = GetPrivateProfileIntA(
        configuration,
        s_simulation_speed_00439138,
        4,
        PTR_s_oregon_ini_004390dc);
    DAT_004390e4 = GetPrivateProfileIntA(
        configuration,
        s_hunt_time_0043914c,
        60,
        PTR_s_oregon_ini_004390dc);

    OT_CLEAR_TEN_BYTES(option_value);
    GetPrivateProfileStringA(
        configuration,
        s_Sound_00439500_00405410,
        s_on_00439508_00405410,
        option_value,
        9,
        PTR_s_oregon_ini_004390dc);
    _strlwr(option_value);
    DAT_004390e8 = strcmp(option_value, s_on_00439508_00405410) == 0;

    OT_CLEAR_TEN_BYTES(option_value);
    GetPrivateProfileStringA(
        configuration,
        s_Music_004394f8_00405410,
        s_on_00439508_00405410,
        option_value,
        9,
        PTR_s_oregon_ini_004390dc);
    _strlwr(option_value);
    DAT_004390ec =
        strcmp(option_value, s_on_00439508_00405410) == 0;

    OT_CLEAR_TEN_BYTES(option_value);
    GetPrivateProfileStringA(
        configuration,
        s_List_of_Legends_004394e8_00405410,
        s_on_00439508_00405410,
        option_value,
        9,
        PTR_s_oregon_ini_004390dc);
    if (strcmp(option_value, s_on_00439508_00405410) == 0) {
        DAT_004390f0 = 1;
        WritePrivateProfileStringA(
            configuration,
            s_List_of_Legends_004394e8_00405410,
            option_value,
            PTR_s_oregon_ini_004390dc);
    } else {
        DAT_004390f0 = 0;
    }

    OT_CLEAR_TEN_BYTES(option_value);
    GetPrivateProfileStringA(
        configuration,
        s_GraveSites_004394dc_00405410,
        s_on_00439508_00405410,
        option_value,
        9,
        PTR_s_oregon_ini_004390dc);
    if (strcmp(option_value, s_on_00439508_00405410) == 0) {
        DAT_004390f4 = 1;
        WritePrivateProfileStringA(
            configuration,
            s_GraveSites_004394dc_00405410,
            option_value,
            PTR_s_oregon_ini_004390dc);
    } else {
        DAT_004390f4 = 0;
    }

    options_menu = GetSubMenu(GetMenu(state->main_window), 2);

    memset(unused_menu_text, 0, sizeof(unused_menu_text));

    CheckMenuItem(options_menu, 0x7a, DAT_004390e8 == 0 ? 0 : 8);
    CheckMenuItem(
        options_menu,
        0x79,
        DAT_004390ec == 0 ? 0 : 8);
    if (DAT_004390f0 == 0) {
        DeleteMenu(options_menu, 0x7b, 0);
    }
}

#pragma optimize("", on)

#undef OT_CLEAR_TEN_BYTES

#endif
