#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

struct MfcCxxCtorArgUnwindMemberProbe {
    int value;

    MfcCxxCtorArgUnwindMemberProbe();
    ~MfcCxxCtorArgUnwindMemberProbe();
};

MfcCxxCtorArgUnwindMemberProbe::MfcCxxCtorArgUnwindMemberProbe()
{
    value = 0;
}

MfcCxxCtorArgUnwindMemberProbe::~MfcCxxCtorArgUnwindMemberProbe()
{
    value = 1;
}

struct OtMfcCxxCtorArgUnwindProbe {
    MfcCxxCtorArgUnwindMemberProbe object00;
    MfcCxxCtorArgUnwindMemberProbe object01;

    OtMfcCxxCtorArgUnwindProbe(
        int unused0,
        int unused1,
        int unused2,
        int unused3);
    ~OtMfcCxxCtorArgUnwindProbe();
};

OtMfcCxxCtorArgUnwindProbe::OtMfcCxxCtorArgUnwindProbe(
    int unused0,
    int unused1,
    int unused2,
    int unused3)
{
    (void)unused0;
    (void)unused1;
    (void)unused2;
    (void)unused3;
}

OtMfcCxxCtorArgUnwindProbe::~OtMfcCxxCtorArgUnwindProbe()
{
}
