// Trail event handlers and journey/dialog flow control split out of
// semantic_10pct_functions.cpp during the per-subsystem repartition pass.
//
// Functions here drive the per-day trail-event runner (broken wagons, weather,
// injuries, lost members, etc.), the trail UI dialogs (guidebook, status,
// trade, talk), the trail calendar/date, the route-divide choice, the
// title-attract animation tick, and the WM_PAINT entry point for the trail
// game dialog.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int DAT_0043bc04;
extern "C" int DAT_00439108;
extern "C" int DAT_004390ec = 0;
extern "C" int DAT_0043b4b0 = 0;
extern "C" int DAT_004390f0 = 0;
extern "C" int DAT_00439e00 = 0;
extern "C" void* DAT_004390a8 = 0;
extern "C" void* DAT_004390ac = 0;
extern "C" void* DAT_004390bc = 0;
extern "C" void* DAT_0043b6a8 = 0;
extern "C" char DAT_0043b650[1] = {0};
extern "C" void* DAT_0043b64c = 0;
extern "C" char DAT_0043b678[0x1d] = {0};
extern "C" void* DAT_00439bd4 = 0;
extern "C" const char DAT_0043a4f0[] = "";
extern "C" const char DAT_0043a4e4[] = "";
extern "C" const char DAT_0043a4d4[] = "";
extern "C" const char DAT_00409e50[] = "";
extern "C" const char DAT_00421020[] = "";
extern "C" const char DAT_0040ded0[] = "";
extern "C" const char DAT_0043b89c[];
extern "C" void* DAT_0043a094 = 0;
extern "C" void* DAT_0043b698 = 0;
extern "C" short DAT_00439cf0[12] = {0};

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" void __cdecl OtTriggerTrailEventById_RealCpp(short event_id);
extern "C" short __cdecl OtResolveBrokenSupplyEventDependency_RealCpp(
    void* event,
    short supply_count,
    unsigned short shortage_flag);
extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotDependency_RealCpp(const void* party);
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" void __cdecl OtFreeHeapBlockDependency_RealCpp(void* block);
extern "C" void __cdecl OtResetTrailEventRuntimeDependency_RealCpp();
extern "C" void __cdecl OtCloseWaveAudioDevice_RealCpp();
extern "C" int __cdecl OtRunModalDialogAndRefreshParent_RealCpp(
    void* instance,
    void* parent_window,
    void* dialog_proc,
    const char* template_name,
    long init_param);

extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam) = 0;
extern "C" int (__stdcall *PTR_LoadStringA_004177e0)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max) = 0;
extern "C" void* (__stdcall *PTR_GetMenu_00405720)(void* window) = 0;
extern "C" void* (__stdcall *PTR_GetSubMenu_00405720)(void* menu, int position) = 0;
extern "C" unsigned int (__stdcall *PTR_GetMenuState_00405720)(
    void* menu,
    unsigned int item_id,
    unsigned int flags) = 0;
extern "C" unsigned int (__stdcall *PTR_CheckMenuItem_00405720)(
    void* menu,
    unsigned int item_id,
    unsigned int check) = 0;
extern "C" int (__stdcall *PTR_DrawMenuBar_00405720)(void* window) = 0;
extern "C" int (__stdcall *PTR_IsWindow_0042b980)(void* window) = 0;
extern "C" void* (__stdcall *PTR_CreateDialogParamA_0042b980)(
    void* instance,
    const char* template_name,
    void* parent_window,
    void* dialog_proc,
    long init_param) = 0;
extern "C" int (__stdcall *PTR_FreeResource_0040b690)(void* resource) = 0;
extern "C" int (__stdcall *PTR_InvalidateRect_0041c920)(
    void* window,
    const void* rect,
    int erase) = 0;
extern "C" int (__stdcall *PTR_UpdateWindow_0041c920)(void* window) = 0;
extern "C" int (__stdcall *PTR_LoadStringA_00405f00)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max) = 0;
extern "C" int (__stdcall *PTR_ShowWindow_00405f00)(void* window, int command_show) = 0;
extern "C" int (__stdcall *PTR_GetWindowRect_00405f00)(void* window, void* rect) = 0;
extern "C" void* (__stdcall *PTR_SendMessageA_0042a680)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam) = 0;
extern "C" void* (__stdcall *PTR_SetFocus_0042a680)(void* window) = 0;
extern "C" int (__stdcall *PTR_GetUpdateRect_0042f5c0)(
    void* window,
    void* rect,
    int erase) = 0;
extern "C" void* (__stdcall *PTR_BeginPaint_0042f5c0)(void* window, void* paint) = 0;
extern "C" void* (__stdcall *PTR_SelectPalette_0042f5c0)(
    void* dc,
    void* palette,
    int force_background) = 0;
extern "C" unsigned int (__stdcall *PTR_RealizePalette_0042f5c0)(void* dc) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_0042f5c0)(void* object) = 0;
extern "C" int (__stdcall *PTR_EndPaint_0042f5c0)(void* window, void* paint) = 0;

