// WIP notes for OtBlitSpriteBuffer @ 0x004106e0.
//
// This file intentionally ends in _notes.cpp so the match build excludes it.
// A compiled blit_sprite_buffer_80pct_wip.cpp TU shifted the brittle CRT
// write_char row while manifest edits are out of scope.
//
// Baseline: current default manifest matched 856/856 before this investigation;
// unrelated dirty files were .claude/settings.json and
// resolve_active_trail_overlay.asm.
//
// Target row:
// - OtBlitSpriteBuffer_000106e0
// - Oregon32.exe RVA 0x000106e0, size 0xc7
// - accepted manifest symbol as of the 2026-06-02 closure:
//   ?OtBlitSpriteBufferTailG_004106e0_Wip@
//   SpriteBlitter_004106e0_TailWip@@QAEXPAXPAURawIndexedBitmap_004106e0_TailWip@@PBX@Z
// - mask: 188-191, covering only the final StretchDIBits IAT operand.
//
// 2026-06-02 closure:
// - Current full-build TailG and TailQ shapes both measured raw 4/199.
// - Raw diff offsets were 0xbc-0xbf only.
// - The differing bytes are the operand of the final `FF 15 <iat-ptr>`
//   StretchDIBits call; opcode, instruction position, surrounding code, and
//   epilogue match.
//
// Best readable candidate measured in an opt-in compiled WIP TU:
// ?OtBlitSpriteBufferDirectImportA_004106e0_80pct@SpriteBlitter_004106e0_80pct@@QAEXPAXPAURawIndexedBitmap_004106e0_80pct@@PBX@Z
//
// Measurement command used a separate output directory:
// tools/otmatch/build-match-candidates.ps1 ... -OutputDirectory
// artifacts/otmatch/vc40-blit-sprite-buffer-80pct -ExtraCompileFlags
// /DOTWIN_ENABLE_BLIT_SPRITE_BUFFER_80PCT_WIP
//
// Best diff:
// - 30/199 bytes differ.
// - Matching spans: 0x00-0x9c and 0xc0-0xc6.
// - Residual offsets: 0x9d-0xb3 0xb5 0xb8-0xb9 0xbc-0xbf.
// - Only 0xbc-0xbf is the StretchDIBits import operand. Earlier residuals are
//   real final-call argument setup drift, not maskable relocation bytes.
//
// Source shape that produced the 30/199 result:
//
// if (sprite_buffer != 0 && bitmap_info != 0) {
//     if (clip_x < base_bitmap->width &&
//         clip_y < base_bitmap->height &&
//         (clip_x + clip_width - 1) >= 0 &&
//         (clip_y + clip_height - 1) >= 0) {
//         previous_x = requested_x;
//         previous_y = requested_y;
//         bitmap_info->bmiHeader.width = clip_width;
//         bitmap_info->bmiHeader.height = clip_height;
//         bitmap_info->bmiHeader.size_image = clip_width * clip_height;
//         StretchDIBits(dc,
//                       base_bitmap->last_x + clip_x,
//                       base_bitmap->last_y + clip_y,
//                       clip_width,
//                       clip_height,
//                       0,
//                       0,
//                       clip_width,
//                       clip_height,
//                       sprite_buffer,
//                       bitmap_info,
//                       1,
//                       0x00cc0020ul);
//     }
// }
//
// Regressions:
// - Explicit draw locals for x/y/width/height: 195/199.
// - Flipping coordinate addend order to clip+base: 39/199 and changed branch
//   spans plus the tail schedule.
