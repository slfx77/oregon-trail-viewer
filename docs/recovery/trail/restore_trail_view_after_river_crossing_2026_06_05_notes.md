# OtRestoreTrailViewAfterRiverCrossing recovery notes, 2026-06-05

Target: `OtRestoreTrailViewAfterRiverCrossing_0002c180`, `Oregon32.exe`
RVA `0x0002c180`, size `0x157`.

Allowed WIP source:
`src/otwin/_recovery/trail/restore_trail_view_after_river_crossing_20260605_wip.cpp`.
The candidate is disabled by default behind
`OTWIN_ENABLE_RESTORE_TRAIL_VIEW_AFTER_RIVER_CROSSING_20260605_WIP`.

## Baseline

- Current verified run: `723/856`, `133` WIP mismatches, artifact
  `a\welcome_loss_promote_probe1`.
- Provided reccmp report:
  `artifacts\otmatch\vc40\reccmp-wip-current-20260605-welcome-loss\otmatch-reccmp-report.json`.
  The active manifest row still compares `_OtRestoreTrailViewAfterRiverCrossing_0002c180_Wip`
  at candidate address `0x100514a0` and reports `matching: 0.0`.
- Provided residual dashboard:
  `artifacts\otmatch\vc40\wip-residuals-current-20260605-welcome-loss\wip-residual-dashboard.csv`.
  The active manifest candidate has `328/343` raw residual.
- Manifest row remains unchanged:
  `tools\otmatch\functions.vc40-real-cpp.csv` points at
  `_OtRestoreTrailViewAfterRiverCrossing_0002c180_Wip`.

## June 5 WIP Candidate

The June 5 TU is a renamed, isolated copy of the prior semantic recovery.
It keeps the same readable method shape:

- stop the active river-crossing sound through `this + 0xa14`;
- reset mode at `this + 0xa20`;
- resync trail action controls;
- show the river-crossing message and update the status text;
- destroy/delete the active crossing state;
- compute the progress range;
- repaint the trail scene and reset the map progress line;
- release the DC;
- re-enable menu items `0..3` and redraw the parent menu bar.

Best retained symbol:
`?OtRestoreTrailViewAfterRiverCrossing_20260605_RealCpp@TrailRestoreViewState_0042c180_20260605@@QAEXPAX@Z`

Best retained build:
`a\restore_trail_view_after_river_crossing_20260605_v0\otwin-match-candidates.dll`

Diff artifacts:

- `a\restore_trail_view_after_river_crossing_20260605_v0_diff_bytes.txt`
- `a\restore_trail_view_after_river_crossing_20260605_v0_diff_disasm.txt`

Diff result:

```text
Original RVA:  0x0002c180
Candidate RVA: 0x00068590
Size:          343 bytes
Differences:   95 / 343
```

Raw diff offsets:

```text
0x10, 0x11, 0x12, 0x13, 0x28, 0x29, 0x2f, 0x30, 0x31, 0x32,
0x34, 0x35, 0x36, 0x37, 0x3a, 0x3b, 0x3c, 0x48, 0x49, 0x4a,
0x4b, 0x4e, 0x4f, 0x50, 0x5e, 0x5f, 0x60, 0x61, 0x64, 0x65,
0x66, 0x67, 0x82, 0x83, 0x84, 0x85, 0x89, 0x8a, 0x8b, 0x8c,
0x92, 0x93, 0x94, 0x95, 0x98, 0x99, 0x9a, 0x9b, 0xa3, 0xa4,
0xa5, 0xa6, 0xaa, 0xab, 0xac, 0xad, 0xd3, 0xd4, 0xd5, 0xd6,
0xe5, 0xe6, 0xe7, 0xe8, 0xed, 0xee, 0xef, 0xf0, 0xf7, 0xf8,
0xf9, 0xfa, 0xfb, 0x100, 0x103, 0x104, 0x105, 0x106, 0x107,
0x109, 0x10d, 0x10e, 0x10f, 0x110, 0x11c, 0x11f, 0x12c, 0x12f,
0x13c, 0x13f, 0x145, 0x149, 0x14a, 0x14b, 0x14c
```

## Mask-Eligible Ranges

These remain legal only after the non-maskable menu-tail instruction bytes
close:

```text
10-13    direct call to stop river-crossing sound dependency
28-2b    direct call to OtSyncTrailActionControls dependency
2f-32    "River Crossing" title string address
34-37    river-crossing body string address
3a-3d    direct call to shared message dialog
48-4b    status/caption string address
4d-50    direct call to status-text update dependency
5e-61    direct call to destroy river-crossing state dependency
64-67    direct call to operator delete / OtSmallFn_00430730
82-85    direct call to OtComputeTrailProgressRange dependency
89-8c    GetDC IAT operand
92-95    DAT_004390bc palette global operand
98-9b    SelectPalette IAT operand
a3-a6    RealizePalette IAT operand
aa-ad    DAT_0043b650 caption short global operand
d3-d6    direct call to render trail travel scene dependency
e5-e8    direct call to reset trail map progress dependency
ed-f0    ReleaseDC IAT operand
f8-fb    GetParent IAT operand, excluding non-maskable modrm byte at f7
104-107  GetMenu IAT operand, excluding non-maskable modrm byte at 103
10d-110  EnableMenuItem IAT operand
149-14c  DrawMenuBar IAT operand
```

Justification: these are relocation/data/IAT/direct-call displacement bytes
where instruction shape, stack effect, and call order otherwise match. They
are not sufficient for promotion while the tail register bytes below differ.

## Non-Maskable Blocker