extern "C" void __cdecl OtRefreshDateDisplayDependency_RealCpp();
extern "C" void __cdecl OtOpenMidiThemeDependency_RealCpp(void* owner_window, const char* theme);
extern "C" void __stdcall OtSetTrailTravelPausedControlsDependency_RealCpp(
    void* owner_window,
    int paused);
extern "C" void __cdecl OtStopMidiAudioDependency2_RealCpp();
extern "C" void __cdecl OtCloseWaveAudioDeviceDependency_RealCpp();
extern "C" void __cdecl OtCloseMidiAudioDeviceDependency_RealCpp();

#pragma pack(push, 1)
struct JourneyState_00424e30 {
    char reserved_000[0x50];
    short weather_variant;
    char reserved_052[2];
    short storm_distance_penalty;
    short river_route_state;
    char reserved_058[2];
    short route_stop_flags;
    char reserved_05c[0x34];
    short ration_level;
    short trail_pace;
    char reserved_094[2];
    short oxen_count;
    short ox_sick;
    short health_penalty_a;
    short health_penalty_b;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short food_from_plants;
    short food_from_hunting;
    char reserved_0a8[4];
    short trail_condition;
    char reserved_0ae[0x12];
    char party_member_names[5][15];
    char reserved_10b[1];
    short recovery_days[5];
    short member_state[5];
    char reserved_120[2];
    short delay_days;
    char reserved_124[0x16];
    short late_season_marker;
};

struct RouteDescriptor_00424e30 {
    char reserved_000[0x124];
    unsigned short location_bitmap_resource_ids[6];
};

struct TrailAnimationState_0042cfc0 {
    char reserved_000[0xa1c];
    int travel_submode;
    int river_crossing_mode;
    char reserved_a24[0x24];
    unsigned int progress;
    unsigned int progress_end;
};

struct TrailEventRunner_00416c50 {
    char reserved_00[6];
    short message_count;
    char reserved_08[0x22];
    int party_member_event_pending[5];

    void OtPrimeActiveTrailEventContextDependency_RealCpp();
    void OtSetTrailDelayDaysDependency_RealCpp(short days);
    void OtRunPartyRecoveryEvent_RealCpp();
    void OtRunBlizzardEvent_RealCpp();
    void OtRunDustStormEvent_RealCpp();
    void OtRunHeavyFogEvent_RealCpp();
    void OtRunNoWaterEvent_RealCpp();
    void OtRunSevereStormEvent_RealCpp();
    void OtRunGraveSiteEvent_RealCpp();
    void OtRunBadWaterEvent_RealCpp();
    void OtRunHailStormEvent_RealCpp();
    void OtRunTrailImpassableEvent_RealCpp();
    void OtRunWanderingOxEvent_RealCpp();
    void OtRunLostTrailEvent_RealCpp();
    void OtRunLostPartyMemberEvent_RealCpp();
    void OtRunNoGrassForOxenEvent_RealCpp();
    void OtRunRoughTrailEvent_RealCpp();
    void OtRunBrokenArmEvent_RealCpp();
    void OtRunBrokenLegEvent_RealCpp();
    void OtRunSnakeBiteEvent_RealCpp();
    void OtRunSnowboundWagonEvent_RealCpp();
    void OtRunWrongTrailEvent_RealCpp();
    void OtRunOxSickEvent_RealCpp();
    void OtRunBrokenWagonWheelEvent_RealCpp();
    void OtRunBrokenWagonAxleEvent_RealCpp();
    void OtRunBrokenWagonTongueEvent_RealCpp();
};

struct TrailEventTextState_0041ac80 {
    void* first_argument;

    void OtSetTrailEventTextDependency_RealCpp(int string_id);
};

struct TrailEventVirtual_00416cb0 {
    virtual void OtUnusedDependency_RealCpp();
    virtual void OtDispatchPendingEventDependency_RealCpp();
};

struct RuntimeWindowState_00405720 {
    char reserved_00[4];
    void* main_window;

    void OtToggleMenuItemCheckState_RealCpp(int unused, unsigned int menu_item_id);
};

struct TrailUiState_0042b370 {
    char reserved_000[4];
    void* active_dialog;
    char reserved_008[0x780];
    void* route_audio_context;
    char reserved_78c[0x280];
    void* trade_state;
    char reserved_a10[8];
    int cycling_dialog_index;
    int travel_submode;

    void OtOpenGuideBookDialog_RealCpp(void* owner_window, long guide_page);
    void OtOpenStatusDialog_RealCpp(void* owner_window);
    void OtOpenCyclingTalkDialog_RealCpp(void* owner_window);
    void OtRunTradeSelectionDialog_RealCpp(void* owner_window);
    void OtPauseTrailTravel_RealCpp(void* owner_window);
    void OtPlayCurrentRouteAudioCueDependency_RealCpp(void* owner_window);
    void OtRefreshTrailTravelAfterDialogDependency_RealCpp(void* owner_window);
};

struct TradeState_0042ba70 {
    void OtSetTradeDialogPromptDependency_RealCpp(const char* text);
};

struct TitleAttractState_0041c920 {
    char reserved_000[0x18];
    char invalid_rect[0x216];
    int frame_index;
};

