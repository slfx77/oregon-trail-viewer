#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

struct TradeDialogPositionedBitmapSlotMemberEhRecovery {
    char bytes[0x28];

    ~TradeDialogPositionedBitmapSlotMemberEhRecovery();
};

extern "C" void __fastcall OtFreePositionedBitmap_RealCpp(
    TradeDialogPositionedBitmapSlotMemberEhRecovery* bitmap);

TradeDialogPositionedBitmapSlotMemberEhRecovery::
    ~TradeDialogPositionedBitmapSlotMemberEhRecovery()
{
    OtFreePositionedBitmap_RealCpp(this);
}

extern "C" long __stdcall OtGetTradeDialogBitmapOwnerForEhRecovery(
    void* window,
    int index)
{
    (void)index;
    return (long)window;
}

extern "C" void __cdecl OtReleaseTradeDialogBitmapOwnerForEhRecovery(void* owner)
{
    (void)owner;
}
