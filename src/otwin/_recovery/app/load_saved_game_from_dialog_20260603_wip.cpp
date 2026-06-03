// Isolated semantic recovery for OtLoadSavedGameFromDialog @ 0x0040c4e0.
//
// Default-disabled. Enable focused probes with:
//   /DOTWIN_ENABLE_LOAD_SAVED_GAME_FROM_DIALOG_20260603_WIP=1

#ifndef OTWIN_ENABLE_LOAD_SAVED_GAME_FROM_DIALOG_20260603_WIP
#define OTWIN_ENABLE_LOAD_SAVED_GAME_FROM_DIALOG_20260603_WIP 0
#endif

#if OTWIN_ENABLE_LOAD_SAVED_GAME_FROM_DIALOG_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(memcpy, memset, strcmp)

typedef void* HWND_0040c4e0_20260603;
typedef void* HANDLE_0040c4e0_20260603;
typedef unsigned long DWORD_0040c4e0_20260603;

typedef int (__stdcall *CreateFileAFn_0040c4e0_20260603)(
    const char* file_name,
    DWORD_0040c4e0_20260603 desired_access,
    DWORD_0040c4e0_20260603 share_mode,
    void* security_attributes,
    DWORD_0040c4e0_20260603 creation_disposition,
    DWORD_0040c4e0_20260603 flags_and_attributes,
    HANDLE_0040c4e0_20260603 template_file);
typedef int (__stdcall *ReadFileFn_0040c4e0_20260603)(
    HANDLE_0040c4e0_20260603 file,
    void* buffer,
    DWORD_0040c4e0_20260603 bytes_to_read,
    DWORD_0040c4e0_20260603* bytes_read,
    void* overlapped);
typedef int (__stdcall *CloseHandleFn_0040c4e0_20260603)(
    HANDLE_0040c4e0_20260603 handle);
typedef void* (__stdcall *GlobalLockFn_0040c4e0_20260603)(void* handle);
typedef int (__stdcall *GlobalUnlockFn_0040c4e0_20260603)(void* handle);
typedef int (__stdcall *MessageBoxAFn_0040c4e0_20260603)(
    HWND_0040c4e0_20260603 window,
    const char* text,
    const char* caption,
    unsigned int type);
typedef unsigned long (__stdcall *GetPrivateProfileStringAFn_0040c4e0_20260603)(
    const char* section,
    const char* key,
    const char* default_value,
    char* returned_string,
    DWORD_0040c4e0_20260603 size,
    const char* file_name);
typedef int (__stdcall *WritePrivateProfileStringAFn_0040c4e0_20260603)(
    const char* section,
    const char* key,
    const char* string_value,
    const char* file_name);

#pragma pack(push, 1)
struct OpenFileNameA_0040c4e0_20260603 {
    DWORD_0040c4e0_20260603 lStructSize;
    HWND_0040c4e0_20260603 hwndOwner;
    void* hInstance;
    const char* lpstrFilter;
    char* lpstrCustomFilter;
    DWORD_0040c4e0_20260603 nMaxCustFilter;
    DWORD_0040c4e0_20260603 nFilterIndex;
    char* lpstrFile;
    DWORD_0040c4e0_20260603 nMaxFile;
    char* lpstrFileTitle;
    DWORD_0040c4e0_20260603 nMaxFileTitle;
    const char* lpstrInitialDir;
    const char* lpstrTitle;
    DWORD_0040c4e0_20260603 Flags;
    unsigned short nFileOffset;
    unsigned short nFileExtension;
    const char* lpstrDefExt;
    long lCustData;
    void* lpfnHook;
    const char* lpTemplateName;
};

struct JourneyState_0040c4e0_20260603 {
    char reserved_000[0x8e];
    short route_segment_id;
    char reserved_090[0xc8];

    JourneyState_0040c4e0_20260603();
    void OtResetLoadedJourneyDefaults_0041a000_20260603();
    int OtValidateLoadedJourneyState_004194b0_20260603();
};

struct RouteDescriptor_0040c4e0_20260603 {
    void OtLoadRouteDescriptor_00424dd0_20260603(short segment_id);
};
#pragma pack(pop)

extern "C" CreateFileAFn_0040c4e0_20260603
    PTR_CreateFileA_0040c4e0_20260603 = 0;