struct LabeledBitmap_00405f00 {
    void OtDrawLabeledBitmapDependency_RealCpp(
        void* instance,
        void* dc,
        int destination_x,
        int destination_y,
        int source_x,
        int source_y);
};

struct LabeledBitmapDisplay_00405f00 {
    LabeledBitmap_00405f00* bitmap;
    void* label_window;

    void OtUpdateLabeledBitmapDisplay_RealCpp(
        void* dc,
        volatile unsigned int string_id,
        void* unused);
};

struct TrailStopTransitionState_0042a680 {
    char reserved_000[0xa48];
    unsigned int progress;
    unsigned int progress_end;

    int OtCheckForTrailStopTransition_RealCpp(void* owner_window, int* stop_state);
};

struct TrailGamePainter_0042f5c0 {
    void OtPaintTrailGameDialogContentDependency_RealCpp(void* window, void* dc);
};

struct TrailDateState_00419280 {
    char reserved_00[0x14];
    short year;
    short month;
    short day;

    void OtAdvanceGameDate_RealCpp();
};

struct MainWindowCloseState_00403470 {
    char reserved_00[8];
    unsigned long interaction_state;

    int OtIsCloseConfirmationState_RealCpp() const;
};
#pragma pack(pop)

extern "C" JourneyState_00424e30* DAT_00439d58;
extern "C" TrailEventTextState_0041ac80 DAT_0043b6a0;
extern "C" TrailEventVirtual_00416cb0* DAT_0043b5c8 = 0;
extern "C" TrailGamePainter_0042f5c0* DAT_0043bc00 = 0;

void TrailEventRunner_00416c50::OtPrimeActiveTrailEventContextDependency_RealCpp()
{
}

void TrailEventRunner_00416c50::OtSetTrailDelayDaysDependency_RealCpp(short)
{
}

void TrailEventTextState_0041ac80::OtSetTrailEventTextDependency_RealCpp(int)
{
}

extern "C" void __stdcall OtSetTrailTravelPausedControlsDependency_RealCpp(
    void*,
    int)
{
}

void TrailUiState_0042b370::OtPlayCurrentRouteAudioCueDependency_RealCpp(void*)
{
}

void TrailUiState_0042b370::OtRefreshTrailTravelAfterDialogDependency_RealCpp(void*)
{
}

void TradeState_0042ba70::OtSetTradeDialogPromptDependency_RealCpp(const char*)
{
}

void LabeledBitmap_00405f00::OtDrawLabeledBitmapDependency_RealCpp(
    void*,
    void*,
    int,
    int,
    int,
    int)
{
}

void TrailGamePainter_0042f5c0::OtPaintTrailGameDialogContentDependency_RealCpp(
    void*,
    void*)
{
}

extern "C" void __cdecl OtRefreshDateDisplayDependency_RealCpp()
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// 00403470
//
// Returns true when the main-window interaction state is the close-confirm
// sentinel value.
int MainWindowCloseState_00403470::OtIsCloseConfirmationState_RealCpp() const
{
    return interaction_state == 0x0b;
}

// 00418d10
//
// Picks which broken-wagon-part event should be queued.
extern "C" void __cdecl OtTriggerRandomBrokenWagonPartEvent_RealCpp()
{
    int part = OtRandomBelow_RealCpp(3);

    switch (part) {
    case 0:
        OtTriggerTrailEventById_RealCpp(0x11);
        break;
    case 1:
        OtTriggerTrailEventById_RealCpp(0x12);
        break;
    case 2:
        OtTriggerTrailEventById_RealCpp(0x13);
        break;
    }
}

// 0042cfc0
//
// Tests whether the trail animation can advance in the current global state.
extern "C" int __fastcall OtCanAdvanceTrailAnimation_RealCpp(
    TrailAnimationState_0042cfc0* animation)
{
    if (DAT_0043bc04 == 0 &&
        DAT_00439d58->route_stop_flags == 0 &&
        animation->river_crossing_mode != 2 &&
        animation->travel_submode != 1) {
        unsigned int progress_end = animation->progress_end;
        if (animation->progress < progress_end) {
            return 1;
        }
    }

    return 0;
}

// 00424e30
//
// Selects the route/location illustration resource ID for route, weather, and
// late-season variants.
extern "C" unsigned int __fastcall OtSelectRouteLocationBitmapResourceId_RealCpp(
    RouteDescriptor_00424e30* route)
{
    int variant_index = 0;

    if (DAT_00439d58->river_route_state != 0) {
        variant_index = 2;
    } else if (DAT_00439d58->late_season_marker >= 8 &&
               DAT_00439d58->late_season_marker <= 10) {
        variant_index = 4;
    }

    if (DAT_00439d58->weather_variant > 0) {
        ++variant_index;
    }

    return route->location_bitmap_resource_ids[variant_index];
}

