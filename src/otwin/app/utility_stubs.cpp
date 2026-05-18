// Real C++ match-candidate implementations for recovered small OTWIN32
// functions.
//
// These are compiled by tools/otmatch/build-match-candidates.ps1 with the x86
// MSVC toolchain. Unlike generated_small_functions.cpp, these functions are
// intended to express recovered behavior in C++ and use matcher masks only for
// unavoidable relocation bytes.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int g_trailProgressStopPending = 0;
extern "C" const char* g_trailEventPrimaryText = 0;
extern "C" const char g_unimplementedEventMessageText[] = "";
extern "C" int g_tradeOfferAccepted = 0;
extern "C" int g_waveAudioAvailable = 0;
extern "C" int g_waveAudioEnabled = 0;
extern "C" int g_usesIndexedColorDisplay = 0;
extern "C" const char g_trailEventPromptText[] = "";
extern "C" const char g_trailEventFollowupText[] = "";
extern "C" unsigned int g_crtRandState = 0;
extern "C" int g_randomGeneratorSeeded = 0;

extern "C" void* __cdecl OtAllocateBlockDependency_RealCpp(unsigned int size, int new_mode);
extern "C" void __cdecl OtCrtDoExitDependency_RealCpp(int exit_code, int quick_exit, int return_to_caller);
extern "C" int __cdecl OtCrtCheckCharacterTypeDependency_RealCpp(int character, int locale, int character_type);
extern "C" void __cdecl OtMarkTrailDialogActiveSideEffect_RealCpp();
extern "C" void __stdcall OtSyncTrailActionControlsDependency_RealCpp(void* owner_window, int enabled);
extern "C" void __cdecl OtStopWaveAudioDependency_RealCpp();
extern "C" int __cdecl OtTimeDependency_RealCpp(int* timer);
extern "C" void __cdecl OtSeedRandomDependency_RealCpp(unsigned int seed);
extern "C" int __cdecl OtRandomDependency_RealCpp();
extern "C" void* __cdecl memset(void* destination, int value, unsigned int size);

#pragma intrinsic(memset)

extern "C" int (__stdcall *PTR_GetOpenFileNameA_00430550)(void* open_file_name) = 0;
extern "C" int (__stdcall *PTR_GetSaveFileNameA_00430556)(void* open_file_name) = 0;
extern "C" void (__stdcall *PTR_RtlUnwind_00436a38)(
    void* frame,
    void* target_ip,
    void* exception_record,
    void* return_value) = 0;
extern "C" void (__stdcall *PTR_GlobalFree_004106c0)(unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_GlobalUnlock_004106c0)(unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_sndPlaySoundA_00428ed0)(const char* sound, unsigned int flags) = 0;
extern "C" int (__stdcall *PTR_ShowWindow_00427f00)(void* window, int command_show) = 0;
extern "C" int (__stdcall *PTR_IsWindowVisible_0040fb50)(void* window) = 0;
extern "C" unsigned long (__stdcall *PTR_CreateSolidBrush_00406940)(unsigned long color) = 0;
extern "C" unsigned long (__stdcall *PTR_GetNearestColor_00406940)(
    void* dc,
    unsigned long color) = 0;
extern "C" void* (__stdcall *PTR_GetDlgItem_00401ed0)(void* dialog, int control_id) = 0;
extern "C" int (__stdcall *PTR_SetWindowPos_00401ed0)(
    void* window,
    void* insert_after,
    int x,
    int y,
    int width,
    int height,
    unsigned int flags) = 0;

#pragma pack(push, 1)
struct MatchedTrailEventObject_00418c70 {
    virtual void OtSetTrailEventPendingState_RealCpp(int volatile pending_value);
    char reserved_04[4];
    short pending;
};

struct PartyFollowupEventObject_004165c0 {
    virtual void OtSetTrailEventPendingState_RealCpp(int pending_value);
    char reserved_04[4];
    short pending;
    char reserved_0a[0x20];
    int member_followup_flags[5];

    void OtSetPartyRecoveryEventPendingState_RealCpp(int pending_value);
    void OtSetPartyDeathEventPendingState_RealCpp(int pending_value);
};

