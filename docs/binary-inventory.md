# Binary Inventory

Observed locally on 2026-04-19 from the sample disc currently in `Sample/`.

## Primary Executables

| Path | Size | Timestamp | Notes |
| --- | ---: | --- | --- |
| `Sample/Oregon Trail CD/OTWIN/OREGON.EXE` | 4,624,766 bytes | 1995-09-07 04:53:08 | DOS MZ executable with an NE new header at `0x90` |
| `Sample/Oregon Trail CD/OTWIN32/Oregon32.exe` | 3,994,624 bytes | 1996-04-05 11:53:08 | DOS MZ executable with a PE header at `0x80` |
| `Sample/Oregon Trail CD/OTWIN32/OREGON32.DLL` | 23,601,152 bytes | 1996-03-09 17:10:08 | Likely contains the bulk of the Win32 game code and/or resources |

## Asset Observations

- The `*.M` and `*.S` files in `OTWIN32/` are `RIFF/WAVE` audio, not custom dialogue containers. Current probe results identify all 155 `.M` files and all 24 `.S` files as WAVE.
- `.M` files are 8-bit PCM mono at 22050 Hz. Matching `.S` files are 8-bit PCM stereo at 22050 Hz.
- The standalone viewer/converter should read these as header-described WAVE files even though their extensions are not `.wav`; the `fmt ` and `data` chunks provide sample rate, channel count, bit depth, byte rate, and duration.
- The Win32 code passes logical names such as `theme.wav`, `land18.wav`, and `matthelp.wav`; `OtOpenWaveAudioFile` then prefers the corresponding `.S` file and falls back to `.M`.
- Short UI/gameplay effects also exist as embedded WAVE resources in `OREGON32.DLL` and are played directly with `sndPlaySoundA`.
- `Sample/Oregon Trail CD/OTWIN/LOGO.BMP` is a 4-bit paletted BMP with dimensions `353 x 183`.
- `OTWIN32/` contains 155 `.M` files, 24 `.S` files, 3 `.MID` files, 2 `.ICO` files, 1 `.DLL`, 1 `.exe`, 1 `.HLP`, and 1 `.INI`.
- Files under `Sample/Oregon Trail CD/Oregon Data/` appear as zero-byte placeholders in this extraction. They are likely HFS alias or metadata artifacts from the mixed-media disc and should not be treated as real Windows asset payloads yet.

## Working Hypotheses

- The Windows 95 release is probably fronted by `Oregon32.exe` with the real gameplay code living mostly in `OREGON32.DLL`.
- The Win16 and Win32 releases likely share content concepts but not necessarily identical binary layout.
- At least some graphics are plain paletted BMPs, but the main scene/art pipeline still needs to be located.

## Questions To Answer Early

1. Are the primary gameplay backgrounds and sprites stored as DLL/EXE resources?
2. Does the game use custom palette management on top of standard GDI bitmap loading?
3. Which code path decides between disk-loaded assets and compiled resources?
4. Does the Win16 build expose debug strings or resource names that make the asset pipeline easier to map?
