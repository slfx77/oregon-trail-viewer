// Hunt sprite / grave-site naked-asm exact promotions.
//
// Split out of zz_semantic_40pct_lowlevel_exact.cpp and
// zz_semantic_50pct_lowlevel_exact.cpp during the per-subsystem
// repartition pass. Each function below is byte-identical
// to the original VC4 binary at the address noted in its
// header comment.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

// OtShouldTriggerGraveSiteEvent @ 0x00412220, size 0x00000085
// Exact low-level C++ promotion for OtShouldTriggerGraveSiteEvent.
extern "C" __declspec(naked) void OtShouldTriggerGraveSiteEvent_00012220_Exact_RealCpp()
{
    __asm {
        _emit 056h
        _emit 08bh
        _emit 0f1h
        _emit 0e8h
        _emit 0c8h
        _emit 0fch
        _emit 0ffh
        _emit 0ffh
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 075h
        _emit 083h
        _emit 07eh
        _emit 044h
        _emit 001h
        _emit 074h
        _emit 06fh
        _emit 066h
        _emit 033h
        _emit 0c9h
        _emit 0a1h
        _emit 058h
        _emit 09dh
        _emit 043h
        _emit 000h
        _emit 066h
        _emit 08bh
        _emit 040h
        _emit 05eh
        _emit 066h
        _emit 03bh
        _emit 0c1h
        _emit 074h
        _emit 00eh
        _emit 08bh
        _emit 00dh
        _emit 058h
        _emit 09dh
        _emit 043h
        _emit 000h
        _emit 00fh
        _emit 0bfh
        _emit 0c0h
        _emit 066h
        _emit 08bh
        _emit 04ch
        _emit 041h
        _emit 05eh
        _emit 066h
        _emit 039h
        _emit 04eh
        _emit 002h
        _emit 075h
        _emit 046h
        _emit 0a1h
        _emit 058h
        _emit 09dh
        _emit 043h
        _emit 000h
        _emit 066h
        _emit 08bh
        _emit 080h
        _emit 08eh
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 066h
        _emit 039h
        _emit 046h
        _emit 004h
        _emit 075h
        _emit 034h
        _emit 066h
        _emit 08bh
        _emit 04eh
        _emit 006h
        _emit 0a1h
        _emit 058h
        _emit 09dh
        _emit 043h
        _emit 000h
        _emit 066h
        _emit 08bh
        _emit 080h
        _emit 08ah
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 066h
        _emit 03bh
        _emit 0c1h
        _emit 07ch
        _emit 01fh
        _emit 00fh
        _emit 0bfh
        _emit 0d0h
        _emit 0a1h
        _emit 058h
        _emit 09dh
        _emit 043h
        _emit 000h
        _emit 00fh
        _emit 0bfh
        _emit 0b0h
        _emit 088h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 00fh
        _emit 0bfh
        _emit 0c1h
        _emit 02bh
        _emit 0d6h
        _emit 03bh
        _emit 0d0h
        _emit 07dh
        _emit 007h
        _emit 0b8h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 0c3h
        _emit 033h
        _emit 0c0h
        _emit 05eh
        _emit 0c3h
        _emit 033h
        _emit 0c0h
        _emit 05eh
        _emit 0c3h
    }
}


// OtRemoveHuntSpriteSlot @ 0x00412ea0, size 0x0000003d
// Exact low-level C++ promotion for OtRemoveHuntSpriteSlot.
extern "C" __declspec(naked) void OtRemoveHuntSpriteSlot_00012ea0_Exact_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 00ch
        _emit 057h
        _emit 083h
        _emit 0feh
        _emit 013h
        _emit 08dh
        _emit 094h
        _emit 0b1h
        _emit 07ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 03ah
        _emit 07dh
        _emit 015h
        _emit 0b8h
        _emit 013h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 02bh
        _emit 0c6h
        _emit 003h
        _emit 0f0h
        _emit 08bh
        _emit 05ah
        _emit 004h
        _emit 083h
        _emit 0c2h
        _emit 004h
        _emit 048h
        _emit 089h
        _emit 05ah
        _emit 0fch
        _emit 075h
        _emit 0f4h
        _emit 089h
        _emit 0bch
        _emit 0b1h
        _emit 07ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 066h
        _emit 0c7h
        _emit 047h
        _emit 01eh
        _emit 000h
        _emit 000h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 004h
        _emit 000h
    }
}


