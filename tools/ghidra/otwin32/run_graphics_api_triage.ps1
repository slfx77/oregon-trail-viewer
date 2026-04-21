param()

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$outputDir = Join-Path $scriptDir "output"
$projectDir = Join-Path $outputDir "ghidra_project"
$projectName = "Otwin32"
$ghidraHome = if ($env:GHIDRA_HOME) { $env:GHIDRA_HOME } else { "C:\tools\ghidra_12.0.2_PUBLIC" }
$analyzeHeadless = Join-Path $ghidraHome "support\analyzeHeadless.bat"
$syncScript = Join-Path $scriptDir "sync_scripts.ps1"
$reportPath = Join-Path $outputDir "graphics_api_callers.txt"
$logPath = Join-Path $outputDir "graphics_api_callers.log"
$stdoutPath = $logPath + ".stdout"
$stderrPath = $logPath + ".stderr"

if (-not (Test-Path $analyzeHeadless)) {
    throw "analyzeHeadless.bat not found at '$analyzeHeadless'."
}

& $syncScript
New-Item -ItemType Directory -Force -Path $outputDir | Out-Null

$apiNames = @(
    "FindResourceA",
    "LoadResource",
    "LockResource",
    "SizeofResource",
    "CreatePalette",
    "AnimatePalette",
    "RealizePalette",
    "SelectPalette",
    "StretchDIBits",
    "CreateDialogParamA",
    "DialogBoxParamA"
)

$apiArgString = ($apiNames | ForEach-Object { "`"$_`"" }) -join " "
$cmdCommand = "call `"$analyzeHeadless`" `"$projectDir`" `"$projectName`" -process `"Oregon32.exe`" -noanalysis -postScript `"OtwinDumpImportedApiCallers.java`" `"$reportPath`" $apiArgString"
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
    throw "Graphics API triage failed. See $logPath."
}

Write-Host ""
Write-Host "Report:"
Write-Host "  $reportPath"