The remaining semantic candidate is instruction-shape aligned through
`ReleaseDC`, aside from maskable address/import/direct-call operands. The
menu tail still has register-color drift:

```text
original:
push 400h
mov ebx,[GetParent]
push 0
push esi
call ebx
push eax
mov edi,[GetMenu]
call edi
push eax
mov ebp,[EnableMenuItem]
call ebp

candidate:
push 400h
mov edi,[GetParent]
push 0
push esi
call edi
push eax
mov ebx,[GetMenu]
call ebx
push eax
mov ebp,[EnableMenuItem]
call ebp
```

Non-maskable offsets for the retained direct-import tail:

```text
0xf7, 0x100, 0x103, 0x109, 0x11c, 0x11f, 0x12c, 0x12f,
0x13c, 0x13f, 0x145
```

These bytes are opcode/modrm/register encodings for the live imported
function pointers and indirect calls, not relocation operands.

## Probes

Built and diffed:

- `v0`: retained direct-import nested tail, `95/343`.
- `v1..v3`: carried forward prior function-pointer tail variants, each
  `95/343` in this worktree.
- `v4`: `get_parent` declared before `get_menu`; optimized back to the
  retained direct-import tail, `95/343`.
- `v5`: assignment-in-first-argument `get_parent`; optimized back to the
  retained direct-import tail, `95/343`.
- `v6`: single registered `get_parent`; optimized back to the retained
  direct-import tail, `95/343`.
- `v7`: dead `keep_state` liveness hint around the first parent/menu call;
  optimized back to the retained direct-import tail, `95/343`.
- backend sanity checks on `v0`: `/d2norecy`, `/d2noforder`, `/d2nojmp`,
  and `/Oy-`; each remained `95/343`.

Variant artifacts are under:

```text
a\restore_trail_view_after_river_crossing_20260605_v*
a\restore_trail_view_after_river_crossing_20260605_d2norecy*
a\restore_trail_view_after_river_crossing_20260605_d2noforder*
a\restore_trail_view_after_river_crossing_20260605_d2nojmp*
a\restore_trail_view_after_river_crossing_20260605_Oy_*
```

## Reccmp Status

The provided reccmp report was used to confirm the active manifest baseline.
A one-row scratch reccmp manifest was generated for the June 5 semantic
symbol at:

```text
a\restore_trail_view_after_river_crossing_20260605_reccmp_v0\manifest.csv
a\restore_trail_view_after_river_crossing_20260605_reccmp_v0\otmatch-reccmp-selection.csv
a\restore_trail_view_after_river_crossing_20260605_reccmp_v0\annotations\otmatch-reccmp-annotations.cpp
```

Local execution did not run because `reccmp-reccmp` is not installed or on
PATH in this shell. The candidate build did produce PDBs, so the blocker is
the missing `reccmp-reccmp` executable, not PDB generation.

## Conclusion

No byte-identical or legal-mask-only candidate was found on 2026-06-05.
The June 5 WIP is a disabled readable checkpoint. The current blocker is the
non-maskable VC4 register allocation in the menu tail: source forms that keep
the original post-`push 400h` schedule color `GetParent`/`GetMenu` as
`edi`/`ebx`, while forms that historically improved the colors either hoist
loads or now fold back to the same direct-import tail.

## 2026-07-18 canonical river-state foundation

`river_crossing_state_runtime.h` now owns the single packed `0xb0` Product ABI
definition used across the river constructor/destructor, trail teardown,
river-decision, utility, and restore-view translation units.

`OtStopSfxAndWaveAudio` is now attributed to its genuine
`RiverCrossingState_004285a0_ProductWip` thiscall member identity. Its accepted
body remains in `utility_stubs.cpp` for stable VC4 code generation.

`OtRestoreTrailViewAfterRiverCrossing_0002c180` remains WIP. The one bounded
canonical-call consolidation removed its temporary owner adapter, duplicate
`0xb0` layout, and duplicate teardown. The Product body now calls the accepted
audio and teardown members directly; COFF `REL32` records at offsets `0x10`
and `0x5e` prove both target identities.

The consolidated function remains 343 bytes and 116 instructions. Its
maskless linked residual is `86/343`; the same 22 complete address operands
leave the invariant `11/255` structural residual at offsets `0xf7`, `0x100`,
`0x103`, `0x109`, `0x11c`, `0x11f`, `0x12c`, `0x12f`, `0x13c`, `0x13f`, and
`0x145`. Those bytes are the established EBX/EDI menu-tail register swap, so
the semantic consolidation produced no structural improvement and the lane is
frozen after at least 16 meaningful variants.

Retained evidence:

- source SHA-256:
  `95e136e16f706ceb4af87034813a8a9a51c92eabb99f7ded61ff4d43eb84ba50`;
- VC4 object SHA-256:
  `aa7c3176f15e9d643d17e29d66e5502d3732f5354b0670770aaaa0e1d108d5d5`;
- linked candidate SHA-256:
  `1474199ee59a24bdad6c16ee0d17e9c45125eb4e94a152f9ec120d20583422a3`;
- linked function SHA-256:
  `49a9d557e763d6ac365d3f34421bdcf6102980554e9e282301af5fef680fb172`;
- diagnostic:
  `artifacts/otmatch/sessions/55pct-v10/lanes/restore-canonical-call/restore-disasm.json`.

The full matcher still reports 731 accepted rows and preserves
`33146/64499` accepted instructions, so this cleanup adds no coverage. Reopen
only with original source/PDB/type evidence or controlled VC4 evidence that
naturally reverses the menu-tail EBX/EDI allocation; do not repeat the
documented declaration, lifetime, function-pointer, backend, or canonical-call
forms.
