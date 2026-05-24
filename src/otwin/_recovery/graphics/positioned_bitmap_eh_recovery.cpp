#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

struct PositionedBitmapEhRecovery {
    char bytes[0x28];

    PositionedBitmapEhRecovery();
    ~PositionedBitmapEhRecovery();
};

extern "C" PositionedBitmapEhRecovery* __fastcall OtInitPositionedBitmap_RealCpp(
    PositionedBitmapEhRecovery* bitmap);
extern "C" void __fastcall OtFreePositionedBitmap_RealCpp(
    PositionedBitmapEhRecovery* bitmap);

PositionedBitmapEhRecovery::PositionedBitmapEhRecovery()
{
    OtInitPositionedBitmap_RealCpp(this);
}

PositionedBitmapEhRecovery::~PositionedBitmapEhRecovery()
{
    OtFreePositionedBitmap_RealCpp(this);
}

struct PositionedBitmapEhOwner18 {
    PositionedBitmapEhRecovery bitmap00;
    PositionedBitmapEhRecovery bitmap01;
    PositionedBitmapEhRecovery bitmap02;
    PositionedBitmapEhRecovery bitmap03;
    PositionedBitmapEhRecovery bitmap04;
    PositionedBitmapEhRecovery bitmap05;
    PositionedBitmapEhRecovery bitmap06;
    PositionedBitmapEhRecovery bitmap07;
    PositionedBitmapEhRecovery bitmap08;
    PositionedBitmapEhRecovery bitmap09;
    PositionedBitmapEhRecovery bitmap10;
    PositionedBitmapEhRecovery bitmap11;
    PositionedBitmapEhRecovery bitmap12;
    PositionedBitmapEhRecovery bitmap13;
    PositionedBitmapEhRecovery bitmap14;
    PositionedBitmapEhRecovery bitmap15;
    PositionedBitmapEhRecovery bitmap16;
    PositionedBitmapEhRecovery bitmap17;

    PositionedBitmapEhOwner18();
    ~PositionedBitmapEhOwner18();
};

PositionedBitmapEhOwner18::PositionedBitmapEhOwner18()
{
}

PositionedBitmapEhOwner18::~PositionedBitmapEhOwner18()
{
}

struct PositionedBitmapEhOwner19 {
    PositionedBitmapEhRecovery bitmap00;
    PositionedBitmapEhRecovery bitmap01;
    PositionedBitmapEhRecovery bitmap02;
    PositionedBitmapEhRecovery bitmap03;
    PositionedBitmapEhRecovery bitmap04;
    PositionedBitmapEhRecovery bitmap05;
    PositionedBitmapEhRecovery bitmap06;
    PositionedBitmapEhRecovery bitmap07;
    PositionedBitmapEhRecovery bitmap08;
    PositionedBitmapEhRecovery bitmap09;
    PositionedBitmapEhRecovery bitmap10;
    PositionedBitmapEhRecovery bitmap11;
    PositionedBitmapEhRecovery bitmap12;
    PositionedBitmapEhRecovery bitmap13;
    PositionedBitmapEhRecovery bitmap14;
    PositionedBitmapEhRecovery bitmap15;
    PositionedBitmapEhRecovery bitmap16;
    PositionedBitmapEhRecovery bitmap17;
    PositionedBitmapEhRecovery bitmap18;

    PositionedBitmapEhOwner19();
    ~PositionedBitmapEhOwner19();
};

PositionedBitmapEhOwner19::PositionedBitmapEhOwner19()
{
}

PositionedBitmapEhOwner19::~PositionedBitmapEhOwner19()
{
}

#pragma pack(push, 1)
struct TrailTravelViewportEhVectorRecovery {
    char reserved_000[0x0c];
    void* sky_region;
    void* ground_region;
    char reserved_014[0x14];
    PositionedBitmapEhRecovery background_strip;
    char reserved_050[0x1c];
    PositionedBitmapEhRecovery distant_landscape;
    char reserved_094[0x18];
    PositionedBitmapEhRecovery ox_frames[5];
    PositionedBitmapEhRecovery wagon;
    PositionedBitmapEhRecovery wagon_frames[5];
    char reserved_264[0x14];
    PositionedBitmapEhRecovery route_strip;

    TrailTravelViewportEhVectorRecovery();
    ~TrailTravelViewportEhVectorRecovery();
};

struct LargePositionedBitmapVector12EhRecovery {
    char reserved_000[0x7a0];
    PositionedBitmapEhRecovery bitmaps[12];

