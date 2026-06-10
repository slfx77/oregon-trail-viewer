// Default-disabled source-shape probes for
// FUN_00426270 / OtRiverChoiceLossSummary_00026270_Wip.
//
// Enable with:
//   /DOTWIN_ENABLE_RIVER_CHOICE_LOSS_SUMMARY_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_RIVER_CHOICE_LOSS_SUMMARY_20260605_RECCMP_WIP
#define OTWIN_ENABLE_RIVER_CHOICE_LOSS_SUMMARY_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_RIVER_CHOICE_LOSS_SUMMARY_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HMODULE_00426270_20260605;
typedef void* HGLOBAL_00426270_20260605;
typedef void* HRSRC_00426270_20260605;

extern "C" __declspec(dllimport) HGLOBAL_00426270_20260605 __stdcall
    GlobalAlloc(unsigned int flags, unsigned long bytes);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(
    HGLOBAL_00426270_20260605 handle);
extern "C" __declspec(dllimport) HRSRC_00426270_20260605 __stdcall
    FindResourceA(
        HMODULE_00426270_20260605 module,
        const void* name,
        const void* type);
extern "C" __declspec(dllimport) HGLOBAL_00426270_20260605 __stdcall
    LoadResource(
        HMODULE_00426270_20260605 module,
        HRSRC_00426270_20260605 resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(
    HGLOBAL_00426270_20260605 resource_data);

#pragma comment(lib, "kernel32.lib")

extern "C" void* DAT_004390ac;
extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int bytes);

typedef HGLOBAL_00426270_20260605 (__stdcall *GlobalAllocFn_00426270_20260605)(
    unsigned int flags,
    unsigned long bytes);

#pragma pack(push, 1)
struct RclsBitmapInfoHeader_00426270_20260605 {
    unsigned long size;
    long width;
    long height;
    unsigned short planes;
    unsigned short bit_count;
    unsigned long compression;
    unsigned long size_image;
    long x_pels_per_meter;
    long y_pels_per_meter;
    unsigned long colors_used;
    unsigned long colors_important;
};

struct RclsBitmapInfo_00426270_20260605 {
    RclsBitmapInfoHeader_00426270_20260605 header;
    unsigned short palette[256];
};

struct RclsRawBitmap_00426270_20260605 {
    char bytes[0x20];

    static void* __cdecl operator new(unsigned int bytes);

    RclsRawBitmap_00426270_20260605(
        HMODULE_00426270_20260605 module,
        int width,
        int height,
        const void* resource_name);
};

struct RclsSprite_00426270_20260605 {
    int source_resource_handle;
    int resource_handle_or_state;
    void* source_pixels;
    short field_0c;
    short source_columns_per_row;
    short mode_or_frame;
    char reserved_12[0x08];
    short horizontal_flip;
    short active_state;
    short transparent_index;
    char reserved_20[0x08];
    short requested_x;
    short requested_y;
    short source_width;
    short source_height;
    char reserved_30[0x08];

    static void* __cdecl operator new(unsigned int bytes);

    RclsSprite_00426270_20260605();
    void OtResetSpriteBlitterBitmapInfo_00426270_20260605();
};

struct RclsState_00426270_20260605 {
    HGLOBAL_00426270_20260605 resource_handles[5];
    void* locked_resources[5];
    HGLOBAL_00426270_20260605 scratch_handle;
    int zero_after_init;
    int reserved_30;
    HGLOBAL_00426270_20260605 resource_c21_handle;
    void* resource_c21_bits;
    HGLOBAL_00426270_20260605 bitmap_info_handle;
    RclsBitmapInfo_00426270_20260605* volatile bitmap_info;
    int field_44;
    int field_48;
    int field_4c;
    int field_50;
    HGLOBAL_00426270_20260605 resource_c22_handle;
    void* resource_c22_bits;
    char reserved_5c[0x14];
    void* scratch_bits;
    RclsRawBitmap_00426270_20260605* raw_background;
    RclsSprite_00426270_20260605* summary_sprite;
    RclsSprite_00426270_20260605* loss_sprites[4];

    RclsState_00426270_20260605*
        OtRiverChoiceLossSummaryProbeA_00426270_20260605();
    RclsState_00426270_20260605*
        OtRiverChoiceLossSummaryProbeB_00426270_20260605();
};
#pragma pack(pop)

