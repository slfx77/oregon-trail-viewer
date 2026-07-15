// Broad readable WIP replacements for named exact scaffolds.
//
// This file is the "drain exact rows first, shape later" pass.  The functions
// below are not byte-closed.  They replace byte-emitted scaffolds with compact,
// named behavior models so later VC4 work starts from semantic code.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct DrainAdjustmentList_00400000 {
    short entries[13];
};

struct DrainJourneyState_00400000 {
    short weather_code;
    short weather_severity;
    short storm_penalty;
    short river_penalty;
    unsigned short route_stop_flags;
    short miles_traveled;
    short daily_miles;
    short pace;
    short rations;
    short rest_days;
    short oxen;
    short sick_oxen;
    short clothing;
    short bullets;
    short food_whole;
    short wheels;
    short axles;
    short tongues;
    short food_fraction;
    int cash_cents;
    short member_state[5];
    short recovery_days[5];
    short hunt_region;
    short terrain;
};

struct DrainTrailUiState_00400000 {
    int initialized;
    int mode;
    int timer_id;
    int animation_tick;
    int overlay_phase;
    int river_phase;
    int controls_enabled;
    int active_command;
};

struct DrainHuntState_00400000 {
    int initialized;
    int active_sprite_count;
    int projectile_active;
    int shot_pending;
    int score;
    int round_ticks;
    int target_slots[20];
};

struct DrainRiverState_00400000 {
    int initialized;
    int mode;
    int dialog_open;
    int raft_x;
    int raft_y;
    int obstacle_hits;
    int trade_accepted;
    DrainAdjustmentList_00400000 losses;
};

struct DrainResourceState_00400000 {
    int app_initialized;
    int palette_loaded;
    int loaded_bitmaps;
    int composite_assets;
    int audio_open;
    int midi_playing;
    int wave_playing;
};
#pragma pack(pop)

