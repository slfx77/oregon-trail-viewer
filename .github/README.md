# Oregon Trail Viewer

Oregon Trail Viewer opens your own copy of *The Oregon Trail* for Windows and lets you browse,
preview and export what the game's files contain: pictures, cursors, sounds, music and text.
No game files are included; point the viewer at an installed or copied game folder.

It is part of the Multitool family and is built on
[Multitool.Shared](https://github.com/slfx77/Multitool.Shared), included as a submodule.

## Game support

Rated on the 1997 reference CD, *The Oregon Trail* v1.2 for Windows and Macintosh.

| Platform | Program | Resources | Images | Audio | Music | Text |
| --- | --- | --- | --- | --- | --- | --- |
| Windows 95 | `OTWIN32` (1996-4-5) | ◐ | ◐ | ◐ | ◐ | ◐ |
| Windows 3.1 | `OTWIN` (1995-9-7) | ◐ | ◐ | ◐ | ◐ | ◐ |

**◐** partly works: the viewer reads, previews and exports this kind of content, but its coverage or its checks against the running game are not complete. The Macintosh program is not read yet.

## Download

Get the latest build from [Releases](https://github.com/slfx77/oregon-trail-viewer/releases). One ZIP holds every program:

| Folder | Program |
| --- | --- |
| `OregonTrailViewer-GUI/win-x64` | The Windows app (Windows 10 version 1809 or later, x64) |
| `OregonTrailViewer-CLI/win-x64` | The command line for Windows |
| `OregonTrailViewer-CLI/linux-x64` | The command line for Linux (extract with `unzip` to keep the executable bit) |

Alpha releases are previews: expect missing pieces and rough edges.

## Command line

```
OregonTrailViewer scan <game folder>          # list files and resources with stable asset IDs
OregonTrailViewer inspect <file> [--id <id>]  # asset metadata
OregonTrailViewer extract <file> -o <folder>  # original bytes, unconverted
OregonTrailViewer convert <file> -o <folder>  # PNG, CSV or WAV
OregonTrailViewer help                        # every command and option
```

On Windows the program opens its window when started without a command.

## Build from source

```
git clone --recursive https://github.com/slfx77/oregon-trail-viewer.git
cd oregon-trail-viewer
dotnet build OregonTrailViewer.slnx -c Release
dotnet test --project tests/OregonTrailViewer.Tests/OregonTrailViewer.Tests.csproj -c Release
```

The window build needs Windows 10 version 1809 or later and the .NET 10 SDK. The command line also
builds on Linux (`dotnet build src/OregonTrailViewer/OregonTrailViewer.csproj -f net10.0`).

## License

The viewer's own code is under [0BSD](../LICENSE). Bundled components keep their own terms; see
[THIRD-PARTY-NOTICES.md](../THIRD-PARTY-NOTICES.md), [LICENSES](../LICENSES) and
[DISTRIBUTION-NOTICE.md](../DISTRIBUTION-NOTICE.md).
