// Product semantic WIP for OtRestoreTrailViewAfterRiverCrossing @ 0x0042c180.
//
// Restores the ordinary overland view after the timed river-crossing phase:
// audio is stopped, the crossing scene is released, the trail scene/progress
// line are redrawn, and the four main menu groups are enabled again.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

#include "../river/river_crossing_state_runtime.h"

extern "C" void* g_gamePalette;
extern "C" short g_activeTrailEventScene;
extern "C" char g_trailDailyStateDirty_0043b70c;
extern "C" char g_trailStatusDirty_0043b89c;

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

extern "C" __declspec(dllimport) void* __stdcall GetParent(void* window);
extern "C" __declspec(dllimport) void* __stdcall GetMenu(void* window);
extern "C" __declspec(dllimport) int __stdcall EnableMenuItem(
    void* menu,
    unsigned int item,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall DrawMenuBar(void* window);
extern "C" __declspec(dllimport) int __stdcall FreeResource(void* resource);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* handle);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* handle);
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(void* window);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")

extern "C" int __cdecl OtRunSharedMessageDialog_00401e70_RealCpp(
    void* owner_window,
    void* message_text,
    void* caption_text,
    int use_alternate_template);
extern "C" void __fastcall OtFreeRawIndexedBitmap_RealCpp(void* bitmap);
extern "C" void __fastcall OtFreeSpriteBlitter_RealCpp(void* sprite);

void __cdecl operator delete(void* block);

#pragma pack(push, 1)
struct TrailAnimationState_0042d460 {
    void OtSyncTrailActionControls_RealCpp(
        void* owner_window,
        int repaint);
};

struct TrailJournalState_0040f950 {
    void OtAppendTrailJournalText_0040f950_ProductWip(
        const char* pending_text);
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

struct TrailMapProgressState_00405f70 {
    void OtResetTrailMapProgressLine_RealCpp(
        void* map_window,
        void* dc,
        int travel_progress);
};

struct TrailProgressView_0042c0b0_Product {
    void OtComputeTrailProgressRange_0042c0b0_Product(
        int* first_mile,
        int* last_mile);
};

struct RiverCrossingOwnedState_0042c180_ProductWip {
    char reserved_000[0x38];
    void* crash_sound_resource;
    char reserved_03c[4];
    void* caption_window;
    void* temporary_heap_handle;
    char reserved_048[4];
    void* base_sprite_resource;
    char reserved_050[4];
    void* splash_sprite_resource;
    char reserved_058[4];
    void* raft_sprite_resource;
    char reserved_060[4];
    void* debris_sprite_resource;
    char reserved_068[4];
    void* grouped_sprite_resources[4];
    char reserved_07c[0x10];
    void* backdrop_bitmap;
    void* sprites[8];

    void OtStopSfxAndWaveAudio_0042c180_Product();
    void OtDestroyRiverCrossingOwnedState_0042c180_Product();
};

struct TrailUiState_0042b370 {
    char reserved_000[0x78c];
    TrailMapProgressState_00405f70* progress_meter;
    char reserved_790[0x27c];
    TrailJournalState_0040f950* trail_journal;
    TrailTravelScene_00006510* travel_scene;
    RiverCrossingOwnedState_0042c180_ProductWip* river_crossing;
    char reserved_a18[8];
    int river_crossing_mode;
    char reserved_a24[0x0c];
    void* render_owner;
    char reserved_a34[0x14];
    unsigned int travelled_distance;
    unsigned int total_distance;
    char reserved_a50[4];
    int overlay_phase;

