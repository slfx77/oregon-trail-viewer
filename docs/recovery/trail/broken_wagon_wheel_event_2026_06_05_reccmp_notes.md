# OtRunBrokenWagonWheelEvent reccmp notes - 2026-06-05

Target: Oregon32.exe RVA 0x173d0, size 0x70.

Scope for this pass was intentionally limited to a default-disabled WIP translation unit:

- `src/otwin/_recovery/trail/broken_wagon_wheel_event_20260605_reccmp_wip.cpp`
- guard: `OTWIN_ENABLE_BROKEN_WAGON_WHEEL_EVENT_20260605_RECCMP_WIP`, default `0`

No manifest, product TU, exact/generated scaffold, backlog, or shared file was edited.

## Baseline

Fresh baseline build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wheel_20260605_reccmp_base -DefaultOptimization /Od -SemanticOptimization /O1
```

Baseline manifest summary:

```text
Function match failures: 130/856
```

Focused baseline diffs:

- `?OtRunBrokenWagonWheelEventAlt12_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ`: candidate RVA 0x00059250, 103/112.
- `?OtRunBrokenWagonWheelEventAlt23_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ`: candidate RVA 0x00059780, 39/112.

`tools\otmatch\run-reccmp-report.ps1` generated annotations/selection under `a\wheel_20260605_reccmp_base\reccmp-wheel`, but could not run reccmp because `reccmp-reccmp` was not on PATH and `RECCMP_RECCMP` was unset in this environment.

## WIP probe results

Enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wheel_20260605_reccmp_p4 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCFlags "/DOTWIN_ENABLE_BROKEN_WAGON_WHEEL_EVENT_20260605_RECCMP_WIP=1"
```

Candidate scan from `a\wheel_20260605_reccmp_p4`:

```text
ReccmpA 0x00059a40 39/112
ReccmpB 0x00059ab0 39/112
ReccmpC 0x00059b20 39/112
ReccmpD 0x00059b90 39/112
ReccmpF 0x00059c70 39/112
ReccmpG 0x00059ce0 39/112
ReccmpH 0x00059d50 39/112
ReccmpM 0x00059fc0 39/112
ReccmpO 0x0005a0b0 39/112
ReccmpQ 0x0005a1a0 39/112
ReccmpS 0x0005a290 39/112
ReccmpE 0x00059c00 42/112
ReccmpI 0x00059dc0 45/112
ReccmpK 0x00059ec0 55/112
ReccmpN 0x0005a030 102/112
ReccmpL 0x00059f40 103/112
ReccmpP 0x0005a120 103/112
ReccmpR 0x0005a210 103/112
ReccmpT 0x0005a300 103/112
ReccmpJ 0x00059e30 110/112
```

Best retained checkpoint:

- Symbol: `?OtRunBrokenWagonWheelEventReccmpB_20260605@TrailEventRunner_BrokenWagonWheelReccmp_20260605@@QAEXXZ`
- Candidate RVA: 0x00059ab0
- Artifact path: `a\wheel_20260605_reccmp_p4`
- Diff artifact: `a\wheel_20260605_reccmp_p4\reccmpB_diff_bytes.txt`
- Disasm artifact: `a\wheel_20260605_reccmp_p4\reccmpB_disasm.txt`
- Raw residual: 39/112

Raw diff offsets for ReccmpB:

```text
0x2, 0x3, 0x4, 0x5, 0xc, 0xd, 0xe, 0xf, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x5b, 0x63
```

Legal-maskable residual bytes, if the hard register/opcode misses were solved:

- `0x02-0x05`: absolute address operand for `g_appInstance`.
- `0x0c-0x0f`: immediate address operand for `g_trailEventTempText` pushed to `LoadStringA`.
- `0x18-0x1b`: imported `LoadStringA` pointer operand.
- `0x20-0x23`: absolute address operand for first `g_journeyState` load.
- `0x26-0x29`: absolute address operand for `g_trailEventTextArgument` store.
- `0x2a-0x2d`: absolute address operand for `g_trailEventTempText` stored into `g_trailEventTextArgument`.
- `0x38-0x3a`: direct call displacement to `OtResolveBrokenSupplyEventDependency_RealCpp`; the fourth displacement byte at `0x3b` happens to match in this build.
- `0x41-0x44`: absolute address operand for tail `g_journeyState` load; opcode/register bytes match here.

Non-maskable blocker in ReccmpB:

```text
Original 004173FE: 66 8b 81 9e 00 00 00   mov ax, word ptr [ecx+9Eh]
Candidate +0x2e:   66 8b 91 9e 00 00 00   mov dx, word ptr [ecx+9Eh]

Original +0x35:    50                     push eax
Candidate +0x35:   52                     push edx

Original +0x45:    8d 77 5a               lea esi, [edi+5Ah]
Candidate +0x45:   8d 4f 5a               lea ecx, [edi+5Ah]

Original tail:     mov dx,[esi] / mov cx,dx / and cx,2 / test cx,cx / mov [esi],dx
Candidate tail:    mov dx,[ecx] / mov si,dx / and si,2 / test si,si / mov [ecx],dx
```

These are opcode, register, and addressing-mode byte differences at offsets `0x30`, `0x35`, `0x46`, `0x4a`, `0x4d`, `0x50`, `0x5b`, and `0x63`; they are not legal relocation/IAT/global/direct-call masks.

## Disabled verification

Default-disabled build after adding the WIP file:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wheel_20260605_reccmp_disabled -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: build succeeded.

Manifest summary on the disabled artifact:

```text
Function match failures: 130/856
```

`Select-String` for `BrokenWagonWheelReccmp_20260605|ReccmpB_20260605` in `a\wheel_20260605_reccmp_disabled\otwin-match-candidates.map` returned no matches, confirming the WIP code is absent when the guard is left at its default.

Focused disabled diffs:

- Alt12 remains 103/112: `a\wheel_20260605_reccmp_disabled\alt12_diff_bytes.txt`
- Alt23 remains 39/112 with the same offset set as ReccmpB: `a\wheel_20260605_reccmp_disabled\alt23_diff_bytes.txt`

## Conclusion

This pass did not find a byte-identical or mask-only-valid C++ shape. The best checkpoint preserves a semantic, default-disabled candidate that reaches the known 39/112 family, but VC4 continues to allocate the wagon-wheel supply count through `DX/EDX` instead of `AX/EAX`, and the route-stop flag pointer/test path through `ECX/SI` instead of `ESI/CX`. Those residuals are concrete non-maskable register/opcode differences.
