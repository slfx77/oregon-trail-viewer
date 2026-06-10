// 2026-06-05 reccmp-guided semantic recovery probes for
// OtCreateInitHuntDialogState @ 0x004122b0.
//
// Default-disabled. Enable only for focused local diffs with:
//   /DOTWIN_ENABLE_CREATE_INIT_HUNT_DIALOG_STATE_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_CREATE_INIT_HUNT_DIALOG_STATE_20260605_RECCMP_WIP
#define OTWIN_ENABLE_CREATE_INIT_HUNT_DIALOG_STATE_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_CREATE_INIT_HUNT_DIALOG_STATE_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* (__stdcall *OtLoadCursorProc_004122b0_20260605)(
    void* instance,
    const void* cursor_name);
typedef void* (__stdcall *OtGlobalAllocProc_004122b0_20260605)(
    unsigned int flags,
    unsigned long bytes);
typedef void* (__stdcall *OtGlobalLockProc_004122b0_20260605)(void* handle);
typedef void* (__stdcall *OtFindResourceProc_004122b0_20260605)(
    void* module,
    const void* resource_name,
    const void* resource_type);
typedef void* (__stdcall *OtLoadResourceProc_004122b0_20260605)(
    void* module,
    void* resource_info);
typedef void* (__stdcall *OtLockResourceProc_004122b0_20260605)(
    void* resource_data);

extern "C" OtLoadCursorProc_004122b0_20260605
    PTR_LoadCursorA_004122b0_20260605 = 0;
extern "C" OtGlobalAllocProc_004122b0_20260605
    PTR_GlobalAlloc_004122b0_20260605 = 0;
extern "C" OtGlobalLockProc_004122b0_20260605
    PTR_GlobalLock_004122b0_20260605 = 0;
extern "C" OtFindResourceProc_004122b0_20260605
    PTR_FindResourceA_004122b0_20260605 = 0;
extern "C" OtLoadResourceProc_004122b0_20260605
    PTR_LoadResource_004122b0_20260605 = 0;
extern "C" OtLockResourceProc_004122b0_20260605
    PTR_LockResource_004122b0_20260605 = 0;

extern "C" void* DAT_004390ac;
extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern void* __cdecl operator new(unsigned int bytes);

#pragma pack(push, 1)
struct OtJourneyState_004122b0_20260605 {
    char reserved_000[0x9c];
    short bullets_available;
    char reserved_09e[0x9c];
    short hunt_region;
};

struct OtHuntSpawnTable_004122b0_20260605 {
    char reserved_000[0x1a];
    short spawn_probabilities[0x200];
};

struct OtPositionedBitmap_004122b0_20260605 {
    char bytes[0x28];

    OtPositionedBitmap_004122b0_20260605();
    ~OtPositionedBitmap_004122b0_20260605();
};

struct OtHuntSpriteBlitter_004122b0_20260605 {
    char bytes[0x38];

    OtHuntSpriteBlitter_004122b0_20260605();
};

struct OtCreateInitHuntDialogState_004122b0_20260605_ReccmpP1 {
    int meat_total;
    void* sprite_backing_handle;
    void* sprite_backing_pixels;
    int kept_meat_total;
    int shots_fired;
    int bullets_available;
    void* target_resources[8];
    void* target_pixels[8];
    void* projectile_resource;
    void* projectile_pixels;
    int target_types[4];
    int hunt_scene_flip;
    int projectile_slope;
    int projectile_intercept;
    unsigned long last_spawn_tick;
    void* sound_resources[5];
    void* sound_pixels[5];
    int paint_ready;
    int round_active;
    int cursor_zone;
    int command_pressed;
    void* paint_dc;
    OtPositionedBitmap_004122b0_20260605 next_button;
    OtPositionedBitmap_004122b0_20260605 start_button;
    OtPositionedBitmap_004122b0_20260605 action_button;
    OtPositionedBitmap_004122b0_20260605 disabled_button;
    unsigned long last_shot_tick;
    int scene_frame;
    int scene_resource_id;
    int shot_x;
    int shot_y;
    void* default_cursor;
    void* hunt_cursor;
    void* background_bitmap;
    OtHuntSpriteBlitter_004122b0_20260605* sprite_slots[20];

