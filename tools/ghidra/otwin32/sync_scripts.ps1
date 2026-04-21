param(
    [switch]$InstallIntoGhidraHome,
    [switch]$Quiet
)

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$sourceDir = Join-Path $scriptDir "scripts"
$userScriptRoot = Join-Path $env:USERPROFILE "ghidra_scripts"
$ghidraHome = if ($env:GHIDRA_HOME) { $env:GHIDRA_HOME } else { "C:\tools\ghidra_12.0.2_PUBLIC" }
$installTargetDir = Join-Path $ghidraHome "Ghidra\Features\Base\ghidra_scripts"

if (-not (Test-Path $sourceDir)) {
    if (-not $Quiet) {
        Write-Host "No repo-local Ghidra script directory found at $sourceDir. Nothing to sync."
    }
    exit 0
}

$scriptFiles = Get-ChildItem $sourceDir -File | Where-Object {
    $_.Extension -in @(".java", ".py")
}
if ($scriptFiles.Count -eq 0) {
    if (-not $Quiet) {
        Write-Host "No repo-local Java or Python Ghidra scripts found in $sourceDir. Nothing to sync."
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
