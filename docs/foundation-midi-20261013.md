# Shared native MIDI playback - October 13, 2026

This increment follows primary `e2108e46` and adopts exact Shared submodule
`bb4f49dd6c0ca9631eba6629595fa6deda9e51f4`.

MIDI now uses the same Shared native player, transport, clock, waveform and
retirement owners as WAVE. The separate MCI session and player are removed.
Without an explicit bank, preparation tries Windows first and supplies OTV's
existing MeltySynth 2.4.1 decoder as fallback. The contextual MIDI bank flyout
accepts SF2 or DLS for both preview and conversion. An explicit bank uses Shared's
decoded-input bridge directly, so a Windows codec cannot override that choice.
No dependency versions changed.

Shared owns bounded replay seeking and the single WAVE writer. OTV supplies
MIDI/bank interpretation and fresh synthesis cursors. Audio renders in blocks of
at most 4,096 frames; seeking replays into bounded scratch storage and adopts the
new cursor only after reaching its position. Waveform analysis has an independent
cursor using the exact admitted bank. Cache identity includes MIDI and original
and derived bank hashes, renderer/adapter identity and the synthesis recipe.
Prepared input and source leases remain owned until native retirement finishes.
Canceled initial preparation is drained and can be retried by a live sibling.

The conversion wrapper retains its historical PCM16 quantization, no-tail
duration, cancellation exception, stream ownership and output conventions. Its
four original streaming tests remain unchanged. Nine new cases exercise SF2,
the installed Windows DLS bank, immutable admitted banks, independent analysis,
forward/backward/EOF seeking, cancellation retry and malformed input. All 13 pass
with zero skips. The Shared prerequisite passes 44 focused cases. Release/Full
portable and Windows consumer builds pass with 6 and 125 warnings respectively,
zero errors and no introduced actionable findings. Scoped post-build WinUI review
is complete; existing diagnostic debt remains. Canonical Shared records source
and payload evidence in `docs/validation/otv-midi-20261013.json`.

Native interaction, audible playback, scrub timing, waveform presentation,
keyboard access, live localization and replacement/navigation acceptance remain
pending. Replay seeking costs O(target frames), rather than indexed seeking.
Preview admission limits encoded MIDI to 16 MiB and banks to 512 MiB; MeltySynth
and DLS parsing still allocate their decoded structures. These are not total
memory bounds. The historical default-bank cache remains, but analysis identity
hashes the actual admitted bytes. A conversion batch captures the bank path
choice; it does not freeze bank bytes across all items. Raw text/hex, remaining
operations, embedded-resource buffering and broader quality/release gates remain
open.