void* __cdecl RclsRawBitmap_00426270_20260605::operator new(
    unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

RclsRawBitmap_00426270_20260605::RclsRawBitmap_00426270_20260605(
    HMODULE_00426270_20260605,
    int,
    int,
    const void*)
{
}

void* __cdecl RclsSprite_00426270_20260605::operator new(unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

RclsSprite_00426270_20260605::RclsSprite_00426270_20260605()
{
}

void RclsSprite_00426270_20260605::
    OtResetSpriteBlitterBitmapInfo_00426270_20260605()
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

RclsState_00426270_20260605*
RclsState_00426270_20260605::
    OtRiverChoiceLossSummaryProbeA_00426270_20260605()
{
    int setup[20];
    int sprite_number;
    register RclsState_00426270_20260605* state = this;
    register int zero = 0;
    register int index;
    register RclsSprite_00426270_20260605** sprite_slot;
    register RclsSprite_00426270_20260605* sprite;
    register RclsBitmapInfo_00426270_20260605* bitmap_info;
    register GlobalAllocFn_00426270_20260605 global_alloc;

    state->field_4c = zero;
    state->field_50 = zero;
    state->raw_background = new RclsRawBitmap_00426270_20260605(
        DAT_004390ac,
        0x21d,
        0x180,
        (const void*)0x0bb8);

    global_alloc = GlobalAlloc;
    state->scratch_handle = global_alloc(0x40, 30000);
    state->scratch_bits = GlobalLock(state->scratch_handle);

    state->resource_c22_handle = LoadResource(
        DAT_004390ac,
        FindResourceA(DAT_004390ac, (const void*)0x0c22, (const void*)10));
    state->resource_c22_bits = LockResource(state->resource_c22_handle);

    state->resource_c21_handle = LoadResource(
        DAT_004390ac,
        FindResourceA(DAT_004390ac, (const void*)0x0c21, (const void*)10));
    state->resource_c21_bits = LockResource(state->resource_c21_handle);

    state->bitmap_info_handle = global_alloc(0, 0x428);
    bitmap_info = (RclsBitmapInfo_00426270_20260605*)GlobalLock(
        state->bitmap_info_handle);
    state->bitmap_info = bitmap_info;
    bitmap_info->header.size = 0x28;
    state->bitmap_info->header.planes = 1;
    state->bitmap_info->header.bit_count = 8;
    state->bitmap_info->header.width = 0x240;
    state->bitmap_info->header.height = 0x98;
    state->bitmap_info->header.compression = zero;
    state->bitmap_info->header.size_image = 0x15600;
    state->bitmap_info->header.x_pels_per_meter = zero;
    state->bitmap_info->header.y_pels_per_meter = zero;
    state->bitmap_info->header.colors_important = zero;
    state->bitmap_info->header.colors_used = 0x100;

    index = 0;
    {
        register unsigned short* palette =
            (unsigned short*)((char*)bitmap_info + bitmap_info->header.size);
        do {
            *palette = (short)index;
            ++palette;
            ++index;
        } while (index < 0x100);
    }

    {
        register unsigned int sprite_count = 0;
        sprite_slot = state->loss_sprites;
        state->field_48 = zero;
        state->field_44 = zero;
        do {
            *sprite_slot = new RclsSprite_00426270_20260605;
            ++sprite_slot;
            ++sprite_count;
        } while (sprite_count < 4);
    }

    state->summary_sprite = new RclsSprite_00426270_20260605;

    {
        register const void* resource_name = (const void*)0x0c1c;
        register HGLOBAL_00426270_20260605* resource_slot =
            state->resource_handles;
        do {
            *resource_slot = 0;
            *resource_slot = LoadResource(
                DAT_004390ac,
                FindResourceA(DAT_004390ac, resource_name, (const void*)10));
            resource_slot[5] = (HGLOBAL_00426270_20260605)
                LockResource(*resource_slot);
            resource_name = (const void*)((char*)resource_name + 1);
            ++resource_slot;
        } while (resource_name < (const void*)0x0c21);
    }

    setup[0] = 0x48;
    setup[1] = 0x36;
    setup[2] = 0x2d;
    setup[3] = 0x3e;
    setup[5] = 0x3d;
    setup[6] = 0x18;
    setup[7] = 0x17;
    setup[8] = 0x1c;
    setup[10] = 6;
    setup[4] = 0x0b;
    setup[9] = 0x0b;
    setup[14] = 1;
    setup[15] = 0x32;
    setup[11] = 7;
    setup[12] = 7;
    setup[19] = 800;
    setup[13] = 7;
    setup[16] = 0x7d;
    setup[17] = 0x7d;
    setup[18] = 0x7d;

    index = 0;
    sprite_number = 0;
    sprite_slot = state->loss_sprites;
    do {
        sprite = *sprite_slot;
        sprite->source_width = (short)setup[index >> 2];
        sprite->source_height = (short)setup[(index >> 2) + 5];
        sprite->source_pixels = state->locked_resources[index >> 2];
        sprite->source_columns_per_row = (short)setup[(index >> 2) + 10];
        sprite->resource_handle_or_state = setup[(index >> 2) + 15];
        sprite->active_state = (short)sprite_number;
        sprite->mode_or_frame = 0x17;
        sprite->horizontal_flip = 0;
        sprite->field_0c = 0;
        sprite->requested_x = 0;
        sprite->requested_y = 0;
        sprite->transparent_index = 0;
        sprite->OtResetSpriteBlitterBitmapInfo_00426270_20260605();
        ++sprite_number;
        index += 4;
        ++sprite_slot;
    } while (index < 0x10);

    state->loss_sprites[0]->requested_x = 0x0fa;
    state->loss_sprites[0]->requested_y = 0x0d2;
    state->loss_sprites[0]->transparent_index = 1;
    state->loss_sprites[0]->OtResetSpriteBlitterBitmapInfo_00426270_20260605();

    state->zero_after_init = 0;
    state->summary_sprite->requested_y = 0x16a;
    state->summary_sprite->requested_x = 0;
    state->summary_sprite->transparent_index = 1;
    state->summary_sprite->source_width = 0x0b;
    state->summary_sprite->source_height = 0x0b;
    state->summary_sprite->source_pixels = state->locked_resources[4];
    state->summary_sprite->source_columns_per_row = 1;
    state->summary_sprite->resource_handle_or_state = 800;
    state->summary_sprite->active_state = 4;
    state->summary_sprite->mode_or_frame = 0x17;
    state->summary_sprite->horizontal_flip = 0;
    state->summary_sprite->field_0c = 0;
    state->summary_sprite->OtResetSpriteBlitterBitmapInfo_00426270_20260605();

    return state;
}

RclsState_00426270_20260605*
RclsState_00426270_20260605::
    OtRiverChoiceLossSummaryProbeB_00426270_20260605()
{
    int setup[20];
    int sprite_number;
    register RclsState_00426270_20260605* state = this;
    register int zero = 0;
    register int index;
    register RclsSprite_00426270_20260605** sprite_slot;
    register RclsBitmapInfo_00426270_20260605* bitmap_info;
    register GlobalAllocFn_00426270_20260605 global_alloc;

    state->field_4c = zero;
    state->field_50 = zero;
    state->raw_background = new RclsRawBitmap_00426270_20260605(
        DAT_004390ac,
        0x21d,
        0x180,
        (const void*)0x0bb8);

    global_alloc = GlobalAlloc;
    state->scratch_handle = global_alloc(0x40, 30000);
    state->scratch_bits = GlobalLock(state->scratch_handle);

    state->resource_c22_handle = LoadResource(
        DAT_004390ac,
        FindResourceA(DAT_004390ac, (const void*)0x0c22, (const void*)10));
    state->resource_c22_bits = LockResource(state->resource_c22_handle);

    state->resource_c21_handle = LoadResource(
        DAT_004390ac,
        FindResourceA(DAT_004390ac, (const void*)0x0c21, (const void*)10));
    state->resource_c21_bits = LockResource(state->resource_c21_handle);

    state->bitmap_info_handle = global_alloc(0, 0x428);
    bitmap_info = (RclsBitmapInfo_00426270_20260605*)GlobalLock(
        state->bitmap_info_handle);
    state->bitmap_info = bitmap_info;
    bitmap_info->header.size = 0x28;
    state->bitmap_info->header.planes = 1;
    state->bitmap_info->header.bit_count = 8;
    state->bitmap_info->header.width = 0x240;
    state->bitmap_info->header.height = 0x98;
    state->bitmap_info->header.compression = zero;
    state->bitmap_info->header.size_image = 0x15600;
    state->bitmap_info->header.x_pels_per_meter = zero;
    state->bitmap_info->header.y_pels_per_meter = zero;
    state->bitmap_info->header.colors_important = zero;
    state->bitmap_info->header.colors_used = 0x100;

    index = 0;
    {
        register unsigned short* palette =
            (unsigned short*)((char*)bitmap_info + bitmap_info->header.size);
        do {
            *palette = (short)index;
            ++palette;
            ++index;
        } while (index < 0x100);
    }

    {
        register unsigned int sprite_count = 0;
        sprite_slot = state->loss_sprites;
        state->field_48 = zero;
        state->field_44 = zero;
        do {
            *sprite_slot = new RclsSprite_00426270_20260605;
            ++sprite_slot;
            ++sprite_count;
        } while (sprite_count < 4);
    }

    state->summary_sprite = new RclsSprite_00426270_20260605;

    {
        register const void* resource_name = (const void*)0x0c1c;
        register HGLOBAL_00426270_20260605* resource_slot =
            state->resource_handles;
        do {
            *resource_slot = 0;
            *resource_slot = LoadResource(
                DAT_004390ac,
                FindResourceA(DAT_004390ac, resource_name, (const void*)10));
            resource_slot[5] = (HGLOBAL_00426270_20260605)
                LockResource(*resource_slot);
            resource_name = (const void*)((char*)resource_name + 1);
            ++resource_slot;
        } while (resource_name < (const void*)0x0c21);
    }

    setup[0] = 0x48;
    setup[1] = 0x36;
    setup[2] = 0x2d;
    setup[3] = 0x3e;
    setup[5] = 0x3d;
    setup[6] = 0x18;
    setup[7] = 0x17;
    setup[8] = 0x1c;
    setup[10] = 6;
    setup[4] = 0x0b;
    setup[9] = 0x0b;
    setup[14] = 1;
    setup[15] = 0x32;
    setup[11] = 7;
    setup[12] = 7;
    setup[19] = 800;
    setup[13] = 7;
    setup[16] = 0x7d;
    setup[17] = 0x7d;
    sprite_number = 0;
    index = 0;
    setup[18] = 0x7d;
    sprite_slot = state->loss_sprites;
    do {
        (*sprite_slot)->source_width = (short)*(int*)((char*)setup + index);
        (*sprite_slot)->source_height =
            (short)*(int*)((char*)setup + index + 0x14);
        (*sprite_slot)->source_pixels = sprite_slot[-0x1a];
        (*sprite_slot)->source_columns_per_row =
            (short)*(int*)((char*)setup + index + 0x28);
        (*sprite_slot)->resource_handle_or_state =
            *(int*)((char*)setup + index + 0x3c);
        (*sprite_slot)->active_state = (short)sprite_number;
        (*sprite_slot)->mode_or_frame = 0x17;
        (*sprite_slot)->horizontal_flip = 0;
        (*sprite_slot)->field_0c = 0;
        (*sprite_slot)->requested_x = 0;
        (*sprite_slot)->requested_y = 0;
        (*sprite_slot)->transparent_index = 0;
        (*sprite_slot)->OtResetSpriteBlitterBitmapInfo_00426270_20260605();
        ++sprite_number;
        ++sprite_slot;
        index += 4;
    } while (index < 0x10);

    state->loss_sprites[0]->requested_x = 0x0fa;
    state->loss_sprites[0]->requested_y = 0x0d2;
    state->loss_sprites[0]->transparent_index = 1;
    state->loss_sprites[0]->OtResetSpriteBlitterBitmapInfo_00426270_20260605();

    state->zero_after_init = 0;
    state->summary_sprite->requested_y = 0x16a;
    state->summary_sprite->requested_x = 0;
    state->summary_sprite->transparent_index = 1;
    state->summary_sprite->source_width = 0x0b;
    state->summary_sprite->source_height = 0x0b;
    state->summary_sprite->source_pixels = state->locked_resources[4];
    state->summary_sprite->source_columns_per_row = 1;
    state->summary_sprite->resource_handle_or_state = 800;
    state->summary_sprite->active_state = 4;
    state->summary_sprite->mode_or_frame = 0x17;
    state->summary_sprite->horizontal_flip = 0;
    state->summary_sprite->field_0c = 0;
    state->summary_sprite->OtResetSpriteBlitterBitmapInfo_00426270_20260605();

    return state;
}

#pragma optimize("", on)

#endif
