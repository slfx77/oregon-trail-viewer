param(
    [int]$MaxInstructions = 20,
    [string]$OutputPath,
    [string]$Target = "OREGONSP.DLL",
    [switch]$TextOnly,
    [switch]$SkipScriptSync
)

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$outputDir = Join-Path $scriptDir "output"
$projectDir = Join-Path $outputDir "ghidra_project"
$projectName = "Otwin16"
$ghidraHome = if ($env:GHIDRA_HOME) { $env:GHIDRA_HOME } else { "C:\tools\ghidra_12.0.2_PUBLIC" }
$analyzeHeadless = Join-Path $ghidraHome "support\analyzeHeadless.bat"
$syncScript = Join-Path $scriptDir "sync_scripts.ps1"

if ($MaxInstructions -lt 1) {
    throw "MaxInstructions must be greater than zero."
}

$targetStem = [System.IO.Path]::GetFileNameWithoutExtension($Target).ToLowerInvariant()

if (-not $OutputPath) {
    $suffix = if ($TextOnly) { "text" } else { "all" }
    $OutputPath = Join-Path $outputDir ("small_functions_{0}_le{1}_{2}.csv" -f $targetStem, $MaxInstructions, $suffix)
}

if (-not (Test-Path $analyzeHeadless)) {
    throw "analyzeHeadless.bat not found at '$analyzeHeadless'. Set GHIDRA_HOME to your Ghidra installation."
}

if (-not $SkipScriptSync -and (Test-Path $syncScript)) {
    & $syncScript
}

New-Item -ItemType Directory -Force -Path $outputDir | Out-Null

$logPath = Join-Path $outputDir ("small_functions_{0}_le{1}.log" -f $targetStem, $MaxInstructions)
$stdoutPath = $logPath + ".stdout"
$stderrPath = $logPath + ".stderr"

$scriptArgs = @($OutputPath, [string]$MaxInstructions)
if ($TextOnly) {
    $scriptArgs += "--text-only"
}

$scriptArgString = ($scriptArgs | ForEach-Object { "`"$_`"" }) -join " "
$cmdCommand = "call `"$analyzeHeadless`" `"$projectDir`" `"$projectName`" -process `"$Target`" -noanalysis -postScript `"OtwinDumpSmallFunctions.java`" $scriptArgString"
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
    throw "Small-function inventory export failed for $Target. See $logPath."
}

Write-Host ""
Write-Host "Small-function inventory ($Target):"
Write-Host "  $OutputPath"