// 00405720
//
// Toggles a check mark on the application's Options submenu and redraws the
// menu bar.
void RuntimeWindowState_00405720::OtToggleMenuItemCheckState_RealCpp(
    int,
    unsigned int menu_item_id)
{
    void* menu = PTR_GetMenu_00405720(main_window);
    void* submenu = PTR_GetSubMenu_00405720(menu, 2);
    unsigned int check = PTR_GetMenuState_00405720(submenu, menu_item_id, 0);

    if ((check & 8) == 0) {
        check = 8;
    } else {
        check = 0;
    }

    PTR_CheckMenuItem_00405720(submenu, menu_item_id, check);
    PTR_DrawMenuBar_00405720(main_window);
}

// 0042d3a0
//
// Chooses the MCI music cue for the active trail pace when wave audio is
// enabled.
extern "C" void __stdcall OtPlayTrailPaceTheme_RealCpp(void* owner_window)
{
    if (DAT_00439108 != 0) {
        short pace = DAT_00439d58->trail_pace;
        if (pace == 0) {
            OtOpenMidiThemeDependency_RealCpp(owner_window, DAT_0043a4f0);
            return;
        }

        if (pace == 1) {
            OtOpenMidiThemeDependency_RealCpp(owner_window, DAT_0043a4e4);
            return;
        }

        OtOpenMidiThemeDependency_RealCpp(owner_window, DAT_0043a4d4);
    }
}

// 0042d400
//
// Pauses trail travel, updates action controls, stops active audio playback,
// and refreshes the trail view after the pause transition.
void TrailUiState_0042b370::OtPauseTrailTravel_RealCpp(void* owner_window)
{
    TrailUiState_0042b370* state = this;
    void* owner = owner_window;

    if (state->travel_submode != 1) {
        state->travel_submode = 1;
        OtSetTrailTravelPausedControlsDependency_RealCpp(owner, 1);

        if (DAT_0043b4b0 != 0) {
            OtStopMidiAudioDependency2_RealCpp();
        }

        if (DAT_00439108 != 0) {
            OtCloseWaveAudioDeviceDependency_RealCpp();
        } else if (DAT_0043b4b0 != 0) {
            OtCloseMidiAudioDeviceDependency_RealCpp();
        }

        state->OtRefreshTrailTravelAfterDialogDependency_RealCpp(owner);
    }
}

// 0042b370
//
// Opens the guidebook dialog and resumes route audio when travel is still
// active behind the modal dialog.
void TrailUiState_0042b370::OtOpenGuideBookDialog_RealCpp(
    void* owner_window,
    long guide_page)
{
    void* owner = owner_window;
    TrailUiState_0042b370* state = this;

    OtRunModalDialogAndRefreshParent_RealCpp(
        DAT_004390ac,
        owner,
        const_cast<char*>(DAT_00409e50),
        reinterpret_cast<const char*>(0xfa),
        guide_page);

    if (DAT_004390ec != 0 &&
        state->travel_submode != 0 &&
        DAT_0043bc04 != 0 &&
        DAT_00439d58->route_stop_flags == 0) {
        static_cast<TrailUiState_0042b370*>(state->route_audio_context)
            ->OtPlayCurrentRouteAudioCueDependency_RealCpp(owner);
    }
}

// 0042b980
//
// Opens the status dialog, recreating the cached status dialog window handle
// if the previous one is invalid.
void TrailUiState_0042b370::OtOpenStatusDialog_RealCpp(void* owner_window)
{
    TrailUiState_0042b370* state = this;
    void* owner = owner_window;

    if (PTR_IsWindow_0042b980(state->active_dialog) != 0) {
        state->active_dialog = reinterpret_cast<void*>(0x41d040);
    }

    PTR_CreateDialogParamA_0042b980(
        DAT_004390a8,
        reinterpret_cast<const char*>(0xf1),
        owner,
        state->active_dialog,
        0);

    if (DAT_004390ec != 0 &&
        state->travel_submode != 0 &&
        DAT_0043bc04 != 0 &&
        DAT_00439d58->route_stop_flags == 0) {
        static_cast<TrailUiState_0042b370*>(state->route_audio_context)
            ->OtPlayCurrentRouteAudioCueDependency_RealCpp(owner);
    }
}

// 0042b9f0
//
// Opens one of the cycling talk/info dialogs and advances the cycling index.
void TrailUiState_0042b370::OtOpenCyclingTalkDialog_RealCpp(void* owner_window)
{
    TrailUiState_0042b370* state = this;
    void* owner = owner_window;

    OtRunModalDialogAndRefreshParent_RealCpp(
        DAT_004390ac,
        owner,
        const_cast<char*>(DAT_00421020),
        reinterpret_cast<const char*>(0xf5),
        state->cycling_dialog_index);

    state->cycling_dialog_index = (state->cycling_dialog_index + 1) % 3;

    if (DAT_004390ec != 0 &&
        state->travel_submode != 0 &&
        DAT_0043bc04 != 0 &&
        DAT_00439d58->route_stop_flags == 0) {
        static_cast<TrailUiState_0042b370*>(state->route_audio_context)
            ->OtPlayCurrentRouteAudioCueDependency_RealCpp(owner);
    }

}

