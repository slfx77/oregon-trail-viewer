param(
    [string]$OutputPath,
    [string]$Target = "OREGONSP.DLL",
    [string[]]$Addresses,
    [switch]$AllFunctions,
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

$targetStem = [System.IO.Path]::GetFileNameWithoutExtension($Target).ToLowerInvariant()

if (-not $OutputPath) {
    $OutputPath = Join-Path $outputDir ("function_match_manifest_{0}.csv" -f $targetStem)
}

if (-not $AllFunctions -and ($null -eq $Addresses -or $Addresses.Count -eq 0)) {
    throw "Pass -Addresses for selected functions or -AllFunctions to dump every function."
}

$expandedAddresses = @()
foreach ($address in $Addresses) {
    foreach ($part in ($address -split ",")) {
        $trimmed = $part.Trim()
        if ($trimmed) {
            $expandedAddresses += $trimmed
        }
    }
}

if (-not $AllFunctions -and $expandedAddresses.Count -eq 0) {
    throw "No valid addresses were supplied."
}

if (-not (Test-Path $analyzeHeadless)) {
    throw "analyzeHeadless.bat not found at '$analyzeHeadless'. Set GHIDRA_HOME to your Ghidra installation."
}

if (-not $SkipScriptSync -and (Test-Path $syncScript)) {
    & $syncScript
}

New-Item -ItemType Directory -Force -Path $outputDir | Out-Null

$logPath = Join-Path $outputDir ("function_match_manifest_{0}.log" -f $targetStem)
$stdoutPath = $logPath + ".stdout"
$stderrPath = $logPath + ".stderr"

$scriptArgs = @($OutputPath)
if ($AllFunctions) {
    $scriptArgs += "--all"
}
else {
    $scriptArgs += $expandedAddresses
}

$scriptArgString = ($scriptArgs | ForEach-Object { "`"$_`"" }) -join " "
$cmdCommand = "call `"$analyzeHeadless`" `"$projectDir`" `"$projectName`" -process `"$Target`" -noanalysis -postScript `"OtwinDumpFunctionMatchManifest.java`" $scriptArgString"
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
    throw "Function match manifest export failed for $Target. See $logPath."
}

Write-Host ""
Write-Host "Function match manifest ($Target):"
Write-Host "  $OutputPath"
