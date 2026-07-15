// Product semantic WIP for the river-crossing scene state @ 0x004285a0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

#include "../graphics/raw_indexed_bitmap_runtime.h"
#include "../graphics/sprite_blitter_runtime.h"

extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(
    unsigned int flags,
    unsigned long bytes);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* handle);
extern "C" __declspec(dllimport) unsigned int __stdcall GetPaletteEntries(
    void* palette,
    unsigned int start_index,
    unsigned int entry_count,
    void* entries);
extern "C" __declspec(dllimport) void* __stdcall FindResourceA(
    void* module,
    const void* name,
    const void* type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(
    void* module,
    void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(
    void* resource_data);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* module,
    unsigned int id,
    char* buffer,
    int max_count);
extern "C" __declspec(dllimport) void* __stdcall CreateWindowExA(
    unsigned long extended_style,
    const char* class_name,
    const char* window_name,
    unsigned long style,
    int x,
    int y,
    int width,
    int height,
    void* parent,
    void* menu,
    void* instance,
    void* parameter);

#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

extern "C" void* g_appInstance;
extern "C" void* g_resourceModule;
extern "C" void* g_gamePalette;
extern "C" void* g_activeRouteDescriptor;
extern "C" int g_waveAudioEnabled;
extern "C" int g_waveAudioAvailable;

extern "C" void __cdecl OtOpenWaveAudioFile_0000d110_RealCpp(
    void* owner,
    char* logical_name);
extern "C" void __cdecl OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();

#pragma pack(push, 1)
struct RouteDescriptor_004285a0_ProductWip {
    short route_id;
};

struct PaletteEntry_004285a0_ProductWip {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char flags;
};

struct RiverCrossingState_004285a0_ProductWip {
    int reserved_00;
    short crossing_mode;
    short crossing_choice;
    int reserved_08;
    int primary_frame_count;
    int secondary_frame_count;
    int reserved_14;
    PaletteEntry_004285a0_ProductWip palette_entries[8];
    int reserved_38;
    int reserved_3c;
    void* caption_window;
    void* scratch_handle;
    void* scratch_bits;
    void* resource_handle_4c;
    void* resource_bits_50;
    void* resource_handle_54;
    void* resource_bits_58;
    void* resource_handle_5c;
    void* resource_bits_60;
    void* resource_handle_64;
    void* resource_bits_68;
    void* resource_handle_6c;
    void* resource_handle_70;
    void* resource_handle_74;
    void* resource_handle_78;
    void* resource_bits_7c;
    void* resource_bits_80;
    void* resource_bits_84;
    void* resource_bits_88;
    RawIndexedBitmap_00410490_Product* base_bitmap;
    SpriteBlitter_00410660_Product* far_bank_sprite;
    SpriteBlitter_00410660_Product* near_bank_sprite;
    SpriteBlitter_00410660_Product* wagon_sprite;
    SpriteBlitter_00410660_Product* crossing_sprite;
    SpriteBlitter_00410660_Product* effect_sprite_a;
    SpriteBlitter_00410660_Product* effect_sprite_b;
    SpriteBlitter_00410660_Product* effect_sprite_c;
    SpriteBlitter_00410660_Product* effect_sprite_d;

    RiverCrossingState_004285a0_ProductWip(
        void* owner_window,
        short choice,
        short crossing_mode_value);
};
#pragma pack(pop)

typedef char RiverCrossingState_004285a0_size_must_be_0xb0[
    sizeof(RiverCrossingState_004285a0_ProductWip) == 0xb0 ? 1 : -1];

extern "C" int __stdcall
OtInitRiverSpriteLayerFromResource_00428d70_Product(
    void* module,
    const void* resource_name,
    SpriteBlitter_00410660_Product* sprite,
    void** resource_handle,
    void* reserved_bits,
    int width,
    int height,
    int requested_x,
    int requested_y,
    int source_columns,
    int mode)
{
    void* resource_info =
        FindResourceA(module, resource_name, (const void*)10);
    void* resource_data = LoadResource(module, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    sprite->draw_bottom = 0;
    sprite->source_height = (unsigned short)height;
    sprite->source_pixels =
        static_cast<unsigned char*>(LockResource(resource_data));
    sprite->source_frame = 0;
    sprite->source_width = (unsigned short)width;
    sprite->mode_or_variant = (short)mode;
    sprite->source_columns_per_row = (unsigned short)source_columns;
    sprite->requested_x = (short)requested_x;
    sprite->requested_y = (short)requested_y;
    sprite->resource_handle_or_state = 1;
    sprite->transparent_index = 0x17;
    sprite->horizontal_flip = 0;
    sprite->OtResetSpriteBlitterBitmapInfo_Product_004107b0();
    return 1;
}

#pragma code_seg(".otsem")
#pragma optimize("s", off)
#pragma optimize("t", on)

RiverCrossingState_004285a0_ProductWip::
RiverCrossingState_004285a0_ProductWip(
    void* owner_window,
    short choice,
    short crossing_mode_value)
{
    register RiverCrossingState_004285a0_ProductWip* state = this;
    int uses_crossing_effects;
    const void* wagon_resource;
    char caption[52];

    state->scratch_handle = 0;
    state->scratch_bits = 0;
    state->resource_handle_4c = 0;
    state->resource_bits_50 = 0;
    state->resource_handle_54 = 0;
    state->resource_bits_58 = 0;
    state->resource_handle_5c = 0;
    state->resource_bits_60 = 0;
    state->resource_handle_64 = 0;
    state->resource_bits_68 = 0;
    state->resource_handle_6c = 0;
    state->resource_handle_70 = 0;
    state->resource_handle_74 = 0;
    state->resource_handle_78 = 0;
    state->base_bitmap = 0;
    state->far_bank_sprite = 0;
    state->near_bank_sprite = 0;
    state->wagon_sprite = 0;
    state->crossing_sprite = 0;
    state->effect_sprite_a = 0;
    state->effect_sprite_b = 0;
    state->effect_sprite_c = 0;
    state->effect_sprite_d = 0;
    state->reserved_38 = 0;

    GetPaletteEntries(g_gamePalette, 0x71, 8, state->palette_entries);
    state->crossing_mode = crossing_mode_value;
    if (choice == 0x67) {
        state->crossing_choice = crossing_mode_value < 4 ? 100 : 101;
    } else {
        state->crossing_choice = choice;
    }

    uses_crossing_effects =
        crossing_mode_value == 2 || crossing_mode_value == 3 ||
        crossing_mode_value == 5 || crossing_mode_value == 7;

    state->scratch_handle = GlobalAlloc(0x40, 55000);
    state->scratch_bits = GlobalLock(state->scratch_handle);
    state->base_bitmap = new RawIndexedBitmap_00410490_Product(
        g_appInstance,
        300,
        0xb1,
        (const void*)0x4e36);

    state->near_bank_sprite = new SpriteBlitter_00410660_Product;
    OtInitRiverSpriteLayerFromResource_00428d70_Product(
        g_appInstance,
        (const void*)0x4e37,
        state->near_bank_sprite,
        &state->resource_handle_4c,
        state->resource_bits_50,
        0x6e,
        0x4a,
        0xbe,
        0x67,
        1,
        100);
    state->near_bank_sprite->active_state = 1;

    state->far_bank_sprite = new SpriteBlitter_00410660_Product;
    OtInitRiverSpriteLayerFromResource_00428d70_Product(
        g_appInstance,
        (const void*)0x4e38,
        state->far_bank_sprite,
        &state->resource_handle_54,
        state->resource_bits_58,
        0x6e,
        0x4a,
        -0xe6,
        -0x72,
        1,
        101);
    state->far_bank_sprite->active_state =
        uses_crossing_effects == 0 ? 1 : 0;

    if (state->crossing_choice == 100) {
        wagon_resource = (const void*)0x4e2f;
        state->secondary_frame_count = 3;
        state->primary_frame_count = 4;
    } else {
        state->secondary_frame_count = 2;
        state->primary_frame_count = 1;
        wagon_resource = state->crossing_choice == 0x66
                             ? (const void*)0x4e2c
                             : (const void*)0x4e2a;
    }

    state->wagon_sprite = new SpriteBlitter_00410660_Product;
    OtInitRiverSpriteLayerFromResource_00428d70_Product(
        g_appInstance,
        wagon_resource,
        state->wagon_sprite,
        &state->resource_handle_5c,
        state->resource_bits_60,
        0x6d,
        0x45,
        0x88,
        0x47,
        state->primary_frame_count,
        0);
    state->wagon_sprite->active_state = 1;

    if (uses_crossing_effects != 0) {
        if (crossing_mode_value == 2 || crossing_mode_value == 3) {
            state->secondary_frame_count = 3;
            wagon_resource = (const void*)0x4e30;
        } else if (crossing_mode_value == 7) {
            state->secondary_frame_count = 2;
            wagon_resource = (const void*)0x4e2d;
        } else {
            state->secondary_frame_count = 1;
            wagon_resource = (const void*)0x4e2b;
        }

        state->crossing_sprite = new SpriteBlitter_00410660_Product;
        OtInitRiverSpriteLayerFromResource_00428d70_Product(
            g_appInstance,
            wagon_resource,
            state->crossing_sprite,
            &state->resource_handle_64,
            state->resource_bits_68,
            0x6d,
            0x45,
            0x88,
            0x47,
            state->secondary_frame_count,
            0);
        state->crossing_sprite->active_state = 0;

        state->effect_sprite_a = new SpriteBlitter_00410660_Product;
        OtInitRiverSpriteLayerFromResource_00428d70_Product(
            g_appInstance,
            (const void*)0x4e32,
            state->effect_sprite_a,
            &state->resource_handle_6c,
            state->resource_bits_7c,
            0x35,
            0x18,
            0,
            0,
            1,
            0);
        state->effect_sprite_a->active_state = 0;

        state->effect_sprite_b = new SpriteBlitter_00410660_Product;
        OtInitRiverSpriteLayerFromResource_00428d70_Product(
            g_appInstance,
            (const void*)0x4e33,
            state->effect_sprite_b,
            &state->resource_handle_70,
            state->resource_bits_80,
            0x25,
            0x13,
            0,
            0,
            1,
            0);
        state->effect_sprite_b->active_state = 0;

        state->effect_sprite_c = new SpriteBlitter_00410660_Product;
        OtInitRiverSpriteLayerFromResource_00428d70_Product(
            g_appInstance,
            (const void*)0x4e34,
            state->effect_sprite_c,
            &state->resource_handle_74,
            state->resource_bits_84,
            0x20,
            0x1b,
            0,
            0,
            1,
            0);
        state->effect_sprite_c->active_state = 0;

        state->effect_sprite_d = new SpriteBlitter_00410660_Product;
        OtInitRiverSpriteLayerFromResource_00428d70_Product(
            g_appInstance,
            (const void*)0x4e35,
            state->effect_sprite_d,
            &state->resource_handle_78,
            state->resource_bits_88,
            0x12,
            0x0e,
            0,
            0,
            1,
            0);
        state->effect_sprite_d->active_state = 0;
    }

    unsigned long* clear = reinterpret_cast<unsigned long*>(caption);
    for (int index = 0; index < 12; ++index) {
        clear[index] = 0;
    }
    caption[48] = 0;
    caption[49] = 0;
    LoadStringA(
        g_resourceModule,
        (static_cast<RouteDescriptor_004285a0_ProductWip*>(
             g_activeRouteDescriptor)->route_id +
         0x0d) *
            0x10,
        caption,
        0x31);
    state->caption_window = CreateWindowExA(
        0,
        "STATIC",
        caption,
        0x40000001ul,
        0x3c,
        0xb3,
        299,
        0x15,
        owner_window,
        (void*)-1,
        g_appInstance,
        0);

    if (g_waveAudioEnabled != 0 && g_waveAudioAvailable != 0) {
        static char crossing_wave[] = "crssingw.wav";
        OtOpenWaveAudioFile_0000d110_RealCpp(
            owner_window,
            crossing_wave);
        OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
    }
}

#pragma optimize("", on)
#pragma code_seg()
