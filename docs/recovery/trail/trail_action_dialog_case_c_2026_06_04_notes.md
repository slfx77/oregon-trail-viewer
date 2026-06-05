# Trail Action Dialog Case C WIP - 2026-06-04

Target: `FUN_0042bea0_0002bea0`, `Oregon32.exe` RVA `0x0002bea0`,
VA `0x0042bea0`, size `0x186` / 390 bytes.

Current manifest row remains unchanged and still points at
`_OtTrailActionDialogCaseC_0002bea0_Wip` in
`src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`.

## Source

New guarded TU:
`src/otwin/_recovery/trail/trail_action_dialog_case_c_20260604_wip.cpp`.

The TU defaults off:
`OTWIN_ENABLE_TRAIL_ACTION_DIALOG_CASE_C_20260604_WIP` defaults to `0`.

Retained source is semantic C++ only. It models the owner as 16 trail-action
controls, each with three `PositionedBitmap` states. Case C dispatches the
`state_c` bitmap for command ids `0x0fd2..0x0fe1` and calls the already-recovered
`OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0)`.

Important layout/order detail:

- `0x0fd2` maps to offset `0x698` (`travel.state_c`).
- `0x0fd3` maps to offset `0x710` (`pause.state_c`).
- `0x0fd4..0x0fe1` map linearly to offsets `0x008..0x620`.

## Baseline

Artifacts:

- `a\case_c_20260604_dossier\exact_scaffold_disasm.txt`
- `a\case_c_20260604_dossier\placeholder_wip_byte_diff.txt`

The exact scaffold row still compares at `0 / 390`. The manifest-owned root
placeholder remains broad drift at `373 / 390` against this function.

## Validation

Default-disabled full build from `O:\` with VC4:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\cc0 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The short output path `a\cc0` linked successfully. A longer retry path
`a\case_c_20260604_disabled_final` hit `LINK : fatal error LNK1141: failure
during build of exports file`; the short-path retry indicates this was
VC4/linker fragility in the dirty tree, not a source compile failure.

Default-disabled manifest summary on `a\cc0`:

- `match: 459`
- `mismatch: 397`
- Artifact: `a\case_c_20260604_dossier\cc0_disabled_manifest_summary.txt`

That summary reflects the active dirty-tree WIP baseline; this task did not
edit the manifest, backlog, build script, product tree, or exact scaffold.

Enabled candidate build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\case_c_20260604_enabled2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_ACTION_DIALOG_CASE_C_20260604_WIP=1
```

Best symbol:
`?OtTrailActionDialogCaseC_0002bea0_Wip@TrailActionDialogCaseC_0042bea0_20260604@@QAEXPAXI@Z`

Raw byte diff:

- Original RVA: `0x0002bea0`
- Candidate RVA: `0x00060a80`
- Size: `390`
- Differences: `36 / 390`

Artifacts:

- `a\case_c_20260604_enabled2\otwin-match-candidates.dll`
- `a\case_c_20260604_enabled2\otwin-match-candidates.map`
- `a\case_c_20260604_dossier\enabled2_member_byte_diff.txt`
- `a\case_c_20260604_dossier\enabled2_member_disasm_diff.txt`
- `a\case_c_20260604_dossier\enabled2_mask_check.txt`

## Mask Review

This is a mask-valid semantic C++ candidate, not byte-identical. The
instruction bytes, register choices, branch shape, stack arguments, field
offsets, and `ret 8` epilogues match. The remaining raw differences are only
the switch jump-table absolute operand and direct-call displacement operands.

Legal mask ranges for this candidate:

- `0x15-0x18`: switch jump-table absolute operand.
- `0x29-0x2c`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0x40-0x43`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0x54-0x57`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0x6b-0x6e`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0x82-0x85`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0x99-0x9c`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0xb0-0xb3`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0xc7-0xca`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0xde-0xe1`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0xf5-0xf8`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0x10c-0x10f`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0x123-0x126`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0x13a-0x13d`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0x151-0x154`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0x168-0x16b`: direct call to `OtBlitWrappedPositionedBitmap`.
- `0x17f-0x182`: direct call to `OtBlitWrappedPositionedBitmap`.

`enabled2_mask_check.txt` reports:
`Diff offsets outside legal mask ranges: 0`.

## Hard Blockers

No non-maskable codegen blocker remains in the enabled member-method candidate.
Promotion is intentionally blocked by task scope:

- The manifest row was not edited.
- The current manifest symbol is still the root placeholder
  `_OtTrailActionDialogCaseC_0002bea0_Wip`.
- This candidate would require a manifest symbol update to the decorated member
  symbol above plus the legal mask ranges listed here.
- Full-manifest promotion evidence was not produced because promotion edits
  were explicitly out of scope and the dirty tree currently has many unrelated
  WIP failures.

No naked asm, `_emit`, byte arrays, or oracle snippets were retained.

## Main-Agent Promotion

Promoted on 2026-06-04 to product-tree source:
`src/otwin/trail/trail_action_dialog_case_c_20260604.cpp`.

Manifest row `FUN_0042bea0_0002bea0` now points at:
`?OtTrailActionDialogCaseC_20260604_RealCpp@TrailActionDialogCaseC_0042bea0_20260604@@QAEXPAXI@Z`

Product-tree diff against `Oregon32.exe` RVA `0x0002bea0`:

- Candidate artifact: `a\case_c_product_probe1\otwin-match-candidates.dll`
- Candidate RVA: `0x00060a80`
- Raw differences: `36 / 390`
- Non-mask residual: `0 / 390`

Manifest mask ranges:
`21-24 41-44 64-67 84-87 107-110 130-133 153-156 176-179 199-202 222-225 245-248 268-271 291-294 314-317 337-340 360-363 383-386`

Full manifest gate after re-anchoring blank-symbol layout-sensitive rows:

```powershell
match-functions.ps1 -SummaryOnly -AllowMismatches
```

Result against `a\case_c_product_probe1`:

- `match: 706`
- `mismatch: 150`

The two `OtFreePositionedBitmapEhThunk_00429d35/00429d40` rows were left
unchanged by the reanchor helper because only exact small-stub byte hits were
available in this link; they remain part of the active WIP queue.
