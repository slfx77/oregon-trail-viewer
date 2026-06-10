# OtDispatchTrailScenePhaseCallbacks 2026-06-05 Reccmp WIP

## Scope

- Original: `Oregon32.exe` RVA `0x00019200`, size `0x77`.
- Manifest candidate at start of pass: `_OtDispatchTrailScenePhaseCallbacks_00419200_RealCpp`.
- Focused WIP source: `src/otwin/_recovery/trail/trail_scene_phase_dispatch_20260605_reccmp_wip.cpp`.
- The WIP source is default-disabled by `OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260605_RECCMP_PROBES`, which defaults to `0`.
- No manifest, backlog, product TU, or exact scaffold edits were made for this pass.

## Baseline

Current user-supplied comparison artifacts:

- `artifacts/otmatch/vc40/wip-residuals-current-20260605-menu-command-range/wip-residual-dashboard.csv`
- `artifacts/otmatch/vc40/reccmp-wip-current-20260605-menu-command-range/otmatch-reccmp-report.html`
- `artifacts/otmatch/vc40/reccmp-wip-current-20260605-menu-command-range/otmatch-reccmp-report.json`

The current reccmp JSON row for this symbol is:

| address | name | matching | recomp |
| --- | --- | --- | --- |
| `0x419200` | `_OtDispatchTrailScenePhaseCallbacks_00419200_RealCpp` | `0.883720930232558` | `0x1006e634` |

Baseline byte/disasm diff against `a/menu_command_range_product_promote_probe2` remained `28/119`, with legal relocation/address drift at `0x11-0x14`, `0x1b-0x1e`, `0x39-0x3c`, and `0x42-0x45`, plus the hard non-maskable dispatch drift at `0x4f-0x5a`.

Original dispatch block:

```asm
0041924C: 8B 4D 00           mov ecx,dword ptr [ebp+0]
0041924F: 66 89 1D 72 B6 43  mov word ptr ds:[0043B672h],bx
00419256: BF 01 00 00 00     mov edi,1
0041925B: 8B 01              mov eax,dword ptr [ecx]
0041925D: FF 50 04           call dword ptr [eax+4]
```

## Probe Build

Default-disabled compile check:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Foa\tspd20260605q\trail_scene_phase_dispatch_20260605_reccmp_wip.default2.obj src\otwin\_recovery\trail\trail_scene_phase_dispatch_20260605_reccmp_wip.cpp
```

Result: object length `132`, confirming the WIP file contributes no probe symbols by default.

Enabled compile check:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260605_RECCMP_PROBES=1 /Foa\tspd20260605q\trail_scene_phase_dispatch_20260605_reccmp_wip.enabled2.obj src\otwin\_recovery\trail\trail_scene_phase_dispatch_20260605_reccmp_wip.cpp
```

Result: object length `5940`.

Focused candidate build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\tspd20260605r2 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260605_RECCMP_PROBES=1
```

Scan command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File docs\recovery\scan-wip-alt-candidates.ps1 -BuildDirectories a\tspd20260605r2 -OutputCsv a\tspd20260605r2\trail-dispatch-20260605-scan.csv -ObjectPattern 'trail_scene_phase_dispatch_20260605' -MaxDiff 140
```

Representative diff artifacts:

- `a/tspd20260605r2/trail-dispatch-20260605-scan.csv`
- `a/tspd20260605r2/Alt300.bytes.txt`
- `a/tspd20260605r2/Alt300.disasm.txt`
- `a/tspd20260605r2/Alt306.bytes.txt`
- `a/tspd20260605r2/Alt306.disasm.txt`
- `a/tspd20260605r2/Alt310.bytes.txt`
- `a/tspd20260605r2/Alt310.disasm.txt`

## Results

| Family | Symbols | Size | Raw diff | Notes |
| --- | --- | ---: | ---: | --- |
| Plateau | `Alt300`, `Alt301`, `Alt302`, `Alt304`, `Alt307`, `Alt308`, `Alt311`, `Alt312` | `119` | `28/119` | Same hard drift at `0x4f-0x5a`; store scheduled after `mov edi,1`. |
| Raw-store | `Alt306`, `Alt309` | `119` | `29/119` | Store moves earlier, but `mov ecx,[ebp+0]` moves after `mov edi,1`; hard drift shifts to `0x4c-0x54` plus `0x56-0x59`. |
| Branch diagnostic | `Alt303`, `Alt310` | `123` | `59/119` | Store can follow `mov ecx`, but only with inserted compare/branch bytes and shifted tails. |
| Guard regression | `Alt305` | `124` | `70/119` | Extra guard reshapes the loop and is not useful. |

Best plateau block, `Alt300`:

```asm
0000004C: 8B 4D 00           mov ecx,dword ptr [ebp+0]
0000004F: BF 01 00 00 00     mov edi,1
00000054: 66 89 1D 00 00 00  mov word ptr ds:[00000000h],bx
0000005B: 8B 01              mov eax,dword ptr [ecx]
0000005D: FF 50 04           call dword ptr [eax+4]
```

Raw-store family, `Alt306`:

```asm
0000004C: 66 89 1D 00 00 00  mov word ptr ds:[00000000h],bx
00000053: BF 01 00 00 00     mov edi,1
00000058: 8B 4D 00           mov ecx,dword ptr [ebp+0]
0000005B: 8B 01              mov eax,dword ptr [ecx]
0000005D: FF 50 04           call dword ptr [eax+4]
```

Branch diagnostic, `Alt310`:

```asm
0000004C: 8B 4D 00           mov ecx,dword ptr [ebp+0]
0000004F: 3B DB              cmp ebx,ebx
00000051: 66 89 1D 00 00 00  mov word ptr ds:[00000000h],bx
00000058: 75 05              jne 0000005F
0000005A: BF 01 00 00 00     mov edi,1
0000005F: 8B 01              mov eax,dword ptr [ecx]
00000061: FF 50 04           call dword ptr [eax+4]
```

`Alt310` is useful only diagnostically: VC4 can be induced to place the store after the selected-callback load, but the C expression requires an always-false branch shape that is non-maskable and lengthens the function.

## Mask Assessment

Legal masks already represented by the manifest:

- `0x11-0x14` / decimal `17-20`: absolute operand for the owner-window global store.
- `0x1b-0x1e` / decimal `27-30`: absolute/displacement operand for the callback table access.
- `0x39-0x3c` / decimal `57-60`: direct-call relative operand for the gate dependency.
- `0x42-0x45` / decimal `66-69`: absolute operand for the runtime-state global load.

The dispatch flag address operand would be legal only after the surrounding instruction order is byte-aligned with the original store. In the current plateau and raw-store candidates, offsets `0x4f-0x5a` or `0x4c-0x54` are instruction-schedule drift, not just address-operand drift, so they cannot be masked.

## Blocker

No byte-identical or legal-mask-only semantic C++ candidate was recovered in this pass. The best readable checkpoint remains the plateau family, represented by `Alt300`, with raw diff `28/119`. The non-maskable blocker is still the dispatch flag/store scheduling region: original emits `mov ecx,[ebp+0]`, flag store, `mov edi,1`, then the vtable call; VC4 keeps choosing either `mov ecx`, `mov edi,1`, flag store, vtable call, or flag store, `mov edi,1`, `mov ecx`, vtable call. Branch-shaped C can approach the order but introduces hard extra opcodes.

Promotable status: blocked, not promotable.
