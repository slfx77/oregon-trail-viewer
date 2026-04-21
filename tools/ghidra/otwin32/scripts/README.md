# OTWIN32 Ghidra Scripts

This directory is the repo-local source of truth for `OTWINRe` Ghidra post-scripts and helpers.

Do not edit copies under `%USERPROFILE%\ghidra_scripts` or the Ghidra installation tree directly. Use `..\sync_scripts.ps1` to mirror repo-local scripts into a Ghidra-recognized script directory before running headless jobs.

Default sync target:

- `%USERPROFILE%\ghidra_scripts`

Optional install-tree sync:

- `$GHIDRA_HOME\Ghidra\Features\Base\ghidra_scripts`

The import runner already calls the sync helper unless `-SkipScriptSync` is supplied.
