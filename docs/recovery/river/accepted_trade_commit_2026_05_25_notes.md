# OtCommitAcceptedTradeOffer_00027d70 closure note

Target row: `OtCommitAcceptedTradeOffer_00027d70`

- Original: `Oregon32.exe`, original RVA `0x00027d70`, size `0x000000e8`.
- Candidate: `_OtCommitAcceptedTradeOffer_00027d70_RealCpp`.
- Candidate object: `src_otwin_river_commit_accepted_trade_offer.obj`.
- Source: `src/otwin/river/commit_accepted_trade_offer.cpp`.
- Shape: VC4 `/GX` semantic C++; no inline asm or `_emit`.
- Raw diff: `52/232`.

Mask ranges:

`12-15 38-41 64-65 80-83 111-112 126-129 133-136 144-145 151-154 158-161 169-170 179-182 184-185 190-193 199-202 222-225`

Mask rationale:

- `12-15`: VC4 EH handler pointer operand in the SEH prologue.
- `38-41`, `64-65`, `80-83`, `111-112`, `144-145`, `169-170`, `184-185`, `199-202`: direct call displacement operands.
- `126-129`, `133-136`, `151-154`, `158-161`, `179-182`, `222-225`: relocated data/global pointer operands.
- No opcode, register, stack-layout, branch, or instruction-schedule differences remain outside those ranges.

Verification:

```powershell
$row = Import-Csv tools\otmatch\functions.vc40-real-cpp.csv |
  Where-Object { $_.name -eq 'OtCommitAcceptedTradeOffer_00027d70' }
$tmp = 'artifacts\otmatch\vc40\otcommitacceptedtrade-only.csv'
$row | Export-Csv -NoTypeInformation -LiteralPath $tmp
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\match-functions.ps1 `
  -ManifestPath $tmp `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateLcmtPath artifacts\otmatch\vc40\otwin-match-candidates-lcmt.dll `
  -CandidateLcmtMapPath artifacts\otmatch\vc40\otwin-match-candidates-lcmt.map `
  -CandidateDllcrtPath artifacts\otmatch\vc40\otwin-match-candidates-dllcrt.dll `
  -CandidateDllcrtMapPath artifacts\otmatch\vc40\otwin-match-candidates-dllcrt.map `
  -SummaryOnly
```

Result:

```text
All function ranges matched: 1/1
  match: 1
```

Full-manifest note: the shared workspace currently has many unrelated WIP and
EH-slice failures, so this closure was verified with the isolated one-row
manifest. The real manifest and backlog were not edited in this pass.
