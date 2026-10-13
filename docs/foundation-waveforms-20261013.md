# Shared WAVE playback and waveform adoption - October 13, 2026

This increment extends primary Oregon Trail `33e4ff1` and retains exact Shared submodule `82f2fa0a4fe42b67d060a2c30e52be33ac8afd8f`. Native interaction and the remaining application migration are separate acceptance work.

## Implementation

The Assets page now owns one Shared `NativeMediaSession` and uses `WindowsFirstMediaInput` for loose and embedded WAVE. Its existing `NativeMediaPreview` enables the built-in progressive waveform, independent PCM cursor and per-application envelope cache. Windows codecs remain first; this WAVE-only adapter registers no new fallback codec or external dependency. Fixed transport height is removed and the audio card uses the shared theme style.

Shared owns source preparation, player replacement, clock, waveform progress/seek, native controls and retirement. Source replacement cancels obsolete preparation; a separately acquired source lease transfers with the immutable encoded input, lasting beyond the page's method-scoped preview lease. Pane departure uses the existing native presentation lifecycle to stop/reset playback; language refresh does not replace the session. Shutdown begins native retirement before waiting for other page work.

Loose WAVE staging reads one original handle with bounded buffers and exact length. Embedded WAVE uses the original language-aware managed resource extractor, then stages the unchanged encoded payload. The temporary file is owned playback input, removed after native playback and waveform readers drain. Failed helper retirement remains attached to its original error and travels with the source lease to Shared's retained-failure owner. Shared reports failed cleanup without automatically retrying it; the portable helper test verifies an explicit owner retry only. Retired cleanup errors cannot overwrite a later preview's detail.

## Validation and remaining boundaries

Affected Release/Full portable and Windows builds pass with 6 and 21 warnings respectively, zero errors and no introduced changed-file findings. All 13 focused preparation/converter cases pass, including eight new cases. The scoped WinUI review and exact source/payload hashes are recorded in canonical Shared's `docs/validation/otv-waveforms-20261013.json`. Tests cover unchanged bytes, named resource languages, original-path replacement, cancellation, unsupported inputs, cleanup and retained-owner retry. These are not native playback tests.

Native acceptance remains open for first playback, waveform progress/cache/seek, unknown or unsupported tracks, rapid source replacement, pause/navigation/reset, collapse, theme/language/DPI and window shutdown. Embedded resource extraction still buffers its legacy module/payload; this increment removes the separate WinRT memory-stream copy but does not claim fully streamed embedded reading. MIDI remains on its existing MCI adapter and needs its own Shared/bounded sound-bank processing adoption. Global diagnostics, platform/publish/license gates and other plan obligations remain open.
