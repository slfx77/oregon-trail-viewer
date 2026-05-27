#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__cdecl* OtMfcSehNoEsiCallback)(void);

extern "C" int __stdcall OtMfcSehNoEsiCxxReturnZero(
    OtMfcSehNoEsiCallback callback,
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

extern "C" int __stdcall OtMfcSehNoEsiCxxReturnCallbackOrZero(
    OtMfcSehNoEsiCallback callback,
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

extern "C" void __stdcall OtMfcSehNoEsiCxxVoidCallOnly(
    OtMfcSehNoEsiCallback callback,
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

extern "C" void __stdcall OtMfcSehNoEsiFinallyCallOnly(
    OtMfcSehNoEsiCallback callback,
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

extern "C" void __stdcall OtMfcSehNoEsiExceptCallOnly(
    OtMfcSehNoEsiCallback callback,
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;

    __try {
        callback();
    } __except (1) {
    }
}

struct OtMfcSehNoEsiThisProbe {
    int value;

    int CxxReturnZero(
        OtMfcSehNoEsiCallback callback,
        int unused1,
        int unused2,
        int unused3);
    int CxxReturnCallbackOrZero(
        OtMfcSehNoEsiCallback callback,
        int unused1,
        int unused2,
        int unused3);
    void CxxVoidCallOnly(
        OtMfcSehNoEsiCallback callback,
        int unused1,
        int unused2,
        int unused3);
    void SehFinallyCallOnly(
        OtMfcSehNoEsiCallback callback,
        int unused1,
        int unused2,
        int unused3);
};

int OtMfcSehNoEsiThisProbe::CxxReturnZero(
    OtMfcSehNoEsiCallback callback,
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;

    value = 0;
    try {
        callback();
    } catch (...) {
        return value;
    }

    return value;
}

int OtMfcSehNoEsiThisProbe::CxxReturnCallbackOrZero(
    OtMfcSehNoEsiCallback callback,
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;

    value = 0;
    try {
        return callback();
    } catch (...) {
        return value;
    }
}

void OtMfcSehNoEsiThisProbe::CxxVoidCallOnly(
    OtMfcSehNoEsiCallback callback,
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;

    try {
        value = callback();
    } catch (...) {
    }
}

void OtMfcSehNoEsiThisProbe::SehFinallyCallOnly(
    OtMfcSehNoEsiCallback callback,
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;

    __try {
        value = callback();
    } __finally {
    }
}
