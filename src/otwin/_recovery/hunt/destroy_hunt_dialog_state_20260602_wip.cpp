// Isolated semantic-recovery candidates for OtDestroyHuntDialogState @ 0x00412730.
//
// This is the manifest-selected byte-closed candidate. Define the macro to 0
// only for local link-order experiments.

#ifndef OTWIN_ENABLE_DESTROY_HUNT_DIALOG_STATE_WIP
#define OTWIN_ENABLE_DESTROY_HUNT_DIALOG_STATE_WIP 1
#endif

#if OTWIN_ENABLE_DESTROY_HUNT_DIALOG_STATE_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "winmm.lib")

extern "C" __declspec(dllimport) int __stdcall FreeResource(void* resource);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* handle);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* handle);
extern "C" __declspec(dllimport) int __stdcall DestroyCursor(void* cursor);
extern "C" __declspec(dllimport) int __stdcall sndPlaySoundA(
    const char* sound,
    unsigned int flags);

void __cdecl operator delete(void* block);

#pragma pack(push, 1)
struct HuntPositionedBitmap_00412730 {
    char reserved_00[0x28];

    ~HuntPositionedBitmap_00412730();
};

struct HuntSpriteBlitter_00412730_DestroyWip {
    void OtFreeSpriteBlitterDependency_00412730();
};

struct RawIndexedBitmap_00412730_DestroyWip {
    void OtFreeRawIndexedBitmapDependency_00412730();
};

struct HuntDialogState_00412730_DestroyWip {
    char reserved_000[0x04];
    void* state_memory_handle;
    char reserved_008[0x10];
    void* target_resource_pairs[8];
    char reserved_038[0x20];
    void* projectile_resource;
    char reserved_05c[0x24];
    void* sound_resources[5];
    char reserved_094[0x28];
    HuntPositionedBitmap_00412730 bitmap_0xbc;
    HuntPositionedBitmap_00412730 bitmap_0xe4;
    HuntPositionedBitmap_00412730 bitmap_0x10c;
    HuntPositionedBitmap_00412730 bitmap_0x134;
    char reserved_15c[0x18];
    void* hunt_cursor;
    RawIndexedBitmap_00412730_DestroyWip* frame_buffer;
    HuntSpriteBlitter_00412730_DestroyWip* sprite_slots[20];

    ~HuntDialogState_00412730_DestroyWip();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

HuntPositionedBitmap_00412730::~HuntPositionedBitmap_00412730()
{
}

void HuntSpriteBlitter_00412730_DestroyWip::OtFreeSpriteBlitterDependency_00412730()
{
}

void RawIndexedBitmap_00412730_DestroyWip::OtFreeRawIndexedBitmapDependency_00412730()
{
}

HuntDialogState_00412730_DestroyWip::~HuntDialogState_00412730_DestroyWip()
{
    register int index;
    register HuntSpriteBlitter_00412730_DestroyWip* sprite;
    register HuntSpriteBlitter_00412730_DestroyWip** sprite_slot;

    sndPlaySoundA(0, 0);

    sprite_slot = sprite_slots;
    for (index = 0; index < 20; ++index) {
        sprite = *sprite_slot;
        if (sprite != 0) {
            sprite->OtFreeSpriteBlitterDependency_00412730();
            operator delete(sprite);
        }
        ++sprite_slot;
    }

    {
        register int remaining_pairs;
        register void** resource_pair;
        register int (__stdcall *free_resource)(void*);

        resource_pair = target_resource_pairs;
        remaining_pairs = 4;
        free_resource = FreeResource;

        do {
            free_resource(resource_pair[0]);
            free_resource(resource_pair[1]);
            resource_pair += 2;
            --remaining_pairs;
        } while (remaining_pairs != 0);

        free_resource(sound_resources[0]);
        free_resource(sound_resources[1]);
        free_resource(sound_resources[2]);
        free_resource(sound_resources[3]);
        free_resource(sound_resources[4]);
        free_resource(projectile_resource);
    }

    GlobalUnlock(state_memory_handle);
    GlobalFree(state_memory_handle);
    DestroyCursor(hunt_cursor);

    {
        RawIndexedBitmap_00412730_DestroyWip* bitmap = frame_buffer;
        if (bitmap != 0) {
            bitmap->OtFreeRawIndexedBitmapDependency_00412730();
            operator delete(bitmap);
        }
    }
}

#pragma optimize("", on)

#endif