    OtCreateInitHuntDialogState_004122b0_20260605_ReccmpP1();
    ~OtCreateInitHuntDialogState_004122b0_20260605_ReccmpP1();

    int OtChooseHuntSceneResourceIdDependency_004122b0_20260605();
};
#pragma pack(pop)

extern "C" OtJourneyState_004122b0_20260605* g_journeyState;
extern "C" OtHuntSpawnTable_004122b0_20260605* DAT_0043a094;

extern "C" void* __fastcall OtInitPositionedBitmap_RealCpp(
    OtPositionedBitmap_004122b0_20260605* bitmap);
extern "C" int __cdecl OtChooseHuntSceneResourceId_00012ee0_SemanticAlt6_RealCpp();

#pragma optimize("s", off)
#pragma optimize("t", on)

OtPositionedBitmap_004122b0_20260605::
OtPositionedBitmap_004122b0_20260605()
{
    OtInitPositionedBitmap_RealCpp(this);
}

OtPositionedBitmap_004122b0_20260605::
~OtPositionedBitmap_004122b0_20260605()
{
}

OtHuntSpriteBlitter_004122b0_20260605::
OtHuntSpriteBlitter_004122b0_20260605()
{
}

OtCreateInitHuntDialogState_004122b0_20260605_ReccmpP1::
~OtCreateInitHuntDialogState_004122b0_20260605_ReccmpP1()
{
}

int OtCreateInitHuntDialogState_004122b0_20260605_ReccmpP1::
OtChooseHuntSceneResourceIdDependency_004122b0_20260605()
{
    return OtChooseHuntSceneResourceId_00012ee0_SemanticAlt6_RealCpp();
}

