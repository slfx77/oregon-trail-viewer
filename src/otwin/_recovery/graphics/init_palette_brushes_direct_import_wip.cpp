// Direct-import WIP for OtInitPaletteBrushes @ 0x00403530.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_gamePalette_406370_semantic;
extern "C" void* g_paletteBackgroundBrush_403530_semantic;
extern "C" void* g_paletteWhiteBrush_403530_semantic;
extern "C" int g_usesIndexedColorDisplay_403530_semantic;

extern "C" __declspec(dllimport) void* __stdcall GetDC(void* window);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(void* window, void* dc);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    void* dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) int __stdcall UnrealizeObject(void* object);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(void* dc);
extern "C" __declspec(dllimport) unsigned long __stdcall GetNearestColor(
    void* dc,
    unsigned long color);
extern "C" __declspec(dllimport) void* __stdcall CreateSolidBrush(
    unsigned long color);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

#pragma pack(push, 1)
struct PaletteBrushOwner_00403530_DirectImport {
    char reserved_00[4];
    void* owner_window;

    void OtInitPaletteBrushesDirectImport_00403530_RealCpp();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void PaletteBrushOwner_00403530_DirectImport::
    OtInitPaletteBrushesDirectImport_00403530_RealCpp()
{
    register PaletteBrushOwner_00403530_DirectImport* state = this;
    void* dc = GetDC(state->owner_window);

    SelectPalette(dc, g_gamePalette_406370_semantic, 0);
    UnrealizeObject(g_gamePalette_406370_semantic);
    RealizePalette(dc);

    if (g_usesIndexedColorDisplay_403530_semantic != 0) {
        g_paletteBackgroundBrush_403530_semantic =
            CreateSolidBrush(0x0288f4fcul);
    } else {
        g_paletteBackgroundBrush_403530_semantic =
            CreateSolidBrush(GetNearestColor(dc, 0x0088f4fcul));
    }

    g_paletteWhiteBrush_403530_semantic =
        CreateSolidBrush(0x00fffffful);

    ReleaseDC(state->owner_window, dc);
}

#pragma optimize("", on)
