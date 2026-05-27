# Trail Micro-Control WIP Pass - 2026-05-26

Targets:

- `OtAddTrailDelayDays` (`0x00016380`, size `0x3d`)
- `OtDispatchTrailScenePhaseCallbacks` (`0x00019200`, size `0x77`)
- `OtDestroyTrailGameDialogOwnedResources` (`0x0002a6f0`, size `0x9a`)

Constraint: no inline ASM, no manifest/backlog/generated edits, and no
promotion. Candidate build used
`artifacts/otmatch/trail-micro-control-codex`.

## Baseline Recheck

`artifacts/otmatch/vc40-wip5-final-verified` still reports `192/856`
manifest failures. The target residuals matched the existing notes:

- `OtAddTrailDelayDays`: manifest symbol `26/61`; best isolated variants
  remain `22/61`.
- `OtDispatchTrailScenePhaseCallbacks`: `28/119`.
- `OtDestroyTrailGameDialogOwnedResources`: `37/154`.

## New Probes Tried

Transient probes were built and measured, then removed from source because they
did not close and the extra symbols shifted blank-RVA reanchor-sensitive rows
(`FUN_00405bb9`, `write_char`) in the full manifest run.

- AddDelay: added `Extra73`-`Extra77`, trying predeclared flag sources,
  explicit `short*` delay ownership, `char*` delay-field ownership, and
  declaration-order schedules intended to keep requested delay in `cx` while
  keeping the delay pointer in `esi`. All regressed to broad `58/61`
  residuals.
- Dispatch: added `Alt64`-`Alt66`, trying inline helper dependencies around
  the dispatch-flag clear and a volatile slot load. All stayed at `28/119`
  with the same hard block: VC4 still emits `mov edi,1` before the global flag
  store.
- Destroy: added `Wip49`-`Wip52`, trying direct function-pointer calls before
  cached calls and a callback-dependent callee expression. Results were
  `147/154`, `147/154`, `147/154`, and `143/154`.

## Residual

No mask-only closure found. The best hard residuals remain the documented
floors: AddDelay `22/61`, Dispatch `28/119`, Destroy `37/154`.
