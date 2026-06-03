# OtInitLandmarkDisplay 2026-06-03b Notes

Target row:

- Manifest name: `OtInitLandmarkDisplay_00005bd0`
- Program: `Oregon32.exe`
- Original VA/RVA: `0x00405bd0` / `0x00005bd0`
- Size: `0x19a` bytes
- Current accepted symbol:
  `?OtInitLandmarkDisplay_00405bd0_RealCpp@LabeledBitmapDisplay_00405bd0_20260603@@QAEPAU1@PAX0PBD@Z`
- Previous manifest note: root drain WIP, previously measured `398/410` raw residual.

Sources inspected:

- Manifest row: `tools/otmatch/functions.vc40-real-cpp.csv`
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`
- Accepted WIP scaffold: `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`
- Prior semantic probe: `src/otwin/_recovery/trail/init_landmark_display_20260602_wip.cpp`
- Ghidra decompile: `tools/ghidra/otwin32/output/fifth_graphics_decompile.c`
- Named Ghidra copy: `tools/ghidra/otwin32/output/onehundredfiftythird_trail_map_display_decompile.c`
- Prior readable notes: `docs/recovery/trail/trail_map_display_notes.md`

Behavior summary:

- Loads a landmark-display descriptor resource of type `0x07d3`.
- Descriptor words store image bounds, bitmap resource id, label bounds, and label string id.
- On load failure, shows `"Can't load resource"` with caption `"LandmarkDisplay constructor"` and posts quit.
- On success, locks the descriptor, stores image/label rectangles into the display object, allocates a positioned bitmap, loads its bitmap payload through `OtLoadIndexedBitmapFromResource`, loads the label string from `g_resourceModule`, creates a child `STATIC` control, frees the descriptor resource, and returns `this`.

Isolated candidate:

- Source: `src/otwin/_recovery/trail/init_landmark_display_20260603b_wip.cpp`
- Guard macro: `OTWIN_ENABLE_INIT_LANDMARK_DISPLAY_20260603B_WIP`
- Candidate symbol:
  `?OtInitLandmarkDisplay_20260603b_Wip@LabeledBitmapDisplay_00405bd0_20260603b@@QAEPAU1@PAX0PBD@Z`
- Artifact directory: `artifacts/otmatch/landmark-20260603b`
- Candidate DLL: `artifacts/otmatch/landmark-20260603b/init_landmark_display_20260603b_wip.dll`
- Candidate map: `artifacts/otmatch/landmark-20260603b/init_landmark_display_20260603b_wip.map`

Verification:

- Baseline full candidate build before edits failed at link:
  `LINK : fatal error LNK1141: failure during build of exports file`.
- Because the shared candidate DLL could not be produced, this session used an isolated `/NOENTRY` DLL for one-symbol comparison. The link used `/FORCE:UNRESOLVED`, so EH/helper externals are not runnable but are sufficient for instruction-byte comparison.
- Focused compile:
  `cl.exe /nologo /c /Gd /Zl /O1 /GX /DOTWIN_ENABLE_INIT_LANDMARK_DISPLAY_20260603B_WIP=1`
- Focused raw diff:
  `71/410` by `tools/otmatch/diff-symbol-bytes.ps1`.
- Mask audit:
  all 71 raw differences are covered by relocation/IAT/direct-call/data-address operands; unmasked residual is `none`.

Legal mask ranges from the isolated probe:

- `0x02-0x05`, `0x14-0x17`, `0x7b-0x7e`: VC4 EH `__except_list`/`fs:[0]` registration operands in the isolated force-linked image.
- `0x0c-0x0f`: VC4 EH handler address.
- `0x37-0x3a`, `0x42-0x45`, `0x67-0x6a`, `0x6f-0x72`, `0x8b-0x8e`, `0x14e-0x151`, `0x187-0x18a`, `0x191-0x194`: IAT operands for `FindResourceA`, `LoadResource`, `MessageBoxA`, `PostQuitMessage`, `LockResource`, `LoadStringA`, `CreateWindowExA`, and `FreeResource`.
- `0x5b-0x5e`, `0x60-0x63`, `0x12e-0x131`, `0x146-0x149`, `0x17f-0x182`: string/global data operands for the error caption/text, `g_resourceModule` loads, and `"STATIC"`.
- `0xe2-0xe5`, `0x105-0x108`, `0x134-0x137`: direct-call displacements for allocation/operator-new, positioned-bitmap construction, and indexed-bitmap loading.

Promotion blockers:

- Cleared. The worker-created default-enabled WIP files that caused `LNK1141`
  were switched back to default-disabled, restoring the shared build.
- Added product-tree source:
  `src/otwin/trail/init_landmark_display_20260603.cpp`.
- Added a narrow `/GX` build-script rule for the product TU, matching the
  existing per-file EH-sensitive recovery pattern.
- Normal linked product diff against `a\landprod1` reports `68/410` raw
  differences, all covered by legal mask operands:
  `12-15 55-58 66-69 91-94 96-99 103-106 111-114 139-142 226-229 261-264 302-305 308-311 326-329 334-337 383-386 391-394 401-404`.
- Full manifest verification after reanchoring `write_char` and
  `OtMfcSehUnwindFunclet_00422080` reports `689/856`, with the remaining
  `167` failures still deliberate WIP semantic conversions.

Conclusion:

- Promoted as product-tree semantic C++ on 2026-06-03.
