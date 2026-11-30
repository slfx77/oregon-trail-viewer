# OTWINRe

Reverse-engineering workspace for the Windows 3.1 / Windows 95 releases of *The Oregon Trail*.

The long-term target is a source tree that can produce a byte-for-byte or behaviorally matching executable for the original game, while also supporting a separate modernization path for fixing compatibility issues on current Windows versions.

This initial pass sets up three things:

- a clean C++ repo in this directory instead of treating the disc image as the repo
- a small host-side probe tool for identifying executables and asset containers
- working notes for the decompilation workflow and future standalone viewer

## Current Targets

- `Sample/Oregon Trail CD/OTWIN/OREGON.EXE`: Win16-era executable dated 1995-09-07
- `Sample/Oregon Trail CD/OTWIN32/Oregon32.exe`: Win32 launcher dated 1996-04-05
- `Sample/Oregon Trail CD/OTWIN32/OREGON32.DLL`: large Win32 game payload dated 1996-03-09

The sample disc under `Sample/` is intentionally ignored by git so local reference media does not become part of source control by default.

What the viewer supports for each build and media type, and what remains to reach Supported, is in
[docs/game-compatibility.md](docs/game-compatibility.md).

## Layout

- `src/otwin/<subsystem>/`: recovered Oregon Trail source by subsystem (app, audio, graphics, hunt, river, trail). Product source must be pure C++ accepted by the original VC4 compiler; companion `*_notes.cpp` files hold readable documentation.
- `src/otwin/_recovery/<subsystem>/`: isolated readable C++ probes and partial semantic candidates that do not yet byte-match. This is workbench source, not finished product source.
- `src/otwin/_exact/<subsystem>/`: legacy exact-match scaffolding retained while the remaining rows are recovered. It contains historical ASM/`_emit` debt and is not an acceptable destination for new decompiled code.
- `tools/otprobe/`: first inspection CLI plus its `probe.cpp` library
- `tools/otresdump/`: PE resource extractor (descriptor BMPs, raw bytes, .rc/.res emission for the matching pipeline)
- `tools/otmatch/`: manifest-driven function byte matcher for original-vs-rebuilt verification, including the VC4 link anchors in `match_dll_anchors.cpp`
- `src/OregonTrailViewer/`: standalone C# (WinUI 3) asset viewer
- `tests/OregonTrailViewer.Tests/`: xUnit tests for the viewer's Core parsers
- `docs/reverse-engineering-plan.md`: phased decompilation plan
- `docs/decompilation-handoff.md`: workflow guide for continuing the matching effort within the current tree layout
- `docs/binary-inventory.md`: concrete observations from the local sample disc
- `docs/standalone-viewer-roadmap.md`: plan for the standalone C# viewer
- `docs/viewer-handoff-plan.md`: concrete handoff for starting the viewer in a separate parallel session

The viewer follows the layout conventions of `NeversoftMultitool` — unpackaged WinUI 3, code-behind + `x:Bind`, xUnit 3 — but is Oregon Trail-specific and has no runtime dependency on that project.

The viewer also provides portable `scan`, `inspect`, `extract`, `convert`, `capabilities`, and
`preferences` commands. Its Windows Explore shell opens one folder or file for Data (original
resource metadata) and Assets (preview, selection, and batch conversion). No arguments opens the
GUI; `--gui <source>` opens a particular file or folder. Application settings persist theme and
language, with the same values available through `preferences --theme dark --language en-US`.
See [operations and verification](docs/modernization.md) for source selection, original-resource
extraction, conversion, shared package setup, and platform boundaries.

## Build

### Native (C++)

Use a Visual Studio developer shell, or call `vcvars64.bat` before configuring with Ninja.

```powershell
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

### Viewer (C# / WinUI 3)

Independent of the CMake build. Requires the .NET 10 SDK with Windows workload;
the Windows build pins Windows App SDK 2.4.0.

```powershell
dotnet build OregonTrailViewer.slnx
dotnet test OregonTrailViewer.slnx
dotnet run --project src/OregonTrailViewer -f net10.0-windows10.0.19041.0
```

Inside the viewer, use **Open Dump Folder...** and select `tools/ghidra/otwin32/output/trail_descriptor_dump/` (produced by `otresdump`) to browse decoded descriptors and preview bitmaps.

MIDI files are rendered to WAV offline through MeltySynth. Windows uses its local `gm.dls` by default; CLI callers can provide an SF2 or DLS bank explicitly, including on other platforms. Interactive MIDI preview remains Windows MCI playback.

## Usage

Probe a single file:

```powershell
build\bin\otprobe.exe "Sample\Oregon Trail CD\OTWIN\LOGO.BMP"
```

Probe a whole directory recursively:

```powershell
build\bin\otprobe.exe "Sample\Oregon Trail CD\OTWIN32"
```

Summary only:

```powershell
build\bin\otprobe.exe "Sample\Oregon Trail CD\OTWIN32" --summary-only
```

## Function Matching

Recovered match-candidate C++ under `src/otwin/<subsystem>/` and
`src/otwin/_exact/<subsystem>/` is compiled by `tools/otmatch/build-match-candidates.ps1`
into the otmatch DLL (32-bit VC4 toolchain). Byte matching against the original
binary is tracked with explicit function manifests:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.example.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe"
```

Use `tools\ghidra\otwin32\run_function_match_manifest.ps1` to export original
function ranges from Ghidra, then fill in rebuilt candidate RVAs or symbols as
matching C++ functions become real compiled code.

## Project Principles

- Keep matching work and modernization work separate. Matching should reconstruct original behavior first; fixes can layer on top after that baseline is understood.
- Decompiled product code is pure C++ that compiles with Visual C++ 4.0. Do not add inline ASM, naked functions, or emitted instruction bytes; keep a readable C++ attempt in `_recovery/` when exact code generation is not yet solved.
- Treat host-side tools as disposable research support. They should help inventory resources, decode formats, and confirm hypotheses without dictating the final recovered game architecture.
- Prefer documented file format knowledge over one-off scripts. That will make it much easier to stand up a reliable standalone viewer in this repo once the graphics and palette formats are understood.
