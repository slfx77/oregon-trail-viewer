// Source-shape probes for compact hunt loop/projectile helpers.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef long LPARAM;
typedef unsigned int WPARAM;
typedef int BOOL;
typedef void* HWND;
typedef void* HACCEL;

struct OtPoint_00414ba0_Shape {
    long x;
    long y;
};

struct OtMsg_00414ba0_Shape {
    HWND hwnd;
    UINT message;
    WPARAM wParam;
    LPARAM lParam;
    DWORD time;
    OtPoint_00414ba0_Shape pt;
};

#pragma pack(push, 1)
struct HuntSprite_00414450_Shape {
    DWORD last_tick;
    DWORD tick_interval;
    char reserved_008[0x12];
    short direction;
    char reserved_01c[0x02];
    short state;
    char reserved_020[0x08];
    short x;
    short y;
};

struct HuntRuntimeState_00414ba0_Shape {
    int redraw_pending;
    char reserved_004[0x70];
    int projectile_slope;
    int projectile_intercept;
    char reserved_07c[0x2c];
    int active_round;
    int round_running;
    char reserved_0b0[0x04];
    int round_done;
    void* render_context;
    char reserved_0bc[0xac];
    int projectile_x;
    int projectile_y;
    char reserved_170[0x0c];
    HuntSprite_00414450_Shape* sprite_slots[20];

    int OtRunHuntRoundLoopAlt1_00414ba0_RealCpp(HWND dialog);
    void OtAdvanceHuntProjectileAlt1_00414450_RealCpp(void* render_context);

    void OtSpawnRandomHuntTargetDependency_00414ba0();
    void OtAdvanceHuntTargetsDependency_00414ba0(void* render_context);
    void OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450(
        void* render_context,
        int slot);
    void OtResolveHuntShotHitDependency_00414450();
    void OtRemoveHuntSpriteSlotDependency_00414450(int slot);
    void OtRedrawHuntSpriteSlotDependency_00414450(
        void* render_context,
        int slot);
};
#pragma pack(pop)

extern "C" __declspec(dllimport) DWORD __stdcall timeGetTime();
extern "C" __declspec(dllimport) BOOL __stdcall PeekMessageA(
    OtMsg_00414ba0_Shape* message,
    HWND window,
    UINT first_message,
    UINT last_message,
    UINT remove_message);
extern "C" __declspec(dllimport) int __stdcall TranslateAcceleratorA(
    HWND window,
    HACCEL accelerator,
    OtMsg_00414ba0_Shape* message);
extern "C" __declspec(dllimport) BOOL __stdcall IsDialogMessageA(
    HWND dialog,
    OtMsg_00414ba0_Shape* message);
extern "C" __declspec(dllimport) BOOL __stdcall TranslateMessage(
    const OtMsg_00414ba0_Shape* message);
extern "C" __declspec(dllimport) long __stdcall DispatchMessageA(
    const OtMsg_00414ba0_Shape* message);

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "user32.lib")

// Canonical storage is owned by app/app_option_state_runtime.cpp.
extern "C" int DAT_004390e4;
extern "C" HACCEL DAT_004390b4 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

void HuntRuntimeState_00414ba0_Shape::OtSpawnRandomHuntTargetDependency_00414ba0()
{
}

void HuntRuntimeState_00414ba0_Shape::OtAdvanceHuntTargetsDependency_00414ba0(
    void*)
{
}

void HuntRuntimeState_00414ba0_Shape::
    OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450(void*, int)
{
}

void HuntRuntimeState_00414ba0_Shape::OtResolveHuntShotHitDependency_00414450()
{
}

void HuntRuntimeState_00414ba0_Shape::OtRemoveHuntSpriteSlotDependency_00414450(
    int)
{
}

void HuntRuntimeState_00414ba0_Shape::OtRedrawHuntSpriteSlotDependency_00414450(
    void*,
    int)
{
}

