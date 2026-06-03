// Manifest-selected semantic recovery candidate for
// OtDestroyRiverCrossingState at 0x00428bf0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int g_riverWaveAudioEnabled_00428bf0 = 0;

extern "C" void __cdecl OtCloseWaveAudioDevice_0000d0a0_Exact_RealCpp();
extern "C" void __fastcall OtFreeRawIndexedBitmap_RealCpp(void* bitmap);
extern "C" void __fastcall OtFreeSpriteBlitter_RealCpp(void* sprite);
extern "C" void __cdecl OtSmallFn_00430730(void* block);

extern "C" __declspec(dllimport) int __stdcall FreeResource(void* resource);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* handle);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* handle);
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(void* window);

#pragma pack(push, 1)
struct RiverCrossingState_00428bf0 {
    char pad_000[0x38];
    void* crash_sound_resource;
    char pad_03c[0x04];
    void* caption_window;
    void* temporary_heap_handle;
    char pad_048[0x04];
    void* base_sprite_resource;
    char pad_050[0x04];
    void* splash_sprite_resource;
    char pad_058[0x04];
    void* raft_sprite_resource;
    char pad_060[0x04];
    void* debris_sprite_resource;
    char pad_068[0x04];
    void* grouped_sprite_resource_0;
    void* grouped_sprite_resource_1;
    void* grouped_sprite_resource_2;
    void* grouped_sprite_resource_3;
    char pad_07c[0x10];
    void* backdrop_bitmap;
    void* base_sprite;
    void* splash_sprite;
    void* raft_sprite;
    void* debris_sprite;
    void* grouped_sprite_0;
    void* grouped_sprite_1;
    void* grouped_sprite_2;
    void* grouped_sprite_3;

    void OtDestroyRiverCrossingState_20260602_RealCpp();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void RiverCrossingState_00428bf0::OtDestroyRiverCrossingState_20260602_RealCpp()
{
    register RiverCrossingState_00428bf0* state = this;
    register void* owned_object;

    if (g_riverWaveAudioEnabled_00428bf0 != 0) {
        OtCloseWaveAudioDevice_0000d0a0_Exact_RealCpp();
    }

    if (state->crash_sound_resource != 0) {
        FreeResource(state->crash_sound_resource);
    }

    if (state->temporary_heap_handle != 0) {
        GlobalUnlock(state->temporary_heap_handle);
        GlobalFree(state->temporary_heap_handle);
    }

    owned_object = state->backdrop_bitmap;
    if (owned_object != 0) {
        OtFreeRawIndexedBitmap_RealCpp(owned_object);
        OtSmallFn_00430730(owned_object);
    }

    if (state->base_sprite_resource != 0) {
        FreeResource(state->base_sprite_resource);
    }

    owned_object = state->splash_sprite;
    if (owned_object != 0) {
        OtFreeSpriteBlitter_RealCpp(owned_object);
        OtSmallFn_00430730(owned_object);
    }

    if (state->splash_sprite_resource != 0) {
        FreeResource(state->splash_sprite_resource);
    }

    owned_object = state->base_sprite;
    if (owned_object != 0) {
        OtFreeSpriteBlitter_RealCpp(owned_object);
        OtSmallFn_00430730(owned_object);
    }

    if (state->raft_sprite_resource != 0) {
        FreeResource(state->raft_sprite_resource);
    }

    owned_object = state->raft_sprite;
    if (owned_object != 0) {
        OtFreeSpriteBlitter_RealCpp(owned_object);
        OtSmallFn_00430730(owned_object);
    }

    if (state->debris_sprite_resource != 0) {
        FreeResource(state->debris_sprite_resource);
    }

    owned_object = state->debris_sprite;
    if (owned_object != 0) {
        OtFreeSpriteBlitter_RealCpp(owned_object);
        OtSmallFn_00430730(owned_object);
    }

    if (state->grouped_sprite_resource_0 != 0) {
        FreeResource(state->grouped_sprite_resource_0);
        FreeResource(state->grouped_sprite_resource_1);
        FreeResource(state->grouped_sprite_resource_2);
        FreeResource(state->grouped_sprite_resource_3);
    }

    owned_object = state->grouped_sprite_0;
    if (owned_object != 0) {
        OtFreeSpriteBlitter_RealCpp(owned_object);
        OtSmallFn_00430730(owned_object);

        owned_object = state->grouped_sprite_1;
        if (owned_object != 0) {
            OtFreeSpriteBlitter_RealCpp(owned_object);
            OtSmallFn_00430730(owned_object);
        }

        owned_object = state->grouped_sprite_2;
        if (owned_object != 0) {
            OtFreeSpriteBlitter_RealCpp(owned_object);
            OtSmallFn_00430730(owned_object);
        }

        owned_object = state->grouped_sprite_3;
        if (owned_object != 0) {
            OtFreeSpriteBlitter_RealCpp(owned_object);
            OtSmallFn_00430730(owned_object);
        }
    }

    DestroyWindow(state->caption_window);
}

#pragma optimize("", on)
