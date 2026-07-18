// River-crossing scene state and sprite-layer rendering.
//
// Split out of semantic_30pct_functions.cpp during the per-subsystem
// repartition pass. Functions here drive the river-crossing scene: they
// composite layered sprites, advance the river overlay, and resolve the
// player's crossing choice.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_activeTextGlobalHandle = 0;
extern "C" int (__stdcall *PTR_ReleaseGlobalHandle_0040f840)(void* handle) = 0;
extern "C" int (__stdcall *PTR_FreeGlobalHandle_0040f840)(void* handle) = 0;

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" void __cdecl OtCloseWaveAudioDevice_RealCpp();

extern "C" void __cdecl OtRenderRiverCrossingBackdropDependency_RealCpp(void* owner);
extern "C" void __cdecl OtRenderRiverCrossingRemainingLayersDependency_RealCpp(
    void* dc,
    void* owner);
extern "C" void __cdecl OtExtractSpriteRegionToBufferDependency_RealCpp(
    void* source,
    void* buffer);
extern "C" void __cdecl OtCompositeSpriteIntoBufferDependency_RealCpp(
    void* sprite,
    void* buffer,
    void* source);
extern "C" void __cdecl OtBlitSpriteBufferDependency_RealCpp(
    void* dc,
    void* source,
    void* buffer);

extern "C" short __cdecl OtChooseFordRiverResultDependency_RealCpp();
extern "C" short __cdecl OtChooseCaulkRiverResultDependency_RealCpp();
extern "C" short __cdecl OtChooseFerryRiverResultDependency_RealCpp();

extern "C" void* g_applicationModule_00405a40_20260603;
extern "C" int g_cdMediaMode_00439108;
extern "C" short g_riverCrossingChoice = 0;
extern "C" short g_riverCrossingDialogResult = 0;
extern "C" int g_riverResultPromptStringId;
extern "C" const char* g_trailEventPrimaryText;
extern "C" const char* g_trailEventSecondaryText;
extern "C" const char g_trailEventFollowupText[];
extern "C" const char g_trailEventPromptText[];

extern "C" int (__stdcall *PTR_sndPlaySoundA_00428e10)(
    const char* sound,
    unsigned int flags) = 0;
extern "C" void* (__stdcall *PTR_FindResourceA_0040b690)(
    void* instance,
    const void* resource_name,
    const void* resource_type);
extern "C" void* (__stdcall *PTR_LoadResource_0040b690)(
    void* instance,
    void* resource_info);
extern "C" void* (__stdcall *PTR_LockResource_0040b690)(void* resource);
extern "C" int (__stdcall *PTR_FreeResource_0040b690)(void* resource);

#pragma pack(push, 1)
struct RiverLossJourneyState_0040f180 {
    char reserved_000[0x96];
    short oxen_count;
    short ox_sick;
    char reserved_09a[0x7c];
    short member_state[5];
};

struct RiverCrossingSprite_00427e80 {
    char reserved_00[0x1e];
    short visible;
    char reserved_20[8];
    short x;
    short y;
};

struct RiverCrossingView_00427e80 {
    char reserved_00[0x48];
    void* sprite_buffer;
    char reserved_4c[0x40];
    void* source_region;
    RiverCrossingSprite_00427e80* sprites[8];

    void OtUpdateRiverCrossingOverlay_RealCpp(void* dc, void* owner);
    void OtRenderRiverCrossingSpriteLayer_RealCpp(void* dc, int layer);
};

struct TrailEventTextRuntime_0041aac0_20260603 {
    void* first_argument;
    char* OtFormatGameMessageText_0001ac80_ProductWip(int string_id);
};

// RiverCrashSoundState_00428e10 struct + OtPlayEmbeddedRaftCrashSound_RealCpp
// method removed alongside the readable form below; see the removal comment
// near offset 0x00428e10. Naked-asm scaffold in
// _exact/river/exact_promotions.cpp is the manifest-accepted form.
#pragma pack(pop)

extern "C" TrailEventTextRuntime_0041aac0_20260603 g_trailEventRuntimeState;

extern "C" RiverLossJourneyState_0040f180* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtRenderRiverCrossingBackdropDependency_RealCpp(void*)
{
}

extern "C" void __cdecl OtRenderRiverCrossingRemainingLayersDependency_RealCpp(
    void*,
    void*)
{
}

extern "C" void __cdecl OtExtractSpriteRegionToBufferDependency_RealCpp(
    void*,
    void*)
{
}

extern "C" void __cdecl OtCompositeSpriteIntoBufferDependency_RealCpp(
    void*,
    void*,
    void*)
{
}

extern "C" void __cdecl OtBlitSpriteBufferDependency_RealCpp(
    void*,
    void*,
    void*)
{
}

// Releases the currently loaded global resource block used by a river/trail view.
extern "C" void __cdecl OtReleaseCachedGlobalHandle_RealCpp()
{
    void* handle = g_activeTextGlobalHandle;

    if (handle != 0) {
        PTR_ReleaseGlobalHandle_0040f840(handle);
        PTR_FreeGlobalHandle_0040f840(g_activeTextGlobalHandle);
        g_activeTextGlobalHandle = 0;
    }
}

