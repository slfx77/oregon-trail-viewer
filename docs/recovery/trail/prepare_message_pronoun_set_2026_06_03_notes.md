# OtPrepareMessagePronounSet_0001aac0 Recovery Notes

## Scope

- Target: `OtPrepareMessagePronounSet_0001aac0`
- Binary: `Oregon32.exe`
- VA/RVA/size: `0x0041aac0` / `0x0001aac0` / `0x15f`
- Current manifest symbol: `_OtPrepareMessagePronounSet_0001aac0_Wip`
- This pass added only a default-disabled isolated candidate:
  `src/otwin/_recovery/trail/prepare_message_pronoun_set_20260603_wip.cpp`.

## Candidate

Enable with:

```powershell
-ExtraCompileFlags /DOTWIN_ENABLE_PREPARE_MESSAGE_PRONOUN_SET_20260603_WIP
```

Final focused build:

```text
a\pmps3
```

Candidate symbol:

```text
?OtPrepareMessagePronounSet_0001aac0_Wip@TrailEventTextRuntime_0041aac0_20260603@@QAEXF@Z
```

Map entry:

```text
0001:0005d3f0 ?OtPrepareMessagePronounSet_0001aac0_Wip@TrailEventTextRuntime_0041aac0_20260603@@QAEXF@Z 1005e3f0 f src_otwin__recovery_trail_prepare_message_pronoun_set_20260603_wip.obj
```

Candidate RVA from `diff-symbol-bytes.ps1`: `0x0005e3f0`.

## Result

The direct-import source shape is instruction-identical to the original body and
has the same `.text` size (`0x15f`). The remaining raw byte differences are only
relocated absolute operands or direct-call `rel32` operands.

Raw diff summary:

```text
Original RVA:  0x0001aac0
Candidate RVA: 0x0005e3f0
Size:          351 bytes
Differences:   58 / 351
All diff offsets: 0x23, 0x24, 0x25, 0x26, 0x28, 0x29, 0x2a, 0x59, 0x5a, 0x5b, 0x5c, 0x65, 0x66, 0x67, 0x68, 0x83, 0x84, 0x85, 0x86, 0x92, 0x93, 0x94, 0x95, 0xa4, 0xa5, 0xa6, 0xa7, 0xb9, 0xba, 0xbb, 0xbc, 0xce, 0xcf, 0xd0, 0xd1, 0xe3, 0xe4, 0xe5, 0xe6, 0xf8, 0xf9, 0xfa, 0xfb, 0x10c, 0x10d, 0x10e, 0x10f, 0x11c, 0x11d, 0x11e, 0x11f, 0x12b, 0x12c, 0x12d, 0x12e, 0x130, 0x131, 0x132
```

Legal mask ranges, hex offsets:

```text
0x23-0x26  g_journeyState absolute operand for first living-party count
0x28-0x2b  rel32 operand for first OtCountLivingPartyMembers call
0x59-0x5c  g_resourceModule absolute operand
0x65-0x68  LoadStringA IAT absolute operand cached in EBP
0x83-0x86  g_resourceModule absolute operand
0x92-0x95  CharUpperBuffA IAT absolute operand
0xa4-0xa7  g_resourceModule absolute operand
0xb9-0xbc  g_resourceModule absolute operand
0xce-0xd1  g_resourceModule absolute operand
0xe3-0xe6  g_resourceModule absolute operand
0xf8-0xfb  g_resourceModule absolute operand
0x10c-0x10f  g_resourceModule absolute operand
0x11c-0x11f  CharUpperBuffA IAT absolute operand
0x12b-0x12e  g_journeyState absolute operand for second living-party count
0x130-0x133  rel32 operand for second OtCountLivingPartyMembers call
```

Manifest-format decimal mask string, if promoted later:

```text
35-38 40-43 89-92 101-104 131-134 146-149 164-167 185-188 206-209 227-230 248-251 268-271 284-287 299-302 304-307
```

The two direct-call operands include one byte each that happens to compare equal
in this build (`0x2b` and `0x133`), but the full four-byte `rel32` operands are
address-sensitive and should be masked as complete operands.

## Product Promotion

Promoted through product-tree source:
`src/otwin/trail/prepare_message_pronoun_set_20260603.cpp`.

Product verification artifact:
`a\pmpsp1`.

Focused diff against the product symbol:

```text
Original RVA:  0x0001aac0
Candidate RVA: 0x0005e3f0
Size:          351 bytes
Differences:   58 / 351
```

The product diff offsets match the WIP closure exactly, and the manifest row
uses the decimal mask above.

## Source Shape Notes

- The earlier recovery-pointer shape reproduced the control flow but inverted
  `EBX`/`EBP` in the string-load block and ended one byte short.
- Direct `__declspec(dllimport)` calls to `LoadStringA` and `CharUpperBuffA`
  reproduce the original schedule: `string_base` in `EBX`, cached `LoadStringA`
  IAT target in `EBP`, and direct IAT calls for `CharUpperBuffA`.
- No manifest, backlog, generated exact file, or shared product TU was edited by
  this pass.
