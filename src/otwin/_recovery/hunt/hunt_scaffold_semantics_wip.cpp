// Readable WIP replacements for compact hunt exact scaffolds.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);

#pragma pack(push, 1)
struct HuntSpriteBlitter_00412730_Wip {
    void OtFreeSpriteBlitterDependency_00412730();
};

struct RawIndexedBitmap_00412730_Wip {
    void OtFreeRawIndexedBitmapDependency_00412730();
};

struct HuntDialogState_00412730_Wip {
    char reserved_000[0x04];
    void* state_memory_handle;
    char reserved_008[0x10];
    void* target_resource_pairs[8];
    char reserved_038[0x20];
    void* scene_resource;
    char reserved_05c[0x24];
    void* target_table_resource;
    void* scene_bitmap_resource;
    void* sprite_bitmap_resource;
    void* mask_bitmap_resource;
    void* palette_resource;
    char reserved_094[0xe0];
    void* hunt_cursor;
    RawIndexedBitmap_00412730_Wip* frame_buffer;
    HuntSpriteBlitter_00412730_Wip* sprite_slots[20];
};

struct JourneyState_004128c0_Wip {
    char reserved_000[0x54];
    short money;
    char reserved_056[0x06];
    short current_mileage;
    char reserved_05e[0x2e];
    short previous_mileage;
    char reserved_08e[0xac];
    short hunt_region;
};

struct HuntSpawnTable_004128c0_Wip {
    char reserved_00[0x1a];
    short spawn_probabilities[0x100];
};
#pragma pack(pop)

extern "C" JourneyState_004128c0_Wip* g_journeyState;
extern "C" HuntSpawnTable_004128c0_Wip* g_huntSpawnTable_004128c0 = 0;

extern "C" void __cdecl OtReleaseResourceDependency_00412730(void* resource);
extern "C" void __cdecl OtReleaseHeapObjectDependency_00412730(void* object);
extern "C" void __cdecl OtUnlockGlobalMemoryDependency_00412730(void* handle);
extern "C" void __cdecl OtFreeGlobalMemoryDependency_00412730(void* handle);
extern "C" void __cdecl OtDestroyCursorDependency_00412730(void* cursor);
extern "C" int __stdcall sndPlaySoundA(const char* sound, unsigned int flags);

#pragma comment(lib, "winmm.lib")

#pragma optimize("s", off)
#pragma optimize("t", on)

void HuntSpriteBlitter_00412730_Wip::OtFreeSpriteBlitterDependency_00412730()
{
}

void RawIndexedBitmap_00412730_Wip::OtFreeRawIndexedBitmapDependency_00412730()
{
}

extern "C" void __cdecl OtReleaseResourceDependency_00412730(void*)
{
}

extern "C" void __cdecl OtReleaseHeapObjectDependency_00412730(void*)
{
}

extern "C" void __cdecl OtUnlockGlobalMemoryDependency_00412730(void*)
{
}

extern "C" void __cdecl OtFreeGlobalMemoryDependency_00412730(void*)
{
}

extern "C" void __cdecl OtDestroyCursorDependency_00412730(void*)
{
}

// Releases hunt-dialog resources: active sounds, sprite blitters, loaded RCDATA
// blocks, state memory, the cursor, and the transient frame buffer.
extern "C" void __cdecl OtDestroyHuntDialogState_00012730_Wip(
    HuntDialogState_00412730_Wip* state)
{
    int index;

    sndPlaySoundA(0, 0);

    for (index = 0; index < 20; ++index) {
        HuntSpriteBlitter_00412730_Wip* blitter = state->sprite_slots[index];
        if (blitter != 0) {
            blitter->OtFreeSpriteBlitterDependency_00412730();
            OtReleaseHeapObjectDependency_00412730(blitter);
        }
    }

    for (index = 0; index < 8; ++index) {
        OtReleaseResourceDependency_00412730(state->target_resource_pairs[index]);
    }

    OtReleaseResourceDependency_00412730(state->target_table_resource);
    OtReleaseResourceDependency_00412730(state->scene_bitmap_resource);
    OtReleaseResourceDependency_00412730(state->sprite_bitmap_resource);
    OtReleaseResourceDependency_00412730(state->mask_bitmap_resource);
    OtReleaseResourceDependency_00412730(state->palette_resource);
    OtReleaseResourceDependency_00412730(state->scene_resource);

    OtUnlockGlobalMemoryDependency_00412730(state->state_memory_handle);
    OtFreeGlobalMemoryDependency_00412730(state->state_memory_handle);
    OtDestroyCursorDependency_00412730(state->hunt_cursor);

    if (state->frame_buffer != 0) {
        state->frame_buffer->OtFreeRawIndexedBitmapDependency_00412730();
        OtReleaseHeapObjectDependency_00412730(state->frame_buffer);
    }
}

// Rolls whether a requested hunt target type may spawn in the current region,
// scaling table odds down when the party is near the previous mileage marker.
extern "C" int __cdecl OtRollHuntTargetSpawnChance_000128c0_Wip(
    int target_type)
{
    static const int table_index_by_target[10] = {
        2, 3, 10, 0, 1, 6, 4, 5, 7, 9
    };
    int distance_scale = 10;
    int distance_delta;
    short probability;

    probability = g_huntSpawnTable_004128c0->spawn_probabilities[
        g_journeyState->hunt_region * 11 + table_index_by_target[target_type]];

    distance_delta =
        (int)g_journeyState->current_mileage -
        (int)g_journeyState->previous_mileage;
    if (distance_delta < 20) {
        distance_scale = 1;
    } else if (distance_delta < 40) {
        distance_scale = 5;
    }

    if (probability == 5) {
        if (g_journeyState->money < 400) {
            return 0;
        }
        return OtRandomBelow_RealCpp(100) < distance_scale * 4;
    }

    return OtRandomBelow_RealCpp(100) < probability * distance_scale;
}

#pragma optimize("", on)
