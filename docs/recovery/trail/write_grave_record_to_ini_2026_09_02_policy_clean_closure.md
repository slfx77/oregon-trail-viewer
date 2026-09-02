# OtWriteGraveRecordToIni 0x004120b0 Policy-Clean Closure

## Scope and boundary

- Target: `OtWriteGraveRecordToIni_000120b0`, `Oregon32.exe` RVA
  `0x000120b0`, size `0x16c` / 364 bytes.
- Product symbol:
  `?OtWriteGraveRecordToIni_000120b0_Product@GraveSiteRuntime_00411ee0@@QAEXPBD@Z`.
- Product source:
  `src/otwin/trail/write_grave_record_to_ini.cpp`.
- Immutable source-boundary SHA-256:
  `3b969c4d6bc8aab0fe413d98be192408ab37888abf938a16a4849c2e8a6427f3`.
- The source-shape trials used semantic locals, named packed-record members,
  direct imported calls, and ordinary typed function pointers. No `register`,
  `volatile`, inline assembly, dead/fake code, TU-layout entropy, or widened
  mask was introduced by a trial.

The original and Product candidate each decode to 121 instructions. The
reviewed behavior copies the active route zone, resolves the last landmark from
the journey landmark history, copies the next landmark, miles, deceased name,
and epitaph into the packed grave record, then writes five values to
`oregon.ini`.

## Evidence reviewed

This pass reviewed the original/candidate instruction streams and the recent
`grave-writer-direct-globals`, `grave-writer-reverse-direct-calls`,
`grave-writer-member-epitaph`, `grave-writer-initialized-writer`,
`grave-writer-inline-landmark-count`, `grave-writer-direct-format-indirect-write`,
and `grave-writer-first-call-cache` lanes before testing combined shapes.

All promotion-oriented trials ran through the serialized source-shape runner.
The normal batches performed non-trusting restoration and reproduced the
baseline source, object, canonical DLL, and map hashes. A separate
`-NoRestoreBuild` run was used only to retain the best trial DLL for diagnostic
disassembly; it restored the source snapshot and is not promotion evidence.

## Bounded source-shape results

Eighteen new meaningful, policy-clean variants were tested:

| Shape | Raw differences |
| --- | ---: |
| Named `epitaph` plus ordinary top writer, late assignment | 104 |
| Named `epitaph` plus lexical late writer initialization | 112 |
| Named `epitaph` plus first-call writer cache expression | 104 |
| Direct `this->last_landmark`, named `epitaph`, ordinary writer | 336 |
| Direct `this->last_landmark`, named `epitaph`, late writer | 336 |
| Direct grave members with repeated direct imports | 336 |
| First-write argument aliases before writer assignment, two orders | 104 / 104 |
| Inline/scoped direct `this->last_landmark` forms | 336 / 337 |
| Declaration-initialized landmark plus named `epitaph`, direct imports | 98 |
| Declaration-initialized landmark plus ordinary top writer | 104 |
| Direct first write, then ordinary local writer | **93** |
| Same hybrid plus declaration-initialized landmark | **93** |
| Writer declared/initialized after the direct first write | 102 |
| Writer declared then assigned after the direct first write | 102 |
| Ordinary writer and formatter locals, two declaration orders | 117 / 117 |

Declaration-initializing the landmark value was optimizer-neutral and continued
to emit `test ax,ax`. Directly keeping `this->last_landmark` live made VC4
materialize a materially different member-store/control-flow schedule. Moving
the ordinary writer declaration after the first write and introducing an
ordinary formatter both regressed the result.

## Best policy-clean candidate

The best raw shape declares an ordinary typed writer near the other locals,
uses the named `epitaph` member, performs the first profile write directly, then
assigns `WritePrivateProfileStringA` to the local writer for the remaining
writes. VC4 hoists the imported target into `esi` at the target offset and keeps
the epitaph address in `edi`.

Diagnostic instruction comparison for that candidate reports:

- raw difference: `93 / 364`;
- original/candidate instruction counts: `121 / 121`;
- exact aligned instructions: 94;
- paired-address-only aligned instructions: 21;
- structural alignment records: 8 in two mismatch islands;
- paired same-offset address operands: 21, covering 84 bytes.

The complete paired same-offset operand ranges are:

```text
4-7 26-29 54-57 71-74 93-96 142-145 159-162 164-167 184-187
204-207 210-213 217-220 254-257 261-264 278-281 298-301
305-308 317-320 328-331 336-339 347-350
```

Applying only those diagnostic paired ranges would still leave ten hard byte
offsets:

```text
0x23 0x24 0xe2 0xe5 0xe8 0xea 0xeb 0xec 0xed 0xee
```

The two non-maskable islands are:

1. At `0x22`, the original emits `cmp ax,cx` (`66 3b c1`) after
   `xor cx,cx`; the candidate emits `test ax,ax` (`66 85 c0`).
2. At `0xe0-0xee`, the original formats `next_landmark` with `ecx` holding the
   promoted value and `eax` holding `value_text`; the candidate swaps those
   volatile roles. The intervening format-string address is therefore not a
   valid paired operand in this structurally drifted alignment.

This hybrid fixes the long-lived `edi` epitaph / `esi` writer roles and the
first-write schedule, but trades the prior tail-register differences for the
second `wsprintfA` register permutation. It is closer in raw bytes than the
98-byte direct-call shape, but it is not exact after legal address pairing.

## Closure decision

No byte-identical or legal-mask-only candidate was found. No mask is proposed,
and the grave manifest row remains `wip`. The Product source and its header were
restored exactly and were not retained with any experimental shape.

Durable ignored evidence is under:

```text
artifacts/otmatch/sessions/55pct-20260901-v2/lanes/grave-writer-policy-clean-combined/
```

Key files are:

- `focused-results.csv` and `focused-results.evidence.json`;
- `closing-focused-results.csv` and `closing-focused-results.evidence.json`;
- `final-focused-results.csv` and `final-focused-results.evidence.json`;
- `diagnostic-93-results.csv` and `diagnostic-93-disasm.json`;
- `allocator-closing-results.csv` and
  `allocator-closing-results.evidence.json`.

The final normal runner evidence records `restoration.passed = true` and
`promotion_eligible = false`, as expected for this no-go plateau.
