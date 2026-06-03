# OtAdvanceWeatherState 0x004199a0 WIP Notes

Target:

- Original: `Oregon32.exe` VA `0x004199a0`, RVA `0x000199a0`, size
  `0x19c` / 412 bytes.
- Manifest row: `OtAdvanceWeatherState_000199a0`.
- Current manifest symbol: `_OtAdvanceWeatherState_000199a0_Wip`.

This session created an isolated source probe in:

```text
src/otwin/_recovery/trail/advance_weather_state_20260602_wip.cpp
```

The worker thread was shut down after the session target was already reached,
so no byte-closure result was reported and no manifest promotion was made. The
TU is default-disabled in normal candidate builds; enable it only for focused
weather-state comparison work:

```powershell
/DOTWIN_ENABLE_ADVANCE_WEATHER_STATE_20260602_WIP=1
```
