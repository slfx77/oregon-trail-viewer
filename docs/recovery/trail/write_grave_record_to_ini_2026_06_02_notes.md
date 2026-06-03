# OtWriteGraveRecordToIni 0x004120b0 Probe Notes

- Target: `OtWriteGraveRecordToIni_000120b0`, Oregon32.exe RVA `0x000120b0`, size `0x16c`.
- Current manifest candidate: `_OtWriteGraveRecordToIni_000120b0_Wip`, raw residual reported by manifest row as `358/364`.
- Exact scaffold reference only: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp` around line 63389. Not edited.
- WIP source: `src/otwin/_recovery/trail/write_grave_record_to_ini_20260602_wip.cpp`, default-disabled behind `OTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260602_WIP`.

## Baseline

- `git status --short --branch` showed a heavily dirty shared tree before edits, including main-agent-owned files. I treated that as baseline.
- Baseline VC4 build succeeded with `tools/otmatch/build-match-candidates.ps1`.
- Baseline manifest summary failed `176/856`; `OtWriteGraveRecordToIni_000120b0` was one of the existing failures.
- Exact scaffold diff against RVA `0x120b0` was `0/364`, confirming the byte reference.
- After adding this default-disabled TU, a later default manifest summary was `177/856`; the build log and `git status` showed additional WIP files from other lanes appearing during this turn. The default map contains no `OtWriteGraveRecordToIni_20260602` or `GraveRecord_004120b0` symbols.

## Semantic Model

- `this` is a packed grave record:
  - `+0x00` zone
  - `+0x02` last landmark
  - `+0x04` next landmark
  - `+0x06` miles to next
  - `+0x08` deceased name, copied with VC4 intrinsic `strcpy`
  - `+0x17` epitaph, copied with CRT `strncpy(..., 0x2d)`
- The function then writes `Zone %d` section values in `oregon.ini`:
  - `GraveLastLandmark`
  - `GraveNextLandmark`
  - `GraveMilesToNext`
  - `GraveName`
  - `Epitaph`

## Best Focused Probe

- Enabled build flag:
  `-ExtraCompileFlags /DOTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260602_WIP=1`
- Candidate decorated symbol:
  `?OtWriteGraveRecordToIni_20260602_Candidate@GraveRecord_004120b0_20260602@@QAEXPBD@Z`
- Last measured candidate RVA: `0x00069b90` in `artifacts/otmatch/vc40-grave-120b0/otwin-match-candidates.dll`.
- Raw focused diff: `118/364`.
- Raw diff offsets:
  `0x4 0x5 0x6 0x7 0x1a 0x1b 0x1c 0x1d 0x23 0x24 0x36 0x37 0x38 0x39 0x47 0x48 0x49 0x4a 0x5d 0x5e 0x5f 0x60 0x85 0x8c 0x8e 0x8f 0x90 0x9c 0x9d 0x9e 0x9f 0xa0 0xa1 0xa2 0xa4 0xa5 0xa6 0xa7 0xac 0xb8 0xb9 0xba 0xbb 0xbc 0xc0 0xc3 0xc4 0xc5 0xc6 0xc7 0xc8 0xc9 0xca 0xcb 0xcc 0xcd 0xce 0xcf 0xd0 0xd1 0xd2 0xd3 0xd4 0xd5 0xd7 0xd9 0xda 0xdb 0xdc 0xdd 0xdf 0xe5 0xea 0xeb 0xec 0xed 0xee 0xfe 0xff 0x100 0x101 0x105 0x106 0x107 0x108 0x10b 0x116 0x117 0x118 0x119 0x12a 0x12b 0x12c 0x12d 0x131 0x132 0x133 0x134 0x13a 0x13d 0x13e 0x13f 0x140 0x148 0x149 0x14a 0x14b 0x14e 0x150 0x151 0x152 0x153 0x159 0x15b 0x15c 0x15d 0x15e 0x161`

## Shaping Attempts

- Literal semantic source with `strcpy` intrinsic and CRT `strncpy` produced the best shape at `118/364`.
- Comparing the landmark index against the zero local instead of literal zero did not change VC4 output; it still emitted `test ax,ax`.
- Marking the profile-write function pointer `register` and swapping function-pointer local declaration order did not change the object bytes.
- Replacing the `wsprintfA` local function pointer with direct global function-pointer calls regressed to `297/364` and grew the function from `0x16c` to `0x176`; VC4 emitted memory-indirect `call dword ptr [PTR]` forms instead of the original `ebp` local.
- Naming/register-pinning the epitaph destination also regressed by making VC4 preserve the grave-name pointer in `ebp`, breaking the `strcpy`/`strncpy` transition.

## Hard Blockers

- Offset `0x23-0x24`: original uses `cmp ax,cx` after `xor cx,cx`; VC4 keeps optimizing the source-level zero comparison to `test ax,ax`. This is opcode/register drift and cannot be masked.
- Offsets around `0x85`, `0x8c`, and final epitaph write setup: original keeps `this->epitaph` in `edi`, while VC4 keeps it in `esi` and uses `edi` for the profile-write function pointer. This is register drift and cannot be masked.
- Offsets around `0x9c-0xa2`: original pushes the first `wsprintfA` numeric argument before loading the function pointer into `ebp`; VC4 loads `ebp` first. This is scheduler drift and cannot be masked.
- First profile write setup around `0xc0-0xdf` has stack-temp LEA/register scheduling differences in addition to legal address operand differences. Those register/scheduler bytes block a mask-only candidate.
- Many remaining four-byte differences are global/string/function-pointer/CRT-call address operands and would be legal mask material only after the opcode/register/scheduler blockers above are solved.

No mask set is proposed for this probe because it is not byte-identical or mask-only-valid.
