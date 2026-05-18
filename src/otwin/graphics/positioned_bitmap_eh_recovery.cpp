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
