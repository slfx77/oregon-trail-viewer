// Product-tree semantic recovery of the main application runtime lifecycle:
// Oregon32.exe RVAs 0x000044f0, 0x00004730, and the associated message
// dispatcher at 0x000039d0. The lifecycle is intentionally kept as ordinary
// C++ so VC4 emits the original nested-constructor/destructor and EH shape.

#include "application_runtime_lifecycle.h"

extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(
    void* instance,
    const void* cursor_name);
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* cursor);
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryA(
    const char* file_name);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* module);
extern "C" __declspec(dllimport) void* __stdcall FindResourceA(
    void* module,
    const void* name,
    const void* type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(
    void* module,
    void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(
    void* resource_handle);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    void* resource_handle);
extern "C" __declspec(dllimport) void __stdcall FatalAppExitA(
    unsigned int action,
    const char* message);
extern "C" __declspec(dllimport) unsigned short __stdcall RegisterClassA(
    const void* window_class);
extern "C" __declspec(dllimport) void* __stdcall LoadIconA(
    void* instance,
    const void* icon_name);
extern "C" __declspec(dllimport) void* __stdcall CreateWindowExA(
    unsigned long ex_style,
    const char* class_name,
    const char* window_name,
    unsigned long style,
    int x,
    int y,
    int width,
    int height,
    void* parent,
    void* menu,
    void* instance,
    void* parameter);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(
    void* window,
    int command_show);
extern "C" __declspec(dllimport) int __stdcall DrawMenuBar(void* window);
extern "C" __declspec(dllimport) void* __stdcall LoadAcceleratorsA(
    void* instance,
    const char* table_name);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* object);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int exit_code);
extern "C" __declspec(dllimport) long __stdcall DefWindowProcA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) void* __stdcall GetDC(void* window);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(
    void* window,
    void* dc);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    void* dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) int __stdcall UnrealizeObject(void* object);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    void* dc);
extern "C" __declspec(dllimport) unsigned long __stdcall GetNearestColor(
    void* dc,
    unsigned long color);
extern "C" __declspec(dllimport) void* __stdcall CreateSolidBrush(
    unsigned long color);

#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

struct WindowClassA_004044f0 {
    unsigned int style;
    void* window_proc;
    int class_extra;
    int window_extra;
    void* instance;
    void* icon;
    void* cursor;
    void* background_brush;
    const char* menu_name;
    const char* class_name;
};

struct DisplayCapabilityPureProbe_00403480 {
    char reserved_00[4];
    void* window;
    void OtProbeIndexedDisplayCapabilityDirectThis_00403480_RealCpp();
};

struct PaletteOwner_004036b0 {
    char reserved_00[4];
    void* owner_window;
    int OtLoadGlobalPalette_004036b0_Semantic();
};

struct FourStringResourceOwner_00403830 {
    void OtLoadFourStringIntoSubResources_00403830_RealCpp();
};

struct StringResourceGroupOwner_004038d0 {
    void OtStringResourceGroupLoad_004038d0_RealCpp();
};

struct ApplicationOptionMenuStateSync_00405320 {
    char reserved_00[4];
    void* main_window;
    void OtOptionMenuStateSync_00405320_RealCpp();
};

extern "C" ApplicationPositionedBitmap_004044f0* __fastcall
    OtInitPositionedBitmap_RealCpp(
        ApplicationPositionedBitmap_004044f0* bitmap);
extern "C" void __fastcall OtFreePositionedBitmapDependencyCall_00406240(
    ApplicationPositionedBitmap_004044f0* bitmap);
extern "C" long __stdcall OtDispatchStoredWindowObject_00405980_RealCpp(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" void __cdecl OtOpenMidiAudioFileMaskClosed_0000cd60_RealCpp(
    void* owner_window,
    const char* filename);
extern "C" void __cdecl OtPlayMidiAudio_0000ced0_RealCpp(int restart);
extern "C" void __cdecl OtOpenWaveAudioFile_0000d110_RealCpp(
    void* owner_window,
    const char* filename);
extern "C" void __cdecl OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
extern "C" void __cdecl OtInitializeJourneyRuntime_0001a120_ProductWip();
extern "C" void __cdecl OtShutdownJourneyRuntime_RealCpp();

extern "C" void* g_applicationModule_00405a40_20260603;
extern "C" int g_initialShowCommand_00405a40_20260603;
extern "C" void* g_mainAccelerator_00402ed0;
extern "C" void* g_resourceModule;
extern "C" void* g_resourceModule_004036b0;
extern "C" void* g_resourceModule_00403830;
extern "C" void* g_gamePalette;
extern "C" int g_usesIndexedColorDisplay;
extern "C" int g_midiAudioEnabled;
extern "C" void* g_optionMenuFont_004390d4_00405320;
extern "C" void* g_dialogFont_004390d8_00405320;

