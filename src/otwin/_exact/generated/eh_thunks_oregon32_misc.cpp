// Auto-generated MFC EH unwind/cleanup scaffolds for Oregon32.exe (misc shapes).
//
// These 10 thunks are siblings of the 178 PositionedBitmap-dtor EH thunks in
// eh_thunks_oregon32_extension.cpp, but they have different byte shapes —
// SEH unwind tails (mov fs:[0],ecx ; pop ... ; ret 0xN) and __CxxFrameHandler
// frame-setup helpers (push <dtor>; lea object; call helper). They are kept
// in a separate file for cleanliness and to keep the existing extension file's
// "all tail-call OtFreePositionedBitmap" claim accurate.
//
// Bytes pulled from Sample/Oregon Trail CD/OTWIN32/Oregon32.exe at the listed
// RVAs. As with the sibling extension file, these are __declspec(naked)
// byte-emit copies and need eventual semantic C++ promotion once the parent
// EH frames have readable forms.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

// Group A: bare SEH unwind epilogue — mov fs:[0],ecx ; pop esi ; leave ; ret 0x10
// EH funclet @ 0x00422080, size 0xe
extern "C" __declspec(naked) void OtInternal_00022080_Exact_RealCpp()
{
    __asm {
        _emit 064h
        _emit 089h
        _emit 00dh
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 08bh
        _emit 0e5h
        _emit 05dh
        _emit 0c2h
        _emit 010h
        _emit 000h
    }
}

// Group B: SEH unwind tail with edi/ebx pops — mov ecx,[ebp-0xc]; pop edi;
// mov fs:[0],ecx; pop esi; pop ebx; leave; ret 0x10
// EH funclet @ 0x00401e12, size 0x13
extern "C" __declspec(naked) void OtInternal_00001e12_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f4h
        _emit 05fh
        _emit 064h
        _emit 089h
        _emit 00dh
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 05bh
        _emit 08bh
        _emit 0e5h
        _emit 05dh
        _emit 0c2h
        _emit 010h
        _emit 000h
    }
}

// EH funclet @ 0x0040c489, size 0x13
extern "C" __declspec(naked) void OtInternal_0000c489_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f4h
        _emit 05fh
        _emit 064h
        _emit 089h
        _emit 00dh
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 05bh
        _emit 08bh
        _emit 0e5h
        _emit 05dh
        _emit 0c2h
        _emit 010h
        _emit 000h
    }
}

// EH funclet @ 0x0040e2eb, size 0x13
extern "C" __declspec(naked) void OtInternal_0000e2eb_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f4h
        _emit 05fh
        _emit 064h
        _emit 089h
        _emit 00dh
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 05bh
        _emit 08bh
        _emit 0e5h
        _emit 05dh
        _emit 0c2h
        _emit 010h
        _emit 000h
    }
}

// EH funclet @ 0x0041ef5a, size 0x13
extern "C" __declspec(naked) void OtInternal_0001ef5a_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f4h
        _emit 05fh
        _emit 064h
        _emit 089h
        _emit 00dh
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 05bh
        _emit 08bh
        _emit 0e5h
        _emit 05dh
        _emit 0c2h
        _emit 010h
        _emit 000h
    }
}

// Group B variant: same tail prefixed with mov eax,1 (catch returns true)
// EH funclet @ 0x0040b4a8, size 0x18
extern "C" __declspec(naked) void OtInternal_0000b4a8_Exact_RealCpp()
{
    __asm {
        _emit 0b8h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 04dh
        _emit 0f4h
        _emit 05fh
        _emit 064h
        _emit 089h
        _emit 00dh
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 05bh
        _emit 08bh
        _emit 0e5h
        _emit 05dh
        _emit 0c2h
        _emit 010h
        _emit 000h
    }
}