// 0042ba70
//
// Runs the trade-selection dialog and refreshes trail state if a trade was
// accepted.
void TrailUiState_0042b370::OtRunTradeSelectionDialog_RealCpp(void* owner_window)
{
    int accepted = 0;
    TrailUiState_0042b370* state = this;
    void* owner = owner_window;

    OtRunModalDialogAndRefreshParent_RealCpp(
        DAT_004390a8,
        owner,
        const_cast<char*>(DAT_0040ded0),
        reinterpret_cast<const char*>(0xfc),
        reinterpret_cast<long>(&accepted));

    if (accepted != 0) {
        static_cast<TradeState_0042ba70*>(state->trade_state)
            ->OtSetTradeDialogPromptDependency_RealCpp(DAT_0043b89c);
        state->OtRefreshTrailTravelAfterDialogDependency_RealCpp(owner);
    }

    if (DAT_004390ec != 0 &&
        state->travel_submode != 0 &&
        DAT_0043bc04 != 0 &&
        DAT_00439d58->route_stop_flags == 0) {
        static_cast<TrailUiState_0042b370*>(state->route_audio_context)
            ->OtPlayCurrentRouteAudioCueDependency_RealCpp(owner);
    }
}

// 00416c50
//
// Runs the "no water" trail event, applying a ten-day delay and posting the
// event-message text when the party is still alive or the event must be shown.
void TrailEventRunner_00416c50::OtRunNoWaterEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    DAT_00439d58->delay_days = 10;
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x2e0);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 00416fd0
//
// Runs the bad-water trail event, applying a twenty-day delay.
void TrailEventRunner_00416c50::OtRunBadWaterEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    DAT_00439d58->delay_days = 20;
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x2f6);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 00417890
//
// Runs the rough-trail event, applying a ten-day delay.
void TrailEventRunner_00416c50::OtRunRoughTrailEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    DAT_00439d58->delay_days = 10;
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x324);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 00416ab0
//
// Runs the dust-storm event, recording the weather variant and delay.
void TrailEventRunner_00416c50::OtRunDustStormEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    event->OtSetTrailDelayDaysDependency_RealCpp(1);
    DAT_00439d58->weather_variant = 10;
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x2d4);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 00416b20
//
// Runs the heavy-fog event, recording the weather variant and delay.
void TrailEventRunner_00416c50::OtRunHeavyFogEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    event->OtSetTrailDelayDaysDependency_RealCpp(1);
    DAT_00439d58->weather_variant = 11;
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x2d8);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 004174b0
//
// Runs an impassable-trail event and applies a random one-to-ten day delay.
void TrailEventRunner_00416c50::OtRunTrailImpassableEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;
    short delay_days;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    delay_days = static_cast<short>(OtRandomBelow_RealCpp(10) + 1);
    event->OtSetTrailDelayDaysDependency_RealCpp(delay_days);
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x30c);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 00417660
//
// Runs a wandering-ox event and applies a random one-to-three day delay.
void TrailEventRunner_00416c50::OtRunWanderingOxEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;
    short delay_days;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    delay_days = static_cast<short>(OtRandomBelow_RealCpp(3) + 1);
    event->OtSetTrailDelayDaysDependency_RealCpp(delay_days);
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x314);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 00417770
//
// Runs the lost-trail event and applies a random one-to-five day delay.
void TrailEventRunner_00416c50::OtRunLostTrailEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;
    short delay_days;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    delay_days = static_cast<short>(OtRandomBelow_RealCpp(5) + 1);
    event->OtSetTrailDelayDaysDependency_RealCpp(delay_days);
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x31c);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 004179a0
//
// Runs the snowbound-wagon event and applies a random one-to-ten day delay.
void TrailEventRunner_00416c50::OtRunSnowboundWagonEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;
    short delay_days;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    delay_days = static_cast<short>(OtRandomBelow_RealCpp(10) + 1);
    event->OtSetTrailDelayDaysDependency_RealCpp(delay_days);
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x32c);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 00417b20
//
// Runs the wrong-trail event and applies a random one-to-five day delay.
void TrailEventRunner_00416c50::OtRunWrongTrailEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;
    short delay_days;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    delay_days = static_cast<short>(OtRandomBelow_RealCpp(5) + 1);
    event->OtSetTrailDelayDaysDependency_RealCpp(delay_days);
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x334);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 004173d0
//
// Handles a broken wagon wheel event, consuming the route-stop spare flag when
// possible before committing the remaining wheel count.
void TrailEventRunner_00416c50::OtRunBrokenWagonWheelEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    PTR_LoadStringA_004177e0(DAT_004390a8, 0x38a, DAT_0043b678, 0x1d);
    JourneyState_00424e30* source = DAT_00439d58;
    DAT_0043b6a8 = DAT_0043b678;
    short wheels = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        source->wagon_wheels,
        2);
    JourneyState_00424e30* journey = DAT_00439d58;
    short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 2);

    if (spare_flag != 0 && wheels > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 2);
        }
        --wheels;
    }

    journey->wagon_wheels = wheels;
}