#pragma pack(pop)

extern "C" MatchedTrailEventObject_00418c70* g_trailEventTable[1] = { 0 };
extern "C" PartyFollowupEventObject_004165c0* g_partyRecoveryFollowupEvent = 0;
extern "C" PartyFollowupEventObject_004165c0* g_partyDeathFollowupEvent = 0;

struct MainWindowState_00403470 {
    char reserved_00[8];
    unsigned long interaction_state;

    int OtIsCloseConfirmationState_RealCpp() const;
};

struct RawIndexedBitmap_0040b710 {
    unsigned long indexed_pixels_handle;
    unsigned long indexed_pixels;
    unsigned long bitmap_info_handle;
    unsigned long bitmap_info;

    void OtBlitRawIndexedBitmapDependency_RealCpp(void* dc, int x, int y);
};

struct PositionedBitmap_0040b720 {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;
    unsigned long bitmap_info;
    unsigned long indexed_pixels;

    PositionedBitmap_0040b720* OtInitAndLoadPositionedBitmap_RealCpp(
        void* module,
        void* descriptor_id);
    int OtLoadPositionedBitmapDescriptorDependency_RealCpp(void* module, void* descriptor_id);
    void OtBlitWrappedPositionedBitmapDependency_RealCpp(void* dc, int source_x, int source_y);
};

#pragma pack(push, 1)
struct SpriteBlitter_004106c0 {
    char reserved_00[0x12];
    unsigned long bitmap_info_handle;
};
#pragma pack(pop)

struct TrailAnimationState_0042d460 {
    char reserved_000[0xa1c];
    int travel_submode;
    int river_crossing_mode;
    char reserved_a24[0x24];
    unsigned int progress;
    unsigned int progress_end;

    int OtResetTrailActionState_RealCpp(void* owner_window);
    void OtMarkTrailDialogActive_RealCpp(int unused);
};

struct TrailOverlayWindow_00405df0 {
    PositionedBitmap_0040b720* overlay_bitmap;
    void* child_window;

    void OtShowTrailOverlayWindow_RealCpp(void* unused, void* dc);
    void OtHideTrailOverlayWindow_RealCpp();
};

struct TrailMapProgressState_00405f70 {
    PositionedBitmap_0040b720* base_bitmap;
    char reserved_04[0x10];
    int last_progress_segment;

    void OtResetTrailMapProgressLine_RealCpp(void* map_window, void* dc, int travel_progress);
    void OtAdvanceTrailProgressMeterDependency_RealCpp(void* map_window, int travel_progress);
};

struct WindowVisibilityState_0040fb50 {
    void* window;

    void OtShowWindowIfHidden_RealCpp(void* unused);
};

struct RiverCrossingState_00428e80 {
    char reserved_00[0x40];
    void* caption_window;
    char reserved_44[0x48];
    RawIndexedBitmap_0040b710* base_bitmap;

    void OtShowRiverCrossingView_RealCpp(void* dc, void* owner_window);
    void OtUpdateRiverCrossingOverlayDependency_RealCpp(void* dc, void* owner_window);
    void OtRenderRiverCrossingSpriteLayerDependency_RealCpp(void* dc, int layer);
    void OtRenderRiverCrossingRemainingLayers_RealCpp(void* dc, void* unused);
};

struct PartyState_00419970 {
    char reserved_000[0x116];
    short member_state[5];
};

#pragma pack(push, 1)
struct JourneyState_00416380 {
    char reserved_000[0x5a];
    unsigned char route_stop_flags;
    char reserved_05b[0x39];
    short delay_days;
};
#pragma pack(pop)

struct TrailCalendarState_00416380 {
    char unused;

    void OtAdvanceTrailCalendarDependency_RealCpp(short days);
};

extern "C" JourneyState_00416380* g_journeyState = 0;
extern "C" TrailCalendarState_00416380 g_trailEventRuntimeState = { 0 };

// 0042aac0
//
// No-op callback/stub used where the executable needs a do-nothing function
// body. The original is a single `ret`.
extern "C" void __cdecl OtNoopCallback_0042aac0_RealCpp()
{
}

