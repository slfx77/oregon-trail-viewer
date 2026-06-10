# OtRunOxDeathEvent 0x004164f0 notes, 2026-06-03

Target:

- Original row: `OtRunOxDeathEvent_000164f0`, Oregon32.exe RVA
  `0x000164f0`, size `0xca` / 202.
- Active manifest symbol:
  `?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ`.
- Active WIP source remains
  `src/otwin/_recovery/trail/ox_death_event_80pct_wip.cpp`.

Validation:

- Built with Legacy MSVC from `C:\msdev`, `/Od` default and `/O1`
  semantic, output under `artifacts/otmatch/agent-ox-death-20260603`.
- The added disabled probe TU plus concurrent untracked WIP files pushed the
  normal long repo path over the VC4 linker command length limit. Final
  default validation was built through a short `subst` repo root and still
  wrote the requested relative artifact path.
- Final active diff:
  candidate RVA `0x0005add0`, raw `79/202`.

Final active diff offsets:

`0x7 0x8 0x11 0x12 0x13 0x14 0x16 0x17 0x18 0x19 0x1b 0x1c 0x1d 0x1e 0x2a 0x2b 0x2c 0x2d 0x2e 0x2f 0x30 0x31 0x32 0x34 0x35 0x36 0x3b 0x3c 0x3d 0x3e 0x3f 0x40 0x41 0x42 0x43 0x44 0x45 0x46 0x47 0x48 0x4a 0x4c 0x4d 0x4e 0x4f 0x50 0x51 0x56 0x5b 0x5f 0x63 0x66 0x70 0x78 0x7b 0x7e 0x7f 0x80 0x81 0x92 0x93 0x94 0x95 0x97 0x98 0x99 0x9a 0xa8 0xa9 0xaa 0xab 0xb4 0xb5 0xb6 0xb7 0xc1 0xc2 0xc3 0xc4`

Mask assessment:

- Legal mask-only operand ranges in the active shape are:
  `0x07-0x0a`, `0x11-0x14`, `0x16-0x19`, `0x1b-0x1e`,
  `0x2a-0x2d`, `0x7e-0x81`, `0x92-0x95`, `0x97-0x9a`,
  `0xa8-0xab`, `0xb4-0xb7`, and `0xc1-0xc4`.
- The remaining bytes are not maskable. They include opcode, register, and
  instruction-schedule drift in the central state update, not only
  relocation/IAT/direct-call/global operands.

Disabled probe TU:

- Added `src/otwin/_recovery/trail/ox_death_event_20260603_wip.cpp`.
- It compiles to an empty object by default.
- Probe macros:
  `OTWIN_ENABLE_OX_DEATH_20260603_BASELINE`,
  `OTWIN_ENABLE_OX_DEATH_20260603_STATE_FIRST`,
  `OTWIN_ENABLE_OX_DEATH_20260603_FLAG_SPLIT`, and
  `OTWIN_ENABLE_OX_DEATH_20260603_POINTER_TRIPLET`.

Probe results:

- In the isolated 20260603 TU, the same-source baseline, split flag-mask, and
  pointer-triplet forms all landed at `144/202`. The state-first form landed
  at `168/202`.
- The isolated TU is not allocator-equivalent to the active
  `ox_death_event_80pct_wip.cpp` TU: even the same-source baseline moved the
  ox-count accumulator to `bp` and shortened the function to `0xc9` bytes.
  Treat these probes as negative evidence only.

Current blocker:

- Original central block keeps `ebp` as the ox-count pointer, reloads
  `g_journeyState` into `edi` before the count load, uses `dx` as the
  decremented ox-count accumulator, uses `ebx` for `&route_stop_flags`, keeps
  route flags in `cx`, and computes the no-oxen mask in `ax`.
- Active candidate keeps `ebp` as the ox-count pointer but uses `bx` as the
  ox-count accumulator, delays the second `g_journeyState` reload until after
  the decrement, uses `eax/ecx` for the state/flag pointer pair, keeps route
  flags in `dx`, and computes the mask in `di`.
- This remains a non-maskable allocator/schedule blocker, so the candidate is
  not promotable.

Follow-up source-shaping pass:

