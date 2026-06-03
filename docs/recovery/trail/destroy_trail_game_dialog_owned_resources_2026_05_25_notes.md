# OtDestroyTrailGameDialogOwnedResources source-shaping notes

Target: `OtDestroyTrailGameDialogOwnedResources`, RVA `0x0042a6f0`,
file RVA `0x0002a6f0`, size `0x9a`.

Constraint for this pass: no inline ASM and no manifest edits. Candidate
source lives in
`src/otwin/_recovery/trail/destroy_trail_game_dialog_owned_resources_80pct_wip.cpp`.

## Original shape

The original prologue/callback teardown schedule is:

```asm
push esi
push edi
mov  eax, [ecx]
mov  edi, ecx
push eax
mov  esi, [0043D424h] ; IsBadCodePtr IAT/cache slot
call esi
mov  ecx, [edi+4]
push ecx
call esi
```

The owned-resource cleanup body then uses `esi` for each optional owned
resource and `edi` for the dialog resource owner:

- `[edi+0xa14]` river view
- `[edi+0xa0c]` trail stop text
- `[edi+0x788]` trail stop display
- `[edi+0xa10]` travel overlay
- `[edi+0x78c]` progress view

## 2026-05-25 attempts

Baseline best shapes before this pass were `Wip3` and `Wip11` at `37/154`.
Both match the resource cleanup body structurally but fail the first callback
schedule:

```asm
mov  esi, [PTR_IsBadCodePtr]
push eax
call esi
mov  eax, [edi+4]
push eax
call esi
```

New variants added in this pass:

| Variant | Shape tried | Residual |
|---|---:|---:|
| `Wip19` | separate callback A load, later function-pointer assignment | `43/154` |
| `Wip20` | preloaded callback A and callback B before callee cache | `144/154` |
| `Wip21` | callback-pair subobject alias | `43/154` |
| `Wip22` | callback-pair alias plus callback A temp | `42/154` |
| `Wip23` | `void**` callback array alias plus callback A temp | `43/154` |
| `Wip24` | `void**` callback array with const cached callee | `42/154` |
| `Wip25` | delayed state/callback assignments | `43/154` |
| `Wip26` | explicit `void**` dereference in call arguments | `42/154` |
| `Wip27` | non-register function-pointer local | `43/154` |
| `Wip28` | non-register state/resource locals | `43/154` |
| `Wip29` | reference binding to global function pointer | `147/154` |
| `Wip30` | const function-pointer local | `42/154` |
| `Wip31` | register const function-pointer local | `43/154` |
| `Wip32` | reference-cast callback loads | `43/154` |

Best after this pass remains `Wip3`/`Wip11` at `37/154`.

## Current blocker

`diff-symbol-disasm.ps1` on `Wip11` still reports:

```text
Differences: 37 / 154
All diff offsets: 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0x10, 0x12,
0x22, 0x23, 0x29, 0x2a, 0x2b, 0x3c, 0x3d, 0x3e, 0x43, 0x44, 0x45,
0x56, 0x57, 0x58, 0x5d, 0x5e, 0x5f, 0x71, 0x72, 0x77, 0x78, 0x79,
0x8a, 0x8b, 0x8c, 0x91, 0x92, 0x93
```

Offsets `0x22..` are legitimate direct-call relocation/displacement bytes
once the callback setup closes. Offsets `0x6..0x13` are still real instruction
shape drift:

- VC4 hoists `mov esi, [PTR_IsBadCodePtr]` before `push eax`.
- VC4 reloads callback B with `mov eax, [edi+4]; push eax`, while the original
  uses `mov ecx, [edi+4]; push ecx`.

No candidate in this pass reached mask-only status.

## 2026-06-02 agent pass

Build output used for final measurement:
`artifacts/otmatch/agent-destroy-trail-resources-final`.

The owned WIP TU was left with no content changes. Temporary probes
`Wip53`-`Wip60` were added, built, measured, and removed because none improved
the callback setup:

