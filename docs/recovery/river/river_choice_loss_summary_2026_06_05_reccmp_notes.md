# River Choice Loss Summary 2026-06-05 Reccmp Notes

Target:
- Function: `FUN_00426270_00026270`
- Current manifest symbol: `_OtRiverChoiceLossSummary_00026270_Wip`
- Original: `Oregon32.exe`
- VA/RVA: `0x00426270` / `0x00026270`
- Size: `0x000003de` / 990 bytes
- New isolated WIP TU:
  `src/otwin/_recovery/river/river_choice_loss_summary_20260605_reccmp_wip.cpp`
- Enable macro:
  `OTWIN_ENABLE_RIVER_CHOICE_LOSS_SUMMARY_20260605_RECCMP_WIP`

Scope guard:
- No manifest, product-source, exact-generated, backlog, or root scaffold edits.
- The retained WIP is default-disabled and only emits symbols when the enable
  macro is passed.

## Dossier

The current manifest row remains the low-similarity root placeholder:

```cpp
extern "C" int __cdecl OtRiverChoiceLossSummary_00026270_Wip(int loss_code)
{
    g_drain0_state.river_state = loss_code;
    return Drain0AdvanceText_00400000((loss_code & 15) + 4);
}
```

Ghidra and original disassembly show this is the constructor/init routine for
the river/trade dialog state object allocated by the trade-offer dialog setup.
The function:

- clears state fields at `+0x4c` and `+0x50`;
- allocates a `0x20` raw indexed bitmap and loads resource `0x21d`;
- allocates/locks a `0x7530` scratch buffer;
- loads resources `0x0c22` and `0x0c21`;
- allocates/initializes a `0x428` BITMAPINFO-style block;
- allocates four `0x38` sprite blitters plus one summary sprite;
- loads resource handles `0x0c1c..0x0c20`;
- initializes four loss sprites and one summary overlay, then resets each
  sprite bitmap-info block.

The WIP TU keeps two source-only probes:

- `?OtRiverChoiceLossSummaryProbeA_00426270_20260605@RclsState_00426270_20260605@@QAEPAU1@XZ`
- `?OtRiverChoiceLossSummaryProbeB_00426270_20260605@RclsState_00426270_20260605@@QAEPAU1@XZ`

`ProbeB` is the retained best checkpoint because its table/resource loop is
closer to the original Ghidra pointer form.

## Build And Diff Commands

Enabled candidate build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& { & 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'a\river_choice_loss_summary_20260605_probe4' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_RIVER_CHOICE_LOSS_SUMMARY_20260605_RECCMP_WIP=1') }"
```

Focused byte diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00026270 -Size 0x000003de `
  -CandidatePath a\river_choice_loss_summary_20260605_probe4\otwin-match-candidates.dll `
  -CandidateMapPath a\river_choice_loss_summary_20260605_probe4\otwin-match-candidates.map `
  -CandidateSymbol "?OtRiverChoiceLossSummaryProbeB_00426270_20260605@RclsState_00426270_20260605@@QAEPAU1@XZ"
```

Disassembly transcript:

```text
a\river_choice_loss_summary_20260605_probe4\probeB.diff-disasm.txt
```

Disabled compile check:

```powershell
cmd /c "call C:\msdev\bin\vcvars32.bat >nul && cl /nologo /c /Gd /Zl /O1 /Foa\river_choice_loss_summary_20260605_disabled_check\rcls.obj src\otwin\_recovery\river\river_choice_loss_summary_20260605_reccmp_wip.cpp"
```

Result: disabled object `a\river_choice_loss_summary_20260605_disabled_check\rcls.obj`,
132 bytes.

## Probe Results

Raw byte-diff history:

| Artifact | ProbeA | ProbeB | Notes |
| --- | ---: | ---: | --- |
| `a\river_choice_loss_summary_20260605_probe2` | `853/990` | `865/990` | Initial enabled full-image source probes. |
| `a\river_choice_loss_summary_20260605_probe3` | `768/990` | `719/990` | Fixed state and sprite field offsets. |
| `a\river_choice_loss_summary_20260605_probe4` | `719/990` | `686/990` | Retained best; improved bitmap-info pointer and unsigned sprite-allocation loop. |

Best full-image symbol:

```text
?OtRiverChoiceLossSummaryProbeB_00426270_20260605@RclsState_00426270_20260605@@QAEPAU1@XZ
```

Best artifact:

```text
a\river_choice_loss_summary_20260605_probe4\otwin-match-candidates.dll
a\river_choice_loss_summary_20260605_probe4\otwin-match-candidates.map
a\river_choice_loss_summary_20260605_probe4\probeB.diff-disasm.txt
```

Best raw diff:

```text
Original RVA:  0x00026270
Candidate RVA: 0x0004c440
Size:          990 bytes
Differences:   686 / 990
```

The full raw offset list is in
`a\river_choice_loss_summary_20260605_probe4\probeB.diff-disasm.txt`.

One-row reccmp command used a scratch manifest under the artifact directory:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\run-reccmp-report.ps1 `
  -ManifestPath a\river_choice_loss_summary_20260605_probe4\probeB.reccmp-manifest.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath a\river_choice_loss_summary_20260605_probe4\otwin-match-candidates.dll `
  -CandidatePdbPath a\river_choice_loss_summary_20260605_probe4\otwin-match-candidates.pdb `
  -CandidateMapPath a\river_choice_loss_summary_20260605_probe4\otwin-match-candidates.map `
  -OutputDirectory a\river_choice_loss_summary_20260605_probe4\reccmp_probeB `
  -Program Oregon32.exe -Limit 1 `
  -ReccmpPath .venv-reccmp\Scripts\reccmp-reccmp.exe -FullJson
```

Reccmp result:

```text
75.75% similar to the original
```

Report artifacts:

```text
a\river_choice_loss_summary_20260605_probe4\reccmp_probeB\otmatch-reccmp-report.json
a\river_choice_loss_summary_20260605_probe4\reccmp_probeB\otmatch-reccmp-report.html
```

## Blockers

This is not promotable and no masks are proposed. Remaining bytes include
non-maskable source/codegen drift:

- Early allocator schedule differs: original emits `push 0x7530` before
  loading the cached `GlobalAlloc` function pointer; ProbeB loads `ebx` first.
- The second `new RclsSprite` block does not reproduce the original VC4 shape:
  original uses `mov edi,eax`, tests `edi`, calls with `ecx=edi`, and has a
  cleanup block in the middle of the function; ProbeB tests/calls through
  `eax` and places cleanup thunks after the main body.
- Resource-load loop register assignment is reversed: original uses `ebx` for
  resource id and `edi` for the state slot; ProbeB uses `edi` for resource id
  and `ebx` for the state slot. This is register/opcode drift, not an operand
  mask.
- Local setup-table scheduling still differs around the grouped `0x0b`, `0x07`,
  and `0x7d` assignments, changing instruction order before the sprite setup
  loop.
- The sprite setup loop still has store/load scheduling drift even though the
  semantic fields and offsets are now aligned. Several direct-call operands
  are shifted by real instruction differences, so they cannot be masked.
- The final summary-sprite block has real instruction-order differences around
  zeroing `state+0x2c`, loading `summary_sprite`, and preparing `edx = 0x0b`.

Mask-like address operands exist for EH handler addresses, imports, globals,
and direct calls, but the surrounding instruction stream is not byte-aligned
and contains the non-maskable differences above.

Status: blocked with a readable, default-disabled semantic WIP retained for
future source-shaping work.