    LargePositionedBitmapVector12EhRecovery();
    ~LargePositionedBitmapVector12EhRecovery();
};

struct LargePositionedBitmapOwner50EhRecovery {
    char reserved_000[0x08];
    PositionedBitmapEhRecovery bitmap00;
    PositionedBitmapEhRecovery bitmap01;
    PositionedBitmapEhRecovery bitmap02;
    PositionedBitmapEhRecovery bitmap03;
    PositionedBitmapEhRecovery bitmap04;
    PositionedBitmapEhRecovery bitmap05;
    PositionedBitmapEhRecovery bitmap06;
    PositionedBitmapEhRecovery bitmap07;
    PositionedBitmapEhRecovery bitmap08;
    PositionedBitmapEhRecovery bitmap09;
    PositionedBitmapEhRecovery bitmap10;
    PositionedBitmapEhRecovery bitmap11;
    PositionedBitmapEhRecovery bitmap12;
    PositionedBitmapEhRecovery bitmap13;
    PositionedBitmapEhRecovery bitmap14;
    PositionedBitmapEhRecovery bitmap15;
    PositionedBitmapEhRecovery bitmap16;
    PositionedBitmapEhRecovery bitmap17;
    PositionedBitmapEhRecovery bitmap18;
    PositionedBitmapEhRecovery bitmap19;
    PositionedBitmapEhRecovery bitmap20;
    PositionedBitmapEhRecovery bitmap21;
    PositionedBitmapEhRecovery bitmap22;
    PositionedBitmapEhRecovery bitmap23;
    PositionedBitmapEhRecovery bitmap24;
    PositionedBitmapEhRecovery bitmap25;
    PositionedBitmapEhRecovery bitmap26;
    PositionedBitmapEhRecovery bitmap27;
    PositionedBitmapEhRecovery bitmap28;
    PositionedBitmapEhRecovery bitmap29;
    PositionedBitmapEhRecovery bitmap30;
    PositionedBitmapEhRecovery bitmap31;
    PositionedBitmapEhRecovery bitmap32;
    PositionedBitmapEhRecovery bitmap33;
    PositionedBitmapEhRecovery bitmap34;
    PositionedBitmapEhRecovery bitmap35;
    PositionedBitmapEhRecovery bitmap36;
    PositionedBitmapEhRecovery bitmap37;
    PositionedBitmapEhRecovery bitmap38;
    PositionedBitmapEhRecovery bitmap39;
    PositionedBitmapEhRecovery bitmap40;
    PositionedBitmapEhRecovery bitmap41;
    PositionedBitmapEhRecovery bitmap42;
    PositionedBitmapEhRecovery bitmap43;
    PositionedBitmapEhRecovery bitmap44;
    PositionedBitmapEhRecovery bitmap45;
    PositionedBitmapEhRecovery bitmap46;
    PositionedBitmapEhRecovery bitmap47;
    char reserved_788[0x1f8];
    PositionedBitmapEhRecovery bitmap48;
    char reserved_9a8[0x38];
    PositionedBitmapEhRecovery bitmap49;

    LargePositionedBitmapOwner50EhRecovery();
    ~LargePositionedBitmapOwner50EhRecovery();
};

struct PositionedBitmapEhOwnerBase04 {
    char reserved_000[0x04];
    PositionedBitmapEhRecovery bitmap00;
    PositionedBitmapEhRecovery bitmap01;
    PositionedBitmapEhRecovery bitmap02;
    PositionedBitmapEhRecovery bitmap03;
    PositionedBitmapEhRecovery bitmap04;
    PositionedBitmapEhRecovery bitmap05;
    PositionedBitmapEhRecovery bitmap06;
    PositionedBitmapEhRecovery bitmap07;
    PositionedBitmapEhRecovery bitmap08;
    PositionedBitmapEhRecovery bitmap09;
    PositionedBitmapEhRecovery bitmap10;
    PositionedBitmapEhRecovery bitmap11;
    PositionedBitmapEhRecovery bitmap12;
    PositionedBitmapEhRecovery bitmap13;

    PositionedBitmapEhOwnerBase04();
    ~PositionedBitmapEhOwnerBase04();
};

struct PositionedBitmapEhOwnerBase14 {
    char reserved_000[0x14];
    PositionedBitmapEhRecovery bitmap00;
    PositionedBitmapEhRecovery bitmap01;
    PositionedBitmapEhRecovery bitmap02;
    PositionedBitmapEhRecovery bitmap03;

