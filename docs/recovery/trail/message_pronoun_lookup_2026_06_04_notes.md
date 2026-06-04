# FUN_0041a960 / OtMessagePronounLookup Recovery Notes

## Scope

- Target: `FUN_0041a960_0001a960`
- Current WIP name: `_OtMessagePronounLookup_0001a960_Wip`
- Binary: `Oregon32.exe`
- VA/RVA/size: `0x0041a960` / `0x0001a960` / `0x11a`
- Current manifest row remains rooted in:
  `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`
- This pass added only a default-disabled focused WIP:
  `src/otwin/_recovery/trail/message_pronoun_lookup_20260604_wip.cpp`

The closing source was promoted into
`src/otwin/trail/inventory_limit_check_20260604.cpp` as
`_OtWouldExceedInventoryLimit_0041a960_RealCpp@8`. The focused WIP remains as
scratch history.

## Recovered Behavior

Despite the current pronoun-oriented WIP name, the original body is an inventory
limit check used by trade/event adjustment code. It takes a signed 16-bit
inventory selector and a signed 16-bit added amount, then returns `1` if the
proposed amount would exceed the category cap:

- selector `0`: `g_journeyState + 0x96`, cap `20`
- selector `1`: `g_journeyState + 0x9a`, cap `50`
- selector `2`: `g_journeyState + 0x9c`, cap `2000`
- selector `3`: `g_journeyState + 0x9e`, cap `3`
- selector `4`: `g_journeyState + 0xa0`, cap `3`
- selector `5`: `g_journeyState + 0xa2`, cap `3`
- selector `6`: 16-bit sum of `g_journeyState + 0xa4` and `+0xa6`, cap `2000`

Selectors outside `0..6`, including negative selectors after sign extension,
return `0`. The original uses callee cleanup (`ret 8`), so the closing candidate
is a `__stdcall` two-argument shape.

## Candidate

Enable with:

```powershell
/DOTWIN_ENABLE_MESSAGE_PRONOUN_LOOKUP_20260604_WIP
```

Focused-link globals for isolated scratch builds only:

```powershell
/DOTWIN_MESSAGE_PRONOUN_LOOKUP_20260604_DEFINE_GLOBALS
```

Best focused artifact:

```text
a\pronounlookup_codex_20260604_focus2
```

Best symbol:

```text
_OtMessagePronounLookup_0001a960_BranchWip@8
```

Map entry:

```text
0001:00000260 _OtMessagePronounLookup_0001a960_BranchWip@8 10001260 f message_pronoun_lookup.obj
```

Candidate RVA from `diff-symbol-bytes.ps1`: `0x00001260`.

## Result

The branch-return candidate is instruction-identical to the original compare
window. Remaining raw byte differences are only the switch jump-table absolute
operand and `g_journeyState` absolute operands.

Focused raw diff summary:

```text
Original RVA:  0x0001a960
Candidate RVA: 0x00001260
Size:          282 bytes
Differences:   36 / 282

All diff offsets: 0x12, 0x13, 0x14, 0x16, 0x17, 0x18, 0x19, 0x3a, 0x3b, 0x3c, 0x3d, 0x5e, 0x5f, 0x60, 0x61, 0x84, 0x85, 0x86, 0x87, 0xa4, 0xa5, 0xa6, 0xa7, 0xc4, 0xc5, 0xc6, 0xc7, 0xe4, 0xe5, 0xe6, 0xe7, 0xea, 0xeb, 0xec, 0xed
```

Legal mask ranges, hex offsets:

```text
0x11-0x14  switch jump-table absolute operand
0x16-0x19  g_journeyState absolute operand for selector 0
0x3a-0x3d  g_journeyState absolute operand for selector 1
0x5e-0x61  g_journeyState absolute operand for selector 2
0x84-0x87  g_journeyState absolute operand for selector 3
0xa4-0xa7  g_journeyState absolute operand for selector 4
0xc4-0xc7  g_journeyState absolute operand for selector 5
0xe4-0xe7  g_journeyState absolute operand for selector 6 first food load
0xea-0xed  g_journeyState absolute operand for selector 6 second food load
```