// 004172d0
//
// Handles a broken wagon axle event, using the same broken-supply flow as
// wheels but with the axle inventory and shortage bit.
void TrailEventRunner_00416c50::OtRunBrokenWagonAxleEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    PTR_LoadStringA_004177e0(DAT_004390a8, 0x38c, DAT_0043b678, 0x1d);
    JourneyState_00424e30* source = DAT_00439d58;
    DAT_0043b6a8 = DAT_0043b678;
    short axles = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        source->wagon_axles,
        4);
    JourneyState_00424e30* journey = DAT_00439d58;
    short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 4);

    if (spare_flag != 0 && axles > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 4);
        }
        --axles;
    }

    journey->wagon_axles = axles;
}

// 00417350
//
// Handles a broken wagon tongue event, updating tongue inventory and the
// matching spare/shortage bit after the shared broken-supply resolution.
void TrailEventRunner_00416c50::OtRunBrokenWagonTongueEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    PTR_LoadStringA_004177e0(DAT_004390a8, 0x38e, DAT_0043b678, 0x1d);
    JourneyState_00424e30* source = DAT_00439d58;
    DAT_0043b6a8 = DAT_0043b678;
    short tongues = OtResolveBrokenSupplyEventDependency_RealCpp(
        event,
        source->wagon_tongues,
        8);
    JourneyState_00424e30* journey = DAT_00439d58;
    short* flags = &journey->route_stop_flags;
    short route_stop_flags = *flags;
    short spare_flag = static_cast<short>(route_stop_flags & 8);

    if (spare_flag != 0 && tongues > 0) {
        if (spare_flag != 0) {
            *flags = static_cast<short>(route_stop_flags ^ 8);
        }
        --tongues;
    }

    journey->wagon_tongues = tongues;
}

// 00416de0
//
// Runs the grave-site event and marks the grave overlay/context as visited.
void TrailEventRunner_00416c50::OtRunGraveSiteEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x2ee);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }

    *reinterpret_cast<int*>(static_cast<char*>(DAT_00439bd4) + 0x44) = 1;
}

// 004165f0
//
// Emits pending "party member is well again" messages and clears each member's
// queued recovery flag.
void TrailEventRunner_00416c50::OtRunPartyRecoveryEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;
    short index = 0;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    do {
        int member_index = index;
        if (event->party_member_event_pending[member_index] == 1) {
            DAT_0043b6a0.first_argument =
                &DAT_00439d58->party_member_names[member_index][0];
            DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x2c8);
            event->party_member_event_pending[member_index] = 0;

            if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
                event->message_count == 1) {
                PTR_SendMessageA_0040feb0(
                    DAT_0043b64c,
                    0x477,
                    static_cast<unsigned short>(event->message_count),
                    reinterpret_cast<long>(DAT_0043b650));
            }
        }
        ++index;
    } while (index < 5);
}

// 004176d0
//
// Runs the lost-party-member event, formats the selected member's name, applies
// a random delay, and chooses one of the lost/found messages.
void TrailEventRunner_00416c50::OtRunLostPartyMemberEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;
    short member_index;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    member_index = OtChooseRandomLivingPartyMemberSlotDependency_RealCpp(DAT_00439d58);
    if (member_index != 0) {
        DAT_0043b6a0.first_argument =
            &DAT_00439d58->party_member_names[member_index][0];

        event->OtSetTrailDelayDaysDependency_RealCpp(
            static_cast<short>(OtRandomBelow_RealCpp(5) + 1));

        DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(
            OtRandomBelow_RealCpp(3) + 0x318);

        if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                DAT_0043b64c,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(DAT_0043b650));
        }
    }
}

// 004177e0
//
// Runs the no-grass-for-oxen event, formatting the current ox-team count into
// the event text before posting it.
void TrailEventRunner_00416c50::OtRunNoGrassForOxenEvent_RealCpp()
{
    char ox_text[12];
    TrailEventRunner_00416c50* event = this;
    int (__stdcall *load_string)(
        void*,
        unsigned int,
        char*,
        int);
    void* instance;

    if (DAT_00439d58->oxen_count != 0) {
        event->OtPrimeActiveTrailEventContextDependency_RealCpp();
        load_string = PTR_LoadStringA_004177e0;
        instance = DAT_004390a8;
        load_string(
            instance,
            (DAT_00439d58->oxen_count > 1) + 0x384,
            ox_text,
            9);
        DAT_0043b6a8 = ox_text;
        DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x320);

        if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                DAT_0043b64c,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(DAT_0043b650));
        }
    }
}