// 00433510
//
// Reads a 32-bit packed value at the current cursor and advances that cursor by
// four bytes.
extern "C" unsigned long __cdecl OtReadPackedU32Cursor_RealCpp(unsigned char** cursor)
{
    unsigned char* next = *cursor;
    next += 4;
    *cursor = next;
    return *reinterpret_cast<unsigned long*>(next - 4);
}

// 00433540
//
// Reads the low 16 bits from a four-byte packed slot, then advances the cursor
// by one slot.
extern "C" unsigned short __cdecl OtReadPackedU16FromU32SlotCursor_RealCpp(
    unsigned char** cursor)
{
    unsigned char* next = *cursor;
    next += 4;
    *cursor = next;
    return *reinterpret_cast<unsigned short*>(next - 4);
}

// 00433520
//
// Reads a 64-bit packed value and advances the cursor by eight bytes.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" unsigned __int64 __cdecl OtReadPackedU64Cursor_RealCpp(unsigned char** cursor)
{
    unsigned char* next = *cursor;
    next += 8;
    *cursor = next;
    unsigned __int64 value = *reinterpret_cast<unsigned __int64*>(next - 8);
    next -= 8;
    return value;
}
#pragma optimize("", on)

// 0040b710
//
// Clears the four handle/pointer fields in a raw indexed bitmap object.
extern "C" RawIndexedBitmap_0040b710* __fastcall OtInitRawIndexedBitmap_RealCpp(
    RawIndexedBitmap_0040b710* bitmap)
{
    bitmap->indexed_pixels_handle = 0;
    bitmap->indexed_pixels = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->bitmap_info = 0;
    return bitmap;
}

// 0040b720
//
// Clears the four resource-handle/pointer fields in a positioned bitmap object.
extern "C" PositionedBitmap_0040b720* __fastcall OtInitPositionedBitmap_RealCpp(
    PositionedBitmap_0040b720* bitmap)
{
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->indexed_pixels = 0;
    bitmap->bitmap_info = 0;
    return bitmap;
}

// 00403470
//
// Returns nonzero when the main window/controller state is the close-confirm
// state that posts the follow-up shutdown message instead of destroying the
// window immediately.
int MainWindowState_00403470::OtIsCloseConfirmationState_RealCpp() const
{
    return !(interaction_state - 0x0b);
}

// 0042d460
//
// Marks the trail UI as dialog-active unless travel is explicitly stopped, then
// runs the global side effect used when sound/UI synchronization is enabled.
#pragma optimize("s", off)
#pragma optimize("t", on)
void TrailAnimationState_0042d460::OtMarkTrailDialogActive_RealCpp(int)
{
    if (travel_submode != 1) {
        travel_submode = 2;
    }

    if (g_waveAudioAvailable != 0) {
        OtMarkTrailDialogActiveSideEffect_RealCpp();
    }
}
#pragma optimize("", on)

// 0042d000
//
// Clears the trail action state after modal river/trail work completes, then
// re-enables the synchronized trail action controls for the owner window.
#pragma optimize("s", off)
#pragma optimize("t", on)
int TrailAnimationState_0042d460::OtResetTrailActionState_RealCpp(void* owner_window)
{
    OtSyncTrailActionControlsDependency_RealCpp((travel_submode = 0, owner_window), 1);
    return 0;
}
#pragma optimize("", on)

// 00416470
//
// Installs the fallback "unimplemented event" text pointer into the active
// trail-event message slot.
extern "C" void __cdecl OtSetUnimplementedEventMessage_RealCpp()
{
    g_trailEventPrimaryText = g_unimplementedEventMessageText;
}

// 0041a300
//
// Clears the 13-entry event-adjustment list used by trail event side effects.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" short* __fastcall OtClearEventAdjustmentList_RealCpp(short* adjustments)
{
    short index = 0;
    do {
        adjustments[index++] = 0;
    } while (index < 13);

    return adjustments;
}
#pragma optimize("", on)