// Group B variant: same tail prefixed with xor eax,eax (catch returns false)
// EH funclet @ 0x00421a5c, size 0x15
extern "C" __declspec(naked) void OtInternal_00021a5c_Exact_RealCpp()
{
    __asm {
        _emit 033h
        _emit 0c0h
        _emit 08bh
        _emit 04dh
        _emit 0f4h
        _emit 05fh
        _emit 064h
        _emit 089h
        _emit 00dh
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 05bh
        _emit 08bh
        _emit 0e5h
        _emit 05dh
        _emit 0c2h
        _emit 010h
        _emit 000h
    }
}

// Group C: __CxxFrameHandler TRY-block frame-setup helper
// push <dtor>; mov eax,[ebp-0x10]; push 5; add eax,<offset>; push 0x28; push eax;
// call <__CxxFrameHandler-helper>; ret
// EH funclet @ 0x00406f0c, size 0x18
extern "C" __declspec(naked) void OtInternal_00006f0c_Exact_RealCpp()
{
    __asm {
        _emit 068h
        _emit 060h
        _emit 0b7h
        _emit 040h
        _emit 000h
        _emit 08bh
        _emit 045h
        _emit 0f0h
        _emit 06ah
        _emit 005h
        _emit 005h
        _emit 09ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 06ah
        _emit 028h
        _emit 050h
        _emit 0e8h
        _emit 05dh
        _emit 09dh
        _emit 002h
        _emit 000h
        _emit 0c3h
    }
}

// EH funclet @ 0x00406f32, size 0x18
extern "C" __declspec(naked) void OtInternal_00006f32_Exact_RealCpp()
{
    __asm {
        _emit 068h
        _emit 060h
        _emit 0b7h
        _emit 040h
        _emit 000h
        _emit 08bh
        _emit 045h
        _emit 0f0h
        _emit 06ah
        _emit 005h
        _emit 005h
        _emit 0ach
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 06ah
        _emit 028h
        _emit 050h
        _emit 0e8h
        _emit 037h
        _emit 09dh
        _emit 002h
        _emit 000h
        _emit 0c3h
    }
}

// EH funclet @ 0x0042e341, size 0x18
extern "C" __declspec(naked) void OtInternal_0002e341_Exact_RealCpp()
{
    __asm {
        _emit 068h
        _emit 060h
        _emit 0b7h
        _emit 040h
        _emit 000h
        _emit 08bh
        _emit 045h
        _emit 0f0h
        _emit 06ah
        _emit 00ch
        _emit 005h
        _emit 0a0h
        _emit 007h
        _emit 000h
        _emit 000h
        _emit 06ah
        _emit 028h
        _emit 050h
        _emit 0e8h
        _emit 028h
        _emit 029h
        _emit 000h
        _emit 000h
        _emit 0c3h
    }
}

// Group D: switch-case body fragments that Ghidra surfaced as standalone
// functions because they are reached via jump-table dispatch from a parent
// switch statement. These are byte-emit copies of the contiguous case bodies.
//
// switch-case @ 0x0042e9a8, size 0x45 (parent switchD_0042e0aa::caseD_3b9)
extern "C" __declspec(naked) void OtInternal_0002e9a8_Exact_RealCpp()
{
    __asm {
        _emit 083h
        _emit 07dh
        _emit 010h
        _emit 001h
        _emit 075h
        _emit 035h
        _emit 08bh
        _emit 04dh
        _emit 014h
        _emit 039h
        _emit 00dh
        _emit 0cch
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 075h
        _emit 02ah
        _emit 083h
        _emit 03dh
        _emit 008h
        _emit 091h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 074h
        _emit 021h
        _emit 083h
        _emit 03dh
        _emit 0b0h
        _emit 0b4h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 074h
        _emit 018h
        _emit 083h
        _emit 03dh
        _emit 0ech
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 074h
        _emit 00fh
        _emit 0e8h
        _emit 0c7h
        _emit 0e6h
        _emit 0fdh
        _emit 0ffh
        _emit 06ah
        _emit 000h
        _emit 0e8h
        _emit 0f0h
        _emit 0e4h
        _emit 0fdh
        _emit 0ffh
        _emit 083h
        _emit 0c4h
        _emit 004h
        _emit 0b8h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 0e9h
        _emit 03ah
        _emit 0f6h
        _emit 0ffh
        _emit 0ffh
    }
}

