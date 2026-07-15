// Indexed-display capability probe from Oregon32.exe RVA 0x00003480.
//
// The original caches the display DC in ESI and GetDeviceCaps in EBX.  VC4's
// speed optimizer reproduces that allocation and its late IAT load when the
// member window is addressed directly through this.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include "app_runtime.h"

extern "C" int g_usesIndexedColorDisplay;

#pragma pack(push, 1)
struct DisplayCapabilityState_00403480 {
    char reserved_00[4];
    void* window;

    void OtProbeIndexedDisplayCapabilityContext_00403480_RealCpp();
};

struct DisplayCapabilityPureProbe_00403480 {
    char reserved_00[4];
    void* window;

    void OtProbeIndexedDisplayCapabilityDirectThis_00403480_RealCpp();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

// VC4's optimizer carries translation-unit context into register allocation.
// This semantically identical source-shape predecessor gives the selected
// function below the same ESI/EBX allocation as the original build.  It is
// unreferenced and is removed by a normal product link with /OPT:REF.
void DisplayCapabilityState_00403480::
    OtProbeIndexedDisplayCapabilityContext_00403480_RealCpp()
{
    register void* dc;

    g_usesIndexedColorDisplay = 1;
    dc = GetDC(this->window);
    if (GetDeviceCaps(dc, 0x0c) != 8 ||
        (GetDeviceCaps(dc, 0x26) & 0x100) == 0) {
        g_usesIndexedColorDisplay = 0;
    }
    ReleaseDC(this->window, dc);
}

void DisplayCapabilityPureProbe_00403480::
    OtProbeIndexedDisplayCapabilityDirectThis_00403480_RealCpp()
{
    register void* dc;

    g_usesIndexedColorDisplay = 1;
    dc = GetDC(this->window);
    if (GetDeviceCaps(dc, 0x0c) != 8 ||
        (GetDeviceCaps(dc, 0x26) & 0x100) == 0) {
        g_usesIndexedColorDisplay = 0;
    }
    ReleaseDC(this->window, dc);
}

#pragma optimize("", on)