#pragma data_seg(".otdat")
// These are the canonical DAT_00439100 and DAT_004390c0 slots consumed by
// the dialog callbacks as well as initialized here.  Keeping one Product
// definition prevents the runtime lifecycle and callbacks from observing
// different copies of the original globals.
extern "C" int g_appBusyCursorActive_Product_004034d0;
extern "C" int g_resourceLibrarySoundMode_004044f0 = 0;
extern "C" void* g_sharedDialogBackgroundBrush_004390c0;
extern "C" void* g_paletteWhiteBrush_004044f0 = 0;
#pragma data_seg()

#pragma code_seg(".otsem")
extern "C" __declspec(allocate(".otsem"))
const char g_resourceLibraryName_004044f0[] = "oregon32.dll";
extern "C" __declspec(allocate(".otsem"))
const char g_resourceLoadFailure_004044f0[] =
    "Can't load resource library. Exiting.";
extern "C" __declspec(allocate(".otsem"))
const char g_resourceAccessFailure_004044f0[] =
    "Trouble accessing resources.";
extern "C" __declspec(allocate(".otsem"))
const char g_mainWindowClassName_004044f0[] = "Oregon Trail";
extern "C" __declspec(allocate(".otsem"))
const char g_mainWindowTitle_004044f0[] = "The Oregon Trail";
extern "C" __declspec(allocate(".otsem"))
const char g_mainWindowMenuName_004044f0[] = "OREGONMENU";
extern "C" __declspec(allocate(".otsem"))
const char g_mainWindowCreateFailure_004044f0[] =
    "Could not create Oregon Trail window.";
extern "C" __declspec(allocate(".otsem"))
const char g_logoMidiName_004044f0[] = "logo.mid";
extern "C" __declspec(allocate(".otsem"))
const char g_logoWaveName_004044f0[] = "logo.wav";
extern "C" __declspec(allocate(".otsem"))
const char g_acceleratorTableName_004044f0[] = "OTHOTKEYS";

ApplicationPositionedBitmap_004044f0::
    ApplicationPositionedBitmap_004044f0()
{
    OtInitPositionedBitmap_RealCpp(this);
}

ApplicationPositionedBitmap_004044f0::
    ~ApplicationPositionedBitmap_004044f0()
{
    OtFreePositionedBitmapDependencyCall_00406240(this);
}

static void OtRegisterAndCreateMainWindow_004044f0(
    MainWindowRuntimeObject_00405a40* runtime)
{
    WindowClassA_004044f0 window_class;
    window_class.style = 0x2000;
    window_class.window_proc = OtDispatchStoredWindowObject_00405980_RealCpp;
    window_class.class_extra = 0;
    window_class.window_extra = 4;
    window_class.instance = g_applicationModule_00405a40_20260603;
    window_class.icon = LoadIconA(
        g_applicationModule_00405a40_20260603,
        reinterpret_cast<const void*>(0x03e8));
    window_class.cursor = LoadCursorA(
        0,
        reinterpret_cast<const void*>(0x7f00));
    window_class.background_brush = 0;
    window_class.menu_name = g_mainWindowMenuName_004044f0;
    window_class.class_name = g_mainWindowClassName_004044f0;

    RegisterClassA(&window_class);
    runtime->main_window = CreateWindowExA(
        0,
        g_mainWindowClassName_004044f0,
        g_mainWindowTitle_004044f0,
        0x00ca0000ul,
        0,
        0,
        0x280,
        0x1b8,
        0,
        0,
        g_applicationModule_00405a40_20260603,
        runtime);
    if (runtime->main_window == 0) {
        FatalAppExitA(0, g_mainWindowCreateFailure_004044f0);
    }
}

#pragma optimize("s", off)
#pragma optimize("t", on)

void MainWindowRuntimeObject_00405a40::
    OtInitPaletteBrushes_Product_00403530()
{
    MainWindowRuntimeObject_00405a40* runtime = this;
    void* dc = GetDC(runtime->main_window);
    SelectPalette(dc, g_gamePalette, 0);
    UnrealizeObject(g_gamePalette);
    RealizePalette(dc);

    if (g_usesIndexedColorDisplay != 0) {
        g_sharedDialogBackgroundBrush_004390c0 =
            CreateSolidBrush(0x0288f4fcul);
    } else {
        g_sharedDialogBackgroundBrush_004390c0 =
            CreateSolidBrush(GetNearestColor(dc, 0x0088f4fcul));
    }
    g_paletteWhiteBrush_004044f0 = CreateSolidBrush(0x00fffffful);
    ReleaseDC(runtime->main_window, dc);
}

#pragma optimize("", on)

#pragma optimize("s", off)
#pragma optimize("t", on)

