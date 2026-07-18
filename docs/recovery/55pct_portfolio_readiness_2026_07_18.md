# 55% portfolio readiness audit

Date: 2026-07-18

## Milestone boundary

The semantic-preparation commit is
`09b2a6b34445bdd41a0908cdad78c92ff3cbe87b`. The final clean readiness
baseline at `f7099c2d225926e57876ba571d0b973efa00506e` reports 33,175 /
64,499 policy-compliant instructions (51.4349%). Reaching 55% requires 2,300
more accepted instructions. The normal 1.5x planning rule therefore requires
a 3,450-instruction primary/alternate portfolio.

This preparation changes no function from WIP to accepted and adds zero
instructions to the percentage. Its purpose is to make the next recovery wave
start from readable, dependency-complete Product C++ and from an honest,
checkpoint-bound queue.

The strict Product graph now links both the EXE and DLL with 247 Product source
roots, zero recovery objects, and no ASM. The source-policy audit reports zero
violations. The EXE still uses the documented synthetic `WinMain` anchor, so
this proves link closure but not yet a runnable reconstruction.

## Prepared source-shaping lanes

### `OtHandleAppMessage_000039d0` — 905 instructions

The prior WM_DESTROY-only stub has been replaced by the complete recovered
main-window dispatcher. The Product body now covers paint, create/destroy,
activation, cursor, palette, timer, menu, screen transitions, hunt outcomes,
custom application messages, child-dialog routing, placement persistence, and
the default `DefWindowProcA` path. Its direct routers and callbacks are
Product-reachable and use canonical module, Sound, Music, MIDI, and dialog
state.

The v14 strict-linked residual is 2,649 / 2,764 maskless bytes. That large
residual is source-shaping work, not missing behavior. The row is ready to start
bounded VC4 source-shape recovery, but remains WIP and contributes no accepted
coverage.

Four callback dependencies retain explicitly documented semantic gaps:
WhoAmI simplifies the occupation-info child dialog, Death does not yet persist
the epitaph, TrailGame simplifies Rest/event handling, and Rafting lacks the
full casualty/collision branch. Those gaps prevent claiming those callback
bodies as complete recovery lanes; they do not change the dispatcher's direct
call topology or double-count its independently owned body.

### `OtLoadSavedGameFromDialog_0000c4e0` — 188 instructions

The Product implementation now uses the original first-`ReadFile` failure
side effect, correct saved-date layout, typed JourneyState allocation and
construction, the validated `0x158` ownership layout, direct Win32/COMDLG
APIs, and the required VC4 `/GX` cleanup topology. Its v14 maskless residual is
618 / 676 bytes. Semantic and dependency preparation is complete; exact source
shape remains open.

### `FUN_00401570_00001570` — 287 instructions

The shared message-dialog callback now uses canonical bitmap
descriptor/free/resize/scaling helpers, preserves both original `GetParent`
calls, removes the non-original null guard, and validates the `0x28` bitmap
and `0xf0` aggregate layouts. Its v14 maskless residual is 1,745 / 2,210
bytes.

The separately manifested
`switchD_004015d8__caseD_110_000018e0` identity remains disjoint under the
canonical body-ownership gate. It is not included in this lane's 287-instruction
yield and must not be scheduled as a duplicate alternate.

### `FUN_00404730_00004730` — 80 instructions

The broad main-window destructor now has a reviewed ownership and EH plan:
unconditional resource-library release, correct conditional GDI cleanup,
typed overlay deletion, journey shutdown, vptr transition, and compiler-owned
reverse destruction of the four positioned-bitmap members. Its v14 maskless
residual is 78 / 272 bytes. This small lane supplies the alternate needed to
keep the portfolio pair-complete without reopening a paused lane.

## Portfolio supply

The six unchanged active reviewed rows supply 2,134 instructions. The four
prepared rows add 1,460, producing ten eligible rows and 3,594 instructions:

| Source                   |   Rows | Instructions |
| ------------------------ | -----: | -----------: |
| Unchanged reviewed queue |      6 |        2,134 |
| HandleApp                |      1 |          905 |
| LoadSavedGame            |      1 |          188 |
| Shared dialog            |      1 |          287 |
| Main-window destructor   |      1 |           80 |
| **Total**                | **10** |    **3,594** |

The 144-instruction buffer is deliberately small but sufficient. All ten rows
are needed: the scanner requires complete primary/alternate pairs, and the
ninth row alone would leave an incomplete assignment even though its raw
instruction sum exceeded 3,450.

The three historical session lanes remain paused unless their exact source,
evidence, residual, and candidate-function bindings reproduce. They are not
being reopened merely to make the portfolio arithmetic work.

## Frozen-lane maintenance

Canonical global consolidation changed eleven frozen source bindings. The
fail-closed scanner caught the drift. An independent COFF review found
identical code/data bytes and relocation topology; the changes were symbol
identity, a redundant zero initializer, or a 32-bit callback return spelling.
All eleven freezes were revalidated against v14 and retained. The detailed
transition evidence is in
`docs/recovery/55pct_frozen_wip_revalidation_2026_07_18.md`.

## Resume gate (satisfied)

Baseline run `20260718T172335764Z-9a232545` and checkpoint session
`checkpoint-0338002517d5-e00fef0cac94` reproduce the strict VC4 build,
verifier, mask audit, Product reachability, and frozen-WIP bindings from the
clean final readiness commit. The reviewed scanner was then run normally,
without any heuristic-readiness, incomplete-assignment, frozen-WIP, or
portfolio-shortfall override.

The result is ten eligible rows / 3,594 instructions in five complete
primary/alternate assignments, zero incomplete assignments, and zero
shortfall. All 30 durable frozen rows remain frozen and the three historical
checkpoint lanes remain paused and excluded. This validation changes no WIP
row to accepted and therefore leaves measured coverage at 51.4349%.

The enforced conditions were:

1. generate dossiers and reviewed readiness/session ledgers from one clean
   checkpoint;
2. carry only decisions whose row-level source, residual, reachability, mask,
   and evidence bindings reproduce;
3. run the normal scanner with no heuristic-readiness, incomplete-assignment,
   frozen-WIP, or portfolio-shortfall override;
4. require at least 3,450 ready instructions in complete primary/alternate
   pairs; and
5. keep focused-loop latency, elapsed-time, and meaningful-variant stop-losses
   enabled.

The exact MFC unwind funclet at `0x422080` remains an uncredited
recovery-only probe. It cannot enter Product coverage until its authentic
parent ownership context is recovered.