// 00417030
//
// Runs the broken-arm event by marking one living party member injured and
// extending their recovery timer.
void TrailEventRunner_00416c50::OtRunBrokenArmEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;
    int member_index = OtChooseRandomLivingPartyMemberSlotDependency_RealCpp(DAT_00439d58);
    short recovery_days;
    short* recovery_slot;

    DAT_00439d58->member_state[member_index] = 8;
    recovery_days = static_cast<short>(OtRandomBelow_RealCpp(6) + 0x1c);
    recovery_slot = &DAT_00439d58->recovery_days[member_index];
    if (*recovery_slot < recovery_days) {
        *recovery_slot = recovery_days;
    }

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    DAT_0043b6a0.first_argument =
        &DAT_00439d58->party_member_names[member_index][0];
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x2fa);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 004170e0
//
// Runs the broken-leg event; same recovery-timer path as broken arm with a
// different injury state and message.
void TrailEventRunner_00416c50::OtRunBrokenLegEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;
    int member_index = OtChooseRandomLivingPartyMemberSlotDependency_RealCpp(DAT_00439d58);
    short recovery_days;
    short* recovery_slot;

    DAT_00439d58->member_state[member_index] = 7;
    recovery_days = static_cast<short>(OtRandomBelow_RealCpp(6) + 0x1c);
    recovery_slot = &DAT_00439d58->recovery_days[member_index];
    if (*recovery_slot < recovery_days) {
        *recovery_slot = recovery_days;
    }

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    DAT_0043b6a0.first_argument =
        &DAT_00439d58->party_member_names[member_index][0];
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x2fe);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 004178f0
//
// Runs the snake-bite event for a randomly selected living party member.
void TrailEventRunner_00416c50::OtRunSnakeBiteEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;
    short member_index;
    int member_index32;
    short recovery_days;
    short* recovery_slot;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    member_index = OtChooseRandomLivingPartyMemberSlotDependency_RealCpp(DAT_00439d58);
    recovery_days = static_cast<short>(OtRandomBelow_RealCpp(4) + 9);
    member_index32 = member_index;
    DAT_00439d58->member_state[member_index32] = 9;
    recovery_slot = &DAT_00439d58->recovery_days[member_index32];
    if (*recovery_slot < recovery_days) {
        *recovery_slot = recovery_days;
    }

    DAT_0043b6a0.first_argument =
        &DAT_00439d58->party_member_names[member_index32][0];
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x328);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 00416cb0
//
// Runs the sick-ox event, escalating to the ox-death event when the temporary
// sickness flag was already set.
void TrailEventRunner_00416c50::OtRunOxSickEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;
    short* sick_flag;

    if (DAT_00439d58->oxen_count != 0) {
        if (DAT_00439d58->trail_condition == 4 &&
            static_cast<short>(OtRandomBelow_RealCpp(2)) != 0) {
            return;
        }

        sick_flag = &DAT_00439d58->ox_sick;
        if (*sick_flag != 0) {
            DAT_0043b5c8->OtDispatchPendingEventDependency_RealCpp();
            return;
        }

        *sick_flag = 1;
        event->OtPrimeActiveTrailEventContextDependency_RealCpp();
        DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x2e4);

        if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                DAT_0043b64c,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(DAT_0043b650));
        }

        if (DAT_00439d58->oxen_count == 1) {
            *reinterpret_cast<unsigned char*>(&DAT_00439d58->route_stop_flags) =
                static_cast<unsigned char>(
                    *reinterpret_cast<unsigned char*>(&DAT_00439d58->route_stop_flags) | 1);
        }
    }
}

// 00416d70
//
// Runs the severe-storm event, adding a distance penalty and weather state.
void TrailEventRunner_00416c50::OtRunSevereStormEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    event->OtSetTrailDelayDaysDependency_RealCpp(1);
    DAT_00439d58->weather_variant = 7;
    DAT_00439d58->storm_distance_penalty =
        static_cast<short>(DAT_00439d58->storm_distance_penalty + 100);
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x2ea);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 00417440
//
// Runs the hail-storm event, adding a smaller distance penalty.
void TrailEventRunner_00416c50::OtRunHailStormEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    event->OtSetTrailDelayDaysDependency_RealCpp(1);
    DAT_00439d58->weather_variant = 9;
    DAT_00439d58->storm_distance_penalty =
        static_cast<short>(DAT_00439d58->storm_distance_penalty + 50);
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x30a);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 00416480
//
// Runs the blizzard event, setting weather and adding the heavy snow penalty.
void TrailEventRunner_00416c50::OtRunBlizzardEvent_RealCpp()
{
    TrailEventRunner_00416c50* event = this;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    event->OtSetTrailDelayDaysDependency_RealCpp(1);
    DAT_0043b6a0.OtSetTrailEventTextDependency_RealCpp(0x2d0);
    DAT_00439d58->weather_variant = 8;
    DAT_00439d58->river_route_state =
        static_cast<short>(DAT_00439d58->river_route_state + 0x320);

    if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            DAT_0043b64c,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(DAT_0043b650));
    }
}

// 0041a270
//
// Releases the journey/runtime blocks allocated for an active trail session and
// clears the trail-event runtime before freeing the cached resource handle.
extern "C" void __cdecl OtShutdownJourneyRuntime_RealCpp()
{
    void* block;

    block = DAT_00439d58;
    if (block != 0) {
        OtFreeHeapBlockDependency_RealCpp(block);
        DAT_00439d58 = 0;
    }

    block = DAT_0043a094;
    if (block != 0) {
        OtFreeHeapBlockDependency_RealCpp(block);
        DAT_0043a094 = 0;
    }

    block = DAT_00439bd4;
    if (block != 0) {
        OtFreeHeapBlockDependency_RealCpp(block);
        DAT_00439bd4 = 0;
    }

    OtResetTrailEventRuntimeDependency_RealCpp();
    PTR_FreeResource_0040b690(DAT_0043b698);
}

