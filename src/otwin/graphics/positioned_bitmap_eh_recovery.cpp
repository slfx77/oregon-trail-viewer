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
