#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __stdcall OtMfcSehNoEbxProbeCallOnly(
    int (__cdecl* callback)(void),
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;

    __try {
        callback();
    } __finally {
    }

    return 0;
}

extern "C" void __stdcall OtMfcSehNoEbxProbeVoidCallOnly(
    int (__cdecl* callback)(void),
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;

    __try {
        callback();
    } __finally {
    }
}

extern "C" void __stdcall OtMfcSehNoEbxProbeEmpty(
    int unused0,
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused0;
    (void)unused1;
    (void)unused2;
    (void)unused3;

    __try {
    } __finally {
    }
}
