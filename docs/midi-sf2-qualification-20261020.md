# MIDI and SF2 input qualification

The existing MIDI/SF2 production candidate at `ed3e9532`, exact Shared
`5fe04772`, now passes its affected portable and Windows checks. MIDI output
flushes after complete generation; SF2 admission checks encoded extents before
the allocating parser, including generated-bank routes. Valid decoded banks
still allocate, and DLS conversion is not made streaming by this change.

The first build found an invalid span capture in the new header-probe test.
The repair captures its integer length instead. The short-header fixture now
slices before allocating, and duplicate theory bodies share one helper.
All 60 original data cases and assertions remain, consolidated into 32 methods.

The tests-only Release/Full rebuild passed with 6 warnings and 0 errors in
9.43 seconds. All 60 cases passed, 0 failures and 0 skips (807 ms runner).
Windows Release/Full passed with 21 warnings and 0 errors in 33.86 seconds.
No diagnostic names a changed component file. Existing dependency advisories
and the unrelated thumbnail-test diagnostic remain; ImageSharp was not upgraded.
Thirteen source occurrences bind to actual producer/deployed/executed PE/PDBs.
Twelve original portable producer DLL/PDB files were retained, with no repeated
production build after the test-only correction.

The postbuild WinUI review introduces no UI concern: this component changes
Core conversion and test code, with no XAML, binding, control or layout change.
Original failed-build evidence and source-only assessments remain preserved under
canonical Shared `TestOutput/otv-sf2-admission-20261018`. The first draft runner
was corrected to the pinned xUnit 3.2.2 XML options before test execution.

GUI playback, listening, real-game media fidelity, full application/platform
coverage, repository-wide quality/licensing and release readiness remain open.
This component result does not complete a milestone or the OTV migration.

[Source-bound qualification](validation/midi-sf2-qualification-20261020.json) records checkpoint 0bc801b6 and the exact retained evidence.
