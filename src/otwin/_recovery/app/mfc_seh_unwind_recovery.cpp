#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int OtMfcSehUnwindProbeCall(int (__cdecl* callback)(void))
{
    int result = 0;

    __try {
        result = callback();
    } __except (1) {
        result = 1;
    }

    return result;
}

extern "C" int OtMfcSehUnwindProbeNested(int (__cdecl* callback)(void))
{
    int result = 0;

    __try {
        __try {
            result = callback();
        } __finally {
            result += 0;
        }
    } __except (0) {
        result = 0;
    }

    return result;
}

extern "C" int __stdcall OtMfcSehUnwindProbeStdCall(
    int (__cdecl* callback)(void),
    int unused1,
    int unused2,
    int unused3)
{
    int result = unused1 + unused2 + unused3;

    __try {
        result = callback();
    } __except (1) {
        result = 1;
    }

    return result;
}

extern "C" int __stdcall OtMfcSehUnwindProbeStdCallFalse(
    int (__cdecl* callback)(void),
    int unused1,
    int unused2,
    int unused3)
{
    int result = unused1 + unused2 + unused3;

    __try {
        result = callback();
    } __except (0) {
        result = 0;
    }

    return result;
}

extern "C" void __stdcall OtMfcSehUnwindProbeStdCallBare(
    int (__cdecl* callback)(void),
    int unused1,
    int unused2,
    int unused3)
{
    int result = unused1 + unused2 + unused3;

    __try {
        result = callback();
    } __finally {
        result += 0;
    }
}

struct MfcCxxUnwindProbeObject {
    int value;

    MfcCxxUnwindProbeObject();
    ~MfcCxxUnwindProbeObject();
};

MfcCxxUnwindProbeObject::MfcCxxUnwindProbeObject()
{
    value = 0;
}

MfcCxxUnwindProbeObject::~MfcCxxUnwindProbeObject()
{
    value = 1;
}

extern "C" int __stdcall OtMfcCxxUnwindProbeCatchAll(
    int (__cdecl* callback)(void),
    int unused1,
    int unused2,
    int unused3)
{
    int result = unused1 + unused2 + unused3;
    MfcCxxUnwindProbeObject object;

    try {
        result = callback();
    } catch (...) {
        result = 1;
    }

    return result + object.value;
}

extern "C" void __stdcall OtMfcCxxUnwindProbeVoidCatchAll(
    int (__cdecl* callback)(void),
    int unused1,
    int unused2,
    int unused3)
{
    int result = unused1 + unused2 + unused3;
    MfcCxxUnwindProbeObject object;

    try {
        result = callback();
    } catch (...) {
        result = 0;
    }

    object.value = result;
}

extern "C" int __stdcall OtMfcCxxUnwindProbeReturnOneNoObject(
    int (__cdecl* callback)(void),
    int unused1,
    int unused2,
    int unused3)
{
    int result = unused1 + unused2 + unused3;

    try {
        result = callback();
    } catch (...) {
        return 1;
    }

    return result;
}

extern "C" int __stdcall OtMfcCxxUnwindProbeReturnZeroNoObject(
    int (__cdecl* callback)(void),
    int unused1,
    int unused2,
    int unused3)
{
    int result = unused1 + unused2 + unused3;

    try {
        result = callback();
    } catch (...) {
        return 0;
    }

    return result;
}

extern "C" void __stdcall OtMfcCxxUnwindProbeVoidNoObject(
    int (__cdecl* callback)(void),
    int unused1,
    int unused2,
    int unused3)
{
    int result = unused1 + unused2 + unused3;

    try {
        result = callback();
    } catch (...) {
        result = 0;
    }

    (void)result;
}

extern "C" int __stdcall OtMfcCxxUnwindProbeAlwaysOneNoObject(
    int (__cdecl* callback)(void),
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
        return 1;
    }

    return 1;
}

extern "C" int __stdcall OtMfcCxxUnwindProbeAlwaysZeroNoObject(
    int (__cdecl* callback)(void),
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

extern "C" void __stdcall OtMfcCxxUnwindProbeVoidCallOnly(
    int (__cdecl* callback)(void),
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

extern "C" int __stdcall OtMfcCxxUnwindProbeReturnCallbackOrZero(
    int (__cdecl* callback)(void),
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

extern "C" int __stdcall OtMfcCxxUnwindProbeReturnCallbackOrOne(
    int (__cdecl* callback)(void),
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
        return 1;
    }
}

extern "C" void __stdcall OtMfcSehUnwindProbeFinallyCallOnly(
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

extern "C" void __stdcall OtMfcSehUnwindProbeExceptCallOnly(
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
    } __except (1) {
    }
}

extern "C" void __stdcall OtMfcSehUnwindProbeExceptFalseCallOnly(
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
    } __except (0) {
    }
}

extern "C" void __stdcall OtMfcSehUnwindProbeFinallyEmpty(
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

extern "C" void __stdcall OtMfcCxxUnwindProbeVoidEmptyCatch(
    int unused0,
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused0;
    (void)unused1;
    (void)unused2;
    (void)unused3;

    try {
    } catch (...) {
    }
}
