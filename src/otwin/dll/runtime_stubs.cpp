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
extern "C" int DAT_10005044 = 0;

// 0x10001ff0  size 10  (mov eax, [esp+4]; mov [DAT_10005044], eax; ret)
//
// One-line setter: stash the caller's int argument in DAT_10005044 and
// return. cdecl, single int parameter, no declared return.
extern "C" void __cdecl FUN_10001ff0_RealCpp(int value)
{
    DAT_10005044 = value;
}
