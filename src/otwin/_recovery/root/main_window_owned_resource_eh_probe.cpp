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

MainWindowOwnedResource_00404730::MainWindowOwnedResource_00404730()
{
    reserved_00[0] = 0;
}

MainWindowOwnedResource_00404730::~MainWindowOwnedResource_00404730()
{
    reserved_00[0] = 1;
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