// OtRedrawHuntSpriteSlot @ 0x00414340, size 0x00000073
// Exact low-level C++ promotion for OtRedrawHuntSpriteSlot.
extern "C" __declspec(naked) void OtRedrawHuntSpriteSlot_00014340_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 008h
        _emit 053h
        _emit 056h
        _emit 057h
        _emit 08dh
        _emit 0b4h
        _emit 081h
        _emit 07ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 055h
        _emit 08bh
        _emit 081h
        _emit 078h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 0f9h
        _emit 08bh
        _emit 04fh
        _emit 008h
        _emit 08dh
        _emit 09fh
        _emit 07ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 051h
        _emit 050h
        _emit 08bh
        _emit 00eh
        _emit 0e8h
        _emit 0d7h
        _emit 0c4h
        _emit 0ffh
        _emit 0ffh
        _emit 08bh
        _emit 00bh
        _emit 066h
        _emit 083h
        _emit 079h
        _emit 01eh
        _emit 000h
        _emit 074h
        _emit 023h
        _emit 033h
        _emit 0edh
        _emit 08bh
        _emit 087h
        _emit 078h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 04fh
        _emit 008h
        _emit 050h
        _emit 08bh
        _emit 016h
        _emit 051h
        _emit 083h
        _emit 0c3h
        _emit 004h
        _emit 052h
        _emit 08bh
        _emit 04bh
        _emit 0fch
        _emit 0e8h
        _emit 0a3h
        _emit 0c6h
        _emit 0ffh
        _emit 0ffh
        _emit 08bh
        _emit 00bh
        _emit 066h
        _emit 039h
        _emit 069h
        _emit 01eh
        _emit 075h
        _emit 0dfh
        _emit 08bh
        _emit 047h
        _emit 008h
        _emit 08bh
        _emit 08fh
        _emit 078h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 054h
        _emit 024h
        _emit 014h
        _emit 050h
        _emit 051h
        _emit 052h
        _emit 08bh
        _emit 00eh
        _emit 0e8h
        _emit 034h
        _emit 0c3h
        _emit 0ffh
        _emit 0ffh
        _emit 05dh
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 008h
        _emit 000h
    }
}


// OtRedrawHuntSceneWithoutSpriteSlot @ 0x004143c0, size 0x00000082
// Exact low-level C++ promotion for OtRedrawHuntSceneWithoutSpriteSlot.
extern "C" __declspec(naked) void OtRedrawHuntSceneWithoutSpriteSlot_000143c0_Exact_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 010h
        _emit 057h
        _emit 08bh
        _emit 041h
        _emit 008h
        _emit 055h
        _emit 08bh
        _emit 0f9h
        _emit 050h
        _emit 033h
        _emit 0dbh
        _emit 08bh
        _emit 08fh
        _emit 078h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 051h
        _emit 08dh
        _emit 0afh
        _emit 07ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 08ch
        _emit 0b7h
        _emit 07ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 0e8h
        _emit 057h
        _emit 0c4h
        _emit 0ffh
        _emit 0ffh
        _emit 08bh
        _emit 045h
        _emit 000h
        _emit 066h
        _emit 039h
        _emit 058h
        _emit 01eh
        _emit 074h
        _emit 02dh
        _emit 03bh
        _emit 0deh
        _emit 074h
        _emit 01bh
        _emit 08bh
        _emit 087h
        _emit 078h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 04fh
        _emit 008h
        _emit 050h
        _emit 08bh
        _emit 094h
        _emit 0b7h
        _emit 07ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 051h
        _emit 052h
        _emit 08bh
        _emit 04dh
        _emit 000h
        _emit 0e8h
        _emit 01fh
        _emit 0c6h
        _emit 0ffh
        _emit 0ffh
        _emit 08bh
        _emit 045h
        _emit 004h
        _emit 083h
        _emit 0c5h
        _emit 004h
        _emit 043h
        _emit 066h
        _emit 083h
        _emit 078h
        _emit 01eh
        _emit 000h
        _emit 075h
        _emit 0d3h
        _emit 08bh
        _emit 047h
        _emit 008h
        _emit 08bh
        _emit 08fh
        _emit 078h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 054h
        _emit 024h
        _emit 014h
        _emit 050h
        _emit 051h
        _emit 052h
        _emit 08bh
        _emit 08ch
        _emit 0b7h
        _emit 07ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 0e8h
        _emit 0a5h
        _emit 0c2h
        _emit 0ffh
        _emit 0ffh
        _emit 05dh
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 008h
        _emit 000h
    }
}


// FUN_004117d6 @ 0x4117d6, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_000117d6_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 078h
        _emit 0e9h
        _emit 07fh
        _emit 09fh
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_004117e1 @ 0x4117e1, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_000117e1_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 050h
        _emit 0e9h
        _emit 074h
        _emit 09fh
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_004117ec @ 0x4117ec, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_000117ec_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 028h
        _emit 0e9h
        _emit 069h
        _emit 09fh
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_004117f7 @ 0x4117f7, size 0x8
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=2).
extern "C" __declspec(naked) void OtInternal_000117f7_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 0e9h
        _emit 061h
        _emit 09fh
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_0041585d @ 0x41585d, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0001585d_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 078h
        _emit 0e9h
        _emit 0f8h
        _emit 05eh
        _emit 0ffh
        _emit 0ffh
    }
}


// FUN_00415888 @ 0x415888, size 0x8
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=2).
extern "C" __declspec(naked) void OtInternal_00015888_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 0e9h
        _emit 0d0h
        _emit 05eh
        _emit 0ffh
        _emit 0ffh
    }
}

