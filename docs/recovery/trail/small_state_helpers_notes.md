// Reconstructed OTWIN32 small trail/event state helpers.
//
// Evidence:
// - tools/ghidra/otwin32/output/small_functions_le20_text.csv
// - tools/ghidra/otwin32/output/thirtyfifth_graphics_decompile.c
// - tools/ghidra/otwin32/output/seventyeighth_graphics_decompile.c
// - tools/ghidra/otwin32/output/sixtyfifth_graphics_decompile.c
// - tools/ghidra/otwin32/output/fiftieth_graphics_decompile.c
// - tools/ghidra/otwin32/output/ninetieth_graphics_decompile.c
// - tools/ghidra/otwin32/output/fiftysecond_graphics_decompile.c
// - tools/ghidra/otwin32/output/thirtyfirst_graphics_decompile.c
//
// Status:
// - Real semantic C++ reconstruction, not byte-literal stubs.
// - Function names and field names are descriptive until the original class
//   names and layouts are recovered.

namespace otwin::reconstructed::trail {

constexpr short kEventAdjustmentEntryCount = 13;
constexpr short kPartyMemberCount = 5;
constexpr short kDeadPartyMemberState = 0x0f;
constexpr short kPartyFollowupFlagCount = 5;
constexpr int kTravelSubmodeStopped = 1;
constexpr int kTravelSubmodeDialogActive = 2;
constexpr short kRouteStopDelayedFlag = 0x20;

struct TrailEventObject;

using TrailEventSetPendingFn = void (*)(TrailEventObject* event, int pending);
using AdvanceTrailCalendarFn = void (*)(short days);
using SyncTrailActionControlsFn = void (*)(void* owner_window, short enabled);
using DialogActiveSideEffectFn = void (*)();

struct TrailEventVtable {
    TrailEventSetPendingFn set_pending;
};

struct TrailEventObject {
    const TrailEventVtable* vtable;  // +0x00
    char reserved_04[4];             // +0x04
    short pending;                   // +0x08
};

#pragma pack(push, 1)
struct PartyFollowupEventObject {
    const TrailEventVtable* vtable;  // +0x00
    char reserved_04[4];             // +0x04
    short pending;                   // +0x08
    char reserved_0a[0x20];          // +0x0a
    int member_followup_flags[kPartyFollowupFlagCount]; // +0x2a
};
#pragma pack(pop)

struct PartyState {
    char reserved_000[0x116];
    short member_state[kPartyMemberCount];
};

struct JourneyState {
    char reserved_00[0x50];
    short weather_variant;        // +0x50
    char reserved_52[0x04];
    short river_route_state;      // +0x56
    char reserved_58[0x02];
    short route_stop_flags;       // +0x5a
    char reserved_5c[0x38];
    short delay_days;             // +0x94
    char reserved_96[0xa4];
    short late_season_marker;     // +0x13a
};

struct TrailAnimationState {
    char reserved_000[0xa1c];
    int travel_submode;        // +0xa1c
    int river_crossing_mode;   // +0xa20
    char reserved_a24[0x24];
    unsigned int progress;     // +0xa48
    unsigned int progress_end; // +0xa4c
};

struct RouteDescriptor {
    char reserved_000[0x124];
    unsigned short location_bitmap_resource_ids[6]; // +0x124
};

// 0042a3c0
//
// Returns nonzero while an overlay/crossing screen is active over the normal
// trail viewport. Original reads DAT_0043bc04 directly.
int OtIsTrailOverlayActive(const int* trail_overlay_active)
{
    return *trail_overlay_active;
}

// 00416470
//
// Installs the generic "unimplemented event" message pointer into the active
// trail-event message slot. Original stores pointer 0x00439c4c into
// DAT_0043b666.
void OtSetUnimplementedEventMessage(const char** active_event_message,
                                    const char* unimplemented_event_message)
{
    *active_event_message = unimplemented_event_message;
}

// 00416460
//
// Sets or clears the pending flag at +0x08 on an event object. The original
// method takes a full stack word and truncates it through the 16-bit store.
void OtSetTrailEventPendingState(TrailEventObject* event, int pending)
{
    event->pending = static_cast<short>(pending);
}

// 004165c0
//
// Sets or clears the queued party-recovery event. Clearing also drops each
// per-member recovery flag used by the later "well again" message pass.
void OtSetPartyRecoveryEventPendingState(PartyFollowupEventObject* event, int pending)
{
    event->pending = static_cast<short>(pending);
    if (pending == 0) {
        for (short index = 0; index < kPartyFollowupFlagCount; ++index) {
            event->member_followup_flags[index] = 0;
        }
    }
}

// 004168a0
//
// Same storage pattern as the recovery event, but used for grouped party-death
// follow-up messages.
void OtSetPartyDeathEventPendingState(PartyFollowupEventObject* event, int pending)
{
    event->pending = static_cast<short>(pending);
    if (pending == 0) {
        for (short index = 0; index < kPartyFollowupFlagCount; ++index) {
            event->member_followup_flags[index] = 0;
        }
    }
}

// 00427d50
//
// Selects the prompt text shown by the trade-offer dialog. Zero means the
// pending/default offer text; nonzero means the accepted-trade confirmation.
const char* OtGetTradeOfferPromptText(int trade_accepted,
                                      const char* pending_offer_text,
                                      const char* accepted_offer_text)
{
    return trade_accepted == 0 ? pending_offer_text : accepted_offer_text;
}

// 00418c70
//
// Dispatches a trail event by ID through the event object's first vtable entry.
void OtTriggerTrailEventById(short event_id, TrailEventObject* const* trail_events)
{
    TrailEventObject* event = trail_events[event_id];
    event->vtable->set_pending(event, 1);
}

// 00418c90
//
// Clears a trail event's pending flag by ID through the same event table.
void OtClearTrailEventById(short event_id, TrailEventObject* const* trail_events)
{
    TrailEventObject* event = trail_events[event_id];
    event->vtable->set_pending(event, 0);
}

// 00418cb0
//
// Queues the party-recovery follow-up and marks the affected party slot.
void OtQueuePartyRecoveryEventForMember(short member_index, PartyFollowupEventObject* recovery_event)
{
    recovery_event->vtable->set_pending(reinterpret_cast<TrailEventObject*>(recovery_event), 1);
    recovery_event->member_followup_flags[member_index] = 1;
}

// 00418ce0
//
// Queues the party-death follow-up and marks the affected party slot.
void OtQueuePartyDeathEventForMember(short member_index, PartyFollowupEventObject* death_event)
{
    death_event->vtable->set_pending(reinterpret_cast<TrailEventObject*>(death_event), 1);
    death_event->member_followup_flags[member_index] = 1;
}

// 0041a300
//
// Clears the 13-entry event adjustment list used by trail event side effects.
short* OtClearEventAdjustmentList(short* adjustments)
{
    for (short index = 0; index < kEventAdjustmentEntryCount; ++index) {
        adjustments[index] = 0;
    }

    return adjustments;
}

// 0041a410
//
// Returns whether any event adjustment slot is nonzero.
int OtHasEventAdjustmentEntries(const short* adjustments)
{
    int has_entries = 0;
    for (short index = 0; index < kEventAdjustmentEntryCount; ++index) {
        if (adjustments[index] != 0) {
            has_entries = 1;
        }
    }

    return has_entries;
}

// 00419970
//
// Counts the party slots that are not marked with the dead-state value 0x0f.
short OtCountLivingPartyMembers(const PartyState* party)
{
    short living_members = 0;
    for (short index = 0; index < kPartyMemberCount; ++index) {
        if (party->member_state[index] != kDeadPartyMemberState) {
            ++living_members;
        }
    }

    return living_members;
}

// 004195c0
//
// Maps the party's aggregate health score into the trail-HUD condition string
// bucket: 0x90, 0x91, 0x92, or 0x93.
int OtGetPartyHealthClassStringId(short party_health_score)
{
    int string_id = 0x90;
    if (party_health_score > 1000) {
        string_id = 0x91;
    }

    if (party_health_score > 2000) {
        ++string_id;
    }

    if (party_health_score > 3000) {
        ++string_id;
    }

    return string_id;
}

// 00416380
//
// Applies a trail delay. The original adds to the delay counter only when the
// new delay exceeds the current pending delay, then always advances the
// calendar/event machinery via FUN_0041ac20(days).
void OtAddTrailDelayDays(JourneyState* journey, short days, AdvanceTrailCalendarFn advance_calendar)
{
    if (journey->delay_days < days) {
        journey->delay_days = static_cast<short>(journey->delay_days + days);
        journey->route_stop_flags = static_cast<short>(journey->route_stop_flags | kRouteStopDelayedFlag);
    }

    advance_calendar(days);
}

// 0042cfc0
//
// Returns nonzero when the normal overland trail animation can advance.
int OtCanAdvanceTrailAnimation(int trail_overlay_active,
                               const JourneyState* journey,
                               const TrailAnimationState* animation)
{
    if (trail_overlay_active != 0) {
        return 0;
    }

    if (journey->route_stop_flags != 0) {
        return 0;
    }

    if (animation->river_crossing_mode == 2) {
        return 0;
    }

    if (animation->travel_submode == 1) {
        return 0;
    }

    return animation->progress < animation->progress_end ? 1 : 0;
}

// 00430fd0
//
// Stores the CRT random-generator seed/state used by OtRandomBelow. This is
// now byte-matched as real C++ in `matched/semantic_small_functions.cpp`.
void OtSeedRandomGenerator(unsigned int* random_seed_state, unsigned int seed)
{
    *random_seed_state = seed;
}

// 0042d000
//
// Clears the trail action submode and synchronizes the action controls.
int OtResetTrailActionState(TrailAnimationState* animation,
                            void* owner_window,
                            SyncTrailActionControlsFn sync_controls)
{
    animation->travel_submode = 0;
    sync_controls(owner_window, 1);
    return 0;
}

// 0042d460
//
// Marks the trail dialog active unless the action state is explicitly stopped.
void OtMarkTrailDialogActive(TrailAnimationState* animation,
                             int side_effect_enabled,
                             DialogActiveSideEffectFn side_effect)
{
    if (animation->travel_submode != kTravelSubmodeStopped) {
        animation->travel_submode = kTravelSubmodeDialogActive;
    }

    if (side_effect_enabled != 0) {
        side_effect();
    }
}

// 00424e30
//
// Selects one of six route/location illustration resource IDs from the active
// route descriptor. Variant order is base, weather, alternate route/winter,
// alternate+weather, late-season/snow, late-season+weather.
unsigned short OtSelectRouteLocationBitmapResourceId(const RouteDescriptor* route,
                                                     const JourneyState* journey)
{
    int variant_index = 0;
    if (journey->river_route_state == 0) {
        if (journey->late_season_marker > 7 && journey->late_season_marker < 11) {
            variant_index = 4;
        }
    } else {
        variant_index = 2;
    }

    if (journey->weather_variant > 0) {
        ++variant_index;
    }

    return route->location_bitmap_resource_ids[variant_index];
}

}  // namespace otwin::reconstructed::trail
