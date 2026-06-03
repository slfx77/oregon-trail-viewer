# OtInitLandmarkDisplay 0x00405bd0 WIP Notes

Target:

- Original: `Oregon32.exe` VA `0x00405bd0`, RVA `0x00005bd0`, size
  `0x19a` / 410 bytes.
- Manifest row: `OtInitLandmarkDisplay_00005bd0`.
- Current manifest symbol: `_OtInitLandmarkDisplay_00005bd0_Wip`.

This session created an isolated source probe in:

```text
src/otwin/_recovery/trail/init_landmark_display_20260602_wip.cpp
```

The worker thread was shut down after the session target was already reached,
so no byte-closure result was reported and no manifest promotion was made. The
TU is default-disabled in normal candidate builds; enable it only for focused
landmark-display comparison work:

```powershell
/DOTWIN_ENABLE_INIT_LANDMARK_DISPLAY_20260602_WIP=1
```