- Rechecked the active baseline from `a\overlay-promote1`:
  `?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ`
  at candidate RVA `0x0005bb50` remains raw `79/202`.
- Added more default-disabled probes to
  `src/otwin/_recovery/trail/ox_death_event_20260603_wip.cpp`:
  `GHIDRA_TEMPS`, `COUNT_TEMP`, `RAW_BYTES`, `SEEDED_MASK`, `STOP_FIRST`,
  `REGISTER_COUNT`, and `DUAL_STOP_FIRST`.
- A full `build-match-candidates.ps1` probe compiled the object but hit the
  known VC4 link command-length failure (`filename or extension is too long`),
  so focused `/FORCE:UNRESOLVED` DLLs were used for instruction-shape diffs.
- Default-disabled compile check passed:
  `a\oxd-20260603-default-empty\ox_death_event_20260603_wip.obj`
  was emitted as a 114-byte empty object.

Focused solo-probe results:

- Artifacts were written under `a\oxd-20260603-solo-<SymbolSuffix>` and
  diffed with `diff-symbol-bytes.ps1`; `RegisterCount` was also checked with
  `diff-symbol-disasm.ps1`.

| Probe macro | Symbol suffix | Raw diff |
|---|---:|---:|
| `OTWIN_ENABLE_OX_DEATH_20260603_BASELINE` | `Baseline` | `143/202` |
| `OTWIN_ENABLE_OX_DEATH_20260603_STATE_FIRST` | `StateFirst` | `166/202` |
| `OTWIN_ENABLE_OX_DEATH_20260603_FLAG_SPLIT` | `FlagSplit` | `143/202` |
| `OTWIN_ENABLE_OX_DEATH_20260603_POINTER_TRIPLET` | `PointerTriplet` | `143/202` |
| `OTWIN_ENABLE_OX_DEATH_20260603_GHIDRA_TEMPS` | `GhidraTemps` | `187/202` |
| `OTWIN_ENABLE_OX_DEATH_20260603_COUNT_TEMP` | `CountTemp` | `188/202` |
| `OTWIN_ENABLE_OX_DEATH_20260603_RAW_BYTES` | `RawBytes` | `166/202` |
| `OTWIN_ENABLE_OX_DEATH_20260603_SEEDED_MASK` | `SeededMask` | `185/202` |
| `OTWIN_ENABLE_OX_DEATH_20260603_STOP_FIRST` | `StopFirst` | `166/202` |
| `OTWIN_ENABLE_OX_DEATH_20260603_REGISTER_COUNT` | `RegisterCount` | `164/202` |
| `OTWIN_ENABLE_OX_DEATH_20260603_DUAL_STOP_FIRST` | `DualStopFirst` | `166/202` |

Combined and backend-flag diagnostics:

- `a\oxd-20260603-probes1` (old probes plus first new batch) produced a
  focused-link `PointerTriplet` raw `75/202`, but disassembly showed the same
  non-maskable central shape as the active `80pct` TU: `bx` holds the ox count,
  `eax/ecx` hold the state/flag pointer pair, `dx` holds route flags, and `di`
  holds the mask. The lower raw count is focused-link operand coincidence, not
  a source-shape close.
- `a\oxd-20260603-probes2` (all probes) regressed the combined
  `PointerTriplet` to `143/202`; no combined probe beat the active full
  candidate.
- C2 flag sweep on the combined probe TU:
  `/O1`, `/d2noimmreg`, `/d2noforder`, `/d2nocombine`, `/d2nofpeep`,
  `/d2sched0`, `/d2cost0`, and `/d2cost1` all kept `PointerTriplet` as the
  focused-link best at `75/202`; `/d2norecy` and `/d2norisc` regressed it to
  `91/202`; `/d2sched1` regressed the best shape to `RawBytes` at `155/202`.
  Artifacts were written under `a\oxd-20260603-<flag>`. No backend flag
  changed the blocker into a mask-only residual.

Follow-up blocker:

- The active full-candidate result is still the meaningful best result:
  `a\overlay-promote1`, candidate RVA `0x0005bb50`, raw `79/202`.
- Legal mask ranges remain only the address/call/data operands already listed
  above. The central-block bytes are still real instruction-shape drift:
  original `ebp/edi/dx/ebx/cx/ax` roles versus candidate
  `ebp/eax/ecx/bx/dx/di`.
