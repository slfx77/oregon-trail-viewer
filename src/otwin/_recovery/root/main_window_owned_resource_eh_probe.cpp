#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

// Probe for the small EH cleanup at 0x00405bb9.  The original cleanup loads a
// local owner at [ebp-0xd0] and tail-calls the resource-owner destructor at
// 0x00404730.  The destructor body itself is still a WIP row, but this source
// gives the compiler the same readable local-object cleanup shape.

struct MainWindowOwnedResource_00404730 {
    char reserved_00[0x28];

    MainWindowOwnedResource_00404730();
    ~MainWindowOwnedResource_00404730();
};

extern "C" int __cdecl OtMainWindowOwnedResourceMayThrow_00405bb9(
    MainWindowOwnedResource_00404730* owner,
    volatile char* scratch,
    int seed);

struct MainWindowPositionedBitmap_00404730 {
    char bytes[0x28];

    ~MainWindowPositionedBitmap_00404730();
};

extern "C" void __fastcall OtFreePositionedBitmap_RealCpp(
    MainWindowPositionedBitmap_00404730* bitmap);
extern "C" void __cdecl OtShutdownJourneyRuntime_RealCpp();

void __cdecl operator delete(void* block);

extern "C" void* (__stdcall *PTR_LoadCursorA_00404730)(void* instance, unsigned int cursor_id) = 0;
extern "C" void* (__stdcall *PTR_SetCursor_00404730)(void* cursor) = 0;
extern "C" int (__stdcall *PTR_DeletePaletteObject_00404730)(void* object) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_00404730)(void* object) = 0;

extern "C" int g_mainWindowBusyCursor_00404730 = 0;
extern "C" void* g_mainWindowPalette_00404730 = 0;
extern "C" void* g_mainWindowFirstGdiObject_00404730 = 0;
extern "C" void* g_mainWindowSecondGdiObject_00404730 = 0;
extern "C" void* g_mainWindowOptionalObjectA_00404730 = 0;
extern "C" void* g_mainWindowOptionalObjectB_00404730 = 0;
extern "C" void* g_mainWindowOptionalObjectC_00404730 = 0;

#pragma pack(push, 1)
struct MainWindowOwnedResourceDtorCandidate_00404730 {
    virtual ~MainWindowOwnedResourceDtorCandidate_00404730();

    void* main_window;
    char reserved_08[0x0c];
    MainWindowPositionedBitmap_00404730 backdrop;
    MainWindowPositionedBitmap_00404730 title;
    MainWindowPositionedBitmap_00404730 guide;
    MainWindowPositionedBitmap_00404730 wagon;
    MainWindowPositionedBitmap_00404730* active_overlay;
    unsigned int overlay_timer;
    int should_start_overlay_timer;
};

#pragma pack(pop)

MainWindowOwnedResource_00404730::MainWindowOwnedResource_00404730()
{
    reserved_00[0] = 0;
}

MainWindowOwnedResource_00404730::~MainWindowOwnedResource_00404730()
{
    reserved_00[0] = 1;
}

MainWindowPositionedBitmap_00404730::~MainWindowPositionedBitmap_00404730()
{
    OtFreePositionedBitmap_RealCpp(this);
}

MainWindowOwnedResourceDtorCandidate_00404730::
    ~MainWindowOwnedResourceDtorCandidate_00404730()
{
    register void* (__stdcall *load_cursor)(void*, unsigned int);
    register void* (__stdcall *set_cursor)(void*);
    register int (__stdcall *delete_object)(void*);
    register MainWindowPositionedBitmap_00404730* overlay;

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
        overlay->~MainWindowPositionedBitmap_00404730();
        operator delete(overlay);
    }

    OtShutdownJourneyRuntime_RealCpp();

    set_cursor(load_cursor(0, 0x7f00));
}

extern "C" int __cdecl OtMainWindowOwnedResourceMayThrow_00405bb9(
    MainWindowOwnedResource_00404730* owner,
    volatile char* scratch,
    int seed)
{
    return owner->reserved_00[0] + scratch[0] + seed;
}

