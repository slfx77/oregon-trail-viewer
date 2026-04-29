# Binary Inventory

Observed locally on 2026-04-19 from the sample disc currently in `Sample/`.

## Primary Executables

| Path | Size | Timestamp | Notes |
| --- | ---: | --- | --- |
| `Sample/Oregon Trail CD/OTWIN/OREGON.EXE` | 4,624,766 bytes | 1995-09-07 04:53:08 | DOS MZ executable with an NE new header at `0x90` |
| `Sample/Oregon Trail CD/OTWIN32/Oregon32.exe` | 3,994,624 bytes | 1996-04-05 11:53:08 | DOS MZ executable with a PE header at `0x80` |
| `Sample/Oregon Trail CD/OTWIN32/OREGON32.DLL` | 23,601,152 bytes | 1996-03-09 17:10:08 | Likely contains the bulk of the Win32 game code and/or resources |

## Compiler And Linker Evidence

- The Win32 binaries were built with Microsoft Visual C++ tooling, not Borland, Watcom, or Delphi.
- `Oregon32.exe` and `OREGON32.DLL` are PE32/i386 images with optional-header linker version `3.0`, subsystem version `4.0`, no debug directory, and no surviving Rich header.
- Both binaries contain the string `Microsoft Visual C++ Runtime Library`.
- The recovered Ghidra symbol set identifies statically linked MSVC C/C++ runtime helpers in `Oregon32.exe`, including `___CxxFrameHandler`, `___InternalCxxFrameHandler`, `__global_unwind2`, `__local_unwind2`, `__ArrayUnwind`, `_CallCatchBlock2`, `_rand`, and `__exit`.
- `Oregon32.exe` imports only `KERNEL32.dll`, `USER32.dll`, `GDI32.dll`, `comdlg32.dll`, and `WINMM.dll`; `OREGON32.DLL` imports only `KERNEL32.dll`. Neither imports `MSVCRT.dll` nor `CRTDLL.dll`, so treat the CRT/C++ runtime as statically linked.
- Best current attribution: Microsoft Visual C++ 4.0-era x86 toolchain. The PE header preserves only linker `3.0`, not the full tool build, but public MSVC version listings map LINK `3.00.5270` to Visual C++ 4.0, then `3.10` to Visual C++ 4.1, `4.20` to Visual C++ 4.2, and `5.00` to Visual C++ 5.0. This fits the March/April 1996 timestamps.
- Matching implication: prioritize MSVC 4.0 x86 codegen and CRT behavior for matching trials. Check Visual C++ 4.1 only when a specific function's codegen disagrees; newer MSVC should be assumed non-matching unless proven function-by-function.
- Tooling note: `tools/otmatch/build-match-candidates.ps1` supports a `LegacyMsvc` mode for locally installed Visual C++ 4.x compiler trials.
- Local validation on 2026-04-22 found the expected Visual C++ 4.0 tools at `C:\MSDEV`: `CL.EXE` reports `Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 10.00.5270 for 80x86`, and `LINK.EXE` reports `Microsoft (R) 32-Bit Incremental Linker Version 3.00.5270`.

