# FUN_004277b0 / OtTradeOfferListCursor 2026-06-04 Notes

Target:

- Manifest row: `FUN_004277b0_000277b0`
- Original: `Oregon32.exe` VA `0x004277b0`, RVA `0x000277b0`,
  size `0x123` / 291 bytes.
- Current manifest candidate: `_OtTradeOfferListCursor_000277b0_Wip`.
- Current row source remains
  `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`.
- New owned WIP TU:
  `src/otwin/_recovery/river/trade_offer_list_cursor_20260604_wip.cpp`.
- The WIP TU is default-disabled behind
  `OTWIN_ENABLE_TRADE_OFFER_LIST_CURSOR_20260604_WIP`.

Scope guard:

- No edits to root scaffold, manifest, backlog, generated exact files, or
  product TUs.
- Scratch/build output prefix used for this lane:
  `a\tradecursor_codex_20260604_*`.
  `a\trade_cursor_20260604_worker\*` for the worker full-image retry.
- Semantic probes only; no naked asm or hybrid `_emit` closure.

## Baseline Dossier

Initial `git status --short --branch`:

```text
## main
```

The current root-scaffold WIP is a placeholder:

```cpp
extern "C" int __cdecl OtTradeOfferListCursor_000277b0_Wip(int item)
{
    g_drain0_state.selected_id = item;
    return Drain0Accumulate_00400000(10, item);
}
```

Ghidra caller context in `eleventh_graphics_decompile.c` and
`thirteenth_graphics_decompile.c` shows this function is called from a
river/rafting dialog `WM_INITDIALOG` path after setting the busy cursor and
`DAT_004390c8 = dialog`. It is not a packed-data cursor helper.

Observed exact-byte behavior from
`src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`:

- VC4 `/GX` C++ EH prologue.
- Locals contain two `RECT`-shaped 16-byte slots at `[ebp-1c]` and `[ebp-10]`.
- Calls:
  - `GetParent(dialog)`, then `GetClientRect(parent, &client_rect)`.
  - `GetDialogBaseUnits()` twice.
  - `SetWindowPos(dialog, 0, left + 10, top + 10, width - 20,
    height - 20, 4)`.
  - `GetClientRect(dialog, &client_rect)`.
  - `new 0x8c`, then optional constructor call at `0x00426270`.
  - failure path with message text `0x0043a0f4` and caption `0x0043a120`.
- State object layout facts from nearby dialog code:
  - `+0x5c`: dialog DC, released on `WM_DESTROY`.
  - `+0x60`: mouse x / cursor x from `WM_MOUSEMOVE`.
  - `+0x68`: river audio mode flag.

Original instruction schedule summary:

```text
GetClientRect(GetParent(dialog), &client_rect)
GetDialogBaseUnits()
GetDialogBaseUnits()
SetWindowPos(dialog, 0, left + 10, top + 10, width - 20, height - 20, 4)
GetClientRect(dialog, &client_rect)
operator new(0x8c)
state = eax
EH state = 0
if (state != 0) state->ctor()
EH state = -1
if (state == 0) MessageBoxA(dialog, text, caption, 0)
return saved_result

allocation-failure-continuation:
state = 0
state->dc = GetDC(dialog)
SetWindowLongA(dialog, 8, state)
SelectPalette(state->dc, DAT_004390bc, 0)
RealizePalette(state->dc)
```

The last block is reached through compiler EH/control-flow layout, not by a
normal source-level null guard order. This makes the candidate sensitive to
VC4 allocation and constructor scheduling.

## Focused Probe Commands

