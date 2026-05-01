param(
    [ValidateSet("All", "Oregon32.exe", "OREGON32.DLL")]
    [string]$Target = "All",

    [switch]$IncludeNonText,
    [switch]$SkipScriptSync
)

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$outputDir = Join-Path $scriptDir "output"
$projectDir = Join-Path $outputDir "ghidra_project"
$projectName = "Otwin32"
$ghidraHome = if ($env:GHIDRA_HOME) { $env:GHIDRA_HOME } else { "C:\tools\ghidra_12.0.2_PUBLIC" }
$analyzeHeadless = Join-Path $ghidraHome "support\analyzeHeadless.bat"
$syncScript = Join-Path $scriptDir "sync_scripts.ps1"

if (-not (Test-Path $analyzeHeadless)) {
    throw "analyzeHeadless.bat not found at '$analyzeHeadless'. Set GHIDRA_HOME to your Ghidra installation."
}

if (-not $SkipScriptSync -and (Test-Path $syncScript)) {
    & $syncScript
}

New-Item -ItemType Directory -Force -Path $outputDir | Out-Null

$targets = @()
if ($Target -eq "All" -or $Target -eq "Oregon32.exe") {
    $targets += "Oregon32.exe"
}
if ($Target -eq "All" -or $Target -eq "OREGON32.DLL") {
    $targets += "OREGON32.DLL"
}

foreach ($targetName in $targets) {
    $safeName = ($targetName -replace '\.', '_').ToLowerInvariant()
    $outputPath = Join-Path $outputDir ("function_metrics_{0}.csv" -f $safeName)
    $logPath = Join-Path $outputDir ("function_metrics_{0}.log" -f $safeName)
    $stdoutPath = $logPath + ".stdout"
    $stderrPath = $logPath + ".stderr"

    $scriptArgs = @($outputPath)
    if (-not $IncludeNonText) {
        $scriptArgs += "--text-only"
    }

    $scriptArgString = ($scriptArgs | ForEach-Object { "`"$_`"" }) -join " "
    $cmdCommand = "call `"$analyzeHeadless`" `"$projectDir`" `"$projectName`" -process `"$targetName`" -noanalysis -postScript `"OtwinDumpFunctionMetrics.java`" $scriptArgString"
    $cmdArgs = @("/c", $cmdCommand)

    Write-Host "Exporting function metrics for $targetName..."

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
        throw "Function metrics export failed for $targetName. See $logPath."
    }

    Write-Host ""
    Write-Host "Function metrics:"
    Write-Host "  $outputPath"
    Write-Host ""
}
