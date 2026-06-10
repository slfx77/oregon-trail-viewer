# FUN_00401000 Bootstrap/Numeric Edit Filter WIP Notes

Assigned lane: `FUN_00401000_00001000`, `Oregon32.exe` RVA `0x00001000`, size `0x105`.

The current manifest symbol `_OtBootstrapIniAndResourceProbe_00001000_Wip` is still misleading. A fresh targeted Ghidra decompile on 2026-06-05 identified the body as:

```c
void FUN_00401000(HWND dialog, int control_id)
```

Behavior: read up to 8 chars from a dialog edit control, copy the text into a filtered buffer, remove bytes outside `'0'..'9'`, and if the text changed, call `SetWindowTextA` then `PostMessageA(control, 0xb7, 0, 0)`.

## Dossier

- Manifest row: `FUN_00401000_00001000`, binary `Oregon32.exe`, original VA `0x00401000`, RVA `0x00001000`, size `0x00000105`, candidate `_OtBootstrapIniAndResourceProbe_00001000_Wip`, no masks.
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, byte-emitted `FUN_00401000_00001000_Exact_RealCpp`.
- Existing placeholder: `src/otwin/_recovery/root/scaffold_drain_to_50_wip.cpp`, returns `Drain50ResourceStep_00400000(1, 0x10)`.
- Focused WIP TU: `src/otwin/_recovery/app/bootstrap_ini_resource_probe_20260605_wip.cpp`, default-disabled by `OTWIN_ENABLE_BOOTSTRAP_INI_RESOURCE_PROBE_20260605_WIP`.
- Targeted Ghidra output was generated outside the repo at `%TEMP%\otwin_bootstrap_401000_decompile_20260605.c`.

## Focused Builds

All builds used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_BOOTSTRAP_INI_RESOURCE_PROBE_20260605_WIP=1
```

Best final artifact:

`artifacts\otmatch\vc40-bootstrap-401000-20260605-p4\otwin-match-candidates.dll`

## Candidate Results

Best raw candidate:

- Symbol: `_OtFilterNumericEditText_00001000_CommaZeroPostWip`
- Candidate RVA in p4 artifact: `0x00036d10`
- Raw residual: `62 / 261`
- Diff offsets:

```text
0x3, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf,
0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
0x20, 0x21, 0x22, 0x24, 0x25, 0x26, 0x27, 0x28,
0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x30,
0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x3a, 0x3b,
0x3c, 0x3d, 0x50, 0x5d, 0xe1, 0xe2, 0xe3, 0xe4,
0xf9, 0xfa, 0xfb, 0xfc
```

Other measured p4 candidates:

- `_OtFilterNumericEditText_00001000_PostStructWip`: `64 / 261`. This keeps the inline copy/filter/compare body byte-identical from `0x3e` through `0xda`, but VC4 assigns `GetDlgItem` to `ebx` and `dialog` to `ebp`, opposite the original tail.
- `_OtFilterNumericEditText_00001000_CommaZeroCursorSeedPostWip`: `242 / 261`, regressed after cursor seeding.

Earlier p2/p3 probes:

- `_OtFilterNumericEditText_00001000_CallInitCommaZeroPostWip`: `62 / 261`, same byte count and offsets as `CommaZeroPostWip`.
- `_OtFilterNumericEditText_00001000_RegisterPtrPostWip`: `64 / 261`.
- `_OtFilterNumericEditText_00001000_RegisterDialogPostWip`: `68 / 261`.
- `_OtFilterNumericEditText_00001000_DirectPostWip`: `247 / 261`; `""` emitted a string-literal byte load and shifted the body.
- `_OtFilterNumericEditText_00001000_LocalArraysPostWip`: `242 / 261`.
- `_OtFilterNumericEditText_00001000_LocalArraysCommaZeroPostWip`: `65 / 261`.

## Residual Classification

Not byte-identical and not mask-only.

Mask-valid in the best raw symbol:

- `0x3a-0x3d`: `GetWindowTextA` IAT operand.
- `0xe1-0xe4`: `SetWindowTextA` IAT operand.
- `0xf9-0xfc`: `PostMessageA` IAT operand.

Real shape drift:

- `0x03-0x36`: first-call setup/prologue schedule. Original computes filtered and original buffer addresses, saves `ebx/esi/edi/ebp`, stages `GetWindowTextA` and nested `GetDlgItem` args, loads `GetDlgItem` into `ebp`, pushes `dialog` in `ebx`, then zeroes the filtered buffer through `eax` immediately before `call ebp`. The best raw candidate zeroes part of the filtered buffer earlier and calls `GetDlgItem` before staging the outer `GetWindowTextA` args.
- `0x50` and `0x5d`: inline `strcpy` register-save shape. Original uses `eax` to preserve the copied length across `shr ecx,2`; the best raw candidate uses `edx`.

The near-best `PostStructWip` has a cleaner middle body but still has non-maskable tail register/call-shape drift at the two later `GetDlgItem` calls. No candidate in this pass is safe to promote or mask.
