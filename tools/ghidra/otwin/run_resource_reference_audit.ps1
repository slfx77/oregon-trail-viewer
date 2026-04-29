param(
    [string]$OutputPath,
    [string]$Target = "OREGONSP.DLL",
    [string[]]$Resources,
    [string]$AuditDir,
    [switch]$Decompile,
    [switch]$IncludeSmallScalars,
    [switch]$SkipScriptSync
)

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$repoRoot = (Resolve-Path (Join-Path $scriptDir "..\..\..")).Path
$outputDir = Join-Path $scriptDir "output"
$projectDir = Join-Path $outputDir "ghidra_project"
$projectName = "Otwin16"
$ghidraHome = if ($env:GHIDRA_HOME) { $env:GHIDRA_HOME } else { "C:\tools\ghidra_12.0.2_PUBLIC" }
$analyzeHeadless = Join-Path $ghidraHome "support\analyzeHeadless.bat"
$syncScript = Join-Path $scriptDir "sync_scripts.ps1"

if (-not $AuditDir) {
    $AuditDir = Join-Path $repoRoot "artifacts\asset-audit-2026-04-27\full"
}

if (-not (Test-Path $analyzeHeadless)) {
    throw "analyzeHeadless.bat not found at '$analyzeHeadless'. Set GHIDRA_HOME to your Ghidra installation."
}

if (-not $SkipScriptSync -and (Test-Path $syncScript)) {
    & $syncScript
}

New-Item -ItemType Directory -Force -Path $outputDir | Out-Null

$targetKey = ([System.IO.Path]::GetFileName($Target).ToLowerInvariant() -replace '[^a-z0-9]+', '_').Trim('_')
if (-not $OutputPath) {
    $OutputPath = Join-Path $outputDir ("resource_reference_audit_{0}.csv" -f $targetKey)
}

$expandedResources = @()
foreach ($resource in $Resources) {
    foreach ($part in ($resource -split ",")) {
        $trimmed = $part.Trim()
        if ($trimmed) {
            $expandedResources += $trimmed
        }
    }
}

$unreferencedCsv = Join-Path $AuditDir "unreferenced_assets.csv"
$namedCsv = Join-Path $AuditDir "named_assets_for_review.csv"
if ($expandedResources.Count -eq 0) {
    if (Test-Path $unreferencedCsv) {
        $expandedResources += Import-Csv $unreferencedCsv |
            Select-Object -ExpandProperty resource_id -Unique
    }

    if (Test-Path $namedCsv) {
        $expandedResources += Import-Csv $namedCsv |
            Select-Object -ExpandProperty name -Unique
    }
}

$expandedResources = $expandedResources | Where-Object { $_ } | Sort-Object -Unique
if ($expandedResources.Count -eq 0) {
    throw "No resources supplied and no review CSVs found under '$AuditDir'."
}

$scriptArgs = @($OutputPath)
if ($Decompile) {
    $decompileDir = Join-Path $outputDir ("resource_reference_decompile_{0}" -f $targetKey)
    $scriptArgs += @("--decompile-dir", $decompileDir)
}
if ($IncludeSmallScalars) {
    $scriptArgs += "--include-small-scalars"
}
$scriptArgs += $expandedResources

$logPath = Join-Path $outputDir ("resource_reference_audit_{0}.log" -f $targetKey)
$stdoutPath = $logPath + ".stdout"
$stderrPath = $logPath + ".stderr"

$scriptArgString = ($scriptArgs | ForEach-Object { "`"$_`"" }) -join " "
$cmdCommand = "call `"$analyzeHeadless`" `"$projectDir`" `"$projectName`" -process `"$Target`" -noanalysis -postScript `"OtwinDumpResourceReferences.java`" $scriptArgString"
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
    throw "Resource-reference audit failed for $Target. See $logPath."
}

Write-Host ""
Write-Host "Resource-reference audit ($Target):"
Write-Host "  $OutputPath"
