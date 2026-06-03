// Isolated recovery candidate for OtResumeTrailTravelView @ 0x0042a950.
//
// Keep this TU disabled by default while the function is not byte-closed so
// adding it does not perturb the normal match-candidate link order.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_RESUME_TRAIL_TRAVEL_VIEW_20260603_WIP
#define OTWIN_ENABLE_RESUME_TRAIL_TRAVEL_VIEW_20260603_WIP 0
#endif

#if OTWIN_ENABLE_RESUME_TRAIL_TRAVEL_VIEW_20260603_WIP

typedef void* (__stdcall *SelectPaletteFn_0042a950_20260603)(
    void* dc,
    void* palette,
    int force_background);

extern "C" void* g_gamePalette;
extern "C" int g_midiAudioEnabled;
extern "C" int g_midiPlaybackActive;
extern "C" int g_waveAudioAvailable;

extern "C" short g_trailSceneCaption_0042a950_20260603 = 0;

extern "C" void* volatile PTR_SelectPalette_0042a950_20260603 = 0;

extern "C" __declspec(dllimport) void* __stdcall GetDC(void* window);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(void* dc);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(
    void* window,
    void* dc);

extern "C" void __cdecl OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp();
extern "C" void __cdecl OtCloseWaveAudioDevice_0040d0a0_RealCpp();
extern "C" void __cdecl OtPlayMidiAudio_0000ced0_RealCpp(int play_mode);

#pragma pack(push, 1)
struct JourneyState_0042a950_20260603 {
    char reserved_000[0x5a];
    short route_stop_flags;
};

struct TrailTravelScene_0042a950_20260603 {
    void OtRenderTrailTravelSceneDependency_20260603(
        void* dc,
        void* owner,
        unsigned int travelled_distance,
        unsigned int total_distance,
        int overlay_phase,
        int caption_id);
};

struct TrailMapProgressState_0042a950_20260603 {
    void OtResetTrailMapProgressLineDependency_20260603(
        void* map_window,
        void* dc,
        int travel_progress);
    void OtAdvanceTrailMapProgressLineDependency_20260603(
        void* map_window,
        int travel_progress);
};

struct TrailResumeState_0042a950_20260603 {
    char reserved_000[0x78c];
    TrailMapProgressState_0042a950_20260603* progress_meter;
    char reserved_790[0x280];
    TrailTravelScene_0042a950_20260603* travel_scene;
    char reserved_a14[8];
    int travel_pause_pending;
    int travel_submode;
    int overlay_caption_active;
    char reserved_a28[8];
    void* render_owner;
    char reserved_a34[0x14];
    unsigned int travelled_distance;
    unsigned int total_distance;
    char reserved_a50[4];
    int overlay_phase;

    int OtResumeTrailTravelView_20260603_RealCpp(
        void* owner_window,
        int continue_state,
        int progress_end);
    void OtSyncTrailActionControlsDependency_20260603(
        void* owner_window,
        int enabled);
    void OtPlayTrailPaceThemeDependency_20260603(void* owner_window);
    void OtPauseTrailTravelDependency_20260603(void* owner_window);
};
#pragma pack(pop)

extern "C" JourneyState_0042a950_20260603* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

int TrailResumeState_0042a950_20260603::
    OtResumeTrailTravelView_20260603_RealCpp(
        void* owner_window,
        int continue_state,
        int progress_end)
{
    register TrailResumeState_0042a950_20260603* state = this;
    register void* owner = owner_window;
    register void* dc = GetDC(owner);
    register SelectPaletteFn_0042a950_20260603 select_palette =
        (SelectPaletteFn_0042a950_20260603)PTR_SelectPalette_0042a950_20260603;

    select_palette(dc, g_gamePalette, 0);
    RealizePalette(dc);

    if (state->overlay_caption_active != 0) {
        state->travel_scene->OtRenderTrailTravelSceneDependency_20260603(
            dc,
            state->render_owner,
            state->travelled_distance,
            state->total_distance,
            state->overlay_phase,
            g_trailSceneCaption_0042a950_20260603);
    } else {
        state->travel_scene->OtRenderTrailTravelSceneDependency_20260603(
            dc,
            state->render_owner,
            state->travelled_distance,
            state->total_distance,
            state->overlay_phase,
            0);
    }

    register int progress = progress_end;
    state->progress_meter->OtResetTrailMapProgressLineDependency_20260603(
        owner,
        dc,
        progress);
    state->progress_meter->OtAdvanceTrailMapProgressLineDependency_20260603(
        owner,
        progress);

    register int zero = 0;
    ReleaseDC(owner, dc);

    if (continue_state != zero) {
        state->travel_pause_pending = zero;
        state->travel_submode = zero;
        state->OtSyncTrailActionControlsDependency_20260603(owner, 1);

        if (g_midiAudioEnabled != zero && g_midiPlaybackActive != zero) {
            if (g_waveAudioAvailable == zero) {
                OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp();
                state->OtPlayTrailPaceThemeDependency_20260603(owner);
                if (g_journeyState->route_stop_flags == zero) {
                    OtCloseWaveAudioDevice_0040d0a0_RealCpp();
                    OtPlayMidiAudio_0000ced0_RealCpp(zero);
                    return 0;
                }
            } else if (g_journeyState->route_stop_flags == zero) {
                OtCloseWaveAudioDevice_0040d0a0_RealCpp();
                OtPlayMidiAudio_0000ced0_RealCpp(-1);
                return 0;
            }
        } else if (g_midiAudioEnabled == zero && g_midiPlaybackActive != zero) {
            OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp();
            return 0;
        }
    } else {
        state->OtPauseTrailTravelDependency_20260603(owner);
    }

    return 0;
}

void TrailTravelScene_0042a950_20260603::
    OtRenderTrailTravelSceneDependency_20260603(
        void*,
        void*,
        unsigned int,
        unsigned int,
        int,
        int)
{
}

void TrailMapProgressState_0042a950_20260603::
    OtResetTrailMapProgressLineDependency_20260603(void*, void*, int)
{
}

void TrailMapProgressState_0042a950_20260603::
    OtAdvanceTrailMapProgressLineDependency_20260603(void*, int)
{
}

void TrailResumeState_0042a950_20260603::
    OtSyncTrailActionControlsDependency_20260603(void*, int)
{
}

void TrailResumeState_0042a950_20260603::
    OtPlayTrailPaceThemeDependency_20260603(void*)
{
}

void TrailResumeState_0042a950_20260603::
    OtPauseTrailTravelDependency_20260603(void*)
{
}

#pragma optimize("", on)

#endif