Manifest-format decimal mask string, if promoted later:

```text
17-20 22-25 58-61 94-97 132-135 164-167 196-199 228-231 234-237
```

The first mask range covers the full four-byte switch-table address operand.
Depending on link layout, one byte may happen to compare equal, but the operand
is still address material.

## Product Promotion

Product artifact:

```text
a\inventory_limit_promote_probe1
```

Product symbol:

```text
_OtWouldExceedInventoryLimit_0041a960_RealCpp@8
```

Product one-symbol diff:

```text
Original RVA:  0x0001a960
Candidate RVA: 0x0005b670
Size:          282 bytes
Differences:   36 / 282
```

All remaining differences are the same switch-table and `g_journeyState`
absolute operands listed above. The manifest row now uses:

```text
17-20 22-25 58-61 94-97 132-135 164-167 196-199 228-231 234-237
```

Full manifest verification against `a\inventory_limit_promote_probe1` reports
`154/856` failures after re-anchoring the known layout-sensitive blank-RVA rows:

- `write_char`: `0x00073b70`
- `OtMfcSehUnwindFunclet_00422080`: `0x0006b270`

## Attempts

- `OtMessagePronounLookup_0001a960_StdcallWip@8` in
  `a\pronounlookup_codex_20260604_focus1`: direct boolean `return` expressions,
  `256 / 282` raw differences. VC4 generated `setg` boolean materialization and
  an early default return block, so the control-flow shape was wrong.
- `OtMessagePronounLookup_0001a960_LocalWip@8` in
  `a\pronounlookup_codex_20260604_focus1`: cached `g_journeyState` local with
  direct boolean `return` expressions, also `256 / 282` raw differences.
- `OtMessagePronounLookup_0001a960_BranchWip@8` in
  `a\pronounlookup_codex_20260604_focus2`: explicit `if (...) return 1;`
  branches with shared final `return 0`, `35 / 282` raw differences, all legal
  address operands.

## Verification

Focused build command:

```powershell
$out = 'a\pronounlookup_codex_20260604_focus2'
New-Item -ItemType Directory -Force -Path $out | Out-Null
$env:PATH = 'C:\msdev\bin;' + $env:PATH
$env:INCLUDE = 'C:\msdev\include;C:\msdev\mfc\include;C:\msdev\atl\include;' + $env:INCLUDE
$env:LIB = 'C:\msdev\lib;C:\msdev\mfc\lib;' + $env:LIB
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_MESSAGE_PRONOUN_LOOKUP_20260604_WIP `
  /DOTWIN_MESSAGE_PRONOUN_LOOKUP_20260604_DEFINE_GLOBALS `
  /Foa\pronounlookup_codex_20260604_focus2\message_pronoun_lookup.obj `
  src\otwin\_recovery\trail\message_pronoun_lookup_20260604_wip.cpp
C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG `
  /MAP:a\pronounlookup_codex_20260604_focus2\otwin-match-candidates.map `
  /OUT:a\pronounlookup_codex_20260604_focus2\otwin-match-candidates.dll `
  a\pronounlookup_codex_20260604_focus2\message_pronoun_lookup.obj
```

Focused diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0001a960 -Size 0x11a `
  -CandidatePath a\pronounlookup_codex_20260604_focus2\otwin-match-candidates.dll `
  -CandidateMapPath a\pronounlookup_codex_20260604_focus2\otwin-match-candidates.map `
  -CandidateSymbol _OtMessagePronounLookup_0001a960_BranchWip@8 `
  -DumpHex
```

Default-disabled compile sanity check:

```text
a\pronounlookup_codex_20260604_disabled_check
```

The normal `build-match-candidates.ps1` full build was attempted from `O:\` into
`a\pronounlookup_codex_20260604_baseline` before this WIP was enabled, but the
existing full link failed with `LINK : fatal error LNK1141: failure during build
of exports file`. The focused scratch link above was used for this single-symbol
closure.
