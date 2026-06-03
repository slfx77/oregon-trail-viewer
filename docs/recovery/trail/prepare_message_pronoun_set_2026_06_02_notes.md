# OtPrepareMessagePronounSet_0001aac0 Recovery Notes

## Scope

- Target: `OtPrepareMessagePronounSet_0001aac0`
- Binary: `Oregon32.exe`
- VA/RVA/size: `0x0041aac0` / `0x0001aac0` / `0x15f` bytes
- Current manifest symbol: `_OtPrepareMessagePronounSet_0001aac0_Wip`
- Manifest row state: WIP semantic conversion, no mask ranges, prior `345/351`
  residual note from 2026-05-21.
- Existing source owner: `src/otwin/_recovery/trail/trail_state_scaffold_semantics_wip.cpp`
  contains the current short tail-only WIP. This pass did not edit that shared
  TU.

## Inputs

- Manifest: `tools/otmatch/functions.vc40-real-cpp.csv`, row
  `OtPrepareMessagePronounSet_0001aac0`.
- Generated scaffold:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`,
  `OtPrepareMessagePronounSet_0001aac0_Exact_RealCpp`.
- Ghidra decompile:
  `tools/ghidra/otwin32/output/sixtythird_graphics_decompile.c`.
- Existing notes/backlog:
  `docs/exact-to-semantic-backlog.md` fifth WIP redirect entry.
- Current residual artifacts:
  `artifacts/otmatch/vc40/wip-residual-dashboard.md` and focused
  `diff-symbol-*` output.

## Recovered Behavior

This is a `thiscall` text-runtime method. It rejects requested modes outside
`0..2`, collapses requested singular mode `1` to plural mode `2` when more
than one party member is alive, and returns early if the cached mode already
matches. On a cache miss it reloads eight pronoun/person-word buffers using
`LoadStringA`, uppercases the first byte of two capitalized variants with
`CharUpperBuffA`, then updates the cached mode. If exactly one party member is
alive and the original requested mode was `1`, the active name pointer is set
to the runtime's `+0x1c` subject buffer; otherwise it is restored from the
runtime's name pointer at `+0x00`.

Known runtime layout:

- `+0x00`: default/name pointer
- `+0x04`: active name pointer
- `+0x10`: cached pronoun mode
- `+0x1c`: subject/single-person active-name buffer
- `+0x26`: capitalized subject buffer
- `+0x30`: object buffer
- `+0x3a`: possessive buffer
- `+0x44`: verb/person-word buffer
- `+0x4e`: capitalized verb/person-word buffer
- `+0x58`: possessive noun buffer
- `+0x62`: reflexive buffer

Resource IDs are `mode + 0x226`, `mode + 0x229`, `mode + 0x22c`,
`mode + 0x231`, `mode + 0x237`, and `mode + 0x234`; each string load uses a
buffer length of `10`.

## WIP Artifact

Added `src/otwin/_recovery/trail/prepare_message_pronoun_set_20260602_wip.cpp`
as a default-disabled isolated TU. Enable it only for experiments with:

```powershell
-ExtraCompileFlags /DOTWIN_ENABLE_PREPARE_MESSAGE_PRONOUN_SET_20260602_WIP
```

Best semantic symbol in the enabled TU:

```text
?OtPrepareMessagePronounSet_0001aac0_Wip@TrailEventTextRuntime_0041aac0_20260602@@QAEXF@Z
```

## Baseline Diff

Focused diff against the current manifest symbol:

- Candidate object:
  `artifacts/otmatch/vc40/src_otwin__recovery_trail_trail_state_scaffold_semantics_wip.obj`
- Candidate RVA in the current build: `0x00064bb0`
- Residual: `345/351`
- Hard blocker: current symbol is a short `__cdecl` helper (`push esi; push edi;
  ...; ret`) and omits the original `thiscall` prologue, local `mode`, eight
  `LoadStringA` calls, two `CharUpperBuffA` calls, cached-mode write schedule,
  and `ret 4` epilogue.

## Validation Log

- Default-disabled guardrail build:
  `artifacts/otmatch/vc40-pronoun-20260602-default`.
  The manifest-selected `_OtPrepareMessagePronounSet_0001aac0_Wip` remains in
  `src_otwin__recovery_trail_trail_state_scaffold_semantics_wip.obj` at
  candidate RVA `0x00064bb0` with residual `345/351`, confirming the isolated
  TU is inert unless its enable macro is supplied.

- Enabled experiment build:
  `artifacts/otmatch/vc40-pronoun-20260602`, compiled with
  `/DOTWIN_ENABLE_PREPARE_MESSAGE_PRONOUN_SET_20260602_WIP`.
  The best readable symbol is:

  ```text
  ?OtPrepareMessagePronounSet_0001aac0_Wip@TrailEventTextRuntime_0041aac0_20260602@@QAEXF@Z
  ```

  Candidate object:
  `artifacts/otmatch/vc40-pronoun-20260602/src_otwin__recovery_trail_prepare_message_pronoun_set_20260602_wip.obj`.
  Candidate RVA: `0x0005d2f0`. Residual: `243/351`.

The enabled candidate now has the original `thiscall` prologue, parameter
load, validation branches, local `mode` stack slot, eight `LoadStringA` calls,
two `CharUpperBuffA` calls, cached-mode store, active-name update branches, and
`ret 4` epilogue. It is not promotable because the first cache-miss load block
chooses the wrong long-lived registers and shifts the later tail by one byte.

Current legal mask ranges before the structural blocker:

- `0x23-0x26`: absolute operand for the first `g_journeyState` load.
- `0x28-0x2b`: rel32 operand for the first direct call to
  `OtCountLivingPartyMembers`.

Do not mask the later resource-module, import, or recount operands in this
artifact. They are semantically equivalent relocation/call sites, but the
candidate is already out of instruction phase after the load-block schedule
drift, so those bytes are not safe mask material yet.

Hard blocker bytes start at original offset `0x55`:

```text
original:  6a 0a                         push 0Ah
           8b 15 a8 90 43 00             mov edx,[g_resourceModule]
           0f bf d8                      movsx ebx,ax
           8d 46 1c                      lea eax,[esi+1Ch]
           8b 2d 88 d6 43 00             mov ebp,[LoadStringA]

candidate: 8b 1d ...                     mov ebx,[PTR_LoadStringA_0041aac0]
           6a 0a                         push 0Ah
           0f bf e8                      movsx ebp,ax
           8d 46 1c                      lea eax,[esi+1Ch]
           8b 15 ...                     mov edx,[g_resourceModule]
```

The same EBX/EBP inversion continues through the string-ID LEAs and indirect
calls (`ff d5` in the original, `ff d3` in the candidate). The final
possessive-noun ID uses `add ebx,234h; push ebx` in the original but
`add ebp,234h; push ebp` in the candidate. This also leaves branch-displacement
drift at `0x13`, `0x1d`, and `0x51-0x52`, and the candidate body ends one byte
shorter (`.text` size `0x15e` vs. the original `0x15f`, with the compared final
byte falling on `0xcc`).

No manifest, backlog, generated exact file, or shared WIP was edited.