- New Ghidra-temp and count-temp forms preserved readable semantics but made
  the body longer and increased residuals. Stop-first forms did not force
  `edi`/`ebx` ownership. The explicit `register` count probe moved the count
  into `di`, not `dx`, and shortened the body to `0xc5`.
- No byte-identical or mask-only-valid candidate was found in this pass.

2026-06-04 continuation:

- Added four more default-disabled probes to
  `src/otwin/_recovery/trail/ox_death_event_20260603_wip.cpp`:
  `RELOAD_BEFORE_COUNT`, `INT_MASK_RELOAD`, `DECOMP_RELOADS`, and
  `SHORT_ACCUM_COPY`.
- Focused one-object `/FORCE:UNRESOLVED` DLLs were used for quick
  instruction-shape checks under `a\oxdeath_solo_*`. These are not promotion
  evidence because unresolved call/data operands distort raw counts, but they
  are useful for central-block register/schedule diagnostics.

| Probe macro | Symbol suffix | Focused raw diff |
|---|---:|---:|
| `OTWIN_ENABLE_OX_DEATH_20260604_RELOAD_BEFORE_COUNT` | `ReloadBeforeCount` | `155/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_INT_MASK_RELOAD` | `IntMaskReload` | `192/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_DECOMP_RELOADS` | `DecompReloads` | `162/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_SHORT_ACCUM_COPY` | `ShortAccumCopy` | `169/202` |

- `ReloadBeforeCount` was the least-bad new probe, but its object disassembly
  still missed the original allocator contract: it used `edi` as the ox-count
  base, `bp` as the decremented count, `ebx` as the state reload, `eax` as
  `&route_stop_flags`, `cx` as route flags, and `dx` as the mask. That is a
  different non-maskable schedule from both the original and the active
  `80pct` candidate.
- `DecompReloads` preserved the Ghidra-style original-count local and extra
  journey reloads, but lengthened the body and split the central roles into
  `edi`/`eax`/`ebx`/`cx`/`ax`/`bp`, including `lea edx,[ecx-1]` and
  `lea edx,[ecx-2]` instead of the original `dx` decrement sequence.