// 0041a410
//
// Tests whether any event-adjustment entry is nonzero.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" int __fastcall OtHasEventAdjustmentEntries_RealCpp(const short* adjustments)
{
    short index = 0;
    int has_entries = 0;
    do {
        if (adjustments[index] != 0) {
            has_entries = 1;
        }
        ++index;
    } while (index < 13);

    return has_entries;
}
#pragma optimize("", on)

// 00419970
//
// Counts party members whose state is not the dead-state marker 0x0f.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const PartyState_00419970* party)
{
    short living_members = 0;
    short index = 0;
    const short dead_state = 0x0f;
    do {
        if (party->member_state[index] != dead_state) {
            ++living_members;
        }
        ++index;
    } while (index < 5);

    return living_members;
}
#pragma optimize("", on)

// 00418c70
//
// Queues a trail event by ID through the first vtable slot on the global trail
// event table.
extern "C" void __cdecl OtTriggerTrailEventById_RealCpp(short event_id)
{
    MatchedTrailEventObject_00418c70* event = g_trailEventTable[event_id];
    event->OtSetTrailEventPendingState_RealCpp(1);
}

// 00418c90
//
// Clears a trail event pending flag through the same event-table dispatch path.
extern "C" void __cdecl OtClearTrailEventById_RealCpp(short event_id)
{
    MatchedTrailEventObject_00418c70* event = g_trailEventTable[event_id];
    event->OtSetTrailEventPendingState_RealCpp(0);
}

// 00416460
//
// Sets or clears the pending flag at +0x08 on a trail event object. The original
// stack parameter is loaded as a full int and truncated by the 16-bit store.
void MatchedTrailEventObject_00418c70::OtSetTrailEventPendingState_RealCpp(
    int volatile pending_value)
{
    pending = static_cast<short>(pending_value);
}

// 004165c0
//
// Sets or clears the queued party-recovery event. Clearing also drops each
// per-member recovery flag.
#pragma optimize("s", off)
#pragma optimize("t", on)
void PartyFollowupEventObject_004165c0::OtSetPartyRecoveryEventPendingState_RealCpp(
    int pending_value)
{
    pending = static_cast<short>(pending_value);
    if (pending_value == 0) {
        memset(member_followup_flags, 0, sizeof(member_followup_flags));
    }
}
#pragma optimize("", on)

// 004168a0
//
// Same pending/flag storage pattern as the recovery event, used for grouped
// party-death follow-up messages.
#pragma optimize("s", off)
#pragma optimize("t", on)
void PartyFollowupEventObject_004165c0::OtSetPartyDeathEventPendingState_RealCpp(
    int pending_value)
{
    pending = static_cast<short>(pending_value);
    if (pending_value == 0) {
        memset(member_followup_flags, 0, sizeof(member_followup_flags));
    }
}
#pragma optimize("", on)

// 00418cb0
//
// Queues the party-recovery follow-up and marks the affected party slot.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" void __cdecl OtQueuePartyRecoveryEventForMember_RealCpp(short member_index)
{
    g_partyRecoveryFollowupEvent->OtSetTrailEventPendingState_RealCpp(1);
    g_partyRecoveryFollowupEvent->member_followup_flags[member_index] = 1;
}
#pragma optimize("", on)

// 00418ce0
//
// Queues the party-death follow-up and marks the affected party slot.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" void __cdecl OtQueuePartyDeathEventForMember_RealCpp(short member_index)
{
    g_partyDeathFollowupEvent->OtSetTrailEventPendingState_RealCpp(1);
    g_partyDeathFollowupEvent->member_followup_flags[member_index] = 1;
}
#pragma optimize("", on)

// 00427d50
//
// Chooses the trade-offer dialog text. A zero accepted flag keeps the pending
// offer text; nonzero switches to the accepted-offer confirmation text.
extern "C" const char* __cdecl OtGetTradeOfferPromptText_RealCpp()
{
    if (g_tradeOfferAccepted != 0) {
        return g_trailEventFollowupText;
    }

    return g_trailEventPromptText;
}

// 0042a3c0
//
// Returns the global trail-overlay-active flag.
extern "C" int __cdecl OtIsTrailOverlayActive_RealCpp()
{
    return g_trailProgressStopPending;
}

