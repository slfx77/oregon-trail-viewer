// Focused semantic recovery for FUN_00404730 @ 0x00404730.
//
// Default-disabled so normal match-candidate builds do not add another active
// WIP symbol. Enable only for focused comparison builds:
//   -ExtraCompileFlags /DOTWIN_ENABLE_MAIN_WINDOW_OWNED_RESOURCE_DTOR_20260605

#if defined(OTWIN_ENABLE_MAIN_WINDOW_OWNED_RESOURCE_DTOR_20260605)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* MainWindowHandle_00404730_20260605;
typedef void* MainWindowCursor_00404730_20260605;
typedef int (__stdcall *MainWindowDeleteObjectProc_00404730_20260605)(void*);
typedef int (__stdcall *MainWindowFreeLibraryProc_00404730_20260605)(
    MainWindowHandle_00404730_20260605 module);
typedef MainWindowCursor_00404730_20260605 (__stdcall *
    MainWindowLoadCursorProc_00404730_20260605)(
        void* instance,
        unsigned int cursor_id);
typedef MainWindowCursor_00404730_20260605 (__stdcall *
    MainWindowSetCursorProc_00404730_20260605)(
        MainWindowCursor_00404730_20260605 cursor);

extern "C" MainWindowLoadCursorProc_00404730_20260605
    PTR_LoadCursorA_00404730;
extern "C" MainWindowSetCursorProc_00404730_20260605
    PTR_SetCursor_00404730;
// Historical probe name; Ghidra identifies this import slot as FreeLibrary.
extern "C" MainWindowFreeLibraryProc_00404730_20260605
    PTR_DeletePaletteObject_00404730;
extern "C" MainWindowDeleteObjectProc_00404730_20260605
    PTR_DeleteObject_00404730;

extern "C" int g_mainWindowBusyCursor_00404730;
extern "C" MainWindowHandle_00404730_20260605 g_mainWindowPalette_00404730;
extern "C" void* g_mainWindowFirstGdiObject_00404730;
extern "C" void* g_mainWindowSecondGdiObject_00404730;
extern "C" void* g_mainWindowOptionalObjectA_00404730;
extern "C" void* g_mainWindowOptionalObjectB_00404730;
extern "C" void* g_mainWindowOptionalObjectC_00404730;

struct MainWindowPositionedBitmap_00404730_20260605 {
    char bytes[0x28];

    ~MainWindowPositionedBitmap_00404730_20260605();
};

extern "C" void __fastcall OtFreePositionedBitmap_RealCpp(
    MainWindowPositionedBitmap_00404730_20260605* bitmap);
extern "C" void __cdecl OtShutdownJourneyRuntime_RealCpp();

void __cdecl operator delete(void* block);

#pragma pack(push, 1)
struct MainWindowOwnedResourceDtor_00404730_20260605 {
    virtual ~MainWindowOwnedResourceDtor_00404730_20260605();

    void* main_window;
    char reserved_08[0x0c];
    MainWindowPositionedBitmap_00404730_20260605 backdrop;
    MainWindowPositionedBitmap_00404730_20260605 title;
    MainWindowPositionedBitmap_00404730_20260605 guide;
    MainWindowPositionedBitmap_00404730_20260605 wagon;
    MainWindowPositionedBitmap_00404730_20260605* active_overlay;
    unsigned int overlay_timer;
    int should_start_overlay_timer;
};
#pragma pack(pop)

MainWindowPositionedBitmap_00404730_20260605::
    ~MainWindowPositionedBitmap_00404730_20260605()
{
    OtFreePositionedBitmap_RealCpp(this);
}

MainWindowOwnedResourceDtor_00404730_20260605::
    ~MainWindowOwnedResourceDtor_00404730_20260605()
{
    register MainWindowSetCursorProc_00404730_20260605 set_cursor;
    register MainWindowLoadCursorProc_00404730_20260605 load_cursor;
    register MainWindowDeleteObjectProc_00404730_20260605 delete_object;
    register MainWindowPositionedBitmap_00404730_20260605* overlay;

    g_mainWindowBusyCursor_00404730 = 1;
    load_cursor = PTR_LoadCursorA_00404730;
    set_cursor = PTR_SetCursor_00404730;
    set_cursor(load_cursor(0, 0x7f02));

    PTR_DeletePaletteObject_00404730(g_mainWindowPalette_00404730);

    delete_object = PTR_DeleteObject_00404730;
    delete_object(g_mainWindowFirstGdiObject_00404730);
    delete_object(g_mainWindowSecondGdiObject_00404730);

    if (g_mainWindowOptionalObjectA_00404730 != 0) {
        delete_object(g_mainWindowOptionalObjectA_00404730);
    }
    if (g_mainWindowOptionalObjectB_00404730 != 0) {
        delete_object(g_mainWindowOptionalObjectB_00404730);
    }
    if (g_mainWindowOptionalObjectC_00404730 != 0) {
        delete_object(g_mainWindowOptionalObjectC_00404730);
    }

    overlay = active_overlay;
    if (overlay != 0) {
        overlay->~MainWindowPositionedBitmap_00404730_20260605();
        operator delete(overlay);
    }

    OtShutdownJourneyRuntime_RealCpp();

    set_cursor(load_cursor(0, 0x7f00));
}

#endif
