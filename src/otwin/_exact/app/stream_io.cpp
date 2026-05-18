// Generic stream / file / runtime helpers split out of
// semantic_10pct_functions.cpp during the per-subsystem repartition pass.
//
// Functions here are CRT-shaped helpers (rand, atoi, strdup, strncnt, fsopen,
// pointer validation wrappers, runtime-message exit) plus the dependency stubs
// that they call into.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" unsigned int g_crtRandState;
extern "C" int g_crtFatalBannerEnabled = 0;

extern "C" int __cdecl OtStrToLongDependency_RealCpp(const char* text);
extern "C" void* __cdecl OtAcquireStreamDependency_RealCpp();
extern "C" void* __cdecl OtOpenStreamDependency_RealCpp(
    const char* path,
    const char* mode,
    int share_flag,
    void* stream);
extern "C" unsigned int __cdecl OtStringLengthDependency_RealCpp(const char* text);
extern "C" void* __cdecl OtMallocDependency_RealCpp(unsigned int size);
extern "C" char* __cdecl OtStringCopyDependency_RealCpp(char* destination, const char* source);
extern "C" void __cdecl OtRuntimeMessageDependency_RealCpp(int message_id);
extern "C" void __cdecl OtCrtFatalMessageBannerDependency_RealCpp();
extern "C" void __cdecl OtFreeHeapBlockDependency_RealCpp(void* block);
extern "C" void __cdecl OtResetTrailEventRuntimeDependency_RealCpp();
extern "C" short __cdecl OtChooseFordRiverResultDependency_RealCpp();
extern "C" short __cdecl OtChooseCaulkRiverResultDependency_RealCpp();
extern "C" short __cdecl OtChooseFerryRiverResultDependency_RealCpp();

extern "C" void (__stdcall *PTR_ExitProcess_00431240)(unsigned int exit_code) = 0;
extern "C" int (__stdcall *PTR_IsBadReadPtr_004345f0)(const void* pointer, unsigned int size) = 0;
extern "C" int (__stdcall *PTR_IsBadStringPtr_00434610)(const void* pointer, unsigned int size) = 0;
extern "C" int (__stdcall *PTR_IsBadCodePtr_00434630)(const void* pointer) = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __cdecl OtStrToLongDependency_RealCpp(const char*)
{
    return 0;
}

extern "C" void* __cdecl OtAcquireStreamDependency_RealCpp()
{
    return 0;
}

extern "C" void* __cdecl OtOpenStreamDependency_RealCpp(
    const char*,
    const char*,
    int,
    void*)
{
    return 0;
}

extern "C" unsigned int __cdecl OtStringLengthDependency_RealCpp(const char*)
{
    return 0;
}

extern "C" void* __cdecl OtMallocDependency_RealCpp(unsigned int)
{
    return 0;
}

extern "C" char* __cdecl OtStringCopyDependency_RealCpp(char*, const char*)
{
    return 0;
}

extern "C" void __cdecl OtRuntimeMessageDependency_RealCpp(int)
{
}

extern "C" void __cdecl OtCrtFatalMessageBannerDependency_RealCpp()
{
}

extern "C" void __cdecl OtFreeHeapBlockDependency_RealCpp(void*)
{
}

extern "C" void __cdecl OtResetTrailEventRuntimeDependency_RealCpp()
{
}

extern "C" short __cdecl OtChooseFordRiverResultDependency_RealCpp()
{
    return 0;
}

extern "C" short __cdecl OtChooseCaulkRiverResultDependency_RealCpp()
{
    return 0;
}

extern "C" short __cdecl OtChooseFerryRiverResultDependency_RealCpp()
{
    return 0;
}

// 00430fe0
//
// VC CRT rand() linear-congruential generator used by the game random helper.
extern "C" int __cdecl OtCrtRand_RealCpp()
{
    g_crtRandState = g_crtRandState * 214013u + 2531011u;
    return static_cast<int>((g_crtRandState & 0x7fff0000u) >> 16);
}

// 00430610
//
// CRT atoi wrapper; the original forwards directly to the shared string-to-long
// parser and returns its integer result.
extern "C" int __cdecl OtAtoi_RealCpp(const char* text)
{
    const char* value = text;
    return OtStrToLongDependency_RealCpp(value);
}

// 004364b0 / 00436d30
//
// Counts bytes up to either the first NUL or the caller-supplied maximum.
extern "C" unsigned int __cdecl OtStrnCnt_RealCpp(unsigned int max_count, const char* text)
{
    const char* cursor = text;
    unsigned int remaining = max_count;

    if (remaining != 0) {
        do {
            if (*cursor == 0) {
                return static_cast<unsigned int>(cursor - text);
            }

            ++cursor;
        } while (--remaining != 0);
    }

    if (*cursor == 0) {
        return static_cast<unsigned int>(cursor - text);
    }

    return max_count;
}

// 004368a0
//
// CRT strdup implementation: allocate strlen(source)+1 and copy on success.
extern "C" char* __cdecl OtStrDup_RealCpp(const char* source)
{
    const char* original = source;
    char* copy = static_cast<char*>(OtMallocDependency_RealCpp(
        OtStringLengthDependency_RealCpp(original) + 1));

    if (copy != 0) {
        OtStringCopyDependency_RealCpp(copy, original);
    }

    return copy;
}

// 004345f0
//
// CRT pointer validation wrapper for readable memory ranges.
extern "C" int __cdecl OtValidateRead_RealCpp(const void* pointer, unsigned int size)
{
    int valid = 1;
    if (PTR_IsBadReadPtr_004345f0(pointer, size) != 0) {
        valid = 0;
    }

    return valid;
}

// 00434610
//
// CRT pointer validation wrapper for readable string ranges.
extern "C" int __cdecl OtValidateStringRead_RealCpp(const void* pointer, unsigned int size)
{
    int valid = 1;
    if (PTR_IsBadStringPtr_00434610(pointer, size) != 0) {
        valid = 0;
    }

    return valid;
}

// 00434630
//
// CRT pointer validation wrapper for executable function pointers.
extern "C" int __cdecl OtValidateExecute_RealCpp(const void* pointer)
{
    int valid = 1;
    if (PTR_IsBadCodePtr_00434630(pointer) != 0) {
        valid = 0;
    }

    return valid;
}

// 00430c20
//
// CRT fsopen wrapper: acquire a stream slot, then open it with the supplied
// path/mode/share arguments.
extern "C" void* __cdecl OtFsOpen_RealCpp(
    const char* path,
    const char* mode,
    int share_flag)
{
    void* stream = OtAcquireStreamDependency_RealCpp();
    if (stream == 0) {
        return 0;
    }

    return OtOpenStreamDependency_RealCpp(path, mode, share_flag, stream);
}

// 00431240
//
// CRT fatal runtime-message exit helper.
extern "C" void __cdecl OtCrtRuntimeMessageExit_RealCpp(int message_id)
{
    if (g_crtFatalBannerEnabled == 1) {
        OtCrtFatalMessageBannerDependency_RealCpp();
    }

    OtRuntimeMessageDependency_RealCpp(message_id);
    PTR_ExitProcess_00431240(0xff);
}

#pragma optimize("", on)