// 00430fd0
//
// Stores the CRT random-generator seed/state value used by OtRandomBelow.
extern "C" void __cdecl OtSeedRandomGenerator_RealCpp(unsigned int seed)
{
    g_crtRandState = seed;
}

// 004106c0
//
// Frees the BITMAPINFO allocation owned by a sprite blitter. The source sprite
// sheet itself is owned by the surrounding hunt/river/rafting state.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" void __fastcall OtFreeSpriteBlitter_RealCpp(SpriteBlitter_004106c0* sprite)
{
    unsigned long handle = sprite->bitmap_info_handle;
    if (handle != 0) {
        PTR_GlobalUnlock_004106c0(handle);
        register unsigned long free_handle =
            ((volatile SpriteBlitter_004106c0*)sprite)->bitmap_info_handle;
        PTR_GlobalFree_004106c0(free_handle);
    }
}
#pragma optimize("", on)

extern "C" void __cdecl OtRiverLayerDependencySink_RealCpp()
{
}

// 00405df0
//
// Hides the trail overlay child window.
#pragma optimize("s", off)
#pragma optimize("t", on)
void TrailOverlayWindow_00405df0::OtHideTrailOverlayWindow_RealCpp()
{
    PTR_ShowWindow_00427f00(child_window, 0);
}
#pragma optimize("", on)

void PositionedBitmap_0040b720::OtBlitWrappedPositionedBitmapDependency_RealCpp(void*, int, int)
{
    OtRiverLayerDependencySink_RealCpp();
}

int PositionedBitmap_0040b720::OtLoadPositionedBitmapDescriptorDependency_RealCpp(void*, void*)
{
    OtRiverLayerDependencySink_RealCpp();
    return 1;
}

// 0040b730
//
// Clears a positioned-bitmap object, then loads its type-0x7d2 descriptor.
#pragma optimize("s", off)
#pragma optimize("t", on)
PositionedBitmap_0040b720*
PositionedBitmap_0040b720::OtInitAndLoadPositionedBitmap_RealCpp(void* module, void* descriptor_id)
{
    bitmap_info_handle = 0;
    indexed_pixels_handle = 0;
    indexed_pixels = 0;
    bitmap_info = 0;
    OtLoadPositionedBitmapDescriptorDependency_RealCpp(module, descriptor_id);
    return this;
}
#pragma optimize("", on)

// 00405db0
//
// Blits the trail overlay art and shows the associated child window if needed.
#pragma optimize("s", off)
#pragma optimize("t", on)
void TrailOverlayWindow_00405df0::OtShowTrailOverlayWindow_RealCpp(void*, void* dc)
{
    overlay_bitmap->OtBlitWrappedPositionedBitmapDependency_RealCpp(dc, 0, 0);

    if (PTR_IsWindowVisible_0040fb50(child_window) == 0) {
        PTR_ShowWindow_00427f00(child_window, 5);
    }
}
#pragma optimize("", on)

// 0040fb50
//
// Shows a window only when it is not already visible.
#pragma optimize("s", off)
#pragma optimize("t", on)
void WindowVisibilityState_0040fb50::OtShowWindowIfHidden_RealCpp(void*)
{
    if (PTR_IsWindowVisible_0040fb50(window) == 0) {
        PTR_ShowWindow_00427f00(window, 5);
    }
}
#pragma optimize("", on)

// 00406940
//
// Creates the ground-fill brush for the trail travel scene. Palette mode uses
// palette index 0xe3 directly; RGB mode asks GDI for the nearest device color.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" unsigned long __stdcall OtCreateTrailGroundBrush_RealCpp(void* dc)
{
    if (g_usesIndexedColorDisplay != 0) {
        return PTR_CreateSolidBrush_00406940(0x010000e3);
    }

    return PTR_CreateSolidBrush_00406940(PTR_GetNearestColor_00406940(dc, 0x0000fa3a));
}
#pragma optimize("", on)

// 00406980
//
// Creates the sky-fill brush for the trail travel scene. Palette mode uses
// palette index 0xe2; RGB mode uses the nearest color for the recovered sky RGB.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" unsigned long __stdcall OtCreateTrailSkyBrush_RealCpp(void* dc)
{
    if (g_usesIndexedColorDisplay != 0) {
        return PTR_CreateSolidBrush_00406940(0x010000e2);
    }

    return PTR_CreateSolidBrush_00406940(PTR_GetNearestColor_00406940(dc, 0x00fad763));
}
#pragma optimize("", on)

