# Shared conversion execution - October 13, 2026

This increment follows `a728edb` and retains exact Shared pin
`bb4f49dd6c0ca9631eba6629595fa6deda9e51f4`.

GUI and CLI conversion now invoke the registered `otv.convert` executable
operation. It delegates one complete captured batch to the existing converter.
Source/language grouping, combined text outputs, per-item failures, overwrite
policy, relative paths, MIDI interpretation and CLI contracts remain unchanged.
Selection membership and options are captured before the GUI destination picker;
later checkbox, source and bank-choice changes do not change the submitted plan.

The GUI uses Shared `OwnedSequentialJob` for cancellation and retirement. Its
independent source lease survives browsing-source replacement and remains held
until execution and cancellation callbacks drain. The existing single-job gate
includes the picker. Queued progress must match the active request and job and
cannot replace cancellation or terminal status. Page shutdown drains the job and
picker action; failed input retirement is retained for retry before another job
or during shutdown. Successful output files remain after individual failures.

All 14 focused cases pass: seven new operation/lifetime cases and seven unchanged
CLI/workspace cases. Release/Full portable and Windows builds pass with 6 and 21
warnings respectively, zero errors and no introduced findings. The initial GUI
build's missing namespace import, test-only analyzer finding, and supplemental
CSV count expectation have passing successors. Scoped post-build WinUI review
is complete. Canonical Shared records source/payload evidence in
`docs/validation/otv-operations-20261013.json`.

Native picker/cancel/close, language changes and source replacement during GUI
conversion remain queued. A source lease retains catalog ownership, not immutable
file or sound-bank bytes: the existing converter opens those paths when used.
Its resource and bank parsers still allocate internally. Original-byte extraction
is still CLI-only. Broader quality, platform publishing and release gates remain
open.