int HuntRuntimeState_00414ba0_Shape::OtRunHuntRoundLoopAlt1_00414ba0_RealCpp(
    HWND dialog)
{
    DWORD (__stdcall *time_get_time)();
    DWORD start_tick;
    int result;
    OtMsg_00414ba0_Shape message;

    redraw_pending = 0;
    result = 1;
    time_get_time = timeGetTime;
    start_tick = time_get_time();
    while (round_done == 0) {
        if (PeekMessageA(&message, 0, 0, 0, 0) != 0) {
            if (message.message == 0x12) {
                result = 0;
                round_done = 1;
            } else {
                PeekMessageA(&message, 0, 0, 0, 1);
                if (TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message) == 0 &&
                    IsDialogMessageA(dialog, &message) == 0) {
                    TranslateMessage(&message);
                    DispatchMessageA(&message);
                }
            }
        } else {
            if (round_running == 1) {
                if (time_get_time() - start_tick >=
                    static_cast<DWORD>(DAT_004390e4 * 1000)) {
                    round_done = 1;
                }
                if (round_running == 1) {
                    if (active_round == 1) {
                        OtSpawnRandomHuntTargetDependency_00414ba0();
                    }
                }
            }

            if (active_round == 1 && round_running == 1) {
                time_get_time();
                OtAdvanceHuntProjectileAlt1_00414450_RealCpp(render_context);
                OtAdvanceHuntTargetsDependency_00414ba0(render_context);
                OtAdvanceHuntProjectileAlt1_00414450_RealCpp(render_context);
            }
        }
    }

    return result;
}

void HuntRuntimeState_00414ba0_Shape::OtAdvanceHuntProjectileAlt1_00414450_RealCpp(
    void* draw_context)
{
    int slot;
    int projectile_slot;
    HuntSprite_00414450_Shape* sprite;
    DWORD now;
    int x;
    int y;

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
    x = static_cast<int>(sprite->x);
    y = static_cast<int>(sprite->y);
    switch (sprite->direction) {
    case 0:
        y -= 8;
        if (y < projectile_y) {
            OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450(
                draw_context,
                projectile_slot);
            OtResolveHuntShotHitDependency_00414450();
            OtRemoveHuntSpriteSlotDependency_00414450(projectile_slot);
            return;
        }
        break;
    case 1:
        x -= 8;
        y = projectile_intercept + (projectile_slope * x) / 1000;
        if (x < projectile_x) {
            OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450(
                draw_context,
                projectile_slot);
            OtResolveHuntShotHitDependency_00414450();
            OtRemoveHuntSpriteSlotDependency_00414450(projectile_slot);
            return;
        }
        break;
    case 2:
    case 3:
        y -= 8;
        x = ((y - projectile_intercept) * 1000) / projectile_slope;
        if (y < projectile_y) {
            OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450(
                draw_context,
                projectile_slot);
            OtResolveHuntShotHitDependency_00414450();
            OtRemoveHuntSpriteSlotDependency_00414450(projectile_slot);
            return;
        }
        break;
    case 4:
        x += 8;
        y = projectile_intercept + (projectile_slope * x) / 1000;
        if (projectile_x < x) {
            OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450(
                draw_context,
                projectile_slot);
            OtResolveHuntShotHitDependency_00414450();
            OtRemoveHuntSpriteSlotDependency_00414450(projectile_slot);
            return;
        }
        break;
    default:
        OtRedrawHuntSceneWithoutSpriteSlotDependency_00414450(
            draw_context,
            projectile_slot);
        OtRemoveHuntSpriteSlotDependency_00414450(projectile_slot);
        return;
    }

    sprite->x = static_cast<short>(x);
    sprite_slots[projectile_slot]->y = static_cast<short>(y);
    OtRedrawHuntSpriteSlotDependency_00414450(draw_context, projectile_slot);
}

#pragma optimize("", on)