Build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& { & 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'a\tradecursor_codex_20260604_probe1' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_TRADE_OFFER_LIST_CURSOR_20260604_WIP=1') }"
```

Diff command template:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x000277b0 -Size 0x123 `
  -CandidatePath a\tradecursor_codex_20260604_probe1\otwin-match-candidates.dll `
  -CandidateMapPath a\tradecursor_codex_20260604_probe1\otwin-match-candidates.map `
  -CandidateSymbol "<symbol>" `
  -DumpHex
```

## Results

The monolithic opt-in builds compiled the WIP object, then failed at the shared
VC4 link step with the existing long command-line/path pressure:

```text
Program 'link.exe' failed to run: The filename or extension is too long
```

Focused validation therefore used the compiled WIP object linked alone with
`/FORCE:UNRESOLVED`. These scratch DLLs are for instruction-byte comparison
only, not runnable artifacts.

Initial semantic variants were wrong because they treated the opening block as
a client-frame draw. Raw residuals:

- `a\tradecursor_codex_20260604_force1`, first variants:
  `265 / 291`.
- `a\tradecursor_codex_20260604_force2`, corrected setup order:
  `175 / 291`.
- `a\tradecursor_codex_20260604_force3`, shorter failure path:
  `134 / 291`.
- `a\tradecursor_codex_20260604_force4`, final `void` setup helper:
  `73 / 291`.

Best symbol:

```text
_OtTradeOfferListCursor_000277b0_20260604_SetupDialog
```

Best raw diff:

```text
Original RVA:  0x000277b0
Candidate RVA: 0x00001020
Size:          291 bytes
Differences:   73 / 291
All diff offsets:
0x5, 0xc, 0xd, 0xe, 0xf, 0x17,
0x28, 0x29, 0x2a, 0x2b,
0x2f, 0x30, 0x31, 0x32,
0x37, 0x38, 0x39, 0x3a,
0x68, 0x69, 0x6a, 0x6b,
0x79, 0x7a, 0x7b, 0x7c,
0x98, 0x99,
0xac, 0xad, 0xae, 0xaf,
0xb1, 0xb2, 0xb3, 0xb4,
0xb8, 0xb9, 0xba, 0xbb,
0xbf, 0xc0, 0xc1, 0xc2,
0xc7, 0xc8, 0xc9, 0xca,
0xd4,
0xe4, 0xe5, 0xe6, 0xe7,
0xeb, 0xec, 0xed, 0xee,
0xf4, 0xf5, 0xf6, 0xf7,
0xff, 0x100, 0x101, 0x102,
0x109, 0x10a, 0x10b, 0x10c,
0x11d, 0x11e, 0x11f, 0x120
```

Diff/disassembly transcript:

```text
a\tradecursor_codex_20260604_force4\setupdialog.diff-disasm.txt
```

Mask-like ranges in the best probe:

```text
0x0c-0x0f   VC4 EH handler address operand
0x28-0x2b   GetParent IAT operand
0x2f-0x32   GetClientRect IAT/global operand
0x37-0x3a   GetDialogBaseUnits IAT/global operand
0x68-0x6b   SetWindowPos IAT operand
0x79-0x7c   direct operator-new call operand
0x98-0x9b   direct constructor call operand
0xac-0xaf   failure caption/string operand
0xb1-0xb4   failure text/string operand
0xb8-0xbb   GetParent IAT operand
0xbf-0xc2   MessageBoxA IAT operand
0xc7-0xca   PostQuitMessage/user-call IAT operand
0xe4-0xe7   success one-arg imported/helper call operand
0xeb-0xee   GetDC IAT operand
0xf4-0xf7   DAT_004390bc palette global operand
0xff-0x102  SelectPalette IAT operand
0x109-0x10c RealizePalette IAT operand
0x11d-0x120 SetWindowLongA IAT operand
```

Non-maskable residuals remain, so this is not promotable:

- `0x05`/`0x17`: forced-link PE relocation/context bytes in the SEH setup are
  not enough by themselves to justify closure.
- `0xd4`: the forced-link success entry starts at candidate offset `0xdb`
  while the original success entry starts at `0x8b`; the opcode byte at the
  corresponding raw offset is different even though the final success block
  shape is recognizably the same when viewed in disassembly.
- Some operand ranges above are only mask-like in a forced one-object DLL.
  They would need verification in a normal full candidate image before being
  accepted as legal masks.

The final retained WIP is useful because it expresses the recovered semantics:

- fit the river/rafting child dialog inside its parent with `SetWindowPos`;
- allocate and construct a `0x8c` dialog state object;
- show a failure `MessageBoxA(GetParent(dialog), ...)` and post a user call on
  allocation/constructor failure;
- on success, clear state `+0x64`, get/store the dialog DC at `+0x5c`, select
  and realize `DAT_004390bc`, set `+0x68 = 1`, clear `+0x6c`, and install the
  state with `SetWindowLongA(dialog, 8, state)`.

No manifest/backlog/root scaffold/generated/product-source edits were made.

## 2026-06-04 Worker Full-Image Retry

The earlier full-link path-pressure blocker was avoided by building from `O:\`
with a short output path:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& { & 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'a\trade_cursor_20260604_worker\f2' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_TRADE_OFFER_LIST_CURSOR_20260604_WIP=1') }"
```

Full candidate image:

```text
O:\a\trade_cursor_20260604_worker\f2\otwin-match-candidates.dll
O:\a\trade_cursor_20260604_worker\f2\otwin-match-candidates.map
```

The WIP constructor wrapper now calls the existing full-image exact symbol
`_FUN_00426270_00026270_Exact_RealCpp`, making the opt-in semantic probe
linkable without editing exact, manifest, backlog, generated, or product
source files. The retained probe remains default-disabled behind
`OTWIN_ENABLE_TRADE_OFFER_LIST_CURSOR_20260604_WIP`.

Best full-image symbol:

```text
_OtTradeOfferListCursor_000277b0_20260604_SetupDialog
```

Raw full-image diff:

```text
Original RVA:  0x000277b0
Candidate RVA: 0x0004cda0
Size:          291 bytes
Differences:   70 / 291
```

Scratch transcripts:

```text
a\trade_cursor_20260604_worker\f2_setupdialog.diff-bytes.txt
a\trade_cursor_20260604_worker\f2_setupdialog.diff-disasm.txt
a\trade_cursor_20260604_worker\f2_one_row_mask_manifest.csv
a\trade_cursor_20260604_worker\f2_one_row_mask_match.txt
```

Legal mask ranges for the full-image candidate:

```text
0x0c-0x0f   VC4 C++ EH handler address operand.
0x28-0x2b   GetParent import-pointer operand.
0x2f-0x32   GetClientRect import-pointer load operand.
0x37-0x3a   GetDialogBaseUnits import-pointer load operand.
0x68-0x6b   SetWindowPos import-pointer operand.
0x79-0x7c   Direct operator-new call displacement.
0x98-0x9b   Direct constructor-wrapper call displacement; only two bytes differ
            raw, but the full rel32 operand is the legal mask unit.
0xac-0xaf   Empty caption string/data address operand.
0xb1-0xb4   Allocation-failure message string/data address operand.
0xb8-0xbb   GetParent import-pointer operand.
0xbf-0xc2   MessageBoxA import-pointer operand.
0xc7-0xca   PostQuitMessage import-pointer operand.
0xe4-0xe7   ShowCursor import-pointer operand.
0xeb-0xee   GetDC import-pointer operand.
0xf4-0xf7   DAT_004390bc palette global address operand.
0xff-0x102  SelectPalette import-pointer operand.
0x109-0x10c RealizePalette import-pointer operand.
0x11d-0x120 SetWindowLongA import-pointer operand.
```

All unmasked instruction bytes now match in the full candidate image. A
scratch one-row manifest using the symbol and mask ranges above passed the
repo matcher:

```text
All function ranges matched: 1/1
  match: 1
```

Promotion is intentionally not performed in this lane because ownership
excludes real manifest/backlog/scaffold/product edits.
