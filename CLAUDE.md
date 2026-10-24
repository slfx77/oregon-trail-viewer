# Local corpus workflow

The private corpus profile is `../CorpusTool/profiles/OTWINRe.json`. It is ignored
by Git and records locally owned media, source locations, and date evidence.
Keep those details out of the public README and source-control history.

Original media lives in the shared `../Media/<build>/` directory. CorpusTool
generates extracted files into this repository's `Sample/Builds/` and manifests
into `Sample/Catalog/`. From the repository root:

```powershell
../CorpusTool/bin/CorpusTool.exe verify --config ../CorpusTool/profiles/OTWINRe.json
../CorpusTool/bin/CorpusTool.exe plan --config ../CorpusTool/profiles/OTWINRe.json
../CorpusTool/bin/CorpusTool.exe generate --config ../CorpusTool/profiles/OTWINRe.json
```

The profile records reader choices and extraction limitations. The viewer CLI
extracts assets from files and PE/NE resources; disc extraction uses a separate
reader. Keep complete source media and associated preservation sidecars.

Existing legacy sample paths are used by `harness.toml` and reverse-engineering
scripts. Consult the private profile's provenance before renaming them, and
update and verify all consumers together. Generation targets `Sample/Builds/`.