- Default-disabled full VC4 build through the short `O:\` repo root succeeded
  at `a\oxdeath_20260604_default`. The probe TU compiled to a 114-byte empty
  object when no macro was enabled.
- Active default diff for
  `?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ`
  in `a\oxdeath_20260604_default` remains candidate RVA `0x0005bb50`,
  raw `79/202`, with the same diff offsets and mask assessment as above.
- Full summary verification against `a\oxdeath_20260604_default` reported
  `698` matches and `158` mismatches in this workspace build; the failures
  remain the expected WIP semantic-conversion queue plus layout-sensitive rows
  such as `write_char` and `OtMfcSehUnwindFunclet_00422080` that the main
  promotion agent owns for re-anchoring.
- No byte-identical or mask-only-valid candidate was found. The best retained
  WIP remains the active default-disabled/passive probe file plus the manifest
  active `80pct` symbol; the hard blocker is still the central update wanting
  original `ebp/edi/dx/ebx/cx/ax` roles while the active full candidate emits
  `ebp/eax/ecx/bx/dx/di`.

2026-06-04 Codex continuation:

- Reverified the clean default-disabled build from the short `O:\` repo root:
  `a\oxdeath_codex_20260604_base` and
  `a\oxdeath_codex_20260604_afterprobes` both leave the active manifest symbol
  `?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ`
  at candidate RVA `0x0005bcc0`, raw `79/202`, with the same diff offsets as
  above. Full summary stayed at `701` matches and `155` mismatches.
- Added six more default-disabled probes to
  `src/otwin/_recovery/trail/ox_death_event_20260603_wip.cpp`:
  `REGISTERED_GHIDRA`, `STATE_FIRST_COUNT`, `CHAR_BASE_SPLIT`,
  `COUNT_PTR_THEN_GHIDRA`, `COUNT_PTR_INT_FLAG`, and
  `POINTERS_FIRST_INT_FLAG`.
- Focused one-object `/FORCE:UNRESOLVED` probe results under
  `a\oxdeath_codex_20260604_probe_*`:

| Probe macro | Symbol suffix | Focused raw diff |
|---|---:|---:|
| `OTWIN_ENABLE_OX_DEATH_20260604_REGISTERED_GHIDRA` | `RegisteredGhidra` | `188/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_STATE_FIRST_COUNT` | `StateFirstCount` | `166/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_CHAR_BASE_SPLIT` | `CharBaseSplit` | `162/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_COUNT_PTR_THEN_GHIDRA` | `CountPtrThenGhidra` | `164/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_COUNT_PTR_INT_FLAG` | `CountPtrIntFlag` | `159/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_POINTERS_FIRST_INT_FLAG` | `PointersFirstIntFlag` | `159/202` |

- `CharBaseSplit` and `CountPtrThenGhidra` got the decremented ox count into
  `dx`, but kept the count pointer in `eax`, the sick-state base in `ecx`, the
  route-stop pointer in `edi`, the route flags in `bx`, and the mask in `bp`.
  The `int`-mask probes moved the mask to `ebp`, not `eax`, and still left the
  count pointer in `eax`.
- Existing-probe focused spot checks reconfirmed the split evidence:
  `PointerTriplet` keeps route flags in `cx` but uses `di` for the count;
  `DecompReloads` gets `edi` for the sick-state base and `dx` for the count,
  but uses `ebx` as the count pointer and `bp` as the mask.
- No source-only byte-identical or legal-mask closure was found. The remaining
  active residual is still not legal-mask-only: address/call/data operands can
  be masked, but the central state-update block still has real opcode,
  register, and schedule drift.

2026-06-04 Agent2 continuation:

- Scope stayed in the owned WIP/notes files. Scratch/build output was written
  under `a\oxdeath_20260604_agent2` from the short `O:\` repo root.
- Re-read the workflow, playbook, prior notes, active WIP TU, manifest row,
  and Ghidra decompile before editing. Current manifest row still points at:
  `?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ`.
- Baseline/default build:
  `a\oxdeath_20260604_agent2\base`, candidate RVA `0x0005be00`,
  raw `79/202`. Full summary was `703` matches and `153` mismatches in this
  shared WIP tree.
- Added seven default-disabled probes to
  `src/otwin/_recovery/trail/ox_death_event_20260603_wip.cpp`:
  `AGENT2_ALIAS_ACTIVE`, `AGENT2_EAX_MASK_ORDER`,
  `AGENT2_COUNT_SLOT_FIRST`, `AGENT2_SPLIT_LIVE_RANGE`,
  `AGENT2_STATE_PAIR_THEN_COUNT`, `AGENT2_SEED_STATE_BEFORE_COUNT`, and
  `AGENT2_COUNT_STATE_CAST_SLOT`.
- Focused one-object `/FORCE:UNRESOLVED` probe results:

| Probe macro | Symbol suffix | Focused raw diff |
|---|---:|---:|
| `OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_ALIAS_ACTIVE` | `Agent2AliasActive` | `143/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_EAX_MASK_ORDER` | `Agent2EaxMaskOrder` | `190/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_COUNT_SLOT_FIRST` | `Agent2CountSlotFirst` | `188/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_SPLIT_LIVE_RANGE` | `Agent2SplitLiveRange` | `167/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_STATE_PAIR_THEN_COUNT` | `Agent2StatePairThenCount` | `160/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_SEED_STATE_BEFORE_COUNT` | `Agent2SeedStateBeforeCount` | `190/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_AGENT2_COUNT_STATE_CAST_SLOT` | `Agent2CountStateCastSlot` | `162/202` |

- Full linked validation for the least-bad new probe:
  `Agent2AliasActive` at
  `?OtRunOxDeathEvent_20260604_Agent2AliasActive@TrailEventRunner_004164f0_20260603@@QAEXXZ`
  was built under `a\oxdeath_20260604_agent2\f1` after the longer child path
  `full_Agent2AliasActive` hit the known VC4/link command-length failure.
  The full diff was candidate RVA `0x0005be00`, raw `144/202`, so this probe
  is a real regression, not focused-link operand noise.
- Default-disabled post-probe verification:
  `a\oxdeath_20260604_agent2\after` leaves the active manifest symbol at
  candidate RVA `0x0005be00`, raw `79/202`; the probe TU object remains
  114 bytes when no macro is enabled; full summary remains `703` matches and
  `153` mismatches.
- Active post-probe diff offsets remain:
  `0x7 0x8 0x11 0x12 0x13 0x14 0x16 0x17 0x18 0x19 0x1b 0x1c 0x1d 0x1e 0x2a 0x2b 0x2c 0x2d 0x2e 0x2f 0x30 0x31 0x32 0x34 0x35 0x36 0x3b 0x3c 0x3d 0x3e 0x3f 0x40 0x41 0x42 0x43 0x44 0x45 0x46 0x47 0x48 0x4a 0x4c 0x4d 0x4e 0x4f 0x50 0x51 0x56 0x5b 0x5f 0x63 0x66 0x70 0x78 0x7b 0x7e 0x7f 0x80 0x81 0x92 0x93 0x94 0x95 0x97 0x98 0x99 0x9a 0xa8 0xa9 0xaa 0xab 0xb4 0xb5 0xb6 0xb7 0xc1 0xc2 0xc3 0xc4`.
- Legal mask-only ranges remain only the existing address/call/data operands:
  `0x07-0x0a`, `0x11-0x14`, `0x16-0x19`, `0x1b-0x1e`,
  `0x2a-0x2d`, `0x7e-0x81`, `0x92-0x95`, `0x97-0x9a`,
  `0xa8-0xab`, `0xb4-0xb7`, and `0xc1-0xc4`. The active residual is not
  legal-mask-only.
- `Agent2AliasActive` (`#pragma optimize("a", on)`) regressed the central
  roles to count base in `eax`, decremented count in `bp`, state in `ecx`,
  flags pointer in `edx`, flags in `di`, and mask in `bx`.
  `STATE_PAIR_THEN_COUNT` and `COUNT_STATE_CAST_SLOT` did not keep the
  original `ebp/edi/dx/ebx/cx/ax` contract either. The seed-mask forms grew
  the body and moved the mask away from `ax`.
