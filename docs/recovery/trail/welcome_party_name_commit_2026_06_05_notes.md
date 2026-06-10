# Welcome Party Name Commit / Loss Event Setup Recovery Notes

Function row:
- `FUN_00416120_00016120`
- Original PE/RVA/size: `Oregon32.exe`, RVA `0x00016120`, size `0x000001e9`
- Manifest symbol: `_OtWelcomePartyNameCommit_00016120_Wip`
- Focused source probe symbol: `_OtWelcomePartyNameCommit_20260605_Wip`
- WIP source: `src/otwin/_recovery/trail/welcome_party_name_commit_20260605_wip.cpp`
- Measurement artifact: `artifacts/otmatch/vc40/otwin-match-candidates.dll`

## Semantic Dossier

The legacy manifest name says "welcome party-name commit", but this body is
the welcome/arrival loss event setup. It allocates a 13-short adjustment list,
rolls party member losses, rolls counts for oxen, food, wagon wheels, clothing,
bullets, and spare axle/tongue parts, chooses the one-member vs multi-member
loss path through journey state, applies the adjustment list, checks whether
any adjustments remain, optionally loads string resource `0x3af`, formats the
adjustment list, formats game message `0x3ac` or `0x3ad`, deletes the list, and
returns the shared message buffer.

Source shaping in the WIP file:
- Corrected the packed journey-state offsets: party count at `0x96`, oxen cap
  at `0x9a`, food cap at `0x9c`, wheel cap at `0x9e`, clothing cap at `0xa0`,
  bullet cap at `0xa2`, axle cap at `0xa4`, and tongue cap at `0xa6`.
- Routed the one-member decision through a journey-state member dependency
  rather than a separate route-state global, matching the original `ecx` load
  from the journey state.
- Shaped the multi-member party loss loop to preserve VC4's `edi`/`ebx` setup,
  `di` increment, and indexed short store.
- Added a 16-bit spare-part cap temporary so axle plus tongue uses the original
  `mov ax` / `add ax` / `movsx eax, ax` sequence.
- Kept the WIP default-disabled with
  `OTWIN_ENABLE_WELCOME_PARTY_NAME_COMMIT_20260605_WIP 0`.

## Builds And Measurements

Normal shared build:
- Command: `tools/otmatch/build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1`
- Result: succeeded with the WIP default-disabled.
- Current shared dirty-baseline manifest summary observed during this pass:
  `136/856` function failures. This was not used as a promotion signal because
  many unrelated WIP rows are dirty in this checkout.

Manifest-visible row symbol:
- Symbol: `_OtWelcomePartyNameCommit_00016120_Wip`
- Candidate RVA: `0x00050252`
- Focused raw residual after the final focused relink: `481 / 489`
- This is still the root placeholder symbol, not the shaped source candidate.

Source candidate without `/GX`:
- Enabling the WIP source under the normal non-`/GX` compile shape produced no
  VC4 EH prologue and measured `479 / 489`.
- A global `/GX` build was blocked by unrelated compile errors in
  `src/otwin/_recovery/trail/trail_game_shutdown_sequence_20260605_wip.cpp`.

Focused `/GX` source probe:
- Recompiled only
  `src_otwin__recovery_trail_welcome_party_name_commit_20260605_wip.obj` with
  `/Gd /Zl /O1 /GX /DOTWIN_ENABLE_WELCOME_PARTY_NAME_COMMIT_20260605_WIP=1`,
  then relinked the main candidate DLL using the existing build object order.
- Symbol: `_OtWelcomePartyNameCommit_20260605_Wip`
- Candidate RVA: `0x00074b40`
- Raw residual: `118 / 489`
- Disassembly shape: instruction stream, branches, stack frame, EH prologue,
  register choices, field offsets, loop structure, calls, destructor path, and
  return epilogue match the original after excluding relocated operands.

## Mask Audit

All `118` focused source-candidate byte differences are legal mask material:
- EH handler/unwind pointer: `0x0c-0x0f`
- Direct call rel32 bytes:
  `0x26-0x29`, `0x40-0x43`, `0x61-0x63`, `0x8f-0x91`,
  `0xb4-0xb6`, `0xcf-0xd1`, `0xea-0xec`, `0x105-0x107`,
  `0x120-0x122`, `0x132-0x135`, `0x13f-0x141`, `0x15d-0x15f`,
  `0x17c-0x17f`, `0x183-0x186`, `0x1aa-0x1ad`, `0x1c6-0x1c9`,
  and `0x1cc-0x1ce`.
- Global/data/IAT addresses:
  `0x51-0x54`, `0x73-0x76`, `0x81-0x84`, `0x9c-0x9f`,
  `0xc1-0xc4`, `0xdc-0xdf`, `0xf7-0xfa`, `0x112-0x115`,
  `0x12d-0x130`, `0x193-0x196`, `0x19f-0x1a2`, `0x1b0-0x1b3`,
  `0x1c1-0x1c4`, and `0x1d4-0x1d7`.

There are no known non-maskable hard diffs in the focused `/GX` source
candidate.

## Verdict

The focused source candidate is legal-mask-only under `/GX`, with `118 / 489`
raw residual bytes all explained by EH/data/IAT/direct-call relocation material.
The manifest row is not closable in this scoped pass because the accepted row
still points at the root placeholder symbol, and manifest, root scaffold,
product TU, generated exact scaffold, and build-tool edits were out of scope.
