param(
    [switch]$InstallIntoGhidraHome,
    [switch]$Quiet
)

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
# The NE project shares the same Ghidra script set as the 32-bit pipeline;
# keep the source of truth under tools/ghidra/otwin32/scripts/ so a single
# edit covers both projects. We also accept a local scripts/ directory under
# tools/ghidra/otwin/ for NE-specific overrides if one ever needs to exist.
$sharedSourceDir = (Resolve-Path (Join-Path $scriptDir "..\otwin32\scripts")).Path
$localSourceDir = Join-Path $scriptDir "scripts"
$userScriptRoot = Join-Path $env:USERPROFILE "ghidra_scripts"
$ghidraHome = if ($env:GHIDRA_HOME) { $env:GHIDRA_HOME } else { "C:\tools\ghidra_12.0.2_PUBLIC" }
$installTargetDir = Join-Path $ghidraHome "Ghidra\Features\Base\ghidra_scripts"

$sourceDirs = @()
if (Test-Path $sharedSourceDir) { $sourceDirs += $sharedSourceDir }
if (Test-Path $localSourceDir) { $sourceDirs += $localSourceDir }

if ($sourceDirs.Count -eq 0) {
    if (-not $Quiet) {
        Write-Host "No Ghidra script directories found. Nothing to sync."
    }
    exit 0
}

$scriptFiles = @()
foreach ($dir in $sourceDirs) {
    $scriptFiles += Get-ChildItem $dir -File | Where-Object {
        $_.Extension -in @(".java", ".py")
    }
}

if ($scriptFiles.Count -eq 0) {
    if (-not $Quiet) {
        Write-Host "No Java or Python Ghidra scripts found in source directories. Nothing to sync."
    }
    exit 0
}

$targetDirs = @($userScriptRoot)
if ($InstallIntoGhidraHome) {
    $targetDirs += $installTargetDir
}

foreach ($targetDir in $targetDirs) {
    New-Item -ItemType Directory -Force -Path $targetDir | Out-Null

    foreach ($file in $scriptFiles) {
        Copy-Item $file.FullName -Destination (Join-Path $targetDir $file.Name) -Force
    }

    if (-not $Quiet) {
        Write-Host ("Synced {0} script(s) to {1}" -f $scriptFiles.Count, $targetDir)
    }
}
