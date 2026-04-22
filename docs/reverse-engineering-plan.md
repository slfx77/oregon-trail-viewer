# Reverse Engineering Plan

## Objectives

1. Recover enough structure from the Windows 3.1 and Windows 95 builds to understand the real code and asset pipelines.
2. Build toward a matching source tree for the original shipping executable.
3. Preserve a second path for modern compatibility fixes without polluting the matching baseline.

## Recommended Track Split

Use two explicit tracks once real source reconstruction begins:

- `matching`: no quality-of-life fixes, no API substitutions unless required for an exact rebuild strategy
- `modern`: compatibility fixes, safer file handling, graphics backend updates, and new diagnostics

That split matters because "make it run better on Windows 11" and "prove this function matches the 1995 binary" are different engineering goals.

## Phase 0: Inventory

- Identify the real code-bearing binaries for Win16 and Win32.
- Enumerate resource containers and file formats.
- Separate audio, bitmap, resource, and script-like data.
- Confirm which assets live on disk versus inside DLL/EXE resources.

The repo now includes `otprobe` to automate part of this step.

## Phase 1: Host-Side Tooling

- Build parsers for BMP, palette, and container formats in modern C++.
- Add resource walkers for NE and PE binaries.
- Emit stable metadata that can also be consumed by the future standalone viewer in this repo.
- Use the tooling to produce repeatable inventories instead of ad hoc notes.

This phase is where format understanding and the future standalone graphics-viewer pipeline should start.

## Phase 2: Code Recovery

- Start with the Win32 build because PE tooling and disassemblers are better.
- Map imports, exported entry points, window classes, dialog resources, and GDI usage.
- Recover subsystems in small slices: startup, asset loading, palette setup, blitting, audio, input, save/load.
- Only after the Win32 structure is understood should the Win16 build be used to answer divergences or identify shared code lineage.

## Phase 3: Matching Build Strategy

- Infer original compiler assumptions from the binary, debug strings, resource layout, and codegen patterns.
- Current Win32 evidence points to Microsoft Visual C++ 4.0-era x86 tooling with a statically linked runtime; matching trials should use that as the first compiler target.
- Keep recovered code in a form that can later be targeted at an older compiler or a compatibility build system.
- Avoid premature rewrites during recovery. Name things clearly, but do not "clean up" behavior until it is proven.

Practical note: a final Win16 matching build may require an older or specialized toolchain. The host tools in this repo intentionally use modern CMake + C++20 and are not meant to constrain that future choice.

## Phase 4: Modernization

- Add toggles for fixed timers, file-path handling, display scaling, and safer memory behavior.
- Keep fixes reviewable as deltas against the recovered original logic.
- Where possible, validate bug fixes by replaying the same asset and rendering paths used by the matching build.

## Immediate Next Technical Steps

- Add PE and NE resource enumeration to `otprobe`.
- Locate the Win32 bitmap and palette loading code in `OREGON32.DLL`.
- Determine whether scene graphics are external BMPs, packed resources, or a custom container.
- Build a small exporter for indexed images plus palettes so the data can be visualized in a standalone viewer under `OTWINRe`.