// 0042c110
//
// Opens the route-divide choice dialog. The current route index selects which
// dialog template and default branch value are shown to the player.
extern "C" int __stdcall OtRunTrailDivideChoiceDialog_RealCpp(void* owner_window)
{
    int route_choice;
    int template_id;
    short route_id = *reinterpret_cast<short*>(
        static_cast<char*>(DAT_0043a094) + 0x16);

    if (route_id == 9) {
        route_choice = 1;
        template_id = 0xe7;
    } else if (route_id == 0x10) {
        route_choice = 2;
        template_id = 0xe8;
    } else {
        route_choice = 3;
        template_id = 0xe9;
    }

    OtRunModalDialogAndRefreshParent_RealCpp(
        DAT_004390a8,
        owner_window,
        reinterpret_cast<void*>(0x41c980),
        reinterpret_cast<const char*>(template_id),
        reinterpret_cast<long>(&route_choice));

    return route_choice;
}

// 0041c920
//
// Advances the alternating title/attract animation frame and invalidates the
// frame rectangle when the title animation is enabled.
extern "C" void __cdecl OtToggleTitleAttractFrame_RealCpp(
    void* window,
    TitleAttractState_0041c920* title)
{
    void* owner_window;

    if (DAT_004390f0 != 0) {
        if (DAT_00439e00 != 0) {
            DAT_00439e00 = 0;
            title->frame_index = 1;
        } else {
            DAT_00439e00 = 1;
            title->frame_index = 2;
        }

        owner_window = window;
        PTR_InvalidateRect_0041c920(owner_window, &title->invalid_rect, 0);
        PTR_UpdateWindow_0041c920(owner_window);
    }
}

// 00405f00
//
// Updates the caption text associated with a bitmap-backed display and redraws
// the labeled bitmap through the recovered bitmap blitter.
void LabeledBitmapDisplay_00405f00::OtUpdateLabeledBitmapDisplay_RealCpp(
    void* dc,
    volatile unsigned int string_id,
    void* visibility_marker)
{
    char text[100];
    LabeledBitmapDisplay_00405f00* display = this;

    PTR_LoadStringA_00405f00(DAT_004390ac, string_id, text, 0x63);
    if (visibility_marker == 0) {
        PTR_ShowWindow_00405f00(display->label_window, 0);
        PTR_GetWindowRect_00405f00(display->label_window, text);
    }

    display->bitmap->OtDrawLabeledBitmapDependency_RealCpp(
        DAT_004390ac,
        dc,
        0,
        0,
        0,
        0);
}

// 0042a680
//
// Checks whether trail progress has reached a stop state, marks the global
// overlay flag for normal progress stops, and focuses the trail control for
// river-stop route nodes.
int TrailStopTransitionState_0042a680::OtCheckForTrailStopTransition_RealCpp(
    void* owner_window,
    int* stop_state)
{
    if (*stop_state <= 0) {
        if (DAT_00439d58->route_stop_flags == 0 &&
            progress < progress_end) {
            *stop_state = 0;
            DAT_0043bc04 = 1;
        } else {
            *stop_state = 1;
        }

        {
            short route_node = *static_cast<short*>(DAT_0043a094);
            if (route_node == 0x12 || route_node == 0x11) {
                PTR_SetFocus_0042a680(
                    PTR_SendMessageA_0042a680(owner_window, 0x47b, 0, 0));
            }
        }
    }

    return 0;
}

// 0042f5c0
//
// Handles WM_PAINT for the trail game dialog, applying the game palette before
// delegating the actual scene/control painting to the dialog painter object.
extern "C" void __cdecl OtPaintTrailGameDialog_RealCpp(void* window)
{
    char update_rect[16];
    char paint[64];

    if (PTR_GetUpdateRect_0042f5c0(window, update_rect, 0) != 0) {
        void* dc = PTR_BeginPaint_0042f5c0(window, paint);
        PTR_SelectPalette_0042f5c0(dc, DAT_004390bc, 0);
        PTR_RealizePalette_0042f5c0(DAT_004390bc);
        PTR_DeleteObject_0042f5c0(dc);
        DAT_0043bc00->OtPaintTrailGameDialogContentDependency_RealCpp(window, dc);
        PTR_EndPaint_0042f5c0(window, paint);
    }
}

// 00419280
//
// Advances the trail calendar by one day, wrapping month/year state and
// updating February for the original leap-year rule before refreshing UI text.
void TrailDateState_00419280::OtAdvanceGameDate_RealCpp()
{
    short next_day = static_cast<short>(day + 1);
    short current_month = month;
    day = next_day;

    if (DAT_00439cf0[current_month] < next_day) {
        day = 1;
        current_month = static_cast<short>(current_month + 1);
        month = current_month;

        if (current_month > 0x0b) {
            month = 0;
            year = static_cast<short>(year + 1);

            if (year % 4 != 0) {
                DAT_00439cf0[1] = 0x1c;
                OtRefreshDateDisplayDependency_RealCpp();
                return;
            }

            DAT_00439cf0[1] = 0x1d;
        }
    }

    OtRefreshDateDisplayDependency_RealCpp();
}

#pragma optimize("", on)
