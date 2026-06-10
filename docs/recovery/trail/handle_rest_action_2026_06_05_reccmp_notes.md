# OtHandleRestAction_0002b7e0 reccmp WIP - 2026-06-05

Target: `OtHandleRestAction_0002b7e0`, `Oregon32.exe` VA `0x0042b7e0`,
RVA `0x0002b7e0`, size `0x19b` / 411 bytes.

Accepted manifest symbol remains `_OtHandleRestAction_0002b7e0_Wip`.
Default-disabled WIP source added:
`src/otwin/_recovery/trail/handle_rest_action_20260605_reccmp_wip.cpp`.
No manifest, backlog, product source, exact generated file, shared tool, or
dirty 2026-06-03 WIP source was edited.

## Baseline

Default-disabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rest_action_20260605_reccmp_default -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: build succeeded. Full manifest summary for that artifact:

```text
Function match failures: 128/856
```

Focused diff for the accepted manifest symbol:

```text
artifact: a\rest_action_20260605_reccmp_default
symbol:   _OtHandleRestAction_0002b7e0_Wip
raw diff: 403/411
```

## Probe Build

Enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rest_action_20260605_reccmp_probe1 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_HANDLE_REST_ACTION_20260605_RECCMP_WIP=1
```

Result: build succeeded.

New candidate symbols:

| Symbol suffix | Raw diff |
| --- | ---: |
| `OtHandleRestActionBest_20260605_ReccmpWip` | `92/411` |
| `OtHandleRestActionEaxCx_20260605_ReccmpWip` | `314/411` |
| `OtHandleRestActionDxPointer_20260605_ReccmpWip` | `333/411` |
| `OtHandleRestActionMovsxCx_20260605_ReccmpWip` | `91/411` |

Best raw-count candidate:

```text
a\rest_action_20260605_reccmp_probe1\otwin-match-candidates.dll
a\rest_action_20260605_reccmp_probe1\otwin-match-candidates.map
?OtHandleRestActionMovsxCx_20260605_ReccmpWip@TrailDialogState_0042b7e0_20260605_reccmp@@QAEXPAX@Z
raw diff: 91/411
```

The `EaxCx` and `DxPointer` shapes reproduced the older shifted families. A
short recheck of adjacent 2026-06-03 mini-harness shapes `15`, `17`, `18`, and
`19` also stayed in the `305/411` shifted family.

## Reccmp

`run-reccmp-report.ps1` was run against the enabled artifact with
`-NamePattern "OtHandleRestAction"`. Because the manifest still targets the
root scaffold symbol, this reports the active manifest row, not the standalone
semantic probes:

```text
_OtHandleRestAction_0002b7e0_Wip is 7.14% similar to the original
```

Report path:
`a\rest_action_20260605_reccmp_probe1\reccmp-active-manifest\otmatch-reccmp-report.json`.

No standalone-probe reccmp score is available without a scratch manifest or
manifest edit, so the byte/disasm diffs are the authority for the new symbols.

## Non-Maskable Blocker

The best `MovsxCx` candidate keeps the body aligned and gets the journey pointer
into `EAX`, but the delay update block still differs in real instruction shape.

Original block:

```asm
A1 <g_journeyState>
8B 54 24 10
83 BB 48 0A 00 00 01
76 02
66 42
66 01 90 94 00 00 00
55
80 48 5A 10
```

Best candidate block:

```asm
83 BB 48 0A 00 00 01
0F BF 4C 24 10
A1 <g_journeyState>
76 01
41
66 01 88 94 00 00 00
55
80 48 5A 10
```

This is not maskable:

- The original loads `g_journeyState` before the rest-day count; the candidate
  compares progress first, then loads/sign-extends the count, then loads the
  journey pointer.
- The original uses `EDX/DX`; the candidate uses `ECX/CX`.
- The original has a two-byte `inc dx` and `jbe +2`; the candidate has a
  one-byte `inc ecx` and `jbe +1`.
- The `add word ptr [eax+94h], <reg16>` register byte differs because of the
  allocator choice.

All of those are opcode/register/schedule/branch-displacement bytes, not
relocation, IAT, global-address, direct-call, jump-table, or EH address
operands.

## Mask Status

No masks are proposed.

If the delay block were closed, the remaining aligned residuals would be legal
address or direct-call operands in principle:

```text
25-28    g_resourceModule absolute address
30-33    rest dialog proc immediate address
37-40    modal dialog helper rel32
74-77    g_journeyState absolute address for progress call
86-89    trail-progress helper rel32
135-138  trail-mode updater rel32
141-144  g_journeyState absolute address for living-party count
146-149  living-party count rel32
157-160  party-rest prefix literal address
164-167  solo-rest prefix literal address
221-224  _itoa rel32
278-281  days suffix literal address
285-288  one-day literal address
346-349  diary append rel32
352-355  delayed-UI global absolute address
370-373  post-rest gate global absolute address
378-381  g_journeyState absolute address for final flag test
397-400  post-rest action rel32
```

Those ranges are not proposed for the current row because the non-address delay
update block still fails.

Result: no byte-identical or legal-mask-only semantic candidate found in this
pass.