| Probe shape | Result |
|---|---:|
| Wip28 shape with `#pragma optimize("g", off)` | `148/154` |
| Wip28 shape with `#pragma optimize("a", off)` | `43/154` |
| Wip28 shape with `#pragma optimize("p", off)` | `43/154` |
| Wip28 shape with `#pragma optimize("w", off)` | `43/154` |
| Wip36 shape with `#pragma optimize("g", off)` | `142/154` |
| comma-expression callee selection | `43/154` |
| return-value `|`/`+` expression probes | `48/154` |

Final fresh-build byte measurements in the current dirty tree:

| Variant | Candidate RVA | Residual |
|---|---:|---:|
| manifest `Wip2` | `0x00054db0` | `43/154` |
| `Wip28` | `0x00055e60` | `42/154` |
| `Wip36` | `0x00056360` | `42/154` |
| `Wip44` | `0x00056860` | `42/154` |
| `Wip52` | `0x00056d60` | `42/154` |

Representative `Wip28` diff offsets:

```text
0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0x10, 0x12,
0x22, 0x23, 0x28, 0x29, 0x2a, 0x2b, 0x3c, 0x3d,
0x3e, 0x42, 0x43, 0x44, 0x45, 0x57, 0x58, 0x5c,
0x5d, 0x5e, 0x5f, 0x70, 0x71, 0x72, 0x76, 0x77,
0x78, 0x79, 0x8a, 0x8b, 0x8c, 0x90, 0x91, 0x92,
0x93
```

Disassembly still shows the same non-maskable callback setup wall:

```asm
; original
mov  eax, [ecx]
mov  edi, ecx
push eax
mov  esi, [0043D424h]
call esi
mov  ecx, [edi+4]
push ecx
call esi

; Wip28
mov  eax, [ecx]
mov  edi, ecx
mov  esi, [PTR_IsBadCodePtr_0042a6f0]
push eax
call esi
mov  eax, [edi+4]
push eax
call esi
```

The later owned-resource cleanup remains structurally aligned. After the
callback setup closes, the remaining byte differences are direct-call
displacement bytes in these decimal offset windows: `34-37`, `40-43`,
`60-63`, `66-69`, `86-89`, `92-95`, `112-115`, `118-121`, `138-141`,
and `144-147`. This pass did not produce a byte-identical or mask-only-valid
candidate.

## 2026-06-02 direct-import closure

Final build output:
`artifacts/otmatch/agent-destroy-trail-resources-20260602-final`.

Closed candidate symbol:
`?OtDestroyTrailGameDialogOwnedResources_Wip53@TrailGameDialogOwnedResources_0042a6f0@@QAEXXZ`

Final fresh-build measurement:

| Candidate | Candidate RVA | Residual |
|---|---:|---:|
| `Wip53` | `0x000576c0` | `37/154` |

Raw diff offsets:

```text
0x9, 0xa, 0xb, 0xc, 0x22, 0x23, 0x28, 0x29, 0x2a, 0x2b,
0x3c, 0x3d, 0x3e, 0x42, 0x43, 0x44, 0x45, 0x56, 0x57,
0x58, 0x5c, 0x5d, 0x5e, 0x5f, 0x70, 0x71, 0x72, 0x76,
0x77, 0x78, 0x79, 0x8b, 0x8c, 0x90, 0x91, 0x92, 0x93
```

Proposed manifest mask ranges, in CSV decimal offset format:

```text
9-12 34-37 40-43 60-63 66-69 86-89 92-95 112-115 118-121 138-141 144-147
```

Mask legality:

- `9-12` is the four-byte absolute IAT/import operand in
  `mov esi, dword ptr ds:[imm32]` for `IsBadCodePtr`.
- `34-37`, `40-43`, `60-63`, `66-69`, `86-89`, `92-95`, `112-115`,
  `118-121`, `138-141`, and `144-147` are the four-byte `rel32` operands of
  direct `call E8` instructions to owned-resource destructors and the heap-free
  helper.
- No opcode, register, stack-layout, branch, EH, or scheduler bytes are masked.
  The `Wip53` direct-import shape matches the original callback prologue:

```asm
push eax
mov  esi, [IsBadCodePtr IAT]
call esi
mov  ecx, [edi+4]
push ecx
call esi
```

`/d2sched0` did not move the existing `Wip2`/`Wip28` residuals, and
`/d2sched1` regressed them by two bytes. No `/GX` or per-file flag is needed for
this closure; the residual is now legal operand drift only.