    void OtRestoreTrailViewAfterRiverCrossing_0042c180_ProductWip(
        void* owner_window);
};
#pragma pack(pop)

typedef char RiverCrossingOwnedStateSizeMustBe176_0042c180[
    sizeof(RiverCrossingOwnedState_0042c180_ProductWip) == 0xb0 ? 1 : -1];

static char kRiverCrossingTitle_0042c180[] = "River Crossing";

#pragma code_seg(".otsem")
#pragma optimize("s", off)
#pragma optimize("t", on)

static void OtDeleteRiverCrossingSprite_0042c180(void* sprite)
{
    if (sprite != 0) {
        OtFreeSpriteBlitter_RealCpp(sprite);
        operator delete(sprite);
    }
}

void RiverCrossingOwnedState_0042c180_ProductWip::
OtStopSfxAndWaveAudio_0042c180_Product()
{
    reinterpret_cast<RiverCrossingState_004285a0_ProductWip*>(this)
        ->OtStopSfxAndWaveAudio_RealCpp();
}

void RiverCrossingOwnedState_0042c180_ProductWip::
OtDestroyRiverCrossingOwnedState_0042c180_Product()
{
    int index;
    RiverCrossingOwnedState_0042c180_ProductWip* state = this;

    if (state->crash_sound_resource != 0) {
        FreeResource(state->crash_sound_resource);
    }
    if (state->temporary_heap_handle != 0) {
        GlobalUnlock(state->temporary_heap_handle);
        GlobalFree(state->temporary_heap_handle);
    }

    if (state->backdrop_bitmap != 0) {
        OtFreeRawIndexedBitmap_RealCpp(state->backdrop_bitmap);
        operator delete(state->backdrop_bitmap);
    }

    if (state->base_sprite_resource != 0) {
        FreeResource(state->base_sprite_resource);
    }
    if (state->splash_sprite_resource != 0) {
        FreeResource(state->splash_sprite_resource);
    }
    if (state->raft_sprite_resource != 0) {
        FreeResource(state->raft_sprite_resource);
    }
    if (state->debris_sprite_resource != 0) {
        FreeResource(state->debris_sprite_resource);
    }

    if (state->grouped_sprite_resources[0] != 0) {
        for (index = 0; index < 4; ++index) {
            FreeResource(state->grouped_sprite_resources[index]);
        }
    }
    for (index = 0; index < 8; ++index) {
        OtDeleteRiverCrossingSprite_0042c180(state->sprites[index]);
    }

    DestroyWindow(state->caption_window);
}

void TrailUiState_0042b370::
OtRestoreTrailViewAfterRiverCrossing_0042c180_ProductWip(
    void* owner_window)
{
    int first_progress;
    int last_progress;
    register TrailUiState_0042b370* state = this;

    state->river_crossing->OtStopSfxAndWaveAudio_0042c180_Product();

    register void* owner = owner_window;
    state->river_crossing_mode = 0;
    reinterpret_cast<TrailAnimationState_0042d460*>(state)
        ->OtSyncTrailActionControls_RealCpp(owner, 1);

    OtRunSharedMessageDialog_00401e70_RealCpp(
        owner,
        &g_trailDailyStateDirty_0043b70c,
        kRiverCrossingTitle_0042c180,
        0);
    state->trail_journal->OtAppendTrailJournalText_0040f950_ProductWip(
        &g_trailStatusDirty_0043b89c);

    register RiverCrossingOwnedState_0042c180_ProductWip* crossing =
        state->river_crossing;
    if (crossing != 0) {
        crossing->OtDestroyRiverCrossingOwnedState_0042c180_Product();
        operator delete(crossing);
    }

    state->river_crossing = 0;

    reinterpret_cast<TrailProgressView_0042c0b0_Product*>(state)
        ->OtComputeTrailProgressRange_0042c0b0_Product(
            &first_progress,
            &last_progress);

    void* dc = GetDC(owner);
    SelectPalette(dc, g_gamePalette, 0);
    RealizePalette(dc);
    state->travel_scene->OtRenderTrailTravelScene_00006510_RealCpp(
        dc,
        state->render_owner,
        state->travelled_distance,
        state->total_distance,
        state->overlay_phase,
        g_activeTrailEventScene);
    state->progress_meter->OtResetTrailMapProgressLine_RealCpp(
        owner,
        dc,
        last_progress);
    ReleaseDC(owner, dc);

    EnableMenuItem(GetMenu(GetParent(owner)), 0, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 1, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 2, 0x400);
    EnableMenuItem(GetMenu(GetParent(owner)), 3, 0x400);
    DrawMenuBar(GetParent(owner));
}

#pragma code_seg()
#pragma optimize("", on)
