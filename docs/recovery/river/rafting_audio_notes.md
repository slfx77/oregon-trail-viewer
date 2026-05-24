// Reconstructed OTWIN32 rafting and river-crossing audio behavior.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfortyseventh_audio_labeled_decompile.c
// - tools/ghidra/otwin32/output/onehundredfortyninth_audio_entrypoints_labeled_decompile.c
// - tools/ghidra/otwin32/output/onehundredfortyseventh_audio_neighborhood.txt
//
// Status:
// - Source notes only. This file is not part of the build.

namespace otwin::reconstructed::river {

// 00426680
//
// Frees rafting minigame state and stops any active async effect sound.
void OtDestroyRaftingDialogState()
{
    // sndPlaySoundA(nullptr, 0);
    //
    // for each of four obstacle sprite blitters:
    //   OtFreeSpriteBlitter();
    //   FUN_00430730(sprite_allocation);
    //   FreeResource(sprite_sheet_resource);
    //
    // FreeResource(background/mask/resources);
    // GlobalUnlock/GlobalFree temporary sprite buffers.
    // Free raw indexed bitmap state and final sprite blitter if present.
}

// 00426ed0
//
// Checks the raft sprite against active obstacle sprites. Hit testing uses a
// narrowed silhouette box rather than the full sprite rectangle; the repeated
// bounds checks shrink the effective hitbox by 10..35 pixels depending on row.
//
// On hit:
// - raft frame/state becomes 3 or 5 based on which side of the obstacle center
//   the raft center was on
// - the display is refreshed by FUN_00426740
// - active wave audio is closed before a memory-backed crash sound is played
// - return value is the 1-based obstacle slot that was hit
void OtResolveRaftObstacleCollision()
{
    // for slot = 1; slot < 4; ++slot {
    //     if (!obstacle[slot].active) continue;
    //     if (!narrowed_boxes_overlap(raft, obstacle[slot])) continue;
    //
    //     raft.frame = raft_center_x < obstacle_center_x ? 3 : 5;
    //     redraw_rafting_scene_without_slot(0);
    //     if (DAT_004390e8 != 0) {
    //         if (DAT_00439108 != 0) OtCloseWaveAudioDevice();
    //         sndPlaySoundA(nullptr, 0);
    //         sndPlaySoundA(state->crash_wave_resource_ptr, SND_ASYNC | SND_MEMORY);
    //     }
    //     return slot;
    // }
    // return 0;
}

// 004270b0
//
// Blocking loop for one rafting round. Audio behavior:
// - starts `wtrrush.wav` through the MCI wave path at loop entry
// - if a rock impact dialog interrupts the loop, async sound is stopped
// - after a nonfatal rock hit, `wtrrush.wav` is reopened and restarted
// - on loop exit, both sndPlaySoundA async playback and MCI wave playback are
//   stopped/closed
void OtRunRaftingRoundLoop()
{
    // Save palette entries 0x71..0x78.
    // if (DAT_00439108 && DAT_004390e8) {
    //     OtOpenWaveAudioFile(hwnd, "wtrrush.wav");
    //     OtPlayWaveAudio();
    // }
    //
    // while (!state->done) {
    //     if (PeekMessageA(...)) pump dialog messages;
    //     else if (state->active) {
    //         every 120ms rotate palette entries 0x71..0x78 with AnimatePalette.
    //         advance raft, splash, rock spawns, and obstacle movement.
    //
    //         if (state->pending_rock_hit && !message_shown) {
    //             Show "You hit a rock!";
    //             sndPlaySoundA(nullptr, 0);
    //             if (leader died) state->done = true;
    //             else restart "wtrrush.wav" and redraw raft/obstacle state.
    //         }
    //     }
    // }
    //
    // sndPlaySoundA(nullptr, SND_PURGE);
    // if (DAT_00439108) OtCloseWaveAudioDevice();
}

// 00428e10
//
// Embedded impact sound playback used by river-crossing crash animation
// variants. It loads RIFF/WAVE RT_RCDATA resource 0x4e3e from Oregon32.exe and
// passes the locked memory directly to sndPlaySoundA.
void OtPlayEmbeddedRaftCrashSound()
{
    // sndPlaySoundA(nullptr, 0);
    //
    // if (state->cached_crash_resource != nullptr) {
    //     FreeResource(state->cached_crash_resource);
    //     state->cached_crash_resource = nullptr;
    // }
    //
    // HRSRC info = FindResourceA(DAT_004390a8, MAKEINTRESOURCEA(0x4e3e), RT_RCDATA);
    // state->cached_crash_resource = LoadResource(DAT_004390a8, info);
    //
    // if (DAT_00439108 != 0) {
    //     OtCloseWaveAudioDevice();
    // }
    //
    // if (state->cached_crash_resource != nullptr) {
    //     const auto* wave = LockResource(state->cached_crash_resource);
    //     sndPlaySoundA(wave, SND_ASYNC | SND_MEMORY);
    // }
}

// 00428ed0
//
// Stops active async sound effects and pauses the current MCI wave device.
// Called while restoring the normal trail view after a river crossing.
void OtStopSfxAndWaveAudio()
{
    // if (DAT_004390e8 != 0) {
    //     sndPlaySoundA(nullptr, 0);
    //     if (DAT_00439108 != 0) {
    //         OtStopWaveAudio();
    //     }
    // }
}

// 00428bf0
//
// Destroys the dedicated river-crossing scene state. This is separate from the
// rafting minigame state at 00426680.
void OtDestroyRiverCrossingState()
{
    // if (DAT_00439108 != 0) OtCloseWaveAudioDevice();
    //
    // Free cached embedded crash sound resource at state+0x38.
    // Free temporary heap buffer at state+0x44.
    // Free raw indexed bitmap at state+0x8c.
    // Free each sprite-layer resource handle and sprite blitter.
    // Destroy caption/child window at state+0x40.
}

// 00428020
//
// First river-crossing crash/loss animation variant. The moving sprite travels
// diagonally until it reaches the midpoint of the base bitmap; then an aftermath
// sprite is enabled and the embedded crash sound plays.
void OtAdvanceRiverCrashVariantA()
{
    // if ((tick & 1) != 0) return;
    // if (primary_sprite.active) {
    //     if (primary_sprite.center has not reached base midpoint) {
    //         primary_sprite.x -= 2;
    //         primary_sprite.y -= 1;
    //         return;
    //     }
    //     primary_sprite.active = false;
    //     aftermath_sprite.active = true;
    //     aftermath_sprite.x = primary_sprite.x;
    //     if (DAT_004390e8) OtPlayEmbeddedRaftCrashSound();
    // }
    // advance aftermath frames and optionally spawn trailing debris.
}

// 004281c0
//
// Second river-crossing crash/loss animation variant. Similar trigger and sound
// behavior to variant A, but the aftermath sprite is cleared immediately instead
// of stepping through the same frame sequence.
void OtAdvanceRiverCrashVariantB()
{
    // if ((tick & 1) != 0) return;
    // move primary sprite toward midpoint;
    // on impact: deactivate primary, activate aftermath, play embedded crash sound.
}

// 00428370
//
// Third river-crossing crash/loss animation variant. The animation advances only
// on every sixth tick, walks through a short primary frame sequence, then either
// plays the embedded crash sound or spawns an aftermath sprite.
void OtAdvanceRiverCrashVariantC()
{
    // if (tick % 6 != 0) return;
    // if (primary_sprite.active) {
    //     primary_sprite.x -= 2;
    //     primary_sprite.y -= 1;
    //     if (++primary_sprite.frame > 2) transition to aftermath;
    // }
    // else if (aftermath_sprite.frame reaches terminal frame) {
    //     aftermath_sprite.active = false;
    //     if (DAT_004390e8) OtPlayEmbeddedRaftCrashSound();
    // }
}

}  // namespace otwin::reconstructed::river