OtCreateInitHuntDialogState_004122b0_20260605_ReccmpP1::
OtCreateInitHuntDialogState_004122b0_20260605_ReccmpP1()
{
    int selected_targets[4];
    short target_table[10];
    short* spawn_row;
    int* selected_write;
    int* selected_scan;
    int* selected_read;
    void** resource_cursor;
    int* target_type_cursor;
    int roll;
    int rejected;
    int index;
    unsigned int scene_resource;
    void* resource_info;
    void* resource_data;
    register OtLoadCursorProc_004122b0_20260605 load_cursor;

    index = 0;
    resource_cursor = (void**)sprite_slots;
    do {
        *resource_cursor = 0;
        ++resource_cursor;
        ++index;
    } while (index < 20);

    background_bitmap = 0;
    kept_meat_total = 0;
    shots_fired = 0;

    if (g_journeyState->bullets_available >= 20) {
        bullets_available = 20;
    } else {
        bullets_available = g_journeyState->bullets_available;
    }

    scene_frame = 0;
    scene_resource_id = OtChooseHuntSceneResourceIdDependency_004122b0_20260605();
    hunt_scene_flip = OtRandomBelow_RealCpp(2);
    load_cursor = PTR_LoadCursorA_004122b0_20260605;
    last_shot_tick = 0;
    hunt_cursor = load_cursor(DAT_004390ac, (const void*)0x0960);
    last_spawn_tick = 0;
    default_cursor = load_cursor(0, (const void*)0x7f00);

    sprite_backing_handle =
        PTR_GlobalAlloc_004122b0_20260605(0x40, 50000);
    sprite_backing_pixels =
        PTR_GlobalLock_004122b0_20260605(sprite_backing_handle);

    sound_resources[0] = 0;
    resource_info = PTR_FindResourceA_004122b0_20260605(
        DAT_004390ac,
        (const void*)0x09c4,
        (const void*)0x000a);
    resource_data = PTR_LoadResource_004122b0_20260605(
        DAT_004390ac,
        resource_info);
    sound_resources[0] = resource_data;
    sound_pixels[0] = PTR_LockResource_004122b0_20260605(resource_data);

    sound_resources[1] = 0;
    resource_info = PTR_FindResourceA_004122b0_20260605(
        DAT_004390ac,
        (const void*)0x09c5,
        (const void*)0x000a);
    resource_data = PTR_LoadResource_004122b0_20260605(
        DAT_004390ac,
        resource_info);
    sound_resources[1] = resource_data;
    sound_pixels[1] = PTR_LockResource_004122b0_20260605(resource_data);

    sound_resources[2] = 0;
    resource_info = PTR_FindResourceA_004122b0_20260605(
        DAT_004390ac,
        (const void*)0x09c6,
        (const void*)0x000a);
    resource_data = PTR_LoadResource_004122b0_20260605(
        DAT_004390ac,
        resource_info);
    sound_resources[2] = resource_data;
    sound_pixels[2] = PTR_LockResource_004122b0_20260605(resource_data);

    sound_resources[3] = 0;
    resource_info = PTR_FindResourceA_004122b0_20260605(
        DAT_004390ac,
        (const void*)0x09c7,
        (const void*)0x000a);
    resource_data = PTR_LoadResource_004122b0_20260605(
        DAT_004390ac,
        resource_info);
    sound_resources[3] = resource_data;
    sound_pixels[3] = PTR_LockResource_004122b0_20260605(resource_data);

    resource_info = PTR_FindResourceA_004122b0_20260605(
        DAT_004390ac,
        (const void*)0x09c8,
        (const void*)0x000a);
    resource_data = PTR_LoadResource_004122b0_20260605(
        DAT_004390ac,
        resource_info);
    sound_resources[4] = resource_data;
    sound_pixels[4] = PTR_LockResource_004122b0_20260605(resource_data);

    projectile_resource = 0;
    resource_info = PTR_FindResourceA_004122b0_20260605(
        DAT_004390ac,
        (const void*)0x0898,
        (const void*)0x000a);
    resource_data = PTR_LoadResource_004122b0_20260605(
        DAT_004390ac,
        resource_info);
    projectile_resource = resource_data;
    *((void* volatile*)&projectile_pixels) =
        PTR_LockResource_004122b0_20260605(resource_data);

    target_table[0] = 2;
    target_table[1] = 3;
    target_table[2] = 10;
    spawn_row = &DAT_0043a094->spawn_probabilities[
        g_journeyState->hunt_region * 11];
    target_table[3] = 0;
    target_table[4] = 1;
    selected_write = selected_targets;
    target_table[5] = 6;
    target_table[6] = 4;
    target_table[7] = 5;
    selected_targets[0] = -1;
    target_table[8] = 7;
    target_table[9] = 9;
    selected_targets[1] = -1;
    selected_targets[2] = -1;
    selected_targets[3] = -1;

    do {
        roll = OtRandomBelow_RealCpp(10);
        rejected = 0;
        selected_scan = selected_targets;
        do {
            if (*selected_scan == roll) {
                rejected = 1;
            }
            ++selected_scan;
        } while (selected_scan < selected_targets + 4);

        scene_resource = (unsigned int)scene_resource_id;
        if (scene_resource >= 0x4b1e &&
            ((scene_resource < 0x4b3c || scene_resource >= 0x4b46) &&
             scene_resource < 0x4b50) &&
            roll == 2) {
            rejected = 1;
        }

        if (!rejected && spawn_row[target_table[roll]] != 0) {
            *selected_write = roll;
            ++selected_write;
        }
    } while (selected_write < selected_targets + 4);

    target_type_cursor = target_types;
    resource_cursor = target_resources;
    selected_read = selected_targets;
    do {
        *resource_cursor = 0;
        roll = *selected_read;
        resource_info = PTR_FindResourceA_004122b0_20260605(
            DAT_004390ac,
            (const void*)(roll + 2000),
            (const void*)0x000a);
        resource_data = PTR_LoadResource_004122b0_20260605(
            DAT_004390ac,
            resource_info);
        *resource_cursor = resource_data;
        resource_cursor[8] = PTR_LockResource_004122b0_20260605(resource_data);
        resource_cursor[1] = 0;
        resource_info = PTR_FindResourceA_004122b0_20260605(
            DAT_004390ac,
            (const void*)(roll + 0x0834),
            (const void*)0x000a);
        resource_data = PTR_LoadResource_004122b0_20260605(
            DAT_004390ac,
            resource_info);
        resource_cursor[1] = resource_data;
        resource_cursor[9] = PTR_LockResource_004122b0_20260605(resource_data);
        *target_type_cursor = roll;
        ++target_type_cursor;
        ++selected_read;
        resource_cursor += 2;
    } while (selected_read < selected_targets + 4);

    index = 0;
    do {
        sprite_slots[index] = new OtHuntSpriteBlitter_004122b0_20260605;
        ++index;
    } while (index < 20);
}

#pragma optimize("", on)

#endif
