// Semantic recovery for the main application paint helper @ 0x00404880.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) void* __stdcall BeginPaint(void* window, void* paint);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    void* dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(void* dc);
extern "C" __declspec(dllimport) unsigned int __stdcall SetTimer(
    void* window,
    unsigned int timer_id,
    unsigned int interval_ms,
    void* timer_proc);
extern "C" __declspec(dllimport) int __stdcall EndPaint(void* window, void* paint);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

extern "C" void* g_gamePalette_00404880 = 0;
extern "C" int g_waveAudioAvailable_00404880 = 0;

extern "C" void __cdecl FUN_00404950_00004950_Exact_RealCpp(void* dc);

struct PositionedBitmap_0040b7b0_Semantic {
    char storage[0x28];

    int OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        void* dc,
        int source_x,
        int source_y);
};

#pragma pack(push, 1)
struct MainWindowPaintState_00404880 {
    void* vtable;
    void* main_window;
    char reserved_08[0x0c];
    PositionedBitmap_0040b7b0_Semantic backdrop;
    PositionedBitmap_0040b7b0_Semantic title;
    PositionedBitmap_0040b7b0_Semantic guide;
    PositionedBitmap_0040b7b0_Semantic wagon;
    PositionedBitmap_0040b7b0_Semantic* active_overlay;
    unsigned int overlay_timer;
    int should_start_overlay_timer;

    void OtPaintMainWindow_00404880_RealCpp();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void MainWindowPaintState_00404880::OtPaintMainWindow_00404880_RealCpp()
{
    char paint[0x40];
    void* dc = BeginPaint(main_window, paint);

    SelectPalette(dc, g_gamePalette_00404880, 0);
    RealizePalette(dc);

    backdrop.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
    title.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
    guide.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
    wagon.OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);

    if (should_start_overlay_timer != 0) {
        active_overlay->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
        if (g_waveAudioAvailable_00404880 == 0) {
            FUN_00404950_00004950_Exact_RealCpp(dc);
        }
        overlay_timer = SetTimer(main_window, 0x02bc, 0x0fa0, 0);
    }

    EndPaint(main_window, paint);
}

#pragma optimize("", on)