// Rolls river-crossing ox losses into the shared loss-adjustment list entry.
extern "C" void __cdecl OtRollRiverCrossingOxLosses_RealCpp(
    short probability,
    short* loss_adjustment)
{
    short roll_index = 0;

    if (g_journeyState->oxen_count > 0) {
        do {
            if (OtRandomBelow_RealCpp(100) < probability) {
                *loss_adjustment = static_cast<short>(*loss_adjustment + 1);
                g_journeyState->ox_sick = 0;
            }

            ++roll_index;
        } while (roll_index < g_journeyState->oxen_count);
    }
}

// Rolls river-crossing casualties into party-member loss-adjustment entries.
extern "C" void __cdecl OtRollRiverCrossingPartyCasualties_RealCpp(
    short probability,
    short* loss_adjustments)
{
    int all_remaining_marked = 1;
    short adjustment_index = 9;

    do {
        if (OtRandomBelow_RealCpp(100) < probability) {
            loss_adjustments[adjustment_index] = 1;
        }

        ++adjustment_index;
    } while (adjustment_index < 13);

    for (adjustment_index = 9; adjustment_index < 13; ++adjustment_index) {
        if (g_journeyState->member_state[adjustment_index - 8] != 0x0f &&
            loss_adjustments[adjustment_index] != 1) {
            all_remaining_marked = 0;
        }
    }

    if (all_remaining_marked != 0) {
        if (OtRandomBelow_RealCpp(100) < probability) {
            loss_adjustments[8] = 1;
        }
    }
}

// Advances the river-crossing overlay sprite coordinates and redraws the
// layered crossing view for the current crossing state.
void RiverCrossingView_00427e80::OtUpdateRiverCrossingOverlay_RealCpp(
    void* dc,
    void* owner)
{
    sprites[1]->x = static_cast<short>(sprites[1]->x + 2);
    sprites[1]->y = static_cast<short>(sprites[1]->y + 1);
    sprites[0]->x = static_cast<short>(sprites[0]->x + 2);
    sprites[0]->y = static_cast<short>(sprites[0]->y + 1);

    OtRenderRiverCrossingBackdropDependency_RealCpp(owner);
    OtRenderRiverCrossingSpriteLayer_RealCpp(dc, 1);
    OtRenderRiverCrossingSpriteLayer_RealCpp(dc, 0);
    OtRenderRiverCrossingRemainingLayersDependency_RealCpp(dc, owner);
}

// Rebuilds and blits one river-crossing sprite layer into the shared sprite
// buffer, compositing only active positioned sprites.
void RiverCrossingView_00427e80::OtRenderRiverCrossingSpriteLayer_RealCpp(
    void* dc,
    int layer)
{
    RiverCrossingSprite_00427e80** selected = &sprites[layer];

    if (*selected != 0) {
        RiverCrossingSprite_00427e80** current = sprites;
        int remaining = 8;

        OtExtractSpriteRegionToBufferDependency_RealCpp(source_region, sprite_buffer);
        do {
            if (*current != 0 && (*current)->visible != 0) {
                OtCompositeSpriteIntoBufferDependency_RealCpp(
                    *selected,
                    sprite_buffer,
                    source_region);
            }
            ++current;
            --remaining;
        } while (remaining != 0);

        OtBlitSpriteBufferDependency_RealCpp(dc, source_region, sprite_buffer);
    }
}

// 0040f760
//
// Finalizes the selected river-crossing option, dispatching the option-specific
// outcome helper and publishing the text/provenance globals consumed by the
// follow-up dialog.
extern "C" short __stdcall OtFinalizeRiverCrossingChoice_RealCpp(int)
{
    int result_text_id = 0;
    int crossing_choice = g_riverCrossingChoice;

    g_riverCrossingDialogResult = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    switch (crossing_choice) {
    case 100:
        result_text_id = OtChooseFordRiverResultDependency_RealCpp();
        break;
    case 101:
        result_text_id = OtChooseCaulkRiverResultDependency_RealCpp();
        break;
    case 102:
        result_text_id = OtChooseFerryRiverResultDependency_RealCpp();
        break;
    }

    if (result_text_id != 0) {
        g_trailEventRuntimeState.OtFormatGameMessageText_0001ac80_ProductWip(result_text_id);
    }

    g_trailEventPrimaryText = g_trailEventPromptText;
    g_trailEventSecondaryText = g_trailEventFollowupText;
    return g_riverCrossingDialogResult;
}

// 00428e10 OtPlayEmbeddedRaftCrashSound_RealCpp readable form removed --
// hit the VC4 register-allocator blocker (original caches both `this` in
// EDI and PTR_sndPlaySoundA in ESI; modern VC4 only caches one). See
// docs/exact-to-semantic-backlog.md Batch 3 attempt notes; intent is
// documented in src/otwin/river/rafting_audio_notes.cpp. The naked-asm
// scaffold in _exact/river/exact_promotions.cpp remains the manifest-
// accepted form.

#pragma optimize("", on)
