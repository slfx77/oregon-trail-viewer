# 0x00422080 EH unwind tail probe

Target bytes at `OriginalRva 0x22080`, size `0xe`:

```text
64 89 0d 00 00 00 00 5e 8b e5 5d c2 10 00
mov fs:[0], ecx; pop esi; mov esp, ebp; pop ebp; ret 10h
```

The four bytes at offsets `0x3-0x6` are the `fs:[0]` immediate/relocation-style
field and are the only bytes expected to vary for a legal mask.

## Probe source

`src/otwin/_recovery/app/mfc_seh_unwind_noesi_probe.cpp` contains no-ASM/no-`_emit`
VC4 source-shaped probes:

- `__stdcall` C++ `try/catch` return-zero and callback-return forms.
- `__stdcall` SEH `__try/__finally` and `__try/__except` forms.
- `__thiscall` member-function variants with four explicit arguments, so the
  generated epilogue still uses `ret 10h`.

Build command used for the closest artifact:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-noesi-this `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /GX
```

Additional flag sweeps also failed to remove the EBX restore:

- `artifacts\otmatch\vc40-noesi_O2` with `/O2`
- `artifacts\otmatch\vc40-noesi_Ox` with `/Ox`
- `artifacts\otmatch\vc40-noesi_O1__Oy_` with `/O1 /Oy-`
- `artifacts\otmatch\vc40-noesi_O2__Oy_` with `/O2 /Oy-`
- `artifacts\otmatch\vc40-noesi_O1__Gf` with `/O1 /Gf`
- `artifacts\otmatch\vc40-noesi_O2__Gf` with `/O2 /Gf`
- `artifacts\otmatch\vc40-noesi-od` with `/Od`

## Closest candidate

Closest symbol:

```text
_OtMfcSehNoEsiCxxReturnZero@16
```

Object:

```text
artifacts\otmatch\vc40-noesi-this\src_otwin__recovery_app_mfc_seh_unwind_noesi_probe.obj
```

The repo disasm diff command was run against the symbol:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x22080 -Size 0xe `
  -CandidatePath artifacts\otmatch\vc40-noesi-this\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40-noesi-this\otwin-match-candidates.map `
  -CandidateSymbol _OtMfcSehNoEsiCxxReturnZero@16 -DumpHex
```

The symbol starts at candidate RVA `0x38992`; the comparable inner tail starts at
candidate RVA `0x389bc` (`symbol + 0x2a`):

```text
original:  64 89 0d 00 00 00 00 5e 8b e5 5d c2 10 00
candidate: 64 89 0d 00 00 00 00 5e 5b 8b e5 5d c2 10
```

Hard mismatch: VC4 emits an extra `pop ebx` at tail offset `0x8`. That shifts
`mov esp, ebp; pop ebp; ret 10h` one byte later, so this is not maskable as a
legal relocation-byte difference.

## 2026-05-27 — re-confirmed structural blocker

Verified the parent-function context at 0x42207F: `pop edi; mov fs:[0], ecx;
pop esi`. The original saves only ESI and EDI, **not EBX**. VC4's SEH machinery
unconditionally saves all three callee-saved registers in any function with a
`__try`/`try` block, so no plain-C++ source shape can produce the EBX-skip
epilogue. The naked-asm path is blocked by project policy.

The most likely path forward is a linker-input change: this 14-byte sequence
probably comes from a prebuilt MFC 4.x runtime object whose author hand-tuned
the prologue. Tracking as a structural blocker rather than a continued
source-shape target.

