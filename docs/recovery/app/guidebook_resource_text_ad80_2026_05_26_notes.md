# FUN_0040ad80_0000ad80 guidebook resource text probe

Target: `FUN_0040ad80_0000ad80`, Oregon32.exe RVA `0xad80`, size `0xc4`.

Readable behavior:

- Resolve RCDATA resource `g_guidebookResourceBase + 0x5654`.
- Load and lock the resource.
- Clear a 50-byte stack title buffer.
- Copy `"Guide book: "` and append string resource `g_guidebookResourceBase + 2000`.
- Set the dialog title, set control `23000` to the locked text payload, then free the resource.

## Verification

Built in an isolated artifact directory:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-app-ad80 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Closest no-ASM symbols in that artifact:

| Symbol | Raw diff |
| --- | ---: |
| `_OtShowGuidebookResourceText_0000ad80_Wip` | 70 / 196 |
| `_OtGuidebookDialogResourceTitle_0040ad80_CandidateA` | 70 / 196 |
| `_OtGuidebookDialogResourceTitle_0040ad80_CandidateC` | 70 / 196 |
| `_OtGuidebookDialogResourceTitle_0040ad80_CandidateD` | 70 / 196 |
| `_OtGuidebookDialogResourceTitle_0040ad80_CandidateF` | 70 / 196 |
| `_OtGuidebookDialogResourceTitle_0040ad80_CandidateH` | 70 / 196 |
| `_OtGuidebookDialogResourceTitle_0040ad80_CandidateK` | 70 / 196 |
| `_OtGuidebookDialogResourceTitle_0040ad80_CandidateL` | 70 / 196 |

Optimization sensitivity check:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-app-ad80-o2 `
  -DefaultOptimization /Od -SemanticOptimization /O2
```

`/O2` did not improve the closest no-ASM symbols; the best remained `70 / 196`.

## Residual

The existing direct-import no-ASM variants reproduce the bulk of the function,
including the `memset`/`strcpy` intrinsic expansion and the `SetWindowTextA`
target cached in `esi`. The remaining hard drift is instruction scheduling:

- Initial `FindResourceA` setup: original emits `push 0Ah` before loading
  `g_appInstance` into `esi`; the no-ASM variants load `esi` first.
- `LoadStringA` setup: original reloads the resource base into `eax` and the app
  instance into `esi` before `not ecx`; the no-ASM variants compute the string
  suffix first and use `ecx` for the module argument.

The hybrid anchor `_OtGuidebookDialogResourceText_0040ad80_Hybrid` still scores
`48 / 196`, with the residual bytes corresponding to data/import address
operands. It is not a no-ASM candidate, so it was not promoted for this pass.

Temporary no-ASM function-pointer-call variants were tested and discarded:

| Trial | Raw diff |
| --- | ---: |
| `_OtShowGuidebookResourceTextPtr_0000ad80_Wip` | 101 / 196 |
| `_OtShowGuidebookResourceTextPtrReload_0000ad80_Wip` | 114 / 196 |

Those variants lost the useful `SetWindowTextA` cache in `esi` and shifted the
tail, so they were worse than the existing direct-import no-ASM forms.