MainWindowRuntimeObject_00405a40::MainWindowRuntimeObject_00405a40()
{
    g_appBusyCursorActive_Product_004034d0 = 1;
    SetCursor(LoadCursorA(0, reinterpret_cast<const void*>(0x7f02)));

    main_window = 0;
    runtime_active = 0;
    reserved_0c = 0;
    interaction_state = 0;
    active_overlay = 0;
    overlay_timer = 0;
    should_start_overlay_timer = 0;

    g_resourceModule = LoadLibraryA(g_resourceLibraryName_004044f0);
    g_resourceModule_004036b0 = g_resourceModule;
    g_resourceModule_00403830 = g_resourceModule;
    if (reinterpret_cast<unsigned long>(g_resourceModule) < 0x20) {
        FatalAppExitA(0, g_resourceLoadFailure_004044f0);
    }

    void* resource_info = FindResourceA(
        g_resourceModule,
        reinterpret_cast<const void*>(0xc8),
        reinterpret_cast<const void*>(0x0a));
    if (resource_info == 0) {
        FatalAppExitA(0, g_resourceAccessFailure_004044f0);
    }
    void* resource_handle = LoadResource(g_resourceModule, resource_info);
    if (resource_handle == 0) {
        FatalAppExitA(0, g_resourceAccessFailure_004044f0);
    }
    int* sound_mode = static_cast<int*>(LockResource(resource_handle));
    if (sound_mode == 0) {
        FatalAppExitA(0, g_resourceAccessFailure_004044f0);
    }
    g_resourceLibrarySoundMode_004044f0 = *sound_mode;
    FreeResource(resource_handle);

    OtRegisterAndCreateMainWindow_004044f0(this);
    reinterpret_cast<DisplayCapabilityPureProbe_00403480*>(this)->
        OtProbeIndexedDisplayCapabilityDirectThis_00403480_RealCpp();
    reinterpret_cast<PaletteOwner_004036b0*>(this)->
        OtLoadGlobalPalette_004036b0_Semantic();
    reinterpret_cast<FourStringResourceOwner_00403830*>(this)->
        OtLoadFourStringIntoSubResources_00403830_RealCpp();
    reinterpret_cast<StringResourceGroupOwner_004038d0*>(this)->
        OtStringResourceGroupLoad_004038d0_RealCpp();
    OtInitPaletteBrushes_Product_00403530();

    should_start_overlay_timer = 1;
    ShowWindow(main_window, g_initialShowCommand_00405a40_20260603);
    DrawMenuBar(main_window);
    runtime_active = 1;
    reinterpret_cast<ApplicationOptionMenuStateSync_00405320*>(this)->
        OtOptionMenuStateSync_00405320_RealCpp();

    if (g_midiAudioEnabled != 0) {
        if (g_resourceLibrarySoundMode_004044f0 == 0) {
            OtOpenMidiAudioFileMaskClosed_0000cd60_RealCpp(
                main_window,
                g_logoMidiName_004044f0);
            OtPlayMidiAudio_0000ced0_RealCpp(0);
        } else {
            OtOpenWaveAudioFile_0000d110_RealCpp(
                main_window,
                g_logoWaveName_004044f0);
            OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
        }
    }

    g_mainAccelerator_00402ed0 = LoadAcceleratorsA(
        g_applicationModule_00405a40_20260603,
        g_acceleratorTableName_004044f0);
    OtInitializeJourneyRuntime_0001a120_ProductWip();
}

MainWindowRuntimeObject_00405a40::~MainWindowRuntimeObject_00405a40()
{
    g_appBusyCursorActive_Product_004034d0 = 1;
    SetCursor(LoadCursorA(0, reinterpret_cast<const void*>(0x7f02)));

    if (g_resourceModule != 0) {
        FreeLibrary(g_resourceModule);
        g_resourceModule = 0;
    }
    DeleteObject(g_optionMenuFont_004390d4_00405320);
    DeleteObject(g_dialogFont_004390d8_00405320);
    if (g_sharedDialogBackgroundBrush_004390c0 != 0) {
        DeleteObject(g_sharedDialogBackgroundBrush_004390c0);
    }
    if (g_paletteWhiteBrush_004044f0 != 0) {
        DeleteObject(g_paletteWhiteBrush_004044f0);
    }
    if (g_gamePalette != 0) {
        DeleteObject(g_gamePalette);
    }

    if (active_overlay != 0) {
        delete active_overlay;
        active_overlay = 0;
    }

    OtShutdownJourneyRuntime_RealCpp();
    SetCursor(LoadCursorA(0, reinterpret_cast<const void*>(0x7f00)));
}

long MainWindowRuntimeObject_00405a40::
    OtDispatchWindowMessage_004039d0_ProductWip(
        unsigned int message,
        unsigned int wparam,
        long lparam)
{
    if (message == 2) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(main_window, message, wparam, lparam);
}

#pragma code_seg()
#pragma optimize("", on)
