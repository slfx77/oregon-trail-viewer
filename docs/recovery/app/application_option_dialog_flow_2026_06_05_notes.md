# Application Option Dialog Flow 2026-06-05

Target: `FUN_00405410_00005410` / `_OtApplicationOptionDialogFlow_00005410_Wip`

- Program: `Oregon32.exe`
- Original VA/RVA: `0x00405410` / `0x00005410`
- Size: `0x0000030f` bytes
- User-provided baseline: `724/856`, `132` WIP mismatches, candidate artifact `a\advance_trail_animation_promote_probe1`
- Current manifest row remains unchanged and still points at `_OtApplicationOptionDialogFlow_00005410_Wip`.

## Semantic Shape

The exact function is a `thiscall` option-menu/configuration helper. It copies the
local section string `"Game Configuration"`, reads `oregon.ini` values for
`simulation speed`, `hunt time`, `Sound`, `Music`, `List of Legends`, and
`GraveSites`, normalizes the sound/music values with `_strlwr`, compares option
text against `"on"`, writes enabled default strings back for legends/gravesites,
then synchronizes the Options submenu check marks and removes the legends item
when disabled.

The isolated WIP lives at:

- `src\otwin\_recovery\app\application_option_dialog_flow_20260605_wip.cpp`

It is default-disabled behind:

- `OTWIN_ENABLE_APPLICATION_OPTION_DIALOG_FLOW_20260605_WIP`

The file deliberately defines only target-local probe data and two class-method
candidate variants. No product TU, generated exact scaffold, backlog, or
`tools\otmatch\functions.vc40-real-cpp.csv` edits were made.

## Reference Artifacts

- Exact-byte sanity disasm: `a\application_option_dialog_flow_20260605_exact_disasm.txt`
  - Original RVA `0x00005410`
  - Exact scaffold symbol `_FUN_00405410_00005410_Exact_RealCpp`
  - Diff count `0 / 783`
- Ghidra decompile checkpoint:
  - `a\application_option_dialog_flow_20260605_decompile.c`
  - `a\application_option_dialog_flow_20260605_decompile.stdout`
  - `a\application_option_dialog_flow_20260605_decompile.stderr`
- Best build artifact:
  - `a\application_option_dialog_flow_20260605_probe2\otwin-match-candidates.dll`
  - `a\application_option_dialog_flow_20260605_probe2\otwin-match-candidates.map`
  - `a\application_option_dialog_flow_20260605_probe2\otwin-match-candidates.pdb`
- Target-scoped reccmp report:
  - `a\application_option_dialog_flow_20260605_reccmp_probe2\otmatch-reccmp-report.html`
  - `a\application_option_dialog_flow_20260605_reccmp_probe2\otmatch-reccmp-report.json`
  - `a\application_option_dialog_flow_20260605_reccmp_probe2\otmatch-reccmp-selection.csv`

## Probe Results

Build command used for the best probe:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\application_option_dialog_flow_20260605_probe2 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_APPLICATION_OPTION_DIALOG_FLOW_20260605_WIP=1
```

Best candidate:

- Symbol: `?OtApplicationOptionDialogFlow_00005410_Candidate@ApplicationOptionDialogFlow_00005410@@QAEXXZ`
- Candidate VA/RVA: `0x100368d0` / `0x000368d0`
- Raw byte diff: `381 / 783`
- reccmp: `64.27%` similar, `0` aligned functions
- Byte diff: `a\application_option_dialog_flow_20260605_probe2_diff_bytes_candidate1.txt`
- Disasm diff: `a\application_option_dialog_flow_20260605_probe2_diff_disasm_candidate1.txt`

Alternate probe:

- Symbol: `?OtApplicationOptionDialogFlowAlt2_00005410_Candidate@ApplicationOptionDialogFlow_00005410@@QAEXXZ`
- Candidate RVA: `0x00036bf0`
- Raw byte diff: `634 / 783`
- Byte diff: `a\application_option_dialog_flow_20260605_probe2_diff_bytes_alt2.txt`

Earlier probe before forcing VC4 intrinsic `strcmp` and `memset` was worse:

- Candidate1 raw diff: `678 / 783`
- Alt2 raw diff: `686 / 783`
- Artifacts: `a\application_option_dialog_flow_20260605_probe1*`

## Non-Maskable Blocker

This is not a byte-identical or legal-mask-only candidate. Address operands for
strings, globals, and imported calls account for many marked bytes, but the
remaining drift includes real instruction and register allocation differences.

The key blockers are:

- Later INI string reads do not keep the original stack-zeroing schedule. The
  original clears `option_value` through a stable `lea ecx,[esp+0c]`,
  `xor eax,eax`, `mov [ecx]`, `mov [ecx+4]`, `mov [ecx+8]` sequence before the
  argument pushes. The best source candidate interleaves pushes and stack writes
  through shifted `[esp+...]` addresses, which changes non-address opcode bytes.
- The menu tail differs in register ownership and branch shape. The original
  keeps the submenu handle in `ebx`, clears the 25-byte scratch with `rep stosd`
  and `stosb`, compares the option globals against zero with branches, and loads
  the `CheckMenuItem` import into `esi`. The candidate uses `esi` for the menu,
  `edi` for `CheckMenuItem`, and computes flags with `cmp global,1; adc; and`.
- The `GraveSites` compare in the original reverses the string cursor registers
  relative to the earlier compares. The semantic source still compiles to a
  valid compare, but the register direction is not consistently original-shaped.

No legal mask ranges are proposed from this checkpoint because the candidate has
non-maskable opcode/register/scheduling differences well beyond relocation,
IAT, direct-call, and string/global address operands.