void RawIndexedBitmap_0040b710::OtBlitRawIndexedBitmapDependency_RealCpp(void*, int, int)
{
    OtRiverLayerDependencySink_RealCpp();
}

void RiverCrossingState_00428e80::OtUpdateRiverCrossingOverlayDependency_RealCpp(void*, void*)
{
    OtRiverLayerDependencySink_RealCpp();
}

void RiverCrossingState_00428e80::OtRenderRiverCrossingSpriteLayerDependency_RealCpp(void*, int)
{
    OtRiverLayerDependencySink_RealCpp();
}

// 00427f00
//
// Shows the river-crossing caption/static child window, blits the base
// river-crossing indexed bitmap at the recovered screen offset, then draws the
// current layered river overlay.
#pragma optimize("s", off)
#pragma optimize("t", on)
void RiverCrossingState_00428e80::OtShowRiverCrossingView_RealCpp(void* dc, void* owner_window)
{
    register RiverCrossingState_00428e80* state = this;
    register void* render_dc = dc;
    void* owner = owner_window;

    PTR_ShowWindow_00427f00(state->caption_window, 5);
    state->base_bitmap->OtBlitRawIndexedBitmapDependency_RealCpp(render_dc, 0x3b, 1);
    state->OtUpdateRiverCrossingOverlayDependency_RealCpp(render_dc, owner);
}
#pragma optimize("", on)

// 00428e80
//
// Draws the remaining river-crossing sprite layers after the two primary
// overlay passes have already been rendered.
#pragma optimize("s", off)
#pragma optimize("t", on)
void RiverCrossingState_00428e80::OtRenderRiverCrossingRemainingLayers_RealCpp(void* dc, void*)
{
    RiverCrossingState_00428e80* state = this;
    void* render_dc = dc;

    state->OtRenderRiverCrossingSpriteLayerDependency_RealCpp(render_dc, 2);
    state->OtRenderRiverCrossingSpriteLayerDependency_RealCpp(render_dc, 3);
    state->OtRenderRiverCrossingSpriteLayerDependency_RealCpp(render_dc, 4);
    state->OtRenderRiverCrossingSpriteLayerDependency_RealCpp(render_dc, 5);
    state->OtRenderRiverCrossingSpriteLayerDependency_RealCpp(render_dc, 6);
    state->OtRenderRiverCrossingSpriteLayerDependency_RealCpp(render_dc, 7);
}
#pragma optimize("", on)

void TrailMapProgressState_00405f70::OtAdvanceTrailProgressMeterDependency_RealCpp(void*, int)
{
    OtRiverLayerDependencySink_RealCpp();
}

// 00405f70
//
// Restores the trail-map base bitmap, resets the drawn progress segment, and
// advances the progress-meter line to the requested travel progress.
#pragma optimize("s", off)
#pragma optimize("t", on)
void TrailMapProgressState_00405f70::OtResetTrailMapProgressLine_RealCpp(
    void* map_window,
    void* dc,
    int travel_progress)
{
    if (base_bitmap != 0) {
        base_bitmap->OtBlitWrappedPositionedBitmapDependency_RealCpp(dc, 0, 0);
    }

    last_progress_segment = 0;
    OtAdvanceTrailProgressMeterDependency_RealCpp(map_window, travel_progress);
}
#pragma optimize("", on)

// 00428ed0
//
// Stops active sndPlaySound playback and, when the wave-audio backend is
// enabled, stops the current MCI wave device without closing it.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" void __cdecl OtStopSfxAndWaveAudio_RealCpp()
{
    if (g_waveAudioEnabled != 0) {
        PTR_sndPlaySoundA_00428ed0(0, 0);

        if (g_waveAudioAvailable != 0) {
            OtStopWaveAudioDependency_RealCpp();
        }
    }
}
#pragma optimize("", on)

