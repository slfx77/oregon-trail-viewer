// Reconstructed OTWIN32 hunting sprite lifecycle and hit handling.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfiftyfirst_hunt_sprite_lifecycle_decompile.c
// - tools/ghidra/otwin32/output/onehundredfiftyfirst_hunt_sprite_lifecycle_neighborhood.txt
//
// Status:
// - Source notes only. This file is not part of the build.
// - Names describe recovered behavior, not final C++ ABI or structure layout.

namespace otwin::reconstructed::hunt {

// HuntState fields observed so far:
// - +0x04/+0x08: shared GlobalAlloc scratch buffer and locked pointer, size 50000.
// - +0x0c: aggregate meat pounds collected in the round.
// - +0x10: bullets fired in the round.
// - +0x14: bullets available this round, capped to 20.
// - +0x18..+0x37: four selected target resource-handle pairs.
// - +0x38..+0x57: locked left/right target sprite-sheet pointers.
// - +0x58/+0x5c: projectile sprite RCDATA handle/pointer, resource 0x898.
// - +0x60..+0x6f: four selected target type ids.
// - +0x74/+0x78: projectile slope/intercept for diagonal shots.
// - +0x7c: last spawn timestamp, used for a 300 ms spawn cooldown.
// - +0x80..+0x90: five embedded sound RCDATA handles, resources 0x9c4..0x9c8.
// - +0x94..+0xa4: locked sound RCDATA pointers.
// - +0x15c: last-shot timestamp; target movement is sped up while non-zero.
// - +0x160/+0x164: hunt scene variant offset and base resource id.
// - +0x168/+0x16c: current shot target x/y.
// - +0x170/+0x174: system/default cursor and custom hunt cursor.
// - +0x178: RawIndexedBitmap used as the blitted hunt background.
// - +0x17c..+0x1cb: ordered active SpriteBlitter pointer list, 20 entries.

// Hunt SpriteBlitter fields observed in this subsystem:
// - +0x00: last update timestamp.
// - +0x04: per-state update interval in ms.
// - +0x08: source sprite-sheet pointer.
// - +0x0c: current frame.
// - +0x0e: frame/column count used by sprite stride.
// - +0x10: transparent palette index, set to 0xe1 for hunt sprites.
// - +0x1a: direction/flip flag for animals, trajectory mode for projectile.
// - +0x1c: target type id; projectile uses 99.
// - +0x1e: state: 0 inactive, 1 moving, 4/6 alternate behavior, 5 hit/falling, 99 projectile.
// - +0x28/+0x2a: x/y.
// - +0x2c/+0x2e: width/height.
// - +0x34: fall/remove y threshold for some target classes.
// - +0x36: draw-order key used to sort the active list.

// 004122b0
//
// Initializes hunt state, including:
// - four generic positioned bitmap slots,
// - the active sprite pointer list,
// - the 50000-byte shared sprite/backdrop scratch buffer,
// - shot/counter fields,
// - the hunt scene/background resource id,
// - five embedded sound resources 0x9c4..0x9c8,
// - projectile sprite resource 0x898,
// - four target sprite-sheet pairs selected from resource ids 2000+type and 0x834+type,
// - twenty SpriteBlitter allocations for active targets/projectiles.
void OtCreateInitHuntDialogState(/* HuntState* state */)
{
    // state->meat_pounds = 0;
    // state->bullets_fired = 0;
    // state->bullets_available = min(journey->bullets, 20);
    // state->scene_base_resource = OtChooseHuntSceneResourceId();
    // state->alternate_scene_variant = OtRandomBelow(2);
    //
    // state->custom_cursor = LoadCursorA(resource_module, MAKEINTRESOURCEA(0x960));
    // state->default_cursor = LoadCursorA(nullptr, IDC_ARROW);
    // state->scratch_handle = GlobalAlloc(GMEM_ZEROINIT, 50000);
    // state->scratch_pixels = GlobalLock(state->scratch_handle);
    //
    // load sound RCDATA resources 0x9c4..0x9c8 into +0x94..+0xa4.
    // load projectile RCDATA resource 0x898 into +0x5c.
    //
    // Select four allowed target classes from the current route/hunt table,
    // excluding duplicates and scene-disallowed target type 2 in some scenes.
    // For each selected class:
    //   left_sheet = LockResource(Find/LoadResource(2000 + type, RT_RCDATA));
    //   right_sheet = LockResource(Find/LoadResource(0x834 + type, RT_RCDATA));
    //
    // Allocate and initialize 20 SpriteBlitter records.
}

// 00412730
//
// Stops hunt sounds and releases every object created by
// OtCreateInitHuntDialogState.
void OtDestroyHuntDialogState(/* HuntState* state */)
{
    // sndPlaySoundA(nullptr, 0);
    // for each active sprite allocation:
    //   OtFreeSpriteBlitter(sprite);
    //   free_object(sprite);
    // free selected target sheet resources.
    // free sound resources 0x9c4..0x9c8 and projectile resource 0x898.
    // GlobalUnlock/GlobalFree scratch buffer.
    // DestroyCursor(custom hunt cursor).
    // OtFreeRawIndexedBitmap(background);
}

// 00412ee0
//
// Chooses the hunt background family. The returned resource ids are in the
// hunt raw-image range rooted at 0x4b00, with families including 0x4b00,
// 0x4b28, 0x4b32, 0x4b46, 0x4b50, and 0x4b5a. If the current snow/weather
// flag at journey offset +0x56 is nonzero, the selected base receives +3.
int OtChooseHuntSceneResourceId()
{
    // Uses journey region/weather fields at DAT_00439d58 +0x8e, +0x56, +0x54
    // and the DAT_00439108 feature flag also seen in the audio path.
    // Low-capability mode narrows selection to 0x4b00 or 0x4b5a.
    return 0;
}

// 004128c0
//
// Reads the current route/hunt probability table to decide whether one target
// type may spawn. The probability is scaled down when the party is close to the
// next distance threshold, and target class 5 is blocked below a recovered
// journey metric of 400.
bool OtRollHuntTargetSpawnChance(/* int target_type */)
{
    // probability = route_table[target_type_remap[target_type]];
    // scale = 10, 5, or 1 from journey distance delta.
    // return OtRandomBelow(100) < probability * scale;
    return false;
}

// 004129d0
//
// Spawns one active hunt target if at least 300 ms have elapsed since the last
// spawn, the target passes its probability roll, and the active list has room.
void OtSpawnRandomHuntTarget(/* HuntState* state */)
{
    // target_type = state->selected_target_types[OtRandomBelow(4)];
    // side_variant = OtRandomBelow(2);
    // if (timeGetTime() - state->last_spawn_timestamp < 300) return;
    // if (!OtRollHuntTargetSpawnChance(target_type)) return;
    //
    // Select x/y, width/height, frame-count, update interval, and draw order
    // from recovered per-target constant tables.
    // slot = OtAllocateOrderedHuntSpriteSlot(draw_order_key);
    // if (slot == -1) return;
    //
    // sprite->state = 1;
    // sprite->source_pixels = selected left/right sprite sheet;
    // sprite->transparent_index = 0xe1;
    // sprite->target_type = target_type;
    // sprite->x = either -60 or 640 based on direction.
    // sprite->horizontal_flip = direction;
    // OtResetSpriteBlitterBitmapInfo(sprite);
}

// 00412dd0
//
// Inserts one inactive SpriteBlitter into the ordered active list. Normal target
// spawns are rejected when too many active entries or too many moving animals
// already exist; projectile insertion passes draw_order_key 0 and bypasses that
// non-projectile limit.
int OtAllocateOrderedHuntSpriteSlot(/* HuntState* state, int draw_order_key */)
{
    // Count active slots and state==1 moving target slots.
    // if ((active_count > 17 || moving_count > 3) && draw_order_key != 0) return -1;
    // Shift pointer entries to preserve draw-order sorting around +0x36.
    return -1;
}

// 00412ea0
//
// Removes a sprite pointer from the ordered active list by compacting later
// pointers forward, then marks the recycled SpriteBlitter inactive.
void OtRemoveHuntSpriteSlot(/* HuntState* state, int slot */)
{
    // recycled = state->active_sprites[slot];
    // shift state->active_sprites[slot + 1..19] left.
    // state->active_sprites[19] = recycled;
    // recycled->state = 0;
}

// 00413030
//
// Applies scene-specific pathing and boundary logic after a target moves.
// Many constants are hard-coded per background resource id. The rules either:
// - flip a target's direction when it enters a lane/obstacle boundary,
// - remove it when it exits the valid scene bounds,
// - or allow the caller to redraw it.
bool OtAdvanceHuntTargetPathing(/* HuntState* state, int slot */)
{
    // active_scene = state->scene_variant_offset + state->scene_base_resource;
    // switch/range checks against resource ids such as 0x4b1e, 0x4b28, 0x4b46.
    // if target crosses offscreen x limits (-0x51 or 0x295), remove slot.
    return false;
}

// 004138d0
//
// Checks whether a hit/falling animal should disappear when it lands in an
// occluded region of the current hunt background rather than leaving a carcass
// visible. The same per-scene lane constants as pathing are reused.
bool OtShouldRemoveFallingHuntTarget(/* HuntState* state, int slot */)
{
    // return scene_specific_ground_or_occlusion_test(sprite->x, sprite->y + sprite->height);
    return false;
}

// 00414340
//
// Rebuilds the dirty sprite buffer for one hunt slot and blits it to the hunt
// window. This funnels through the shared sprite primitive path:
// extract background -> composite active sprites -> StretchDIBits.
void OtRedrawHuntSpriteSlot(/* HuntState* state, HDC dc, int slot */)
{
    // OtExtractSpriteRegionToBuffer(state->active_sprites[slot], state->background, state->scratch_pixels);
    // composite active sprites into the scratch buffer.
    // OtBlitSpriteBuffer(state->active_sprites[slot], dc, state->background, state->scratch_pixels);
}

// 004143c0
//
// Same redraw path as OtRedrawHuntSpriteSlot, but omits one sprite from the
// composite pass. It is used before projectile removal and before deleting
// targets whose falling animation should disappear behind scenery.
void OtRedrawHuntSceneWithoutSpriteSlot(/* HuntState* state, HDC dc, int omitted_slot */)
{
    // Extract the omitted sprite's background region.
    // Composite every active sprite except omitted_slot.
    // Blit the refreshed region.
}

// 00414450
//
// Advances the active projectile sprite. The projectile starts at the recovered
// muzzle/origin point around x=0x121,y=0x122 and moves eight pixels per update
// along one of five trajectory modes. When it crosses the stored shot target
// coordinate, it redraws/removes the projectile and calls OtResolveHuntShotHit.
void OtAdvanceHuntProjectile(/* HuntState* state, HDC dc */)
{
    // Find state==99 projectile slot.
    // If the projectile's update interval has elapsed:
    //   update x/y according to mode.
    //   if projectile crossed target x/y:
    //       OtRedrawHuntSceneWithoutSpriteSlot(state, dc, projectile_slot);
    //       OtResolveHuntShotHit(state);
    //       OtRemoveHuntSpriteSlot(state, projectile_slot);
    //   else OtRedrawHuntSpriteSlot(state, dc, projectile_slot);
}

// 00414620
//
// Handles a click-to-fire action. The raw click is adjusted by -30 x and -20 y
// before bounds checks. If bullets remain and no projectile is active, a
// projectile sprite is inserted at draw-order key 0, a trajectory mode is
// selected, bullet counters are updated, and the shot sound plays.
void OtHandleHuntShot(/* HuntState* state */)
{
    // shot_y -= 0x1e;
    // shot_x -= 0x14;
    // if outside recovered bounds, return.
    // if bullets_available == 0: play empty/no-ammo sound at +0x98.
    // if a state==99 projectile already exists: return.
    //
    // projectile->state = 99;
    // projectile->source_pixels = state->projectile_pixels;
    // projectile->width = 5;
    // projectile->height = 5;
    // projectile->transparent_index = 0xe1;
    // projectile->x = 0x121;
    // projectile->y = 0x122;
    // projectile->trajectory_mode = compute from shot vector.
    //
    // Existing target states 4 and 6 are forced back to moving state 1.
    // play shot sound at +0x94.
    // --bullets_available;
    // ++bullets_fired;
    // last_shot_timestamp = timeGetTime();
}

// 00414860
//
// Resolves the final projectile hit test. The routine walks active sprites
// behind the projectile from front to back, checks whether the shot point lands
// in a target's bounds, and samples the target sprite at local `(x + 2, y + 2)`.
// A hit requires a non-missing, non-transparent palette index.
void OtResolveHuntShotHit(/* HuntState* state */)
{
    // Ignore target type 2 for hit conversion in this pass.
    // On hit against state 1, 4, or 6:
    //   target->frame = recovered hit-start frame for target type.
    //   target->state = 5; // hit/falling
    //   target->fall_remove_y = target->y + recovered per-type offset.
    //   if target_type > 7, set alternate fall limit from y.
    //
    // Add randomized meat directly to state->meat_pounds:
    //   state->meat_pounds += base_meat[target_type] + OtRandomBelow(random_meat[target_type]);
    //
    // For target types < 8, play one of two embedded hit sounds:
    //   target types 0, 1, and 5 use +0xa0; other small targets use +0x9c.
}

// 00413d20
//
// Advances all active hunt targets. Moving animals animate frames, move
// horizontally, may randomly switch between state 1 and alternate behavior
// states 4/6, and are path-clipped by OtAdvanceHuntTargetPathing. Hit/falling
// targets run a separate fall path and either land with a sound or are removed
// if OtShouldRemoveFallingHuntTarget says they disappeared behind scenery.
void OtAdvanceHuntTargets(/* HuntState* state, HDC dc */)
{
    // If last_shot_timestamp is older than 20 seconds, clear it.
    // For each active non-projectile sprite whose interval has elapsed:
    //   advance frame/state/motion.
    //   redraw changed region.
    //   call OtAdvanceHuntProjectile during list traversal.
}

// 00414ba0
//
// Blocking hunt round loop. It pumps dialog messages; while the hunt is active,
// it spawns targets, advances the projectile, advances targets, and advances
// the projectile again. The round ends when the elapsed time reaches
// DAT_004390e4 seconds or the dialog posts the done flag.
bool OtRunHuntRoundLoop(/* HuntState* state, HWND dialog */)
{
    // start_time = timeGetTime();
    // while (!state->done) {
    //   if (!PeekMessageA(...)) {
    //     if (state->active && elapsed >= DAT_004390e4 * 1000) state->done = true;
    //     if (state->running) OtSpawnRandomHuntTarget(state);
    //     if (state->running && state->active) {
    //       OtAdvanceHuntProjectile(state, dc);
    //       OtAdvanceHuntTargets(state, dc);
    //       OtAdvanceHuntProjectile(state, dc);
    //     }
    //   } else pump dialog/accelerator messages.
    // }
    return false;
}

}  // namespace otwin::reconstructed::hunt
