# Third-Party Notices

OregonTrailViewer incorporates components from the following projects.

---

## MeltySynth

A SoundFont 2 MIDI synthesizer written in C#. Used to render MIDI files
to PCM in the batch converter.

- Upstream: https://github.com/sinshu/meltysynth
- NuGet: https://www.nuget.org/packages/MeltySynth
- License: MIT
- Copyright (c) 2021 Nobuaki Tanaka

Distributed unmodified via NuGet under its original MIT license. The MIT
license text is reproduced at the MeltySynth repository above.

---

## SpessaSynth (spessasynth_core)

TypeScript DLS and SoundFont library. Used as a format reference while
writing our own C# DLS reader and SF2 writer (`Core/Dls/` and
`Core/Sf2/`). No code was taken verbatim, but the structure of our
parser and the interpretation of ambiguous RIFF layouts follow
spessasynth_core's behavior for compatibility with Microsoft's `gm.dls`.

- Upstream: https://github.com/spessasus/spessasynth_core
- License: Apache-2.0
- Copyright (c) Spessasus contributors

```
Licensed under the Apache License, Version 2.0 (the "License"); you may
not use this file except in compliance with the License. You may obtain
a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
```

---

## SixLabors.ImageSharp

Test-only comparison oracle for image conversion and source-retention checks.
It is not referenced by the application or asset-audit tool. Production BMP and
PNG conversion uses Multitool.Shared; its dependency notices accompany those outputs.

- Upstream: https://github.com/SixLabors/ImageSharp
- License: Six Labors Split License (Apache-2.0 for non-commercial and
  open-source use)

---

## Microsoft DLS soundfont (gm.dls)

`C:\Windows\System32\drivers\gm.dls` is shipped with Windows. The batch
converter reads each user's own copy at first-run and converts it
in-place to an SF2 cached under `%LOCALAPPDATA%\OregonTrailViewer\`.
OregonTrailViewer does not redistribute any part of `gm.dls` or its
derived SF2 — both remain local to the user's machine.
