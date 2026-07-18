# OtGuideBookDialogProc bounded source-shape audit

Target: `Oregon32.exe` RVA `0x00009e50`, size `0xe6c` (3,692 bytes).

The retained Product callback is readable, maskless, VC4-compatible C++ with
the original stdcall ABI, monolithic message dispatch, twelve owned positioned
bitmaps, placement persistence, all 73 pages, index-dialog flow, and narration.
Its current linked baseline has 2,975 raw and hard differing bytes. It remains
a WIP and receives no coverage credit.

The retained source SHA-256 is
`2fc01d4477c903b9bb40c34eb996f3c7fc2b937085c58cf4986e85c2d0759a26`.
The authoritative plan, result, evidence, and warm-baseline files are under
`artifacts/otmatch/sessions/55pct-v6/lanes/a008-guidebook-proc/`; immutable
DLL, map, object, and source captures are in its `snapshots/<variant>/`
subdirectories.

## Four-variant result

All comparisons cover all 3,692 bytes without masks:

| Variant | Hard differences | Delta | Frame | Result |
| --- | ---: | ---: | ---: | --- |
| Retained baseline | 2,975 | - | `0x88` | Retained. |
| Explicit visibility branches | 2,990 | +15 | `0x88` | Recovered `jne; push 0; jmp; push 5`, but worsened whole-body alignment. |
| Function workspace and `page[3]` | 3,450 | +475 | `0xac` | Correct frame size, but initializers add `0x41` bytes before message dispatch. |
| Branches plus workspace | 3,450 | +475 | `0xac` | Visibility spelling cannot offset the entry-initialization regression. |
| Branches, workspace, factored refresh | 3,444 | +469 | `0xac` | Reverses the original page/dialog load order and grows the shared tail. |

The original message load and first comparison are at `+0x18/+0x21`. The
function-workspace variants move them to `+0x5f/+0x62`, proving that the
decompiler's apparent local workspace cannot be reconstructed as initialized
function-scope arrays. Source-level refresh factoring also does not describe
the original; VC4 already performs the relevant machine-level tail merge.

Do not repeat function-scope initialized workspaces, direct duplicated
visibility calls, or source-level refresh factoring. Revisit these hypotheses
only with a case-local or uninitialized authentic workspace that emits nothing
before `+0x18`, or a visibility spelling that both emits immediate-push
branches and scores below 2,975 hard differences. Four variants do not meet
the repository's eight-variant threshold for a formal whole-lane freeze, so
other evidence-backed hypotheses remain allowed.
