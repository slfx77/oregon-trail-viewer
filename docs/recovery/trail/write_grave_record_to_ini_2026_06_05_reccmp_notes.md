# OtWriteGraveRecordToIni 0x004120b0 Reccmp WIP Notes

Target:

- Manifest row: `OtWriteGraveRecordToIni_000120b0`.
- Original: `Oregon32.exe` VA `0x004120b0`, RVA `0x000120b0`, size `0x16c` / 364 bytes.
- Current accepted manifest symbol remains `_OtWriteGraveRecordToIni_000120b0_Wip`.
- No manifest, backlog, scaffold, product-source, or shared-tool edits were made.

This session created the assigned default-disabled WIP TU:

```text
src/otwin/_recovery/trail/write_grave_record_to_ini_20260605_reccmp_wip.cpp
```

Enable only for focused comparison builds:

```powershell
/DOTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260605_RECCMP_WIP=1
```

## Retained Candidate

Build artifact:

```text
a/write_grave_20260605_retained/
```

Build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\write_grave_20260605_retained `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260605_RECCMP_WIP=1
```

Best retained symbol:

```text
?OtWriteGraveRecordToIni_000120b0_20260605_FormatRegister@GraveRecord_004120b0_20260605@@QAEXPBD@Z
```

Retained-source results:

- Candidate RVA: `0x000750f0`.
- Raw diff: `109/364`.
- reccmp similarity: `70.25%`.
- reccmp output: `a/write_grave_20260605_retained/reccmp/otmatch-reccmp-report.json`.
- Raw diff offsets:
  `0x4, 0x5, 0x6, 0x7, 0x1a, 0x1b, 0x1c, 0x1d, 0x23, 0x24, 0x36, 0x37, 0x38, 0x39, 0x47, 0x48, 0x49, 0x4a, 0x5d, 0x5e, 0x5f, 0x60, 0x8f, 0x90, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa4, 0xa5, 0xa6, 0xa7, 0xac, 0xb8, 0xb9, 0xba, 0xbb, 0xbc, 0xc0, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf, 0xd0, 0xd1, 0xd2, 0xd3, 0xd4, 0xd5, 0xd7, 0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xe5, 0xea, 0xeb, 0xec, 0xed, 0xee, 0xfe, 0xff, 0x100, 0x101, 0x105, 0x106, 0x107, 0x108, 0x116, 0x117, 0x118, 0x119, 0x12a, 0x12b, 0x12c, 0x12d, 0x131, 0x132, 0x133, 0x134, 0x13d, 0x13e, 0x13f, 0x140, 0x148, 0x149, 0x14a, 0x14b, 0x150, 0x151, 0x152, 0x153, 0x15b, 0x15c, 0x15d, 0x15e`.

## Probe Notes

- The retained candidate carries forward the useful 2026-06-04 allocator shape:
  `epitaph_destination` is kept in `edi`, so the `strncpy` destination and final
  `Epitaph` INI write use the original preserved register. The old final
  `push esi` blocker is gone.
- `a/write_grave_20260605_probe1` kept several same-TU variants. In that
  scratch artifact, the `FormatRegister` variant transiently measured
  `107/364` and emitted the original `cmp ax,cx` landmark test. Trimming the TU
  back to a single function did not reproduce that compare; a minimal context
  probe in `a/write_grave_20260605_context1` also failed to reproduce it.
- Additional tail variants in `a/write_grave_20260605_probe2` did not close the
  scheduling drift:
  - `ArgTempTail`: `110/364`.
  - `IniTempFirstWrite`: `108/364`.
  - `DirectTail`: `303/364`.
  - `DirectFormatCachedWrite`: `297/364`.
- A single-function `register short last_landmark_value` probe in
  `a/write_grave_20260605_single_regland` stayed at `109/364` and still emitted
  `test ax,ax`.

## Non-Maskable Blockers

No byte-identical or legal-mask-only candidate was found.

- `0x23-0x24`: original emits `cmp ax,cx` after `xor cx,cx`; retained candidate
  emits `test ax,ax`. This is opcode/register drift, not an address operand.
- `0x9c-0xa2`: original pushes the zone value before loading `PTR_wsprintfA`
  into `ebp`; retained candidate loads `ebp` first, then pushes. This is
  instruction scheduling drift.
- `0xac` and the first `WritePrivateProfileStringA` setup around
  `0xc0-0xdd`: retained candidate uses different local-buffer `lea` registers
  and loads the cached INI writer before the original schedule. These are
  register/order differences mixed with address bytes, so the region is not
  mask-valid.
- Later INI writes still have the same local-buffer setup schedule drift around
  `0xfe-0x108`, `0x116-0x119`, `0x12a-0x134`, and `0x148-0x153`.
- Absolute global, string, import, and direct-call displacement bytes appear
  throughout the residual and would be maskable only after the instruction and
  register shape matches. No mask range is proposed for this WIP.
