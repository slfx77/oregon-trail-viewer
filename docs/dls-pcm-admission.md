# DLS PCM admission

The DLS reader checks mono PCM format, 8/16-bit width, positive representable
sample rate, matching block alignment and complete frames before reading sample
payload bytes. Public-model conversion applies the same checks before borrowing
PCM. Unsupported encoded formats raise `NotSupportedException`.

`DlsSample.FormatTag` defaults to PCM (1), preserving implicit PCM object
initializers. Explicit zero or another unsupported tag is rejected. Valid PCM
sample arithmetic, metadata and both SoundFont writer paths are unchanged.
Extra PCM format bytes remain accepted, and average bytes per second is still
ignored. This change does not redesign complete sample/model allocations.

The October 18, 2026 candidate on Shared `5fe04772` passed all 65 selected cases,
including 36 new cases, with zero failures or skips. Release builds with Full
analysis passed for portable/tests (6 existing warnings) and Windows (21 existing
warnings), with zero errors or diagnostics in changed files. Seven source/PE/PDB
occurrences and the actual executed test deployment match the candidate.

The canonical Shared receipt is
`docs/validation/otv-dls-pcm-admission-20261018.json`. Real-bank listening,
interactive GUI checks, other platforms and publish validation remain open.
