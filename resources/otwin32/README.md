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

For whole-PE reconstruction work, add `-PreserveResourceOrder`. The normal
mode emits a deterministic canonical `.res`; the opt-in mode follows the
original PE resource payload-address order. That is necessary for physical
`.rsrc` reconstruction but is not sufficient when the surrounding product
link layout differs. In the current DLL product target it leaves only 2,124
linker-generated resource-directory timestamp bytes different; the incomplete
EXE diagnostic still has a shifted `.rsrc` layout. Both modes preserve every
resource identity and payload byte that the Windows resource APIs can load.
The original EXE also enumerates one malformed `#LINE` phantom entry that those
APIs cannot load; `otresdump` reports and skips it. Treat the whole-PE comparator,
not the extracted-tree round trip, as the complete `.rsrc` identity gate.

With ordered resources, the current DLL product-WIP has 23,599,012 of
23,601,152 matching whole-file positions (99.990933%). The strict pure-C++ EXE
links without `/FORCE`, but its synthetic `WinMain` returns immediately, so it
is still a non-runnable closure artifact. The current EXE agrees with
867,719/3,994,624 whole-file positions (21.722170%). These are whole-image
reconstruction measurements, not permission to commit the extracted assets or
evidence of recovered-source completion.

This produces, per source binary:

- `<rt_kind>/<lang>/<id>.<ext>` — every readable PE resource as raw bytes (one file
  per `(type, name, language)` triple, mirroring the PE resource directory).
- `<basename>.rc` — a Microsoft RC script that cross-references the raw
  bytes. Human-readable; **does not round-trip cleanly** for standard typed
  resources (BITMAP, ICON, DIALOG, MENU, STRING, ...) because `rc.exe`
  parses-and-reserializes them.
- `<basename>.res` — a Microsoft `.res` file emitted directly with raw
  payload bytes for every readable resource. **Canonical re-embed format** for the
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
