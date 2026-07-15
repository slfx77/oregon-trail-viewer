// Canonical Product implementation of OtRefreshTrailTravelView @ 0x0042acc0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_gamePalette;
extern "C" int g_trailProgressStopPending;

extern "C" __declspec(dllimport) void* __stdcall GetDC(void* window);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    void* dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    void* dc);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(
    void* window,
    void* dc);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

#pragma pack(push, 1)
struct TrailOverlayWindow_00405df0 {
    void OtShowTrailOverlayWindow_RealCpp(void* owner_window, void* dc);
    void OtHideTrailOverlayWindow_RealCpp();
};

struct TrailTravelScene_00006510 {
    void OtRenderTrailTravelScene_00006510_RealCpp(
        void* dc,
        void* owner,
        unsigned int travelled_distance,
        unsigned int total_distance,
        int overlay_phase,
        int caption_id);
};

struct TrailAnimationFrameState_0042acc0_Product {
    char reserved_000[0x0788];
    TrailOverlayWindow_00405df0* trail_stop_overlay;
    char reserved_78c[0x0284];
    TrailTravelScene_00006510* trail_travel_scene;
    char reserved_a14[0x10];
    int stop_transition_pause_pending;
    char reserved_a28[8];
    void* overlay_owner;
    char reserved_a34[0x14];
    unsigned int travelled_distance;
    unsigned int total_distance;
    char reserved_a50[4];
    int overlay_phase;

    void OtRefreshTrailTravelView_0042acc0_Product(void* owner_window);
};
#pragma pack(pop)

#pragma data_seg(".otdat")
extern "C" __declspec(allocate(".otdat"))
short g_trailStopOverlayCaptionId_0042acc0 = 0;
#pragma data_seg()

#pragma code_seg(".otsem")
#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("a", on)

void TrailAnimationFrameState_0042acc0_Product::
    OtRefreshTrailTravelView_0042acc0_Product(void* owner_window)
{
    register void* window = owner_window;
    register TrailAnimationFrameState_0042acc0_Product* state = this;
    register void* dc = GetDC(window);

    SelectPalette(dc, g_gamePalette, 0);
    RealizePalette(dc);
    if (g_trailProgressStopPending != 0) {
        state->trail_stop_overlay->OtShowTrailOverlayWindow_RealCpp(
            window,
            dc);
    } else {
        state->trail_stop_overlay->OtHideTrailOverlayWindow_RealCpp();
        if (state->stop_transition_pause_pending != 0) {
            state->trail_travel_scene->
                OtRenderTrailTravelScene_00006510_RealCpp(
                    dc,
                    state->overlay_owner,
                    state->travelled_distance,
                    state->total_distance,
                    state->overlay_phase,
                    g_trailStopOverlayCaptionId_0042acc0);
        } else {
            state->trail_travel_scene->
                OtRenderTrailTravelScene_00006510_RealCpp(
                    dc,
                    state->overlay_owner,
                    state->travelled_distance,
                    state->total_distance,
                    state->overlay_phase,
                    0);
        }
    }

    ReleaseDC(window, dc);
}

#pragma optimize("a", off)
#pragma optimize("", on)
#pragma code_seg()
