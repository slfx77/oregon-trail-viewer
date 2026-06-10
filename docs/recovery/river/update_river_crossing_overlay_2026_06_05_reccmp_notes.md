# OtUpdateRiverCrossingOverlay 2026-06-05 Reccmp Notes

Target:
- Function: `OtUpdateRiverCrossingOverlay`
- Original RVA: `0x00027e80`
- Original VA: `0x00427e80`
- Size: `0x72` / `114`
- Current manifest symbol:
  `?OtUpdateRiverCrossingOverlayAlt3_00427e80_RealCpp@RiverCrossingOverlayState_00427e80@@QAEXPAX0@Z`

Starting point:
- User-provided baseline: `726/856`, `130` WIP mismatches.
- Candidate artifact for comparison:
  `a\menu_command_range_product_promote_probe2`.
- Current diagnostics:
  `artifacts\otmatch\vc40\wip-residuals-current-20260605-menu-command-range\wip-residual-dashboard.csv`
  and
  `artifacts\otmatch\vc40\reccmp-wip-current-20260605-menu-command-range\otmatch-reccmp-report.html/json`.
- Dashboard row reports `93/114` raw residual for the manifest `Alt3` symbol.
- Reccmp reports `57.89473684210527%` for the manifest `Alt3` symbol.

Current original instruction skeleton:

```asm
83 EC 04              sub esp,4
A1 58 9D 43 00        mov eax,[00439D58]
66 83 78 56 00        cmp word ptr [eax+56h],0
53 56 57              push ebx / push esi / push edi
8B F1                 mov esi,ecx
8B 86 94 00 00 00     mov eax,[esi+94h]
66 83 40 28 02        add word ptr [eax+28h],2
8B 86 94 00 00 00     mov eax,[esi+94h]
8B 5C 24 18           mov ebx,[esp+18h]
66 FF 40 2A           inc word ptr [eax+2Ah]
53                    push ebx
8B 8E 90 00 00 00     mov ecx,[esi+90h]
66 83 41 28 02        add word ptr [ecx+28h],2
8B 8E 90 00 00 00     mov ecx,[esi+90h]
66 FF 41 2A           inc word ptr [ecx+2Ah]
8B CE                 mov ecx,esi
E8 ...                call OtRenderRiverCrossingBackdrop
```

New checkpoint:
- `src/otwin/_recovery/river/update_river_crossing_overlay_20260605_reccmp_wip.cpp`
- Default-disabled by
  `OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260605_RECCMP_WIP`.

Probe build:

```powershell
cmd /c "call C:\msdev\bin\vcvars32.bat >nul && cl /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260605_RECCMP_WIP=1 /Foa\rco605_probe1\rco605.obj src\otwin\_recovery\river\update_river_crossing_overlay_20260605_reccmp_wip.cpp && link /nologo /DLL /NOENTRY /INCREMENTAL:NO /DEBUG /OUT:a\rco605_probe1\rco605.dll /MAP:a\rco605_probe1\rco605.map /PDB:a\rco605_probe1\rco605.pdb a\rco605_probe1\rco605.obj"
```

Artifacts:
- `a\rco605_probe1\rco605.dll`
- `a\rco605_probe1\rco605.map`
- `a\rco605_probe1\rco605.obj`
- `a\rco605_probe1\wip138_bytes.txt`
- `a\rco605_probe1\wip138_disasm.txt`
- `a\rco605_probe1\wip137_asm_diagnostic_disasm.txt`
- `/O2` flag check artifact: `a\rco605_o2\rco605.dll`

Disabled compile check:

```powershell
cmd /c "call C:\msdev\bin\vcvars32.bat >nul && cl /nologo /c /Gd /Zl /O1 /Foa\rco605_disabled\rco605.obj src\otwin\_recovery\river\update_river_crossing_overlay_20260605_reccmp_wip.cpp"
```

Probe residuals against original RVA `0x00027e80`, size `0x72`:

