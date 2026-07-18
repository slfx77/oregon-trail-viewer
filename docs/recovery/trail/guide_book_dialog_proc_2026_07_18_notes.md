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

## Retained uninitialized POD workspace (`55pct-v8`)

The revisit condition above produced a stronger WIP base. The shared POD-only
message workspace is now function-scoped without initializers, while the audio
name, suffix, and page-number arrays remain initialized inside the play branch.
This preserves the original message load and comparison at `+0x18/+0x21` and
recovers the original `sub esp,0ACh` frame without emitting any setup before
dispatch. The three-byte page-number buffer is sufficient for the 73-page
guide book, including its terminator.

The full maskless linked residual improves from `2,974/3,692` to
`2,787/3,692` hard differences. On the strictly shared 3,660-byte
complete-instruction prefix, the diagnostic structural comparison improves:

- exact instructions: `80 -> 151`;
- address-only pairs: `14 -> 40`;
- structural records: `1,013 -> 922`;
- drifted alignments: `810 -> 717`; and
- maximum drift: `64 -> 50`.

The final 32 bytes are excluded only from that instruction-shape diagnostic
because the two streams do not share a complete-instruction boundary there;
the authoritative byte comparison still covers all 3,692 bytes. The retained
source SHA-256 is
`3efded89b437e2df8e670cfd782d8c4412cb6a2ccbca26ffbf68f5e84cae5edc`.
Evidence and non-trusting restoration records are under
`artifacts/otmatch/sessions/55pct-v8/lanes/guidebook-workspace-pod/`.

This remains broad Product C++ WIP and receives no coverage credit. Promotion
still requires a complete zero-hard-residual comparison and the normal strict
verification gates.