extern "C" ReadFileFn_0040c4e0_20260603
    PTR_ReadFile_0040c4e0_20260603 = 0;
extern "C" CloseHandleFn_0040c4e0_20260603
    PTR_CloseHandle_0040c4e0_20260603 = 0;
extern "C" GlobalLockFn_0040c4e0_20260603
    PTR_GlobalLock_0040c4e0_20260603 = 0;
extern "C" GlobalUnlockFn_0040c4e0_20260603
    PTR_GlobalUnlock_0040c4e0_20260603 = 0;
extern "C" MessageBoxAFn_0040c4e0_20260603
    PTR_MessageBoxA_0040c4e0_20260603 = 0;
extern "C" GetPrivateProfileStringAFn_0040c4e0_20260603
    PTR_GetPrivateProfileStringA_0040c4e0_20260603 = 0;
extern "C" WritePrivateProfileStringAFn_0040c4e0_20260603
    PTR_WritePrivateProfileStringA_0040c4e0_20260603 = 0;

extern "C" JourneyState_0040c4e0_20260603*
    g_journeyState_0040c4e0_20260603 = 0;
extern "C" RouteDescriptor_0040c4e0_20260603*
    g_activeRouteDescriptor_0040c4e0_20260603 = 0;
extern "C" void* g_journalTextGlobalHandle_0040c4e0_20260603 = 0;
extern "C" char g_loadedSaveFileTitle_0040c4e0_20260603[0x104] = { 0 };

extern "C" const char* PTR_s_oregon_ini_0040c4e0_20260603 = "oregon.ini";
extern "C" const char g_emptyString_0040c4e0_20260603[] = "";
extern "C" const char g_oregonTrailCaption_0040c4e0_20260603[] =
    "The Oregon Trail";
extern "C" const char g_gameConfiguration_0040c4e0_20260603[] =
    "Game Configuration";
extern "C" const char g_gameDir_0040c4e0_20260603[] = "Game Dir";
extern "C" const char g_saveFileDefExt_0040c4e0_20260603[] = "SAV";
extern "C" const char g_loadSavedGameTitle_0040c4e0_20260603[] =
    "Load a Saved Game";
extern "C" const char g_unreadableSavedGameText_0040c4e0_20260603[] =
    "This saved game is unreadable.";
extern "C" const char g_notOregonTrailSaveText_0040c4e0_20260603[] =
    "The file is not an Oregon Trail file.";
extern "C" const char g_savedGameFilter_0040c4e0_20260603[27] =
    "Oregon Trail games\0*.SAV\0";

extern void* __cdecl operator new(unsigned int bytes);
extern void __cdecl operator delete(void* block);

extern "C" int __stdcall
OtLoadSavedGame_GetOpenFileNameThunk_20260603(
    OpenFileNameA_0040c4e0_20260603*)
{
    return 0;
}