| Symbol | Raw diff | Finding |
| --- | ---: | --- |
| `?Wip136@RcoState605@@QAEXPAX0@Z` | `113/114` | Inline asm dead compare, no forced stack slot; VC4 saves callee registers before the asm block. |
| `?Wip137@RcoState605@@QAEXPAX0@Z` | `113/114` | Same as `Wip136`; the unused volatile stack anchor is optimized away. |
| `?Wip138@RcoState605@@QAEXPAX0@Z` | `87/114` | Best retained source-only class; exact prologue and body schedule, but hard `jne` plus volatile word store remains. |
| `?Wip139@RcoState605@@QAEXPAX0@Z` | `87/114` | Inverted branch ties `Wip138`; hard `je` plus volatile word store remains. |
| `?Wip140@RcoState605@@QAEXPAX0@Z` | `113/114` | Branch-free source-only gate regresses to the byte-test class. |
| `?Wip141@RcoState605@@QAEXPAX0@Z` | `113/114` | Address-spelled branch-free source-only gate also regresses to the byte-test class. |

The `/O2` build in `a\rco605_o2` produced the same residuals as `/O1`; it did
not remove the branch/store payload from `Wip138`/`Wip139`.

Best raw diff (`Wip138`):

```text
Differences: 87 / 114
All diff offsets:
0x4, 0x5, 0x6, 0x7,
0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d,
0x1e, 0x1f, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,
0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35,
0x36, 0x37, 0x38, 0x39, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41,
0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c,
0x4d, 0x4e, 0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,
0x5a, 0x5b, 0x5c, 0x5d, 0x5f, 0x60, 0x65, 0x66, 0x69, 0x6a, 0x6b,
0x6c, 0x6d, 0x6e, 0x6f, 0x70
```

`Wip138` disassembly finding:

```asm
00000000: 83 EC 04           sub         esp,4
00000003: A1 00 00 00 00     mov         eax,[00000000]
00000008: 66 83 78 56 00     cmp         word ptr [eax+56h],0
0000000D: 53                 push        ebx
0000000E: 56                 push        esi
0000000F: 57                 push        edi
00000010: 8B F1              mov         esi,ecx
00000012: 75 07              jne         0000001B
00000014: 66 C7 44 24 0E 00  mov         word ptr [esp+0Eh],0
          00
0000001B: 8B 86 94 00 00 00  mov         eax,dword ptr [esi+00000094h]
```

The first `0x12` bytes match the original instruction structure except the
global load operand at offsets `0x04-0x07`, which would be a legal mask only
after the rest of the stream aligns. The non-maskable blocker is the inserted
branch/store block at candidate offsets `0x12-0x1a`:

```asm
75 07                    jne +7
66 C7 44 24 0E 00 00     mov word ptr [esp+0Eh],0
```

After that block, the layer updates, owner load, render-call setup, saved
register restores, stack release, and `ret 8` follow the original schedule but
are shifted by the inserted bytes. Because the direct-call sites are shifted,
their rel32 operands cannot be legally masked in this candidate.

Inline asm diagnostic:
- `Wip136`/`Wip137` prove a mnemonic asm block can emit the dead
  `mov eax,[global]; cmp word ptr [eax+56h],0`, but VC4 places
  `push ebx; push esi; push edi; mov esi,ecx` before the asm block when the
  readable C++ body needs those callee-save registers. That is a prologue
  order mismatch, not an address mask.
- The unused volatile stack anchor in `Wip137` did not produce the original
  `sub esp,4` / `add esp,4` pair.

Mask assessment:
- No mask proposal is defensible for the 2026-06-05 probes.
- If a future candidate aligns the instruction stream, legal masks would be
  limited to the absolute global operand at `0x04-0x07` and direct-call rel32
  operands at original offsets `0x44-0x47`, `0x52-0x55`, `0x5c-0x5f`, and
  `0x65-0x68`.
- Current residual includes real opcode/control-flow/store bytes and shifted
  call sites, so it is not byte-identical or mask-only-valid.

Status:
- Blocked on a source-shape/codegen issue.
- Best retained checkpoint is `Wip138` / `Wip139` at `87/114`.
- The prior manifest `Alt3` remains `93/114`; this checkpoint improves the
  diagnostic body shape but does not close.
