# 55% Portfolio Readiness Audit — 2026-07-18

This audit records the honest supply boundary before more semantic recovery.
The clean `55pct-v12` baseline at commit `9f5b337` reports 33,175 / 64,499
policy-compliant instructions (51.4349%). Reaching 55% requires 2,300 accepted
instructions; normal 1.5x planning therefore requires a 3,450-instruction
primary/alternate portfolio.

After three bounded v11 lanes were paused, the previously reviewed active queue
contains 2,134 instructions. No additional Product-reachable row is currently
ready. The queue is 1,316 instructions short, so recovery must not resume under
a heuristic-readiness or portfolio-shortfall override.

## Readiness corrections

### `OtHandleAppMessage_000039d0` — 905 instructions

Keep `readiness=needs-implementation` and `dependency_state=incomplete`.
[application_runtime_lifecycle.cpp](../../src/otwin/app/application_runtime_lifecycle.cpp)
implements only `WM_DESTROY -> PostQuitMessage(0)` and the default
`DefWindowProcA` path. The former manifest description incorrectly called this
“real WM_DESTROY” behavior. The original destroy path also handles transition
confirmation, active-dialog destruction, cached-handle release, window-placement
persistence, `WinHelpA(HELP_QUIT)`, and then quit posting. Paint, activation,
cursor, palette, menu, timer, screen-transition, hunt-outcome, and child-dialog
routing are likewise absent.

A faithful body would require three direct routers and ten dialog callbacks that
are absent from the strict Product map. The current stub's
`ProductReachable=True` therefore does not establish reachability of the
recovered behavior. Its broad 2,672 / 2,764 residual is behavior-recovery work,
not a source-shaping lane. The complete dispatcher evidence is in
`tools/ghidra/otwin32/output/fiftysecond_graphics_decompile.c`.

### `FUN_00401570_00001570` — 287 instructions

Keep `readiness=needs-implementation` and `dependency_state=incomplete`. The
shared message-dialog callback is readable Product C++ and its canonical helper
dependencies exist, but the current body adds a non-original null guard, caches
`GetParent` where the original calls twice, and locally reimplements accepted
resize and positioned-bitmap operations. Its bitmap aggregate also lacks the
observed `0x28` member / `0xf0` aggregate layout assertions. The candidate is
316 bytes too long before address operands are considered and remains at
1,787 / 2,210 hard differences.

The original envelope contains the separately manifested
`switchD_004015d8__caseD_110_000018e0` identity (343 instructions). The new
canonical body-range gate proves their current Ghidra bodies are disjoint and
prevents any future overlapping export from contributing twice. They remain one
coupled dialog-recovery problem, however, so do not schedule them as independent
primary/alternate lanes merely because their instruction yields are disjoint.

### Exact but non-Product recovery probe

`OtMfcSehUnwindFunclet_00422080` is a five-instruction byte match generated as
part of an artificial recovery-only constructor/unwind probe. Moving that probe
into Product would not recover authentic game semantics. It remains uncredited
until the actual parent ownership context is recovered.

## Bounded preparation supply

The shortest plausible preparation set is not yet a ready queue:

| Function | Yield | Required preparation |
|---|---:|---|
| `OtHandleAppMessage_000039d0` | 905 | Complete behavior and make all faithful direct dependencies Product-reachable. |
| `OtLoadSavedGameFromDialog_0000c4e0` | 188 | Add authentic `/GX`, preserve first-`ReadFile` failure side effects, and use the typed allocation/constructor cleanup topology. |
| `FUN_00401570_00001570` | 287 | Rebind canonical helpers, preserve disjoint switch ownership, and verify layout/API/EH topology. |
| `FUN_00404730_00004730` | 80 | Correct unconditional module release, member cleanup side effects, vptr transition, and bitmap destruction target. |
| `OtInitializeJourneyRuntime_0001a120` | 78 | Remove non-original clears, restore typed ownership/allocation, add `/GX`, and permit one scheduling measurement. |

Preparing HandleApp plus the save/shared rows would nominally raise portfolio
supply to 3,514 instructions, only 64 above the required floor. Including the
destructor and journey initializer would raise it to 3,672, a 222-instruction
buffer. These numbers are planning bounds only; none of the listed rows becomes
`ready` until a new checkpoint-bound scan proves its semantics, dependencies,
Product reachability, and non-overlapping credited yield.

## Resume condition

Before another recovery variant is run:

1. carry unchanged reviewed decisions and v11 pauses into the new checkpoint
   only when row-level residual, function hash, reachability, and source/evidence
   bindings reproduce;
2. require canonical disjoint body ranges for all credited yield and group
   semantically coupled dialog/switch identities into one recovery lane;
3. require at least 3,450 genuinely ready, paired instructions; and
4. keep the focused-loop latency, elapsed-time, and variant-count stop-losses
   enabled.