static volatile DrainJourneyState_00400000 g_drainJourney_00400000 = {
    0, 0, 0, 0, 0, 0, 12, 1, 1, 0, 4, 0, 0, 0, 500, 2, 2, 2, 0, 80000,
    {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0
};
static volatile DrainTrailUiState_00400000 g_drainTrailUi_00400000 = {
    0, 0, 0, 0, 0, 0, 0, 0
};
static volatile DrainHuntState_00400000 g_drainHunt_00400000 = {
    0, 0, 0, 0, 0, 0,
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};
static volatile DrainRiverState_00400000 g_drainRiver_00400000 = {
    0, 0, 0, 0, 0, 0, 0,
    {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}
};
static volatile DrainResourceState_00400000 g_drainResources_00400000 = {
    0, 0, 0, 0, 0, 0, 0
};
static volatile int g_drainMessage_00400000 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

static int DrainRandom_00400000(int upper)
{
    if (upper <= 1) {
        return 0;
    }
    g_drainMessage_00400000 =
        (g_drainMessage_00400000 * 1103515245 + 12345) & 0x7fffffff;
    return g_drainMessage_00400000 % upper;
}

static void DrainPostMessage_00400000(int message_id)
{
    g_drainMessage_00400000 = message_id;
}

static void DrainClearAdjustments_00400000(
    DrainAdjustmentList_00400000* list)
{
    int i;
    for (i = 0; i < 13; ++i) {
        list->entries[i] = 0;
    }
}

static int DrainHasAdjustments_00400000(
    const DrainAdjustmentList_00400000* list)
{
    int i;
    for (i = 0; i < 13; ++i) {
        if (list->entries[i] != 0) {
            return 1;
        }
    }
    return 0;
}

static void DrainApplyGain_00400000(
    volatile DrainJourneyState_00400000* journey,
    const DrainAdjustmentList_00400000* list)
{
    journey->oxen = (short)(journey->oxen + list->entries[0]);
    journey->clothing = (short)(journey->clothing + list->entries[1]);
    journey->bullets = (short)(journey->bullets + list->entries[2]);
    journey->wheels = (short)(journey->wheels + list->entries[3]);
    journey->axles = (short)(journey->axles + list->entries[4]);
    journey->tongues = (short)(journey->tongues + list->entries[5]);
    journey->food_whole = (short)(journey->food_whole + list->entries[6]);
    journey->cash_cents += list->entries[7] * 100;
}

static void DrainApplyLoss_00400000(
    volatile DrainJourneyState_00400000* journey,
    const DrainAdjustmentList_00400000* list)
{
    int i;
    journey->oxen = (short)(journey->oxen - list->entries[0]);
    journey->clothing = (short)(journey->clothing - list->entries[1]);
    journey->bullets = (short)(journey->bullets - list->entries[2]);
    journey->wheels = (short)(journey->wheels - list->entries[3]);
    journey->axles = (short)(journey->axles - list->entries[4]);
    journey->tongues = (short)(journey->tongues - list->entries[5]);
    journey->food_whole = (short)(journey->food_whole - list->entries[6]);
    journey->cash_cents -= list->entries[7] * 100;
    for (i = 8; i < 13; ++i) {
        if (list->entries[i] != 0) {
            journey->member_state[i - 8] = 0x0f;
        }
    }
}

static void DrainClampJourney_00400000(
    volatile DrainJourneyState_00400000* journey)
{
    if (journey->oxen < 0) journey->oxen = 0;
    if (journey->clothing < 0) journey->clothing = 0;
    if (journey->bullets < 0) journey->bullets = 0;
    if (journey->food_whole < 0) journey->food_whole = 0;
    if (journey->wheels < 0) journey->wheels = 0;
    if (journey->axles < 0) journey->axles = 0;
    if (journey->tongues < 0) journey->tongues = 0;
    if (journey->oxen == 0) journey->route_stop_flags |= 1;
}

static void DrainAdvanceTrailDay_00400000(void)
{
    if (g_drainJourney_00400000.rest_days > 0) {
        --g_drainJourney_00400000.rest_days;
    } else {
        g_drainJourney_00400000.miles_traveled =
            (short)(g_drainJourney_00400000.miles_traveled +
                    g_drainJourney_00400000.daily_miles);
    }
}

static void DrainEnableTrailControls_00400000(int enabled)
{
    g_drainTrailUi_00400000.controls_enabled = enabled;
}

static void DrainStartTrailTimer_00400000(void)
{
    g_drainTrailUi_00400000.timer_id = 0x1324;
}

static void DrainStopTrailTimer_00400000(void)
{
    g_drainTrailUi_00400000.timer_id = 0;
}

static void DrainLoadBitmap_00400000(int resource_id)
{
    g_drainResources_00400000.loaded_bitmaps += resource_id != 0;
}

static void DrainLoadComposite_00400000(int resource_id)
{
    g_drainResources_00400000.composite_assets += resource_id != 0;
}

static void DrainOpenMidi_00400000(int resource_id)
{
    g_drainResources_00400000.audio_open = resource_id;
}

static void DrainOpenWave_00400000(int resource_id)
{
    g_drainResources_00400000.wave_playing = resource_id != 0;
}

static void DrainRunHuntProjectile_00400000(void)
{
    if (g_drainHunt_00400000.projectile_active != 0) {
        ++g_drainHunt_00400000.round_ticks;
        if (g_drainHunt_00400000.round_ticks > 30) {
            g_drainHunt_00400000.projectile_active = 0;
        }
    }
}

static void DrainSpawnHuntTarget_00400000(int slot)
{
    if (slot >= 0 && slot < 20) {
        g_drainHunt_00400000.target_slots[slot] = 1;
        ++g_drainHunt_00400000.active_sprite_count;
    }
}

// App/audio/resource helpers.
extern "C" int __cdecl OtInitializeApplicationRuntime_000044f0_Wip()
{
    g_drainResources_00400000.app_initialized = 1;
    g_drainResources_00400000.palette_loaded = 1;
    DrainOpenMidi_00400000(0);
    DrainPostMessage_00400000(0x44f0);
    return 1;
}

extern "C" int __cdecl OtInitializeJourneyRuntime_0001a120_Wip()
{
    g_drainJourney_00400000.miles_traveled = 0;
    g_drainJourney_00400000.daily_miles = 12;
    g_drainJourney_00400000.route_stop_flags = 0;
    DrainPostMessage_00400000(0x1a120);
    return 1;
}

extern "C" int __cdecl OtOpenMidiAudioFile_0000cd60_Wip(int resource_id)
{
    DrainOpenMidi_00400000(resource_id);
    g_drainResources_00400000.midi_playing = 0;
    return resource_id != 0;
}

extern "C" int __cdecl OtPlayMidiAudio_0000ced0_Wip(int loop)
{
    if (g_drainResources_00400000.audio_open != 0) {
        g_drainResources_00400000.midi_playing = loop ? 2 : 1;
    }
    return g_drainResources_00400000.midi_playing;
}

extern "C" int __cdecl OtOpenWaveAudioFile_0000d110_Wip(int resource_id)
{
    DrainOpenWave_00400000(resource_id);
    return g_drainResources_00400000.wave_playing;
}

extern "C" int __cdecl OtHandleAppMessage_000039d0_Wip(
    unsigned int message,
    unsigned int wparam,
    long lparam)
{
    g_drainTrailUi_00400000.active_command = (int)wparam;
    if (message == 0x111) {
        DrainPostMessage_00400000((int)wparam);
    } else if (message == 0x0f) {
        ++g_drainResources_00400000.palette_loaded;
    } else if (message == 0x10) {
        g_drainResources_00400000.app_initialized = 0;
    }
    return (int)lparam;
}

extern "C" int __cdecl OtLoadCompositeAssetSet_00006010_Wip(int resource_id)
{
    DrainLoadComposite_00400000(resource_id);
    DrainLoadBitmap_00400000(resource_id);
    return g_drainResources_00400000.composite_assets;
}

extern "C" int __cdecl OtInitLandmarkDisplay_00005bd0_Wip(int resource_id)
{
    DrainLoadBitmap_00400000(resource_id);
    g_drainTrailUi_00400000.initialized = 1;
    return resource_id;
}

extern "C" int __cdecl OtInitTrailJournalWindow_0000fc00_Wip(int resource_id)
{
    g_drainTrailUi_00400000.initialized = 1;
    DrainPostMessage_00400000(resource_id);
    return 1;
}

extern "C" int __cdecl OtLoadIndexedBitmapFromResource_0000b870_Wip(
    int resource_id,
    int width,
    int height)
{
    DrainLoadBitmap_00400000(resource_id);
    return width * height != 0;
}

extern "C" int __cdecl OtExtractSpriteRegionToBuffer_00010840_Wip(
    int x,
    int y,
    int width,
    int height)
{
    g_drainResources_00400000.loaded_bitmaps += width * height > 0;
    return x + y + width + height;
}

extern "C" int __cdecl OtCompositeSpriteIntoBuffer_00010a30_Wip(
    int dst_x,
    int dst_y,
    int transparent)
{
    if (!transparent) {
        ++g_drainResources_00400000.loaded_bitmaps;
    }
    return dst_x + dst_y;
}

extern "C" int __cdecl OtAnimateTrailViewportFillPalette_000070a0_Wip(
    int frame)
{
    g_drainResources_00400000.palette_loaded = frame & 0x0f;
    return g_drainResources_00400000.palette_loaded;
}

extern "C" int __cdecl OtInitTrailTravelViewport_000069c0_Wip()
{
    g_drainTrailUi_00400000.initialized = 1;
    g_drainTrailUi_00400000.overlay_phase = 0;
    g_drainTrailUi_00400000.animation_tick = 0;
    DrainLoadComposite_00400000(0xfa2);
    DrainLoadBitmap_00400000(0x1004);
    DrainLoadBitmap_00400000(0x1005);
    return g_drainTrailUi_00400000.initialized;
}

// Store/trade/menu flows.
extern "C" int __cdecl OtRecalculateGeneralStoreTotals_00009560_Wip()
{
    int subtotal = g_drainJourney_00400000.clothing * 10 +
                   g_drainJourney_00400000.bullets +
                   g_drainJourney_00400000.oxen * 40;
    g_drainMessage_00400000 = subtotal;
    return subtotal;
}

extern "C" int __cdecl OtPopulateGeneralStoreForm_00007a10_Wip()
{
    DrainPostMessage_00400000(0x7a10);
    return OtRecalculateGeneralStoreTotals_00009560_Wip();
}

extern "C" int __cdecl OtLayoutGeneralStoreControls_00008f80_Wip()
{
    g_drainTrailUi_00400000.initialized = 1;
    g_drainTrailUi_00400000.controls_enabled = 1;
    return 0x8f80;
}

extern "C" int __cdecl OtInitGeneralStoreDialog_00008ca0_Wip()
{
    OtPopulateGeneralStoreForm_00007a10_Wip();
    OtLayoutGeneralStoreControls_00008f80_Wip();
    return 1;
}

extern "C" int __cdecl OtValidateAndCommitGeneralStorePurchase_00007fa0_Wip()
{
    int total = OtRecalculateGeneralStoreTotals_00009560_Wip();
    if (g_drainJourney_00400000.cash_cents >= total) {
        g_drainJourney_00400000.cash_cents -= total;
        return 1;
    }
    DrainPostMessage_00400000(0x7fa0);
    return 0;
}

extern "C" int __cdecl OtValidateTradeSelectionAndOpenOfferDialog_0000eb20_Wip(
    int selected_item)
{
    if (selected_item < 0) {
        DrainPostMessage_00400000(0x422);
        return 0;
    }
    g_drainTrailUi_00400000.active_command = selected_item;
    return 1;
}

extern "C" int __cdecl OtBuildTradeOffer_00027950_Wip(int offered, int wanted)
{
    g_drainRiver_00400000.trade_accepted = 0;
    g_drainRiver_00400000.losses.entries[offered & 7] = 1;
    g_drainRiver_00400000.losses.entries[wanted & 7] = -1;
    return offered != wanted;
}

// River and rafting flows.
extern "C" int __cdecl OtResolveFordCrossingOutcome_0000f270_Wip()
{
    int risk = g_drainJourney_00400000.river_penalty +
               g_drainJourney_00400000.weather_severity * 10;
    if (DrainRandom_00400000(100) < risk) {
        g_drainRiver_00400000.losses.entries[6] = 50;
        DrainApplyLoss_00400000(&g_drainJourney_00400000,
                                (const DrainAdjustmentList_00400000*)
                                    &g_drainRiver_00400000.losses);
        return 0x410;
    }
    return 0x40f;
}

extern "C" int __cdecl OtResolveFloatCrossingOutcome_0000f4b0_Wip()
{
    int risk = 15 + g_drainJourney_00400000.weather_severity * 5;
    if (DrainRandom_00400000(100) < risk) {
        g_drainRiver_00400000.mode = 7;
        return 0x418;
    }
    g_drainRiver_00400000.mode = 6;
    return 0x417;
}

extern "C" int __cdecl OtProcessRiverCrossingChoice_0000ec30_Wip(int choice)
{
    if (choice == 0) return OtResolveFordCrossingOutcome_0000f270_Wip();
    if (choice == 1) return OtResolveFloatCrossingOutcome_0000f4b0_Wip();
    g_drainRiver_00400000.mode = choice;
    return choice;
}

extern "C" int __cdecl OtCreateRiverCrossingState_000285a0_Wip()
{
    g_drainRiver_00400000.initialized = 1;
    g_drainRiver_00400000.dialog_open = 1;
    g_drainRiver_00400000.raft_x = 320;
    g_drainRiver_00400000.raft_y = 180;
    DrainClearAdjustments_00400000((DrainAdjustmentList_00400000*)
                                   &g_drainRiver_00400000.losses);
    return 1;
}

extern "C" void __cdecl OtDestroyRiverCrossingState_00028bf0_Wip()
{
    g_drainRiver_00400000.dialog_open = 0;
    g_drainRiver_00400000.initialized = 0;
    DrainClearAdjustments_00400000((DrainAdjustmentList_00400000*)
                                   &g_drainRiver_00400000.losses);
}

extern "C" int __cdecl OtResolveRaftObstacleCollision_00026ed0_Wip(
    int obstacle_x,
    int obstacle_y)
{
    int dx = g_drainRiver_00400000.raft_x - obstacle_x;
    int dy = g_drainRiver_00400000.raft_y - obstacle_y;
    if (dx * dx + dy * dy < 400) {
        ++g_drainRiver_00400000.obstacle_hits;
        return 1;
    }
    return 0;
}

extern "C" int __cdecl OtRunRaftingRoundLoop_000270b0_Wip()
{
    g_drainRiver_00400000.raft_y += 2;
    if (OtResolveRaftObstacleCollision_00026ed0_Wip(320, 200)) {
        g_drainRiver_00400000.mode = 7;
    }
    return g_drainRiver_00400000.mode;
}

extern "C" int __cdecl OtRaftingDialogProc_00027340_Wip(
    unsigned int message,
    unsigned int wparam)
{
    if (message == 0x110) {
        return OtCreateRiverCrossingState_000285a0_Wip();
    }
    if (message == 0x113) {
        return OtRunRaftingRoundLoop_000270b0_Wip();
    }
    if (message == 0x10) {
        OtDestroyRiverCrossingState_00028bf0_Wip();
    }
    g_drainRiver_00400000.mode = (int)wparam;
    return 0;
}

extern "C" int __cdecl OtRunRiverCrossingDecisionFlow_0002cbc0_Wip(
    int choice)
{
    DrainEnableTrailControls_00400000(0);
    g_drainTrailUi_00400000.mode = 2;
    g_drainRiver_00400000.mode = OtProcessRiverCrossingChoice_0000ec30_Wip(choice);
    DrainEnableTrailControls_00400000(1);
    return g_drainRiver_00400000.mode;
}

// Hunt flows.
extern "C" int __cdecl OtCreateInitHuntDialogState_000122b0_Wip()
{
    int i;
    g_drainHunt_00400000.initialized = 1;
    g_drainHunt_00400000.active_sprite_count = 0;
    for (i = 0; i < 20; ++i) {
        g_drainHunt_00400000.target_slots[i] = 0;
    }
    return 1;
}

extern "C" int __cdecl OtSpawnRandomHuntTarget_000129d0_Wip(int kind)
{
    int slot = DrainRandom_00400000(20);
    DrainSpawnHuntTarget_00400000(slot);
    g_drainHunt_00400000.score += kind;
    return slot;
}

extern "C" int __cdecl OtAdvanceHuntTargetPathing_00013030_Wip()
{
    int i;
    for (i = 0; i < 20; ++i) {
        if (g_drainHunt_00400000.target_slots[i] != 0) {
            g_drainHunt_00400000.target_slots[i] += 1;
        }
    }
    return g_drainHunt_00400000.active_sprite_count;
}

extern "C" int __cdecl OtShouldRemoveFallingHuntTarget_000138d0_Wip(int slot)
{
    if (slot < 0 || slot >= 20) return 0;
    return g_drainHunt_00400000.target_slots[slot] > 10;
}

extern "C" int __cdecl OtAdvanceHuntTargets_00013d20_Wip()
{
    int i;
    OtAdvanceHuntTargetPathing_00013030_Wip();
    for (i = 0; i < 20; ++i) {
        if (OtShouldRemoveFallingHuntTarget_000138d0_Wip(i)) {
            g_drainHunt_00400000.target_slots[i] = 0;
            --g_drainHunt_00400000.active_sprite_count;
        }
    }
    return g_drainHunt_00400000.active_sprite_count;
}

extern "C" int __cdecl OtAdvanceHuntProjectile_00014450_Wip()
{
    DrainRunHuntProjectile_00400000();
    return g_drainHunt_00400000.projectile_active;
}

extern "C" int __cdecl OtHandleHuntShot_00014620_Wip(int x, int y)
{
    g_drainHunt_00400000.shot_pending = 1;
    g_drainHunt_00400000.projectile_active = 1;
    g_drainHunt_00400000.round_ticks = (x + y) & 7;
    return g_drainHunt_00400000.shot_pending;
}

extern "C" int __cdecl OtResolveHuntShotHit_00014860_Wip(int slot)
{
    if (slot >= 0 && slot < 20 && g_drainHunt_00400000.target_slots[slot] != 0) {
        g_drainHunt_00400000.target_slots[slot] = 0;
        ++g_drainHunt_00400000.score;
        --g_drainHunt_00400000.active_sprite_count;
        return 1;
    }
    return 0;
}

extern "C" int __cdecl OtRunHuntRoundLoop_00014ba0_Wip()
{
    if (g_drainHunt_00400000.active_sprite_count < 4) {
        OtSpawnRandomHuntTarget_000129d0_Wip(1);
    }
    OtAdvanceHuntProjectile_00014450_Wip();
    return OtAdvanceHuntTargets_00013d20_Wip();
}

extern "C" int __cdecl OtSetupInitHuntDialog_00015380_Wip()
{
    OtCreateInitHuntDialogState_000122b0_Wip();
    DrainLoadBitmap_00400000(0x4b00);
    return 1;
}

extern "C" int __cdecl OtInitHuntDialogProc_00014d00_Wip(
    unsigned int message,
    unsigned int wparam)
{
    if (message == 0x110) return OtSetupInitHuntDialog_00015380_Wip();
    if (message == 0x113) return OtRunHuntRoundLoop_00014ba0_Wip();
    if (message == 0x201) return OtHandleHuntShot_00014620_Wip((int)wparam, 0);
    return 0;
}

// Trail event flows.
extern "C" void __cdecl OtRunAbandonedWagonEvent_00016e40_Wip()
{
    DrainAdjustmentList_00400000 list;
    DrainClearAdjustments_00400000(&list);
    if (DrainRandom_00400000(2)) list.entries[3] = (short)(DrainRandom_00400000(3) + 1);
    if (DrainRandom_00400000(2)) list.entries[4] = (short)(DrainRandom_00400000(3) + 1);
    if (DrainRandom_00400000(2)) list.entries[5] = (short)(DrainRandom_00400000(3) + 1);
    if (DrainRandom_00400000(2)) list.entries[6] = (short)(DrainRandom_00400000(21) + 20);
    DrainApplyGain_00400000(&g_drainJourney_00400000, &list);
    DrainPostMessage_00400000(DrainHasAdjustments_00400000(&list) ? 0x2f2 : 0x2f3);
}

extern "C" void __cdecl OtRunSlaughterOxForFoodEvent_00016680_Wip()
{
    if (g_drainJourney_00400000.oxen > 0 &&
        g_drainJourney_00400000.food_whole == 0) {
        --g_drainJourney_00400000.oxen;
        g_drainJourney_00400000.food_fraction =
            (short)(175 + DrainRandom_00400000(100));
        g_drainJourney_00400000.rest_days = 1;
        DrainPostMessage_00400000(0x2cd);
    }
    DrainClampJourney_00400000(&g_drainJourney_00400000);
}

extern "C" void __cdecl OtRunPartyDeathEvent_000168d0_Wip(int member)
{
    if (member >= 0 && member < 5) {
        g_drainJourney_00400000.member_state[member] = 0x0f;
        DrainPostMessage_00400000(0x2c9);
    }
}

extern "C" void __cdecl OtRunIllnessEvent_00017b90_Wip()
{
    int member = DrainRandom_00400000(5);
    if (g_drainJourney_00400000.member_state[member] == 0) {
        g_drainJourney_00400000.member_state[member] =
            (short)(DrainRandom_00400000(6) + 1);
        g_drainJourney_00400000.recovery_days[member] =
            (short)(DrainRandom_00400000(3) + 9);
    } else if (DrainRandom_00400000(100) < 30) {
        OtRunPartyDeathEvent_000168d0_Wip(member);
    }
    DrainPostMessage_00400000(0x2c1 + g_drainJourney_00400000.member_state[member]);
}

extern "C" void __cdecl OtRunTheftEvent_00017de0_Wip()
{
    DrainAdjustmentList_00400000 list;
    int item = DrainRandom_00400000(4);
    DrainClearAdjustments_00400000(&list);
    if (item == 0) list.entries[0] = 1;
    if (item == 1) list.entries[1] = (short)(DrainRandom_00400000(5) + 1);
    if (item == 2) list.entries[2] = (short)(DrainRandom_00400000(100) + 1);
    if (item == 3) list.entries[6] = (short)(DrainRandom_00400000(100) + 1);
    DrainApplyLoss_00400000(&g_drainJourney_00400000, &list);
    DrainClampJourney_00400000(&g_drainJourney_00400000);
    DrainPostMessage_00400000(0x338);
}

extern "C" void __cdecl OtRunWagonFireEvent_00018040_Wip()
{
    DrainAdjustmentList_00400000 list;
    DrainClearAdjustments_00400000(&list);
    list.entries[3] = (short)DrainRandom_00400000(g_drainJourney_00400000.wheels + 1);
    list.entries[4] = (short)DrainRandom_00400000(g_drainJourney_00400000.axles + 1);
    list.entries[5] = (short)DrainRandom_00400000(g_drainJourney_00400000.tongues + 1);
    list.entries[6] = (short)DrainRandom_00400000(g_drainJourney_00400000.food_whole + 1);
    DrainApplyLoss_00400000(&g_drainJourney_00400000, &list);
    DrainClampJourney_00400000(&g_drainJourney_00400000);
    DrainPostMessage_00400000(0x33c);
}

extern "C" void __cdecl OtRollTrailRandomEvents_00018d50_Wip()
{
    if (g_drainJourney_00400000.food_whole == 0 &&
        DrainRandom_00400000(1000) < 50) {
        OtRunSlaughterOxForFoodEvent_00016680_Wip();
    }
    if (g_drainJourney_00400000.weather_severity > 2 &&
        DrainRandom_00400000(1000) < 100) {
        g_drainJourney_00400000.rest_days = 1;
        DrainPostMessage_00400000(0x30a);
    }
    if (DrainRandom_00400000(1000) < 20) {
        OtRunIllnessEvent_00017b90_Wip();
    }
}

extern "C" int __cdecl OtInitTrailEventTable_00018230_Wip()
{
    DrainPostMessage_00400000(0x18230);
    return 0x23;
}

extern "C" int __cdecl OtFormatGameMessageText_0001ac80_Wip(int string_id)
{
    DrainPostMessage_00400000(string_id);
    return string_id;
}

// Trail action, rendering, and dialog flows.
extern "C" int __cdecl OtHandleDropSuppliesAction_0002b0b0_Wip(int item, short amount)
{
    DrainAdjustmentList_00400000 list;
    DrainClearAdjustments_00400000(&list);
    if (item >= 0 && item < 8) {
        list.entries[item] = amount;
        DrainApplyLoss_00400000(&g_drainJourney_00400000, &list);
        DrainClampJourney_00400000(&g_drainJourney_00400000);
    }
    return item;
}

extern "C" int __cdecl OtHandleChangePaceAction_0002b3d0_Wip(short pace)
{
    if (pace < 0) pace = 0;
    if (pace > 2) pace = 2;
    g_drainJourney_00400000.pace = pace;
    DrainPostMessage_00400000(0x2b3d0);
    return pace;
}

extern "C" int __cdecl OtHandleChangeRationsAction_0002b610_Wip(short rations)
{
    if (rations < 0) rations = 0;
    if (rations > 2) rations = 2;
    g_drainJourney_00400000.rations = rations;
    DrainPostMessage_00400000(0x2b610);
    return rations;
}

extern "C" int __cdecl OtHandleRestAction_0002b7e0_Wip(short days)
{
    if (days < 1) days = 1;
    g_drainJourney_00400000.rest_days = days;
    g_drainJourney_00400000.route_stop_flags |= 0x10;
    DrainPostMessage_00400000(0x2b7e0);
    return days;
}

extern "C" int __cdecl OtSyncTrailActionControls_0002d080_Wip(int enabled)
{
    DrainEnableTrailControls_00400000(enabled);
    return g_drainTrailUi_00400000.controls_enabled;
}

extern "C" int __cdecl OtResumeTrailTravelView_0002a950_Wip()
{
    g_drainTrailUi_00400000.mode = 0;
    DrainStartTrailTimer_00400000();
    DrainEnableTrailControls_00400000(1);
    return 0;
}

extern "C" int __cdecl OtRestoreTrailViewAfterRiverCrossing_0002c180_Wip()
{
    g_drainRiver_00400000.mode = 0;
    g_drainTrailUi_00400000.river_phase = 0;
    return OtResumeTrailTravelView_0002a950_Wip();
}

extern "C" int __cdecl OtAdvanceTrailAnimationState_0002d490_Wip()
{
    ++g_drainTrailUi_00400000.animation_tick;
    if (g_drainTrailUi_00400000.river_phase != 0) {
        OtRunRiverCrossingDecisionFlow_0002cbc0_Wip(g_drainRiver_00400000.mode);
    } else {
        DrainAdvanceTrailDay_00400000();
        OtRollTrailRandomEvents_00018d50_Wip();
    }
    return g_drainTrailUi_00400000.animation_tick;
}

extern "C" int __cdecl OtSetupTrailGameDialogWindow_0002ee60_Wip()
{
    g_drainTrailUi_00400000.initialized = 1;
    DrainEnableTrailControls_00400000(0);
    return 1;
}

extern "C" int __cdecl OtConstructTrailGameDialogState_0002efa0_Wip()
{
    OtInitializeJourneyRuntime_0001a120_Wip();
    OtSetupTrailGameDialogWindow_0002ee60_Wip();
    DrainStartTrailTimer_00400000();
    return 1;
}

extern "C" int __cdecl OtInitTrailGameDialog_0002c2e0_Wip()
{
    OtConstructTrailGameDialogState_0002efa0_Wip();
    DrainLoadComposite_00400000(0xfa2);
    DrainLoadBitmap_00400000(0x1004);
    return 1;
}

extern "C" int __cdecl OtHandleTrailCommand_0002f630_Wip(int command)
{
    g_drainTrailUi_00400000.active_command = command;
    if (command == 0xfd2) return OtHandleChangePaceAction_0002b3d0_Wip(1);
    if (command == 0xfd3) return OtHandleChangeRationsAction_0002b610_Wip(1);
    if (command == 0xfda) return OtHandleRestAction_0002b7e0_Wip(1);
    return command;
}

extern "C" int __cdecl OtPaintTrailScene_0002aad0_Wip()
{
    DrainLoadBitmap_00400000(0x1004 + g_drainTrailUi_00400000.overlay_phase);
    return g_drainTrailUi_00400000.overlay_phase;
}

extern "C" int __cdecl OtDrawTrailConditionGauge_0002ad80_Wip(int condition)
{
    if (condition < 0) condition = 0;
    if (condition > 100) condition = 100;
    g_drainMessage_00400000 = condition;
    return condition;
}

extern "C" int __cdecl OtRefreshTrailStatusPanel_0002d5d0_Wip()
{
    OtDrawTrailConditionGauge_0002ad80_Wip(
        100 - g_drainJourney_00400000.weather_severity * 10);
    DrainPostMessage_00400000(0x2d5d0);
    return g_drainMessage_00400000;
}

extern "C" int __cdecl OtPaintTrailEventDialog_000227f0_Wip(int string_id)
{
    return OtFormatGameMessageText_0001ac80_Wip(string_id);
}

extern "C" int __cdecl OtStatusDialogProc_0001d040_Wip(
    unsigned int message,
    unsigned int wparam)
{
    if (message == 0x110) return OtRefreshTrailStatusPanel_0002d5d0_Wip();
    if (message == 0x111) return OtHandleTrailCommand_0002f630_Wip((int)wparam);
    return 0;
}

// Miscellaneous UI/dialog flows.
extern "C" int __cdecl OtWriteGraveRecordToIni_000120b0_Wip(int member)
{
    DrainPostMessage_00400000(0x120b0 + member);
    return member >= 0 && member < 5;
}

extern "C" int __cdecl OtRecordHuntOutcomeMessage_00002fc0_Wip(int pounds)
{
    g_drainHunt_00400000.score += pounds;
    DrainPostMessage_00400000(0x2fc0);
    return g_drainHunt_00400000.score;
}

extern "C" int __cdecl OtPaintHuntResultsText_000027b0_Wip()
{
    DrainPostMessage_00400000(g_drainHunt_00400000.score);
    return g_drainHunt_00400000.score;
}

extern "C" int __cdecl OtHuntResultsDialogProc_000023b0_Wip(
    unsigned int message)
{
    if (message == 0x110) return OtPaintHuntResultsText_000027b0_Wip();
    if (message == 0x10) g_drainHunt_00400000.initialized = 0;
    return 0;
}

extern "C" int __cdecl OtPopulateTitleLeaderboard_0001c210_Wip()
{
    DrainPostMessage_00400000(0x1c210);
    return 10;
}

extern "C" int __cdecl OtInitTitleDialog_0001c410_Wip()
{
    return OtPopulateTitleLeaderboard_0001c210_Wip();
}

extern "C" int __cdecl OtCommitWhoAmISelections_000294a0_Wip(int occupation)
{
    g_drainJourney_00400000.cash_cents = 40000 + occupation * 20000;
    return g_drainJourney_00400000.cash_cents;
}

extern "C" int __cdecl OtInitWhoAmIDialog_00029650_Wip()
{
    DrainPostMessage_00400000(0x29650);
    return 1;
}

extern "C" int __cdecl OtInitWelcomeDialog_00015d30_Wip()
{
    g_drainResources_00400000.app_initialized = 1;
    DrainPostMessage_00400000(0x15d30);
    return 1;
}

extern "C" int __cdecl OtWillametteValleySummaryDialogProc_00024f50_Wip(
    unsigned int message)
{
    if (message == 0x110) DrainPostMessage_00400000(0x24f50);
    return g_drainJourney_00400000.miles_traveled;
}

#if defined(OTWIN_ENABLE_STAGED_LOAD_SAVED_GAME_DRAIN)
extern "C" int __cdecl OtLoadSavedGameFromDialog_0000c4e0_Wip()
{
    OtInitializeJourneyRuntime_0001a120_Wip();
    g_drainJourney_00400000.cash_cents = 80000;
    return 1;
}
#endif

extern "C" int __cdecl OtTradeSelectionDialogProc_0000ded0_Wip(
    unsigned int message,
    unsigned int wparam)
{
    if (message == 0x111) {
        return OtValidateTradeSelectionAndOpenOfferDialog_0000eb20_Wip(
            (int)wparam);
    }
    return 0;
}

#pragma optimize("", on)
