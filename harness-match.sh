#!/usr/bin/env bash
# Manifest-driven matching via decomp-harness. Replaces
# tools/otmatch/match-functions.ps1 for scoring; the candidate build is
# unchanged and still driven by build-match-candidates.ps1.
#
#   bash harness-match.sh                       # score the current candidates
#   bash harness-match.sh --build               # rebuild candidates first
#   MANIFEST=tools/otmatch/functions.coverage-70pct.csv bash harness-match.sh
#
# Two denominators are printed and never merged:
#   * manifest-relative — of the rows scored, how many agree. Rises to 100% as
#     work proceeds; says nothing about how much of the game is recovered.
#   * whole-program     — credited functions over the FULL Ghidra inventory of
#     both shipped images. This is the five-point cadence headline in
#     docs/decompilation-metrics.md.
set -euo pipefail

REPO="$(cd "$(dirname "$0")" && pwd)"
cd "$REPO"

# Prefer the installed console script; fall back to a source checkout, and
# refuse outright if neither is present.
if command -v decomp-harness >/dev/null 2>&1; then
    HARNESS=(decomp-harness)
else
    SRC="${HARNESS_SRC:-/home/slfx77/decomp-harness/src}"
    if [[ ! -d "$SRC/decomp_harness" ]]; then
        echo "ERROR: decomp-harness is not installed and no checkout at $SRC" >&2
        echo "       pip install decomp-harness, or set HARNESS_SRC" >&2
        exit 2
    fi
    export PYTHONPATH="$SRC${PYTHONPATH:+:$PYTHONPATH}"
    HARNESS=(python3 -m decomp_harness.cli.main)
fi

# The AUTHORITATIVE manifest (857 rows, both programs), per
# docs/decompilation-metrics.md. tools/otmatch/functions.csv is a 19-row legacy
# anchor set on an older schema — a smoke test, not a coverage measurement.
MANIFEST="${MANIFEST:-tools/otmatch/functions.vc40-real-cpp.csv}"
OUT="${OUT:-artifacts/otmatch/vc40}"
ORIGINAL_EXE="${ORIGINAL_EXE:-Sample/Oregon Trail CD/OTWIN32/Oregon32.exe}"
ORIGINAL_DLL="${ORIGINAL_DLL:-Sample/Oregon Trail CD/OTWIN32/OREGON32.DLL}"
GHIDRA="${GHIDRA:-tools/ghidra/otwin32/output}"

if [[ "${1:-}" == "--build" ]]; then
    # MSVC 4.0 runs through WSL interop; no Wine required.
    powershell.exe -ExecutionPolicy Bypass -NoProfile -Command \
        "cd '$(wslpath -w "$REPO")'; .\\tools\\otmatch\\build-match-candidates.ps1 \
         -Toolchain LegacyMsvc -VcToolsRoot 'C:\\MSDEV' -OutputDirectory '${OUT//\//\\}' \
         -DefaultOptimization /Od -SemanticOptimization /O1"
    shift
fi

exec "${HARNESS[@]}" match-manifest \
    --isa x86-pe \
    --manifest "$MANIFEST" \
    --original "Oregon32.exe=$ORIGINAL_EXE" \
    --original "OREGON32.DLL=$ORIGINAL_DLL" \
    --candidate "=$OUT/otwin-match-candidates.dll,$OUT/otwin-match-candidates.map" \
    --candidate "lcmt=$OUT/otwin-match-candidates-lcmt.dll,$OUT/otwin-match-candidates-lcmt.map" \
    --candidate "dllcrt=$OUT/otwin-match-candidates-dllcrt.dll,$OUT/otwin-match-candidates-dllcrt.map" \
    --inventory "$GHIDRA/function_metrics_oregon32_exe.csv" \
    --inventory "$GHIDRA/function_metrics_oregon32_dll.csv" \
    --results-csv "$OUT/harness-results.csv" \
    "$@"