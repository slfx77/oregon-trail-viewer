# OtAnimateTrailViewportFillPalette_000070a0 Recovery Notes

Date: 2026-06-03

## Manifest Row

- Row: `OtAnimateTrailViewportFillPalette_000070a0`
- Original: `Oregon32.exe`
- VA/RVA/size: `0x004070a0` / `0x000070a0` / `0x299` bytes
- Current manifest candidate: `_OtAnimateTrailViewportFillPalette_000070a0_Wip`
- Current row note: WIP semantic conversion replacing the emit scaffold, measured `649/665` residual on 2026-05-21 in the drain-to-100 scaffold rewrite.

## Sources Checked

- Manifest: `tools/otmatch/functions.vc40-real-cpp.csv`
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, `OtAnimateTrailViewportFillPalette_000070a0_Exact_RealCpp`
- Existing WIP target: `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`, trivial placeholder at `_OtAnimateTrailViewportFillPalette_000070a0_Wip`
- Ghidra decompile: `tools/ghidra/otwin32/output/onehundredthirtythird_graphics_decompile.c`, requested address `0x4070a0`
- Call-site patterns:
  - `src/otwin/trail/render_trail_travel_scene.cpp`: selects/realizes the global palette, calls this function, then fills sky/ground regions.
  - `src/otwin/trail/render_trail_travel_overlay.cpp`: calls this function at the overlay tail when palette animation is enabled.
- Original disassembly was dumped with VC4 `dumpbin` from `Oregon32.exe`.

## Dossier

The function is a free routine with callee cleanup (`ret 4`). It exits early when the palette-animation enable global at `0x0043b57c` is zero.

Primary globals and imports observed in the original:

- `0x0043b57c`: palette animation enabled flag
- `0x004390e0`: divisor used for `step = 0x40 / divisor`
- `0x00439d58`: journey/trail state pointer
- `0x004390bc`: global game palette handle
- `0x0043d410`: `AnimatePalette` import pointer, loaded into `esi` and reused
- `0x0043d3fc`: `GetPaletteEntries` import pointer

Journey fields used through `DAT_00439d58`:

- `+0x50`: trail/weather condition bucket; values greater than 1 use the gray target path
- `+0x54`: light/season value used to choose the `0xe3` fill color
- `+0x56`: winter/snow overlay days; positive forces the pale fill color
- `+0x5a`: route stop flags; nonzero bypasses frame 2 and frame 3 animation

Behavior summary:

- Always animates palette entry `0xe3` first when enabled.
- `0xe3` fill target is pale `fc fc ff` when `+0x56 > 0`; otherwise `dc aa 00` for low light (`+0x54 <= 20`) or `3a fa 00` for brighter conditions. Flags are set to `1` before `AnimatePalette`.
- Frame `2` with no route stop fades entry `0xe2` downward. Normal conditions fade red/green first and only fade blue once red and green are both below the step. Gray-condition path fades all channels by half-step.
- Frame `3` with no route stop restores entry `0xe2`. Normal conditions first restore blue to `0xfa`, then red to `0x63` and green to `0xd7` using a doubled step. Gray-condition path restores all channels to `200`.
- Other frames snap `0xe2` to `63 d7 fa`, or to `c8 c8 c8` in the gray-condition path. The tail sets flags to `1` and calls `AnimatePalette` for entry `0xe2`.

## WIP Attempt

Added isolated source:

- `src/otwin/_recovery/trail/animate_trail_viewport_fill_palette_20260603_wip.cpp`

The WIP uses a unique symbol, `_OtAnimateTrailViewportFillPalette_20260603_Wip@4`, because the manifest symbol `_OtAnimateTrailViewportFillPalette_000070a0_Wip` is already defined by the shared drain scaffold. This avoids colliding with other active recovery work and keeps promotion as a separate manifest decision.

Artifact dir:

- `artifacts/otmatch/animate-palette-20260603`

Checks run:

- Baseline full candidate build before edits failed in the current dirty tree with `LINK : fatal error LNK1141: failure during build of exports file`.
- Standalone VC4 compile of the WIP TU succeeded with `/O1`.
- Minimal one-object DLL link succeeded for raw comparison.
- Raw `diff-symbol-bytes.ps1` against the minimal DLL reported `613/665` differences.

Best current object shape:

- Object text size: `0x28d` bytes versus original `0x299`.
- Matches the broad original structure: `sub esp,4`, early enable check, `ret 4`, `ebx` step, `esi` cached `AnimatePalette`, frame 2 fade-down, frame 3 restore, and common `0xe2` tail.
- Still not byte-closed.

Primary blockers:

- VC4 does not allocate `edi` in the WIP, while the original saves/restores `edi` and uses it for frame-3 red/green thresholds.
- Missing `edi` save shifts the stack palette entry from original `[esp+0c]` to WIP `[esp+08]`, creating broad byte drift.
- First `AnimatePalette` argument setup differs: original sets flags before the address push and loads the function pointer after pushing `&entry`; the WIP loads `esi` earlier.
- Tail scheduling still differs from the original `ecx = &entry` shape.
- Full manifest verification could not be run because the shared candidate link is already failing before this WIP can be evaluated.

## Mask Status

No mask is proposed. The remaining differences include stack layout, register allocation, branch displacement, and instruction scheduling, not just relocation/IAT/global operands.

If a later source shape closes the structural drift, likely legal mask categories are only the absolute data/import operands for the enable flag, step divisor, journey pointer, palette handle, `AnimatePalette`, and `GetPaletteEntries`.
