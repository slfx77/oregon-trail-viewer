param(
    [switch]$ExeOnly,
    [switch]$DllOnly,
    [switch]$SkipScriptSync
)

$ErrorActionPreference = "Stop"
$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$repoRoot = (Resolve-Path (Join-Path $scriptDir "..\..\..")).Path
$outputDir = Join-Path $scriptDir "output"
$projectDir = Join-Path $outputDir "ghidra_project"
$projectName = "Otwin16"
$syncScript = Join-Path $scriptDir "sync_scripts.ps1"

$ghidraHome = if ($env:GHIDRA_HOME) { $env:GHIDRA_HOME } else { "C:\tools\ghidra_12.0.2_PUBLIC" }
$analyzeHeadless = Join-Path $ghidraHome "support\analyzeHeadless.bat"

if (-not (Test-Path $analyzeHeadless)) {
    throw "analyzeHeadless.bat not found at '$analyzeHeadless'. Set GHIDRA_HOME to your Ghidra installation."
}

if ($ExeOnly -and $DllOnly) {
    throw "Use only one of -ExeOnly or -DllOnly."
}

if (-not $SkipScriptSync -and (Test-Path $syncScript)) {
    & $syncScript
}

$targets = @()

if (-not $DllOnly) {
    $targets += @{
        Name = "OREGON.EXE"
        Path = (Resolve-Path (Join-Path $repoRoot "Sample\Oregon Trail CD\OTWIN\OREGON.EXE")).Path
    }
}

if (-not $ExeOnly) {
    $targets += @{
        Name = "OREGONSP.DLL"
        Path = (Resolve-Path (Join-Path $repoRoot "Sample\Oregon Trail CD\OTWIN\OREGONSP.DLL")).Path
    }
}

New-Item -ItemType Directory -Force -Path $outputDir, $projectDir | Out-Null

Write-Host "=============================================="
Write-Host "OTWIN (16-bit NE) - Ghidra headless import"
Write-Host "=============================================="
Write-Host "Ghidra:  $ghidraHome"
Write-Host "Project: $projectDir"
Write-Host ""

foreach ($target in $targets) {
    $logPath = Join-Path $outputDir ("import_" + $target.Name + ".log")
    $stdoutPath = $logPath + ".stdout"
    $stderrPath = $logPath + ".stderr"

    Write-Host "Importing and analyzing $($target.Name)..."
    Write-Host "Input: $($target.Path)"
    Write-Host "Log:   $logPath"
    Write-Host ""

    $cmdCommand = "call `"$analyzeHeadless`" `"$projectDir`" `"$projectName`" -import `"$($target.Path)`" -overwrite -analysisTimeoutPerFile 1800"
    $cmdArgs = @("/c", $cmdCommand)

    $process = Start-Process `
        -FilePath "cmd.exe" `
        -ArgumentList $cmdArgs `
        -Wait `
        -PassThru `
        -NoNewWindow `
        -RedirectStandardOutput $stdoutPath `
        -RedirectStandardError $stderrPath

    @(
        if (Test-Path $stdoutPath) { Get-Content $stdoutPath }
        if (Test-Path $stderrPath) { Get-Content $stderrPath }
    ) | Set-Content $logPath

    if (Test-Path $logPath) {
        Get-Content $logPath
    }

    Remove-Item $stdoutPath, $stderrPath -ErrorAction SilentlyContinue

    if ($process.ExitCode -ne 0) {
        throw "Ghidra import failed for $($target.Name). See $logPath."
    }

    Write-Host ""
}

Write-Host "Done."
Write-Host "Open the project in Ghidra:"
Write-Host "  $projectDir\$projectName.gpr"
