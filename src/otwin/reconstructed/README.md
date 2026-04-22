# OTWIN32 Reconstruction Sources

This tree holds source-level reconstruction work for recovered `Oregon32.exe`
functions. These files are intentionally separate from the host-side tools in
`src/otwin/probe.cpp`: they are compiled as the `otwinreconstructed_notes`
sanity-check target, but a function is not considered byte-matched until its
compiled bytes are checked against the original with `tools/otmatch/`.

Each reconstructed function should include:

- the original virtual address from `Oregon32.exe`
- the current recovered symbolic name
- the Ghidra output file that was used as evidence
- comments for unresolved globals, object layouts, and API flag meanings
- the matcher manifest row once compiled bytes are ready for comparison

Subsystem files should stay narrow. Prefer adding a new file for a new system
instead of mixing unrelated gameplay, rendering, audio, and persistence code.

Current reconstructed source-note areas:

- `audio/`: MCI MIDI/WAVE helpers and route cue playback.
- `app/`: application entry points that bridge runtime setup and audio.
- `graphics/`: shared resource, indexed-bitmap, sprite blitter, and small Win32 rendering/window primitives.
- `hunt/`: hunting dialog setup, background selection, active sprite lifecycle, projectile, and hit handling.
- `matched/`: x86 MSVC match-candidate C++ used by `tools/otmatch/`.
- `river/`: rafting and river-crossing audio/animation behavior.
- `trail/`: trail map composite resources, route progress-line drawing, route/location displays, and small event/trail state helpers.
