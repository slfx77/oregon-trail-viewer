# Oregon Trail Viewer

Oregon Trail Viewer opens your own copy of *The Oregon Trail* for Windows and lets you browse,
preview and export what the game's files contain: pictures, cursors, sounds, music and text.
No game files are included; point the viewer at an installed or copied game folder.

It is part of the Multitool family and is built on
[Multitool.Shared](https://github.com/slfx77/Multitool.Shared), included as a submodule.

## Download

Releases on this repository carry a Windows build (window and command line) and a Linux command-line
build. Alpha releases are previews: expect missing pieces and rough edges.

## Command line

```
OregonTrailViewer scan <game folder>
OregonTrailViewer inspect <file>
OregonTrailViewer extract <file> -o <folder>
OregonTrailViewer convert <file> -o <folder>
OregonTrailViewer help
```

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
