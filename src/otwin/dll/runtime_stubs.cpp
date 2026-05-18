// OREGON32.DLL recovered runtime stubs.
//
// Tiny game-side helpers extracted by Ghidra as unnamed FUN_* entries in
// OREGON32.DLL .text. Each has the original RVA in its symbol suffix and
// matches the DLL byte-for-byte under VC4. Promote out of FUN_* naming
// once the function's role is identified from caller context.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

// 0x10002000  size 8  (mov eax, 1; ret 0xc)
//
// __stdcall 3-arg function that always returns TRUE. The byte shape
// (b8 01 00 00 00 c2 0c 00) plus the RVA placement near other DLL
// startup glue strongly suggests this is the user DllMain stub --
// DllMain(HINSTANCE, DWORD reason, LPVOID reserved) returning TRUE
// to indicate successful attach/detach.
extern "C" int __stdcall FUN_10002000_RealCpp(void*, unsigned long, void*)
{
    return 1;
}

// Backing global for FUN_10001ff0; the recovered DLL stores the caller's
// argument here verbatim. Address 0x10005044.
extern "C" int g_dllErrorMode = 0;

// 0x10001ff0  size 10  (mov eax, [esp+4]; mov [g_dllErrorMode], eax; ret)
//
// One-line setter: stash the caller's int argument in g_dllErrorMode and
// return. cdecl, single int parameter, no declared return.
extern "C" void __cdecl FUN_10001ff0_RealCpp(int value)
{
    g_dllErrorMode = value;
}

// FUN_10001350 / FUN_10001360 are direct-call wrappers around __lock /
// __unlock. The primary (LIBC) candidate DLL doesn't pull __lock / __unlock
// (those are LIBCMT-specific), so we define empty stubs here purely as
// link targets. The wrapper's call rel32 is mask-covered in its manifest
// row -- the actual callee body is irrelevant for byte-matching the
// wrapper itself.
extern "C" void __cdecl __lock(int) {}
extern "C" void __cdecl __unlock(int) {}

// 0x10001350  size 11  (push 0xd; call __lock; add esp, 4; ret)
//
// Wrapper that takes lock number 13 (the multi-byte character-set
// table lock; per LIBCMT mtdll.h, slot 13 == _MB_CP_LOCK).
extern "C" void __cdecl FUN_10001350_RealCpp()
{
    __lock(13);
}

// 0x10001360  size 11  (push 0xd; call __unlock; add esp, 4; ret)
//
// Companion to FUN_10001350: releases lock slot 13.
extern "C" void __cdecl FUN_10001360_RealCpp()
{
    __unlock(13);
}

// Globals + IAT entries used by FUN_10001580. The mask covers the abs32
// of g_dllPrivateHeapHandle and the abs32 of the IAT call slot, so the
// declarations below just need the right shape, not the right address.
extern "C" int g_dllPrivateHeapHandle = 0;
extern "C" int (__stdcall *PTR_FUN_10001580_iat)(int) = 0;

// 0x10001580  size 13  (mov eax, [g_dllPrivateHeapHandle]; push eax;
//                       call dword ptr [IAT_100080fc]; ret)
//
// Single-arg passthrough: load a global, push it, call an imported
// function indirectly via the IAT, return whatever the call left in
// EAX. The imported function is at IAT slot 0x100080fc (one of the
// stdcall(int) imports; identification deferred until the import
// directory is mapped).
extern "C" int __cdecl FUN_10001580_RealCpp()
{
    return PTR_FUN_10001580_iat(g_dllPrivateHeapHandle);
}

// __setmbcp consumed by FUN_10001e40. Same stub-body story as
// __lock/__unlock above: the LIBC candidate doesn't pull __setmbcp
// (it's pure-LIBCMT for thread safety), and the call rel32 is mask-
// covered in the wrapper's manifest row.
extern "C" int __cdecl __setmbcp(int) { return 0; }

// 0x10001e40  size 11  (push 0xfffffffd; call __setmbcp; add esp, 4; ret)
//
// Wrapper that calls __setmbcp(-3). Code page -3 is the LIBCMT
// _MB_CP_OEM sentinel ("use the system OEM code page"). This wrapper
// is presumably the DLL's "switch to OEM multi-byte mode" helper.
extern "C" void __cdecl FUN_10001e40_RealCpp()
{
    __setmbcp(-3);
}

// LIBCMT __getptd returns a pointer to the per-thread CRT data block.
// Local stub (real body lives in LIBCMT:tidtable.obj which we don't pull
// into the LIBC candidate). The wrapper's call rel32 is mask-covered so
// the stub body is irrelevant for byte-matching.
extern "C" void* __cdecl __getptd() { return 0; }

// 0x10002f40  size 9  (call __getptd; add eax, 8; ret)
//
// PTD-relative accessor: returns __getptd() + 8. The DLL has several
// of these short helpers exposing fields at fixed offsets within the
// per-thread CRT data block; FUN_10002f50 (offset 12) is the
// LIBCMT-supplied ___doserrno, but the offset-8 slot doesn't match
// any LIBCMT helper currently anchored in our candidates.
//
// Per VC4 LIBCMT layout, offset 8 in the PTD struct is _ptmbstate1 or
// the wcstombs() conversion state -- but rather than guess at the C
// runtime accessor's name, leave this as the recovered bytewise
// helper FUN_10002f40 until caller context disambiguates.
extern "C" void* __cdecl FUN_10002f40_RealCpp()
{
    return reinterpret_cast<char*>(__getptd()) + 8;
}