// 00430a40
//
// CRT operator-new allocation wrapper used throughout the executable. It
// forwards the requested byte count with the new-handler retry flag enabled.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int volatile size)
{
    return OtAllocateBlockDependency_RealCpp(size, 1);
}
#pragma optimize("", on)

// 00430eb0
//
// CRT exit wrapper: runs the normal termination path with quick-exit disabled
// and does not return to the caller.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" void __cdecl OtCrtExit_RealCpp(int volatile exit_code)
{
    OtCrtDoExitDependency_RealCpp(exit_code, 0, 0);
}
#pragma optimize("", on)

// 00430ed0
//
// CRT quick-exit wrapper: runs termination with the quick-exit flag enabled and
// does not return to the caller.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" void __cdecl OtCrtQuickExit_RealCpp(int volatile exit_code)
{
    OtCrtDoExitDependency_RealCpp(exit_code, 1, 0);
}
#pragma optimize("", on)

// 004337c0
//
// CRT lead-byte predicate wrapper. It checks the input character against the
// multibyte lead-byte character-type mask.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" int __cdecl OtCrtIsMbbLead_RealCpp(int volatile character)
{
    return OtCrtCheckCharacterTypeDependency_RealCpp(character, 0, 4);
}
#pragma optimize("", on)

// 00430550
//
// Import thunk for COMDLG32 GetOpenFileNameA.
extern "C" int __stdcall OtImportGetOpenFileNameA_RealCpp(void* open_file_name)
{
    return PTR_GetOpenFileNameA_00430550(open_file_name);
}

// 00430556
//
// Import thunk for COMDLG32 GetSaveFileNameA.
extern "C" int __stdcall OtImportGetSaveFileNameA_RealCpp(void* open_file_name)
{
    return PTR_GetSaveFileNameA_00430556(open_file_name);
}

// 00436a38
//
// Import thunk for KERNEL32 RtlUnwind.
extern "C" void __stdcall OtImportRtlUnwind_RealCpp(
    void* frame,
    void* target_ip,
    void* exception_record,
    void* return_value)
{
    PTR_RtlUnwind_00436a38(frame, target_ip, exception_record, return_value);
}

// 00401ed0
//
// Resizes a child dialog control without moving it or changing z-order.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" void __cdecl OtResizeControl_RealCpp(
    void* dialog,
    int control_id,
    int width,
    int height)
{
    void* control = PTR_GetDlgItem_00401ed0(dialog, control_id);
    if (control != 0) {
        PTR_SetWindowPos_00401ed0(control, 0, 0, 0, width, height, 6);
    }
}
#pragma optimize("", on)

void TrailCalendarState_00416380::OtAdvanceTrailCalendarDependency_RealCpp(short)
{
    OtRiverLayerDependencySink_RealCpp();
}

// 00416380
//
// Applies a pending trail delay to the global journey state. When the requested
// delay exceeds the current pending delay, the game accumulates it and marks the
// route-stop flag before advancing the shared calendar/event state.
extern "C" void __stdcall OtAddTrailDelayDays_RealCpp(short days)
{
    short requested_delay = days;
    register JourneyState_00416380* journey = g_journeyState;
    short current_delay = journey->delay_days;
    short* delay_days = &journey->delay_days;

    if (requested_delay > current_delay) {
        *delay_days = static_cast<short>(current_delay + requested_delay);
        g_journeyState->route_stop_flags =
            static_cast<unsigned char>(g_journeyState->route_stop_flags | 0x20);
    }

    g_trailEventRuntimeState.OtAdvanceTrailCalendarDependency_RealCpp(requested_delay);
}

// 0040d4f0
//
// Returns a pseudo-random value in [0, upper_bound). The original lazily seeds
// the CRT generator from time(0) the first time this helper is called.
#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound)
{
    if (g_randomGeneratorSeeded == 0) {
        int seed = OtTimeDependency_RealCpp(0);
        OtSeedRandomDependency_RealCpp(seed);
        g_randomGeneratorSeeded = 1;
    }

    int scaled_random = OtRandomDependency_RealCpp() * upper_bound;
    return scaled_random / 0x8000;
}
#pragma optimize("", on)