References used for the version mapping: Microsoft's [PE format documentation](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format) for `TimeDateStamp` and linker-version fields, Microsoft KB [Q164951](https://jeffpar.github.io/kbarchive/kb/164/Q164951/) for archived Visual C++ tool version strings, and Geoff Chappell's [LINK version notes](https://www.geoffchappell.com/notes/windows/archive/linkcpu.htm).

## Asset Observations

- See `docs/asset-classification-review.md` for the 2026-04-27 pass that
  classifies all primary-container RT_RCDATA rows, verifies extraction, and
  lists the unreferenced review PNGs.
- The `*.M` and `*.S` files in `OTWIN32/` are `RIFF/WAVE` audio, not custom dialogue containers. Current probe results identify all 155 `.M` files and all 24 `.S` files as WAVE.
- `.M` files are 8-bit PCM mono at 22050 Hz. Matching `.S` files are 8-bit PCM stereo at 22050 Hz.
- The standalone viewer/converter should read these as header-described WAVE files even though their extensions are not `.wav`; the `fmt ` and `data` chunks provide sample rate, channel count, bit depth, byte rate, and duration.
- The Win32 code passes logical names such as `theme.wav`, `land18.wav`, and `matthelp.wav`; `OtOpenWaveAudioFile` then prefers the corresponding `.S` file and falls back to `.M`.
- Short UI/gameplay effects also exist as embedded RT_RCDATA WAVE resources and are played directly with `sndPlaySoundA`.
- `Sample/Oregon Trail CD/OTWIN/LOGO.BMP` is a 4-bit paletted BMP with dimensions `353 x 183`.
- `OTWIN32/` contains 155 `.M` files, 24 `.S` files, 3 `.MID` files, 2 `.ICO` files, 1 `.DLL`, 1 `.exe`, 1 `.HLP`, and 1 `.INI`.
- Files under `Sample/Oregon Trail CD/Oregon Data/` appear as zero-byte placeholders in this extraction. They are likely HFS alias or metadata artifacts from the mixed-media disc and should not be treated as real Windows asset payloads yet.

## Audio Playback Notes

- The Win32 build has separate MCI helper sets for sequencer/MIDI playback and wave-audio playback. Wave support uses logical `.wav` names resolved through `OtOpenWaveAudioFile`; MIDI fallback rewrites route audio strings to `.mid` and opens them through the MCI sequencer.
- `OtPlayCurrentRouteAudioCue` loads the current route descriptor's audio string resource at `route_id * 0x10 + 0xd1`; with wave support it plays that clip directly, otherwise it strips the logical extension and appends `.mid`.
- Startup chooses `logo.wav` when wave support is available and `logo.mid` otherwise.
- Rafting and river-crossing effects mix the disk wave path with embedded WAVE resources. `wtrrush.wav` is played through MCI during the rafting loop, while `Oregon32.exe` RT_RCDATA resource `0x4e3e` is played via `sndPlaySoundA(..., SND_ASYNC | SND_MEMORY)` for river crash/impact effects.

## Graphics Resource Primitive Notes

- Type `0x7d2` resources are positioned-bitmap descriptors: `x`, `y`, `width`, `height`, and an optional RT_RCDATA bitmap id.
- Type `0x7da` resources are rectangle/bounds descriptors stored as `x`, `y`, `width`, `height`; the runtime expands them to left/top/right/bottom.
- Indexed image payloads are loaded from RT_RCDATA and copied into owned `GlobalAlloc` memory before drawing.
- The Win32 blitters use 8-bit `BITMAPINFO` blocks with `DIB_PAL_COLORS`; the color table is 256 `WORD` palette indexes (`0..255`), not 256 RGB quads.
- Sprite compositing uses four-byte-aligned indexed rows, skips a per-sprite transparent palette index, and supports horizontal flipping. The same primitive path is shared by hunting targets, About-screen animation, rafting obstacles, and river-crossing overlays.

## Hunting Graphics Notes

- The hunt screen allocates a 50000-byte scratch buffer, one raw indexed background, and 20 reusable sprite blitters.
- Hunt background selection returns resource ids in the `0x4b00` family and applies a `+3` snow/weather offset when the journey weather field requires it.
- The active hunt background is loaded as a raw indexed RT_RCDATA image with width `0x244` (580), height `0x132` (306), and drawn at dialog coordinate `(0x14, 0x1e)`.
- Four target sprite classes are selected for a round; each class loads a pair of RT_RCDATA sprite sheets from resource ids `2000 + target_type` and `0x834 + target_type`.
- The hunt rifle cursor is loaded with `LoadCursorA(resource_module, MAKEINTRESOURCEA(0x960))`.
- The hunt projectile/bullet sprite is RT_RCDATA resource `0x898`.
- Hunt shot/animal effects are embedded RIFF/WAVE RT_RCDATA resources `0x9c4..0x9c8` in `OREGON32.DLL`.
- Hunt sprites use transparent palette index `0xe1`; projectile sprites use target type/state `99`.
- The hit test samples the target sprite's indexed pixels at the final projectile coordinate and ignores transparent pixels before converting the target to the hit/falling state.
- The round tracks aggregate meat pounds and bullets fired. It does not record per-species counts in the recovered hunt result path.

## River-Crossing Graphics Notes

- The fording/river-crossing scene uses a dedicated state object with one base raw indexed bitmap, a 55000-byte scratch buffer, and eight sprite blitter layers.
- The base crossing backdrop is RT_RCDATA resource `0x4e36`, loaded as a raw indexed bitmap with dimensions `300 x 177`, then blitted at dialog coordinate `(0x3b, 1)`.
- The always-created river sprite layers are RT_RCDATA resources `0x4e37`, `0x4e38`, and one variant selected from `0x4e2a`, `0x4e2c`, or `0x4e2f`.
- Loss/crash crossing modes additionally create layers from one of `0x4e2b`, `0x4e2d`, or `0x4e30`, plus aftermath/debris resources `0x4e32`, `0x4e33`, `0x4e34`, and `0x4e35`.
- River sprite layers use the same sprite compositing primitive as hunting/rafting: rebuild the dirty background region into the scratch buffer, composite every active layer, then blit the rebuilt indexed buffer.
- Embedded river crash sound is `Oregon32.exe` RT_RCDATA resource `0x4e3e`, a RIFF/WAVE payload played from memory with `sndPlaySoundA`.
- `OtRenderRiverCrossingRemainingLayers` and `OtStopSfxAndWaveAudio` are now accepted VC4 real-C++ matches in `tools/otmatch/functions.vc40-real-cpp.csv`.

## Travel Graphics Notes

- The current travel-scene dump has base strip resources `0x3b2e` and `0x3b2f`, animated wagon/oxen frames `0x3afe..0x3b02`, overlay frames `0x3b12..0x3b17`, and route strip descriptor `0x3b0f`.
- Further decompilation is still needed to fully label sky/ground/background ownership and any campfire or special travel-state sprites.
- No custom embedded font resource has been proven yet. The current evidence points to standard GDI/font setup calls; keep font extraction as an open question until the relevant UI layout functions are decompiled.

## Trail Map Notes

- Type `0x7d6` resources are composite asset descriptors with image bounds, an optional RT_RCDATA bitmap id, and four auxiliary type `0x7d9` resource ids.
- The trail map composite keeps four locked `0x7d9` point lists and selects one based on whether route-history markers `8` and `0x0f` have been reached.
- The red route-progress line is drawn with `CreatePen(PS_SOLID, 2, RGB(255, 0, 0))`, using point pairs from the active `0x7d9` list.
- Trail progress is divided by `10`, clamped to `0xcf`, and only newly reached point-to-point segments are drawn.
- Type `0x7d3` resources drive labeled route/location displays: image bounds, bitmap id, label bounds, and label string id.

## Working Hypotheses

- The Windows 95 release is probably fronted by `Oregon32.exe` with the real gameplay code living mostly in `OREGON32.DLL`.
- The Win16 and Win32 releases likely share content concepts but not necessarily identical binary layout.
- At least some graphics are plain paletted BMPs, but the main scene/art pipeline still needs to be located.

## Questions To Answer Early

1. Are the primary gameplay backgrounds and sprites stored as DLL/EXE resources?
2. Does the game use custom palette management on top of standard GDI bitmap loading?
3. Which code path decides between disk-loaded assets and compiled resources?
4. Does the Win16 build expose debug strings or resource names that make the asset pipeline easier to map?
