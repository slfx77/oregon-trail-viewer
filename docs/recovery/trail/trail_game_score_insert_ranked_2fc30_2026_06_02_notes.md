# Trail Game Score Insert Ranked 0x2fc30 Notes - 2026-06-02

Target row:

- `FUN_0042fc30_0002fc30`
- Binary/RVA/size: `Oregon32.exe` / `0x0002fc30` / `0xe8`
- Manifest WIP symbol: `_OtTrailGameCommandPostlude_0002fc30_Wip`
- Candidate build: `artifacts/otmatch/agent-trail-2fc30`

## Best Candidate

Symbol:

- `?InsertRankedScoreTrailMicro9@TrailGameScoreList_0042fc30@@QAEHHH@Z`

Final restored-source diff:

- Candidate RVA: `0x0005f150`
- Raw result: `24 / 232`
- Raw diff offsets: `0x14, 0x15, 0x16, 0x17, 0xab, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3, 0xb6, 0xb7, 0xb8, 0xb9, 0xc1, 0xc7, 0xc9, 0xca, 0xcb, 0xcc, 0xd6, 0xd7`

The list insertion loop, count cap/removal, record shift, zero-fill, and repaint
call shape are byte-aligned. Mask-valid portions are only relocation or address
operands: `0x14-0x17` for the parse helper call, `0xb6-0xb9` and `0xc9-0xcc`
for format string addresses, and `0xd6-0xd7` as part of the repaint direct-call
displacement.

## Blocker

No byte-identical or mask-only-valid candidate was found. The best residual is
the first two `wsprintfA` setup sequences. Original loads `primary_value` into
`eax` before loading `PTR_wsprintfA` into `edi`, then reuses `edi` and loads
`secondary_value` into `ecx`:

```text
8b 44 24 18        mov eax, [esp+18h]
8b 3d ...          mov edi, [PTR_wsprintfA]
...
8b 4c 24 28        mov ecx, [esp+28h]
...
51                 push ecx
```

VC4 source forms tested either keep the cached `call edi` shape but emit the
pointer load before `primary_value` and use `eax` for the second value, or get
the argument order right with direct global-pointer calls (`ff 15`) that grow
the function and shift the epilogue. Those opcode/register/order differences
are not mask-valid.
