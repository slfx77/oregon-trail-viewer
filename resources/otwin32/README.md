# OTWIN32 Resources

Raw resource bytes extracted from the Win32 build of *The Oregon Trail*
(`Oregon32.exe` and `OREGON32.DLL`). The tree under `oregon32_exe/` and
`oregon32_dll/` is **gitignored** because the contents are derived from
copyrighted game assets — see the `Sample/` exclusion in the root
`.gitignore` for the same reason.

## Regenerate locally

Place the original disc image under `Sample/Oregon Trail CD/OTWIN32/`, then
from a Visual Studio developer shell at the repo root:

```powershell
cmake -S . -B build -G Ninja
cmake --build build --target otresdump
powershell -ExecutionPolicy Bypass -File tools\otresdump\dump-otwin32.ps1
```

This produces, per source binary:

- `<rt_kind>/<lang>/<id>.<ext>` — every PE resource as raw bytes (one file
  per `(type, name, language)` triple, mirroring the PE resource directory).
- `<basename>.rc` — a Microsoft RC script that cross-references the raw
  bytes. Human-readable; **does not round-trip cleanly** for standard typed
  resources (BITMAP, ICON, DIALOG, MENU, STRING, ...) because `rc.exe`
  parses-and-reserializes them.
- `<basename>.res` — a Microsoft `.res` file emitted directly with raw
  payload bytes for every resource. **Canonical re-embed format** for the
  byte-identical matching pipeline; feed to `link.exe` (or `cvtres.exe`)
  rather than going through `rc.exe`.

## Layout

```
oregon32_exe/                       (gitignored)
├── rt_bitmap/lang_0409/30000.dib   (raw DIB; no BITMAPFILEHEADER)
├── rt_dialog/lang_0409/00200.bin
├── rt_icon/lang_0409/00001.bin
├── rt_menu/lang_0409/name_MAINMENU.bin
├── rt_rcdata/lang_0409/20030.wav   (e.g. 0x4e3e river crash effect)
├── rt_string/lang_0409/00001.bin
├── custom_07d2/lang_0409/...       (positioned-bitmap descriptors)
├── custom_07d8/lang_0409/...       (palettes)
├── oregon32.rc
└── oregon32.res

oregon32_dll/                       (gitignored, same layout)
```

Type folders use canonical lowercase names for standard `RT_*` IDs (1..24)
and `custom_<hex>` for unknown numeric types. Language folders are
`lang_<langid_hex>` (typically `lang_0409` for en-US in Oregon Trail).
