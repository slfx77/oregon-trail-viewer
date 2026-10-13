# Original-byte extraction in Data - October 13, 2026

This increment follows `2af4078` and retains exact Shared pin
`bb4f49dd6c0ca9631eba6629595fa6deda9e51f4`.

Data adds **Extract original...**, explicit overwrite and cancellation controls
for its selected catalog entry. This action is independent of Assets conversion
checkboxes. The selected occurrence, source root and overwrite choice are
captured before the destination picker; browsing another source does not redirect
an admitted extraction. Shared's `ExportJobPresenter` owns native status,
progress, cancellation and the job's source lease through complete retirement.
Window shutdown drains extraction alongside the byte inspector, before retiring
the workspace and localization services. Language changes retain the job.

Both GUI and CLI execute registered `otv.extract`, which runs the original
`AssetExtractor` on a worker. Exact original bytes, named/numeric resource
identity, resource language, source-relative output paths, temporary publication,
overwrite policy and CLI fields/exit behavior remain unchanged. No new parser,
writer, dependency or Shared runtime is introduced.

All 20 affected cases pass, including six new cases for identity/byte/path parity,
overwrite, cancellation and job-owned source retention. Release/Full portable and
Windows builds pass with 6 and 21 warnings, zero errors and no introduced findings.
Scoped post-build WinUI review is complete. A long-path layout issue found during
review is fixed: status has a bounded, selectable, keyboard-accessible scroller.
Canonical Shared records source/payload evidence in
`docs/validation/otv-extraction-20261013.json`.

Native picker, keyboard, resizing/DPI, live localization and close/replacement
interaction remain queued. Embedded extraction retains its existing whole-module
and resource allocations and cancellation granularity. A lease retains catalog
ownership; it does not freeze the contents of lazily opened files. The new GUI
action extracts one Data entry; original-byte GUI batch selection is not claimed.
Broader quality, platform publishing and release gates remain open.
