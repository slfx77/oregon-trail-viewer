param()

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$outputDir = Join-Path $scriptDir "output"
$projectDir = Join-Path $outputDir "ghidra_project"
$projectName = "Otwin32"
$ghidraHome = if ($env:GHIDRA_HOME) { $env:GHIDRA_HOME } else { "C:\tools\ghidra_12.0.2_PUBLIC" }
$analyzeHeadless = Join-Path $ghidraHome "support\analyzeHeadless.bat"
$syncScript = Join-Path $scriptDir "sync_scripts.ps1"
$reportPath = Join-Path $outputDir "first_graphics_decompile.c"
$logPath = Join-Path $outputDir "first_graphics_decompile.log"
$stdoutPath = $logPath + ".stdout"
$stderrPath = $logPath + ".stderr"

if (-not (Test-Path $analyzeHeadless)) {
    throw "analyzeHeadless.bat not found at '$analyzeHeadless'."
}

& $syncScript
New-Item -ItemType Directory -Force -Path $outputDir | Out-Null

$addresses = @(
    "0x004036b0", # resource load + CreatePalette + Select/RealizePalette
    "0x00403530", # smaller palette selection helper
    "0x004039d0", # dialog/UI path that also touches palette selection/realization
    "0x0040b7b0", # StretchDIBits caller
    "0x00406010"  # dense resource-loading function
)

$addressArgString = ($addresses | ForEach-Object { "`"$_`"" }) -join " "
$cmdCommand = "call `"$analyzeHeadless`" `"$projectDir`" `"$projectName`" -process `"Oregon32.exe`" -noanalysis -postScript `"OtwinDecompileFunctionsByAddress.java`" `"$reportPath`" $addressArgString"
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
    throw "First graphics decompile failed. See $logPath."
}

Write-Host ""
Write-Host "Decompile output:"
Write-Host "  $reportPath"
