// Manifest-selected semantic recovery candidate for
// OtAdvanceHuntProjectile @ 00414450.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef unsigned long DWORD;

#pragma pack(push, 1)
struct HuntProjectileSprite_00414450_20260603 {
    DWORD last_tick;
    DWORD tick_interval;
    char reserved_008[0x12];
    unsigned short trajectory_mode;
    char reserved_01c[0x02];
    short state;
    char reserved_020[0x08];
    short x;
    short y;
};

struct HuntRuntimeState_00414450_20260603 {
    char reserved_000[0x74];
    int projectile_slope;
    int projectile_intercept;
    char reserved_07c[0xec];
    int shot_x;
    int shot_y;
    char reserved_170[0x0c];
    HuntProjectileSprite_00414450_20260603* sprite_slots[20];

    void OtAdvanceHuntProjectile_00014450_20260603_RealCpp(void* draw_context);

    void OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450_20260603(
        void* draw_context,
        int slot);
    void OtResolveHuntShotHitDependency_00414450_20260603();
    void OtRemoveHuntSpriteSlotDependency_00414450_20260603(int slot);
    void OtRedrawHuntSpriteSlotDependency_00414450_20260603(
        void* draw_context,
        int slot);
};
#pragma pack(pop)

extern "C" __declspec(dllimport) DWORD __stdcall timeGetTime();

#pragma comment(lib, "winmm.lib")

#pragma optimize("s", off)
#pragma optimize("t", on)

void HuntRuntimeState_00414450_20260603::
    OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450_20260603(void*, int)
{
}

void HuntRuntimeState_00414450_20260603::
    OtResolveHuntShotHitDependency_00414450_20260603()
{
}

void HuntRuntimeState_00414450_20260603::
    OtRemoveHuntSpriteSlotDependency_00414450_20260603(int)
{
}

void HuntRuntimeState_00414450_20260603::
    OtRedrawHuntSpriteSlotDependency_00414450_20260603(void*, int)
{
}

void HuntRuntimeState_00414450_20260603::
    OtAdvanceHuntProjectile_00014450_20260603_RealCpp(void* draw_context)
{
    int slot;
    int projectile_slot;
    HuntProjectileSprite_00414450_20260603* sprite;
    DWORD now;
    unsigned short trajectory_mode;
    short* projectile_x_cell;
    int projectile_x;
    int projectile_y;

    projectile_slot = -1;
    slot = 0;
    do {
        short state = sprite_slots[slot]->state;
        if (state == 0) {
            break;
        }
        if (state == 99) {
            projectile_slot = slot;
        }
        ++slot;
    } while (slot < 19);

    if (projectile_slot == -1) {
        return;
    }

    now = timeGetTime();
    sprite = sprite_slots[projectile_slot];
    if (now - sprite->last_tick < sprite->tick_interval) {
        return;
    }

    sprite->last_tick = now;
    sprite = sprite_slots[projectile_slot];
    trajectory_mode = sprite->trajectory_mode;
    projectile_x_cell = &sprite->x;
    projectile_x = *projectile_x_cell;
    projectile_y = sprite->y;

    switch (trajectory_mode) {
    case 0:
        projectile_y -= 8;
        if (projectile_y < shot_y) {
            OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450_20260603(
                draw_context,
                projectile_slot);
            OtResolveHuntShotHitDependency_00414450_20260603();
            OtRemoveHuntSpriteSlotDependency_00414450_20260603(projectile_slot);
            return;
        }
        break;

    case 1:
        projectile_x -= 8;
        projectile_y =
            projectile_intercept + (projectile_slope * projectile_x) / 1000;
        if (projectile_x < shot_x) {
            OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450_20260603(
                draw_context,
                projectile_slot);
            OtResolveHuntShotHitDependency_00414450_20260603();
            OtRemoveHuntSpriteSlotDependency_00414450_20260603(projectile_slot);
            return;
        }
        break;

    case 2:
    case 3:
        projectile_y -= 8;
        projectile_x =
            ((projectile_y - projectile_intercept) * 1000) / projectile_slope;
        if (projectile_y < shot_y) {
            OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450_20260603(
                draw_context,
                projectile_slot);
            OtResolveHuntShotHitDependency_00414450_20260603();
            OtRemoveHuntSpriteSlotDependency_00414450_20260603(projectile_slot);
            return;
        }
        break;

    case 4:
        projectile_x += 8;
        projectile_y =
            projectile_intercept + (projectile_slope * projectile_x) / 1000;
        if (shot_x < projectile_x) {
            OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450_20260603(
                draw_context,
                projectile_slot);
            OtResolveHuntShotHitDependency_00414450_20260603();
            OtRemoveHuntSpriteSlotDependency_00414450_20260603(projectile_slot);
            return;
        }
        break;

    default:
        OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450_20260603(
            draw_context,
            projectile_slot);
        OtRemoveHuntSpriteSlotDependency_00414450_20260603(projectile_slot);
        return;
    }

    *projectile_x_cell = (short)projectile_x;
    sprite_slots[projectile_slot]->y = (short)projectile_y;
    OtRedrawHuntSpriteSlotDependency_00414450_20260603(
        draw_context,
        projectile_slot);
}

#pragma optimize("", on)
