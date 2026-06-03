# OtRunBrokenWagonTongueEvent recovery notes - 2026-06-03

Scope: `OtRunBrokenWagonTongueEvent` at `Oregon32.exe` VA `0x00417350`,
RVA `0x00017350`, size `0x71`.

Workspace baseline:

- `git status --short --branch` already showed unrelated dirty recovery,
  manifest, backlog, and subsystem work. This pass did not edit the manifest,
  backlog, generated exact files, or shared product TUs.
- Existing retained best before this pass:
  `?OtRunBrokenWagonTongueEventAlt6_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ`,
  candidate RVA `0x00054160` in the short-path default-disabled build,
  raw residual `59/113`.

Source probe:

- Added default-disabled WIP TU:
  `src/otwin/_recovery/trail/broken_wagon_tongue_event_20260603_wip.cpp`.
- Enable with:
  `/DOTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP`.
- Important VC4 command note: `/D...=1` compiled this TU as disabled in the
  focused run. Use the bare `/D...` form above.

Commands used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory bt -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory bu -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory bv -DefaultOptimization /Od -SemanticOptimization /O1
```

The short root output directories were moved after measurement to ignored
artifact storage under `artifacts/otmatch/broken-tongue-20260603/`.

Final enabled probe scan:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `ProbeA` | `0x00053e70` | `103/113` |
| `ProbeB` | `0x00053ef0` | `62/113` |
| `ProbeC` | `0x00053f60` | `103/113` |
| `ProbeD` | `0x00053fe0` | `59/113` |
| `ProbeE` | `0x00054050` | `103/113` |
| `ProbeF` | `0x000540d0` | `65/113` |
| `ProbeG` | `0x00054140` | `103/113` |
| `ProbeH` | `0x000541c0` | `103/113` |
| `ProbeI` | `0x00054240` | `91/113` |
| `ProbeJ` | `0x000542b0` | `91/113` |
| `ProbeK` | `0x00054320` | `89/113` |
| `ProbeL` | `0x00054390` | `58/113` |
| `ProbeM` | `0x00054400` | `103/113` |
| `ProbeN` | `0x00054480` | `103/113` |
| `ProbeO` | `0x00054500` | `100/113` |
| `ProbeP` | `0x00054570` | `103/113` |
| `ProbeQ` | `0x000545f0` | `100/113` |
| `ProbeR` | `0x00054660` | `100/113` |
| `ProbeS` | `0x000546c0` | `59/113` |
| `ProbeT` | `0x00054730` | `103/113` |
| `ProbeU` | `0x000547b0` | `59/113` |

Best measured probe:

- Symbol:
  `?ProbeL_20260603@TrailEventRunner_BrokenWagonTongue_20260603@@QAEXXZ`
- Artifact:
  `artifacts/otmatch/broken-tongue-20260603/bt/otwin-match-candidates.dll`
- Candidate RVA: `0x00054390`
- Raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x53, 0x58, 0x5b, 0x5d, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6d, 0x6e, 0x6f, 0x70`.

Legal mask ranges if the hard bytes ever close:

- `0x02-0x05`: `g_appInstance` absolute address operand.
- `0x0c-0x0f`: `g_trailEventTempText` immediate address pushed for
  `LoadStringA`.
- `0x18-0x1b`: `LoadStringA` IAT operand.
- `0x20-0x23`: source `g_journeyState` absolute address operand.
- `0x26-0x2d`: `g_trailEventTextArgument` store address plus
  `g_trailEventTempText` immediate value.
- `0x38-0x3b`: direct call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`; only `0x39-0x3a` differ in
  this layout because two displacement bytes happen to match.
- `0x41-0x44`: tail `g_journeyState` absolute address operand. Offset `0x40`
  is not maskable because it is the ModR/M register byte.

Remaining non-maskable blockers in `ProbeL`:

- Resolver setup still emits `mov dx,[ecx+0a2h]` / `push edx` at raw offsets
  `0x30` and `0x35`; the original emits `mov ax,[ecx+0a2h]` / `push eax`.
- Tail reload uses `esi` as the journey pointer (`8b 35 ...`) instead of
  original `edx` (`8b 15 ...`), making raw offset `0x40` non-maskable.
- Flag pointer is now correct in `edi`, but route flags and spare mask are
  swapped away from the target shape: candidate keeps route flags in `cx` and
  mask in `dx`; original uses route flags in `si` and mask in `cx`.
- The xor/store tail consequently emits byte xor `xor cl,8` and stores `cx`;
  original emits word xor `xor si,8` and stores `si`.
- Final tongue store uses `[esi+0a2h]`; original uses `[edx+0a2h]`.
- Branch-distance and trailing-byte differences after the xor/store are
  consequences of the shorter byte-xor tail and are not maskable.

Conclusion:

No promotable closure was found. `ProbeL` is the best retained source-only WIP
at `58/113`, a one-byte improvement over the older retained `59/113` floor,
but the remaining differences are register/opcode/addressing-mode drift, not
address/import/direct-call operands.

Final guardrail:

- Default-disabled rebuild:
  `artifacts/otmatch/broken-tongue-20260603/bv/otwin-match-candidates.dll`.
- The new TU compiled to a 150-byte inert object with no
  `TrailEventRunner_BrokenWagonTongue_20260603` symbols in the map.
- One-symbol diff for the prior retained best
  `?OtRunBrokenWagonTongueEventAlt6_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ`
  stayed at `59/113` raw residual in the default-disabled build.
