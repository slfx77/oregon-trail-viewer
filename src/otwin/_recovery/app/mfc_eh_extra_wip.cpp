#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__cdecl* OtMfcEhExtraCallback)(void);

extern "C" int __stdcall OtMfcEhExtraCxxReturnZero(
    OtMfcEhExtraCallback callback,
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;

    try {
        callback();
    } catch (...) {
        return 0;
    }

    return 0;
}

extern "C" int __stdcall OtMfcEhExtraCxxReturnCallbackOrZero(
    OtMfcEhExtraCallback callback,
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;

    try {
        return callback();
    } catch (...) {
        return 0;
    }
}

extern "C" int __stdcall OtMfcEhExtraCxxReturnCallbackOrArgument(
    OtMfcEhExtraCallback callback,
    int fallback,
    int unused2,
    int unused3)
{
    (void)unused2;
    (void)unused3;

    try {
        return callback();
    } catch (...) {
        return fallback;
    }
}

extern "C" void __stdcall OtMfcEhExtraCxxVoidCallOnly(
    OtMfcEhExtraCallback callback,
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;

    try {
        callback();
    } catch (...) {
    }
}

extern "C" int __stdcall OtMfcEhExtraSehFinallyReturnZero(
    OtMfcEhExtraCallback callback,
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

extern "C" void __stdcall OtMfcEhExtraSehFinallyVoid(
    OtMfcEhExtraCallback callback,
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