    PositionedBitmapEhOwnerBase14();
    ~PositionedBitmapEhOwnerBase14();
};

struct SparsePositionedBitmapEhOwner1c {
    char reserved_000[0x6c];
    PositionedBitmapEhRecovery bitmap00;
    char reserved_094[0x28];
    PositionedBitmapEhRecovery bitmap01;
    PositionedBitmapEhRecovery bitmap02;
    PositionedBitmapEhRecovery bitmap03;
    PositionedBitmapEhRecovery bitmap04;

    SparsePositionedBitmapEhOwner1c();
    ~SparsePositionedBitmapEhOwner1c();
};

struct SparsePositionedBitmapEhOwner174 {
    char reserved_000[0x174];
    PositionedBitmapEhRecovery bitmap00;
    char reserved_19c[0xdc];
    PositionedBitmapEhRecovery bitmap01;

    SparsePositionedBitmapEhOwner174();
    ~SparsePositionedBitmapEhOwner174();
};

struct TradeDialogPositionedBitmapSlotMemberEhRecovery {
    char bytes[0x28];

    ~TradeDialogPositionedBitmapSlotMemberEhRecovery();
};

struct TradeDialogBitmapOwnerSlotEhRecovery {
    TradeDialogPositionedBitmapSlotMemberEhRecovery bitmap00;
    TradeDialogPositionedBitmapSlotMemberEhRecovery bitmap01;
    TradeDialogPositionedBitmapSlotMemberEhRecovery bitmap02;
    TradeDialogPositionedBitmapSlotMemberEhRecovery bitmap03;
};
#pragma pack(pop)

TrailTravelViewportEhVectorRecovery::TrailTravelViewportEhVectorRecovery()
{
}

TrailTravelViewportEhVectorRecovery::~TrailTravelViewportEhVectorRecovery()
{
}

LargePositionedBitmapVector12EhRecovery::LargePositionedBitmapVector12EhRecovery()
{
}

LargePositionedBitmapVector12EhRecovery::~LargePositionedBitmapVector12EhRecovery()
{
}

LargePositionedBitmapOwner50EhRecovery::LargePositionedBitmapOwner50EhRecovery()
{
}

LargePositionedBitmapOwner50EhRecovery::~LargePositionedBitmapOwner50EhRecovery()
{
}

PositionedBitmapEhOwnerBase04::PositionedBitmapEhOwnerBase04()
{
}

PositionedBitmapEhOwnerBase04::~PositionedBitmapEhOwnerBase04()
{
}

PositionedBitmapEhOwnerBase14::PositionedBitmapEhOwnerBase14()
{
}

PositionedBitmapEhOwnerBase14::~PositionedBitmapEhOwnerBase14()
{
}

SparsePositionedBitmapEhOwner1c::SparsePositionedBitmapEhOwner1c()
{
}

SparsePositionedBitmapEhOwner1c::~SparsePositionedBitmapEhOwner1c()
{
}

SparsePositionedBitmapEhOwner174::SparsePositionedBitmapEhOwner174()
{
}

SparsePositionedBitmapEhOwner174::~SparsePositionedBitmapEhOwner174()
{
}

extern "C" long __stdcall OtGetTradeDialogBitmapOwnerForEhRecovery(
    void* window,
    int index);
extern "C" void __cdecl OtReleaseTradeDialogBitmapOwnerForEhRecovery(void* owner);

extern "C" void OtTradeDialogOddSlotBitmapCleanupEhRecovery(void* window)
{
    TradeDialogBitmapOwnerSlotEhRecovery* firstOwner =
        (TradeDialogBitmapOwnerSlotEhRecovery*)OtGetTradeDialogBitmapOwnerForEhRecovery(
            window,
            8);
    TradeDialogBitmapOwnerSlotEhRecovery* secondOwner =
        (TradeDialogBitmapOwnerSlotEhRecovery*)OtGetTradeDialogBitmapOwnerForEhRecovery(
            window,
            8);

    if (firstOwner != 0) {
        firstOwner->~TradeDialogBitmapOwnerSlotEhRecovery();
        OtReleaseTradeDialogBitmapOwnerForEhRecovery(firstOwner);
    }

    if (secondOwner != 0) {
        secondOwner->~TradeDialogBitmapOwnerSlotEhRecovery();
        OtReleaseTradeDialogBitmapOwnerForEhRecovery(secondOwner);
    }
}