struct MainWindowOwnedResourcePad98_00405bb9 {
    char bytes[0x98];

    MainWindowOwnedResourcePad98_00405bb9();
    ~MainWindowOwnedResourcePad98_00405bb9();
};

struct MainWindowOwnedResourcePada0_00405bb9 {
    char bytes[0xa0];

    MainWindowOwnedResourcePada0_00405bb9();
    ~MainWindowOwnedResourcePada0_00405bb9();
};

struct MainWindowOwnedResourcePada8_00405bb9 {
    char bytes[0xa8];

    MainWindowOwnedResourcePada8_00405bb9();
    ~MainWindowOwnedResourcePada8_00405bb9();
};

MainWindowOwnedResourcePad98_00405bb9::MainWindowOwnedResourcePad98_00405bb9()
{
    bytes[0] = 0;
}

MainWindowOwnedResourcePad98_00405bb9::~MainWindowOwnedResourcePad98_00405bb9()
{
    bytes[0] = 1;
}

MainWindowOwnedResourcePada0_00405bb9::MainWindowOwnedResourcePada0_00405bb9()
{
    bytes[0] = 0;
}

MainWindowOwnedResourcePada0_00405bb9::~MainWindowOwnedResourcePada0_00405bb9()
{
    bytes[0] = 1;
}

MainWindowOwnedResourcePada8_00405bb9::MainWindowOwnedResourcePada8_00405bb9()
{
    bytes[0] = 0;
}

MainWindowOwnedResourcePada8_00405bb9::~MainWindowOwnedResourcePada8_00405bb9()
{
    bytes[0] = 1;
}

extern "C" int __cdecl OtMainWindowOwnedResourceCleanupPadBefore98_00405bb9(
    int seed)
{
    MainWindowOwnedResourcePad98_00405bb9 pad;
    MainWindowOwnedResource_00404730 owner;

    return OtMainWindowOwnedResourceMayThrow_00405bb9(
        &owner,
        pad.bytes,
        seed);
}

extern "C" int __cdecl OtMainWindowOwnedResourceCleanupPadBeforea0_00405bb9(
    int seed)
{
    MainWindowOwnedResourcePada0_00405bb9 pad;
    MainWindowOwnedResource_00404730 owner;

    return OtMainWindowOwnedResourceMayThrow_00405bb9(
        &owner,
        pad.bytes,
        seed);
}

extern "C" int __cdecl OtMainWindowOwnedResourceCleanupPadBeforea8_00405bb9(
    int seed)
{
    MainWindowOwnedResourcePada8_00405bb9 pad;
    MainWindowOwnedResource_00404730 owner;

    return OtMainWindowOwnedResourceMayThrow_00405bb9(
        &owner,
        pad.bytes,
        seed);
}

extern "C" int __cdecl OtMainWindowOwnedResourceCleanupPadAfter98_00405bb9(
    int seed)
{
    MainWindowOwnedResource_00404730 owner;
    MainWindowOwnedResourcePad98_00405bb9 pad;

    return OtMainWindowOwnedResourceMayThrow_00405bb9(
        &owner,
        pad.bytes,
        seed);
}

extern "C" int __cdecl OtMainWindowOwnedResourceCleanupPadAftera0_00405bb9(
    int seed)
{
    MainWindowOwnedResource_00404730 owner;
    MainWindowOwnedResourcePada0_00405bb9 pad;

    return OtMainWindowOwnedResourceMayThrow_00405bb9(
        &owner,
        pad.bytes,
        seed);
}

extern "C" int __cdecl OtMainWindowOwnedResourceCleanupPadAftera8_00405bb9(
    int seed)
{
    MainWindowOwnedResource_00404730 owner;
    MainWindowOwnedResourcePada8_00405bb9 pad;

    return OtMainWindowOwnedResourceMayThrow_00405bb9(
        &owner,
        pad.bytes,
        seed);
}