extern "C" void __cdecl
OtLoadSavedGame_CopyBounded_00430c50_20260603(
    char*,
    const char*,
    int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

JourneyState_0040c4e0_20260603::JourneyState_0040c4e0_20260603()
{
}

void JourneyState_0040c4e0_20260603::
    OtResetLoadedJourneyDefaults_0041a000_20260603()
{
}

int JourneyState_0040c4e0_20260603::
    OtValidateLoadedJourneyState_004194b0_20260603()
{
    return 1;
}

void RouteDescriptor_0040c4e0_20260603::
    OtLoadRouteDescriptor_00424dd0_20260603(short)
{
}

extern "C" int __cdecl
OtLoadSavedGameFromDialog_0000c4e0_20260603_Wip(
    HWND_0040c4e0_20260603 owner_window)
{
    char file_title[0x104];
    char initial_dir[0x104];
    char file_name[0x104];
    char filter_text[27];
    OpenFileNameA_0040c4e0_20260603 open_file_name;
    JourneyState_0040c4e0_20260603* replacement_journey;
    DWORD_0040c4e0_20260603 bytes_read;
    register HANDLE_0040c4e0_20260603 file;
    void* journal_text;
    register int zero;
    register int loaded;
    register ReadFileFn_0040c4e0_20260603 read_file;

    memcpy(filter_text, g_savedGameFilter_0040c4e0_20260603, 27);
    zero = 0;
    loaded = zero;
    memset(&open_file_name, 0, sizeof(open_file_name));

    PTR_GetPrivateProfileStringA_0040c4e0_20260603(
        g_gameConfiguration_0040c4e0_20260603,
        g_gameDir_0040c4e0_20260603,
        g_emptyString_0040c4e0_20260603,
        initial_dir,
        0x100,
        PTR_s_oregon_ini_0040c4e0_20260603);

    file_name[0] = static_cast<char>(zero);
    open_file_name.lStructSize = sizeof(open_file_name);
    open_file_name.hwndOwner = owner_window;
    open_file_name.lpstrFilter = filter_text;
    open_file_name.lpstrFile = file_name;
    open_file_name.nMaxFile = 0x104;
    open_file_name.lpstrFileTitle = file_title;
    open_file_name.nMaxFileTitle = 0x104;
    open_file_name.lpstrInitialDir = initial_dir;
    open_file_name.lpstrDefExt = g_saveFileDefExt_0040c4e0_20260603;
    open_file_name.lpstrTitle = g_loadSavedGameTitle_0040c4e0_20260603;
    open_file_name.Flags = 0x100c;

    if (OtLoadSavedGame_GetOpenFileNameThunk_20260603(&open_file_name) == 0) {
        return loaded;
    }

    file = reinterpret_cast<HANDLE_0040c4e0_20260603>(
        PTR_CreateFileA_0040c4e0_20260603(
            open_file_name.lpstrFile,
            0x80000000,
            1,
            reinterpret_cast<void*>(zero),
            3,
            1,
            reinterpret_cast<HANDLE_0040c4e0_20260603>(zero)));
    if (file == reinterpret_cast<HANDLE_0040c4e0_20260603>(-1)) {
        PTR_MessageBoxA_0040c4e0_20260603(
            reinterpret_cast<HWND_0040c4e0_20260603>(zero),
            g_unreadableSavedGameText_0040c4e0_20260603,
            g_oregonTrailCaption_0040c4e0_20260603,
            zero);
        return zero;
    }

    g_journeyState_0040c4e0_20260603->
        OtResetLoadedJourneyDefaults_0041a000_20260603();

    read_file = PTR_ReadFile_0040c4e0_20260603;
    if (read_file(
            file,
            g_journeyState_0040c4e0_20260603,
            0x158,
            &bytes_read,
            reinterpret_cast<void*>(zero)) == 0) {
        return zero;
    }

    journal_text =
        PTR_GlobalLock_0040c4e0_20260603(
            g_journalTextGlobalHandle_0040c4e0_20260603);
    read_file(file, journal_text, 0x7d00, &bytes_read, 0);
    PTR_CloseHandle_0040c4e0_20260603(file);

    if (bytes_read != 0) {
        --bytes_read;
        static_cast<char*>(journal_text)[bytes_read] = 0;
    }

    PTR_GlobalUnlock_0040c4e0_20260603(
        g_journalTextGlobalHandle_0040c4e0_20260603);
    loaded = 1;

    g_activeRouteDescriptor_0040c4e0_20260603->
        OtLoadRouteDescriptor_00424dd0_20260603(
            g_journeyState_0040c4e0_20260603->route_segment_id);

    if (g_journeyState_0040c4e0_20260603->
            OtValidateLoadedJourneyState_004194b0_20260603() == 0) {
        PTR_MessageBoxA_0040c4e0_20260603(
            0,
            g_notOregonTrailSaveText_0040c4e0_20260603,
            g_oregonTrailCaption_0040c4e0_20260603,
            0);
        operator delete(g_journeyState_0040c4e0_20260603);
        replacement_journey = new JourneyState_0040c4e0_20260603;
        loaded = 0;
        g_journeyState_0040c4e0_20260603 = replacement_journey;
    } else {
        OtLoadSavedGame_CopyBounded_00430c50_20260603(
            g_loadedSaveFileTitle_0040c4e0_20260603,
            open_file_name.lpstrFileTitle,
            0x104);
        file_name[open_file_name.nFileOffset - 1] = 0;
        if (strcmp(file_name, initial_dir) != 0) {
            PTR_WritePrivateProfileStringA_0040c4e0_20260603(
                g_gameConfiguration_0040c4e0_20260603,
                g_gameDir_0040c4e0_20260603,
                file_name,
                PTR_s_oregon_ini_0040c4e0_20260603);
        }
    }

    return loaded;
}

#pragma optimize("", on)

#endif