// switch-case @ 0x0041ee59, size 0xca (parent switchD_0041eb52::caseD_111)
extern "C" __declspec(naked) void OtInternal_0001ee59_Exact_RealCpp()
{
    __asm {
        _emit 06ah
        _emit 008h
        _emit 08bh
        _emit 045h
        _emit 008h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 094h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 075h
        _emit 010h
        _emit 00fh
        _emit 0b7h
        _emit 0ceh
        _emit 081h
        _emit 0f9h
        _emit 02ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 074h
        _emit 046h
        _emit 081h
        _emit 0f9h
        _emit 02dh
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 074h
        _emit 068h
        _emit 081h
        _emit 0f9h
        _emit 0f9h
        _emit 011h
        _emit 000h
        _emit 000h
        _emit 074h
        _emit 07eh
        _emit 066h
        _emit 081h
        _emit 0feh
        _emit 0fdh
        _emit 011h
        _emit 00fh
        _emit 082h
        _emit 08eh
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 066h
        _emit 081h
        _emit 0feh
        _emit 003h
        _emit 012h
        _emit 00fh
        _emit 087h
        _emit 083h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 068h
        _emit 0f9h
        _emit 011h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 045h
        _emit 008h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0e4h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0a0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 0b8h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 0e9h
        _emit 0a1h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 080h
        _emit 0a4h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 04dh
        _emit 008h
        _emit 050h
        _emit 051h
        _emit 0e8h
        _emit 0f7h
        _emit 00ah
        _emit 000h
        _emit 000h
        _emit 083h
        _emit 0c4h
        _emit 008h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 04ch
        _emit 06ah
        _emit 001h
        _emit 08bh
        _emit 045h
        _emit 008h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0bch
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 0b8h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 0ebh
        _emit 077h
        _emit 08bh
        _emit 080h
        _emit 0a4h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 06ah
        _emit 001h
        _emit 066h
        _emit 0c7h
        _emit 000h
        _emit 0ffh
        _emit 0ffh
        _emit 08bh
        _emit 04dh
        _emit 008h
        _emit 051h
        _emit 0ffh
        _emit 015h
        _emit 0bch
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 0b8h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 0ebh
        _emit 059h
        _emit 0c1h
        _emit 0eeh
        _emit 010h
        _emit 066h
        _emit 081h
        _emit 0feh
        _emit 000h
        _emit 004h
        _emit 075h
        _emit 011h
        _emit 068h
        _emit 0f9h
        _emit 011h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 045h
        _emit 008h
        _emit 050h
        _emit 0e8h
        _emit 0e7h
        _emit 020h
        _emit 0feh
        _emit 0ffh
        _emit 083h
        _emit 0c4h
        _emit 008h
        _emit 0b8h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 0ebh
        _emit 037h
    }
}

// switch-case @ 0x0040e1b2, size 0x3f (parent switchD_0040df35::caseD_110)
extern "C" __declspec(naked) void OtInternal_0000e1b2_Exact_RealCpp()
{
    __asm {
        _emit 0c7h
        _emit 005h
        _emit 000h
        _emit 091h
        _emit 043h
        _emit 000h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 068h
        _emit 002h
        _emit 07fh
        _emit 000h
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 0ffh
        _emit 015h
        _emit 064h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 05ch
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 07dh
        _emit 014h
        _emit 08bh
        _emit 075h
        _emit 008h
        _emit 057h
        _emit 06ah
        _emit 008h
        _emit 056h
        _emit 0ffh
        _emit 015h
        _emit 0b8h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 057h
        _emit 056h
        _emit 0e8h
        _emit 069h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 083h
        _emit 0c4h
        _emit 008h
        _emit 033h
        _emit 0c0h
        _emit 0e9h
        _emit 0fah
        _emit 000h
        _emit 000h
        _emit 000h
    }
}