- Current endpoint: no byte-identical or mask-only-valid candidate was found.
  Best retained candidate remains the active `80pct` symbol at raw `79/202`;
  the next blocker is still the central allocator/scheduler requirement:
  original `ebp` count pointer, `edi` second journey reload, `dx` count,
  `ebx` flags pointer, `cx` flags word, and `ax` mask versus active full
  candidate `ebp/eax/ecx/bx/dx/di`.

Commands used:

```powershell
git status --short --branch

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\oxdeath_20260604_agent2\base `
  -DefaultOptimization /Od -SemanticOptimization /O1

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x000164f0 -Size 0xca `
  -CandidatePath a\oxdeath_20260604_agent2\base\otwin-match-candidates.dll `
  -CandidateMapPath a\oxdeath_20260604_agent2\base\otwin-match-candidates.map `
  -CandidateSymbol "?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ" `
  -DumpHex

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath a\oxdeath_20260604_agent2\after\otwin-match-candidates.dll `
  -CandidateMapPath a\oxdeath_20260604_agent2\after\otwin-match-candidates.map `
  -CandidateLcmtPath a\oxdeath_20260604_agent2\after\otwin-match-candidates-lcmt.dll `
  -CandidateLcmtMapPath a\oxdeath_20260604_agent2\after\otwin-match-candidates-lcmt.map `
  -CandidateDllcrtPath a\oxdeath_20260604_agent2\after\otwin-match-candidates-dllcrt.dll `
  -CandidateDllcrtMapPath a\oxdeath_20260604_agent2\after\otwin-match-candidates-dllcrt.map `
  -SummaryOnly
```

2026-06-04 worker continuation:

- Scope stayed in the owned WIP/notes files. Scratch/build output was written
  under `a\ox_death_20260604_worker` from the short `O:\` repo root.
- Baseline/default build:
  `a\ox_death_20260604_worker\base`, active manifest symbol
  `?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ`
  at candidate RVA `0x0005c110`, raw `79/202`. Full summary in the shared WIP
  tree was `151/856` failures.
- Added five default-disabled probes to
  `src/otwin/_recovery/trail/ox_death_event_20260603_wip.cpp`:
  `WORKER_STATE_BEFORE_COUNT`, `WORKER_FLAG_BEFORE_COUNT`,
  `WORKER_INLINE_FLAG`, `WORKER_SEEDED_AFTER_RELOAD`, and
  `WORKER_GHIDRA_REGISTER`.
- A first default-disabled build to
  `a\ox_death_20260604_worker\after_edit_default` hit the known VC4/link
  command-length limit. Retrying with the shorter child path
  `a\ox_death_20260604_worker\d` succeeded. The probe TU object remained
  114 bytes when no macro was enabled; active diff remained raw `79/202`; full
  summary remained `151/856` failures.
- Full linked probe results:

| Probe macro | Symbol suffix | Artifact dir | Full raw diff |
|---|---:|---|---:|
| `OTWIN_ENABLE_OX_DEATH_20260604_WORKER_STATE_BEFORE_COUNT` | `WorkerStateBeforeCount` | `a\ox_death_20260604_worker\s1` | `166/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_WORKER_FLAG_BEFORE_COUNT` | `WorkerFlagBeforeCount` | `a\ox_death_20260604_worker\s2` | `162/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_WORKER_INLINE_FLAG` | `WorkerInlineFlag` | `a\ox_death_20260604_worker\s3` | `161/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_WORKER_SEEDED_AFTER_RELOAD` | `WorkerSeededAfterReload` | `a\ox_death_20260604_worker\s4` | `191/202` |
| `OTWIN_ENABLE_OX_DEATH_20260604_WORKER_GHIDRA_REGISTER` | `WorkerGhidraRegister` | `a\ox_death_20260604_worker\s5` | `185/202` |

- The least-bad new probe was
  `?OtRunOxDeathEvent_20260604_WorkerInlineFlag@TrailEventRunner_004164f0_20260603@@QAEXXZ`
  at candidate RVA `0x0005c110`, raw `161/202`. It removed the active
  candidate's extra first `test` by letting the `and di,1` flags feed the
  first branch, but it still kept the active bad central allocation:
  `ebp` count pointer, `eax` state base, `ecx` flags pointer, `bx` count,
  `dx` flags word, and `di` mask. It also shortened the function to `0xc7`
  bytes, so the tail no longer lines up.
- `WorkerFlagBeforeCount` got two early journey reloads but assigned them to
  `ebx` and `edx`, used `ebp` as the flags pointer, `di` as the count, `ax`
  as the flags word, and `cx` as the mask. That is a real instruction-shape
  regression from the active `80pct` candidate, not an operand-mask issue.
- `WorkerSeededAfterReload` did force mask materialization through `ax`, but
  VC4 spilled the seeded local to the stack, emitted `sub esp,4`, and grew the
  function to `0xda` bytes. It is not useful for promotion.
- Legal mask-only ranges for the active `80pct` shape remain only the
  address/call/data operands: decimal `7-10`, `17-20`, `22-25`, `27-30`,
  `42-45`, `126-129`, `146-149`, `151-154`, `168-171`, `180-183`, and
  `193-196`. The central block still has opcode/register/schedule drift, so
  the active residual is not legal-mask-only.
- Current endpoint: no byte-identical or mask-only-valid semantic candidate
  was found in this pass. The best retained candidate remains the active
  `80pct` symbol at raw `79/202`; all new default-disabled probes are negative
  source-shape evidence.

2026-06-05 Codex continuation:

- Scope stayed in
  `src/otwin/_recovery/trail/ox_death_event_20260603_wip.cpp` and this note.
  Existing unrelated dirty files were left alone.
- Used the current reccmp WIP report at
  `artifacts/otmatch/vc40/reccmp-wip`: the ox-death row is
  `0x4164f0`,
  `?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ`,
  similarity `0.517857142857143` (`51.79%`), recomp `0x1005c350`.
- Fresh default-disabled baseline from the short `O:\` repo root:
  `a\oxd250605\b`, active manifest symbol at candidate RVA `0x0005c350`,
  raw `79/202`. Full summary at that point was `150/856` failures in the
  shared WIP tree.
- Added five default-disabled probes:
  `OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_POINTERS`,
  `OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_MASK_COPY`,
  `OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_ORIGINAL_COUNT`,
  `OTWIN_ENABLE_OX_DEATH_20260605_PLAIN_INT_STATE_POINTERS`, and
  `OTWIN_ENABLE_OX_DEATH_20260605_LATE_INT_STATE`.
- The new probes test whether the active `ebp` count-pointer shape can be
  combined with Ghidra's `int iVar2` sick-state handle. That combination did
  not close: introducing the int state handle recovers `dx` in some shapes but
  makes the count pointer fall back to `eax`; preserving later state ordering
  leaves the accumulator in `cx`.

| Probe macro | Symbol suffix | Full raw diff | Central allocator result |
|---|---:|---:|---|
| existing `OTWIN_ENABLE_OX_DEATH_20260604_COUNT_PTR_THEN_GHIDRA` | `CountPtrThenGhidra` | `159/202` | `ebp` count pointer, `cx` count, `eax/edx` state/flags pointer, `di` flags, `bx` mask |
| existing `OTWIN_ENABLE_OX_DEATH_20260604_DECOMP_RELOADS` | `DecompReloads` | `167/202` | `edi` sick-state base, but count pointer in `edx`, count in `cx`, extra reloads/growth |
| `OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_POINTERS` | `IntStatePointers` | `166/202` | count in `dx`, but count pointer in `eax`, state in `ecx`, flags pointer in `edi`, flags in `bx`, mask in `bp` |
| `OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_MASK_COPY` | `IntStateMaskCopy` | `166/202` | byte diff matched `IntStatePointers`; the parallel disasm wrapper hit a temp-file copy collision after emitting the byte diff |
| `OTWIN_ENABLE_OX_DEATH_20260605_INT_STATE_ORIGINAL_COUNT` | `IntStateOriginalCount` | `193/202` | stack-spilled `this`, used `esi` for remaining count, and grew the body |
| `OTWIN_ENABLE_OX_DEATH_20260605_PLAIN_INT_STATE_POINTERS` | `PlainIntStatePointers` | `166/202` | same central shape as `IntStatePointers`: `dx` count but `eax` count pointer |
| `OTWIN_ENABLE_OX_DEATH_20260605_LATE_INT_STATE` | `LateIntState` | `167/202` | count pointer in `eax`, count in `cx`, state in `edx`, flags pointer in `edi`, flags in `bx`, mask in `bp` |

- Post-edit default-disabled build at `a\oxd250605\after` left the active
  manifest symbol at candidate RVA `0x0005c470`, raw `79/202`, with the same
  diff offsets:
  `0x7 0x8 0x11 0x12 0x13 0x14 0x16 0x17 0x18 0x19 0x1b 0x1c 0x1d 0x1e 0x2a 0x2b 0x2c 0x2d 0x2e 0x2f 0x30 0x31 0x32 0x34 0x35 0x36 0x3b 0x3c 0x3d 0x3e 0x3f 0x40 0x41 0x42 0x43 0x44 0x45 0x46 0x47 0x48 0x4a 0x4c 0x4d 0x4e 0x4f 0x50 0x51 0x56 0x5b 0x5f 0x63 0x66 0x70 0x78 0x7b 0x7e 0x7f 0x80 0x81 0x92 0x93 0x94 0x95 0x97 0x98 0x99 0x9a 0xa8 0xa9 0xaa 0xab 0xb4 0xb5 0xb6 0xb7 0xc1 0xc2 0xc3 0xc4`.
- Post-edit full summary was `159/856` failures after unrelated concurrent WIP
  changes appeared in the tree, including
  `src/otwin/_recovery/trail/clip_trail_foreground_span_20260605.cpp`.
  The ox-death active raw diff itself stayed unchanged.
- Legal mask-only ranges remain only the address/call/data operands:
  `0x07-0x0a`, `0x11-0x14`, `0x16-0x19`, `0x1b-0x1e`,
  `0x2a-0x2d`, `0x7e-0x81`, `0x92-0x95`, `0x97-0x9a`,
  `0xa8-0xab`, `0xb4-0xb7`, and `0xc1-0xc4`. The central update block still
  has real opcode/register/schedule drift, so the residual is not
  legal-mask-only.
- Current endpoint: no byte-identical or mask-only-valid candidate was found.
  Best retained symbol remains the active
  `?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ`
  at raw `79/202`.
